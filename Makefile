# WidescreenExtraFix: build with the i686 MinGW-w64 toolchain (Arch/CachyOS: pacman -S mingw-w64-gcc python)
CC      = i686-w64-mingw32-gcc
PYTHON  = python3
CFLAGS  = -O2 -Wall -Wextra
LDFLAGS = -shared -s -static-libgcc
VERSION = 1.0

all: WidescreenExtraFix.asi

WidescreenExtraFix.asi: src/widescreenextrafix.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ src/widescreenextrafix.c

dist: WidescreenExtraFix.asi
	@mkdir -p dist
	$(PYTHON) -c "import zipfile; z=zipfile.ZipFile('dist/WidescreenExtraFix-$(VERSION).zip','w',zipfile.ZIP_DEFLATED); [z.write(f) for f in ('WidescreenExtraFix.asi','WidescreenExtraFix.ini','README.md','LICENSE')]; z.close()"
	@echo "dist/WidescreenExtraFix-$(VERSION).zip"

clean:
	rm -rf WidescreenExtraFix.asi dist

.PHONY: all dist clean
