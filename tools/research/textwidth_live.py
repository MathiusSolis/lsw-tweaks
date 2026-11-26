#!/usr/bin/env python3
# textwidth_live.py PID apply | revert | status   (LEGO Star Wars: The Video Game, 1.0.0.2 exe)
# Cantina counter: coins placed at -/+ (measured text width [0x33883AC] * 0.5 + gap). The two reads
# `fld dword [0x33883AC]` at 0x47F1DE and 0x47F255 become `call stub; nop`; stub 0x64A880 = fld [W]; fmul [K]; ret.
# K shared with stud_flight_live.py at 0x64A8F0.
import os, signal, struct, sys
SITES, STUB, KA, W = (0x47F1DE, 0x47F255), 0x64A880, 0x64A8F0, 0x33883AC
ORIG = b'\xd9\x05' + struct.pack('<I', W)
stub = ORIG + b'\xd8\x0d' + struct.pack('<I', KA) + b'\xc3'
pid = int(sys.argv[1]); mem = open(f'/proc/{pid}/mem', 'r+b', buffering=0)
def rd(a, n): mem.seek(a); return mem.read(n)
def wr(a, b):
    os.kill(pid, signal.SIGSTOP)
    try: mem.seek(a); mem.write(b)
    finally: os.kill(pid, signal.SIGCONT)
def call(s): return b'\xe8' + struct.pack('<i', STUB - (s + 5)) + b'\x90'
cmd = sys.argv[2]
if cmd == 'status':
    for s in SITES: print(hex(s), rd(s, 6).hex(), 'orig' if rd(s, 6) == ORIG else 'patched' if rd(s, 6) == call(s) else '?')
    print('K', struct.unpack('<f', rd(KA, 4))[0])
elif cmd == 'apply':
    if any(rd(s, 6) != ORIG for s in SITES): sys.exit('sites not original')
    if rd(STUB, 0x20) != b'\0' * 0x20: sys.exit('stub area not empty')
    wr(STUB, stub)
    for s in SITES: wr(s, call(s))
    print('applied (K from 0x64A8F0)')
elif cmd == 'revert':
    for s in SITES: wr(s, ORIG)
    print('reverted')
