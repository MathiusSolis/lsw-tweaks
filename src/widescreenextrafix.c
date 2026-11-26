/*
 * WidescreenExtraFix for LEGO Star Wars: The Video Game (2005, PC, LegoStarwars.exe patched to 1.0.0.2).
 *
 * An add-on for the "Lego Star Wars (2005) Fix" widescreen patch (Chip's d3d9.dll wrapper). That patch widens the
 * world camera and keeps the HUD in a 4:3 space. Two things it does not touch:
 *   1. Flying-to-HUD effects (collected studs): the start point and size are computed with the (now wider) world
 *      camera, then drawn in the 4:3 HUD space, so a collected stud jumped sideways before flying to the counter.
 *      Hook at 0x47E3ED (end of the start-point loop 0x47E306, esi = record + 0x3C): record+0x48 (start x) and
 *      record+0x60 (start size) are scaled by K.
 *   2. Icons placed next to a text (stud counter in Dexter's Diner: coin, digits, coin): the coins are placed from
 *      the measured text width [0x33883AC], which is in fractions of the real screen width. The two reads at
 *      0x47F1DE and 0x47F255 go through WidthStub, which scales it by K.
 *   K = ratio / (4/3).
 *
 * The executable's code is encrypted on disk (SecuROM) and decrypted at start: the mod waits until the original
 * bytes appear at every site, and patches nothing if they never match.
 */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define SITE_STUD     0x0047E3EDu   /* mov dword [esi+0x14], 1.0 (7 bytes) */
#define SITE_WIDTH1   0x0047F1DEu   /* fld dword [0x33883AC] */
#define SITE_WIDTH2   0x0047F255u
#define HUD_RATIO     (4.0f / 3.0f)

static const unsigned char k_orig_stud[7]  = {0xC7, 0x46, 0x14, 0x00, 0x00, 0x80, 0x3F};
static const unsigned char k_orig_width[6] = {0xD9, 0x05, 0xAC, 0x83, 0x38, 0x03};

float g_k = 1.0f;   /* ratio / (4/3), read by the stubs */

static FILE *g_log;
static char g_dir[MAX_PATH];
static char g_ini[MAX_PATH + 32];

extern void StudStub(void), WidthStub(void);

__asm__(
    ".intel_syntax noprefix\n"
    ".text\n"
    ".globl _StudStub\n"
    "_StudStub:\n"                         /* esi = effect record + 0x3C */
    "    fld dword ptr [esi+0x0c]\n"
    "    fmul dword ptr [_g_k]\n"
    "    fstp dword ptr [esi+0x0c]\n"      /* record+0x48: start x */
    "    fld dword ptr [esi+0x24]\n"
    "    fmul dword ptr [_g_k]\n"
    "    fstp dword ptr [esi+0x24]\n"      /* record+0x60: start size */
    "    mov dword ptr [esi+0x14], 0x3f800000\n"   /* displaced instruction */
    "    push 0x47E3F4\n"
    "    ret\n"
    ".globl _WidthStub\n"
    "_WidthStub:\n"
    "    fld dword ptr ds:[0x33883AC]\n"
    "    fmul dword ptr [_g_k]\n"
    "    ret\n"
    ".att_syntax\n");

static void Log(const char *fmt, ...)
{
    va_list ap;

    if (!g_log)
        return;
    va_start(ap, fmt);
    vfprintf(g_log, fmt, ap);
    va_end(ap);
    fputc('\n', g_log);
    fflush(g_log);
}

static int Write(uintptr_t addr, const void *bytes, size_t len)
{
    DWORD old;

    if (!VirtualProtect((void *)addr, len, PAGE_EXECUTE_READWRITE, &old))
        return 0;
    memcpy((void *)addr, bytes, len);
    VirtualProtect((void *)addr, len, old, &old);
    FlushInstructionCache(GetCurrentProcess(), (void *)addr, len);
    return 1;
}

static int Branch(uintptr_t site, unsigned char op, const void *target, size_t len)
{
    unsigned char b[8];
    int rel = (int)((uintptr_t)target - (site + 5));

    b[0] = op;
    memcpy(b + 1, &rel, 4);
    memset(b + 5, 0x90, len - 5);
    return Write(site, b, len);
}

