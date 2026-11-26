#!/usr/bin/env python3
# stud_flight_live.py PID apply K | k K | revert | status   (LEGO Star Wars: The Video Game, 1.0.0.2 exe)
# Same engine code as LSW II: loop 0x47E306 converts each flying-to-HUD effect's world start into camera units
# (rec+0x48 x via call 0x4B3010) and computes the start size (rec+0x60), then `mov dword [esi+0x14],1.0` at
# 0x47E3ED (esi = rec+0x3C). Hook there -> cave 0x64A800: x *= K, size *= K, then the original mov, back to 0x47E3F4.
# K at 0x64A8F0 (read only: .text is not writable at run time).
import os, signal, struct, sys
SITE, RESUME, CAVE, KA = 0x47E3ED, 0x47E3F4, 0x64A800, 0x64A8F0
ORIG = bytes.fromhex('c746140000803f')
def fmul(off): return bytes.fromhex('d946') + bytes([off]) + b'\xd8\x0d' + struct.pack('<I', KA) + bytes.fromhex('d95e') + bytes([off])
code = fmul(0x0c) + fmul(0x24) + ORIG + b'\x68' + struct.pack('<I', RESUME) + b'\xc3'
hook = b'\xe9' + struct.pack('<i', CAVE - (SITE + 5)) + b'\x90\x90'
pid = int(sys.argv[1]); mem = open(f'/proc/{pid}/mem', 'r+b', buffering=0)
def rd(a, n): mem.seek(a); return mem.read(n)
def wr(a, b):
    os.kill(pid, signal.SIGSTOP)
    try: mem.seek(a); mem.write(b)
    finally: os.kill(pid, signal.SIGCONT)
site, cmd = rd(SITE, 7), sys.argv[2]
if cmd == 'status':
    print('site', site.hex(), 'patched' if site == hook else 'original' if site == ORIG else '?', 'K', struct.unpack('<f', rd(KA, 4))[0])
elif cmd == 'apply':
    if site != ORIG: sys.exit('site not original')
    if rd(CAVE, 0x100) != b'\0' * 0x100: sys.exit('cave not empty')
    wr(KA, struct.pack('<f', float(sys.argv[3]))); wr(CAVE, code); wr(SITE, hook); print('applied K', sys.argv[3])
elif cmd == 'k':
    wr(KA, struct.pack('<f', float(sys.argv[3]))); print('K', sys.argv[3])
elif cmd == 'revert':
    wr(SITE, ORIG); print('reverted')