static int SitesReady(void)
{
    return !IsBadReadPtr((void *)SITE_STUD, 16) &&
           !memcmp((void *)SITE_STUD, k_orig_stud, sizeof k_orig_stud) &&
           !memcmp((void *)SITE_WIDTH1, k_orig_width, sizeof k_orig_width) &&
           !memcmp((void *)SITE_WIDTH2, k_orig_width, sizeof k_orig_width);
}

/* "auto", "16:9", "3840:1080", "2.37" -> ratio (0 = auto) */
static float ParseRatio(const char *s)
{
    float a, b;

    while (*s == ' ' || *s == '\t')
        s++;
    if (!*s || !_strnicmp(s, "auto", 4))
        return 0.0f;
    if (sscanf(s, "%f:%f", &a, &b) == 2 && a > 0 && b > 0)
        return a / b;
    if (sscanf(s, "%f", &a) == 1 && a > 0.5f && a < 10.0f)
        return a;
    return 0.0f;
}

/* auto: the resolution the widescreen fix uses (its d3d9.ini), else the screen size */
static float AutoRatio(const char **source)
{
    char path[MAX_PATH + 32];
    int w, h;

    snprintf(path, sizeof path, "%s\\d3d9.ini", g_dir);
    w = GetPrivateProfileIntA("RESOLUTION", "width", 0, path);
    h = GetPrivateProfileIntA("RESOLUTION", "height", 0, path);
    if (w > 0 && h > 0) {
        *source = "d3d9.ini";
        return (float)w / (float)h;
    }
    w = GetSystemMetrics(SM_CXSCREEN);
    h = GetSystemMetrics(SM_CYSCREEN);
    *source = "screen size";
    return h > 0 ? (float)w / (float)h : HUD_RATIO;
}

static DWORD WINAPI Install(LPVOID unused)
{
    char buf[64];
    const char *source = "AspectRatio";
    float ratio;
    int i;
    (void)unused;

    /* SecuROM decrypts .text after the DLL is loaded: wait until the sites hold the expected bytes. */
    for (i = 0; i < 1200 && !SitesReady(); i++)
        Sleep(50);
    if (i == 1200) {
        Log("Expected code not found, not patching (not LEGO Star Wars 1.0.0.2?)");
        return 0;
    }

    GetPrivateProfileStringA("WidescreenExtraFix", "AspectRatio", "auto", buf, sizeof buf, g_ini);
    ratio = ParseRatio(buf);
    if (ratio <= 0.0f)
        ratio = AutoRatio(&source);
    if (ratio <= HUD_RATIO + 0.01f) {
        Log("Ratio %.4f (%s): not wider than 4:3, nothing to fix", ratio, source);
        return 0;
    }
    g_k = ratio / HUD_RATIO;

    if (!Branch(SITE_STUD, 0xE9, (void *)StudStub, sizeof k_orig_stud) ||
        !Branch(SITE_WIDTH1, 0xE8, (void *)WidthStub, sizeof k_orig_width) ||
        !Branch(SITE_WIDTH2, 0xE8, (void *)WidthStub, sizeof k_orig_width)) {
        Log("VirtualProtect failed, patch incomplete");
        return 0;
    }
    Log("Installed: ratio %.4f (%s), factor %.4f", ratio, source, g_k);
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE inst, DWORD reason, LPVOID reserved)
{
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        char path[MAX_PATH];
        char *p;

        DisableThreadLibraryCalls(inst);
        GetModuleFileNameA(inst, path, MAX_PATH);
        memcpy(g_dir, path, sizeof g_dir);
        p = strrchr(g_dir, '\\');
        if (p) *p = 0;
        p = strrchr(path, '.');
        if (p) *p = 0;
        snprintf(g_ini, sizeof g_ini, "%s.ini", path);
        strncat(path, ".log", MAX_PATH - strlen(path) - 1);
        g_log = fopen(path, "w");
        Log("WidescreenExtraFix 1.0");
        CloseHandle(CreateThread(NULL, 0, Install, NULL, 0, NULL));
    }
    return TRUE;
}
