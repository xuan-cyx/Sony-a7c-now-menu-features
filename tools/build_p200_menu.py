#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""build_p200_menu.py — 构建 FW 2.00 菜单 mod（MenuA7C2_200.mod）。

用法：
    python tools/build_p200_menu.py [src=...] [name=...] [out=...] [bss=81920]

需要 ARM GNU Toolchain（arm-none-eabi-gcc / ld / readelf）。
工具链查找顺序：
    1. 环境变量 ARM_GCC_BIN 指向的 bin 目录
    2. 系统 PATH
"""
import csv
import hashlib
import io
import os
import shutil
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

SRC = "src/menu_a7c2_sfx200.c"
TRAMP = "src/menu_a7c2_trampoline200.S"
LINKER = "src/mod_v2.ld"
PACK = "tools/pack_smod.py"
LAYOUT = "resources/reference_layout_ilce7c_fw200.txt"
NAME = "A7C II 菜单"
OUT = "dist/MenuA7C2_200.mod"
BSS = 81920

for a in sys.argv[1:]:
    if a.startswith("src="):
        SRC = a[4:]
    elif a.startswith("name="):
        NAME = a[5:]
    elif a.startswith("out="):
        OUT = a[4:]
    elif a.startswith("bss="):
        BSS = int(a[4:], 0)
    else:
        raise SystemExit("unknown arg: " + a)


def find_tool(name):
    base = os.environ.get("ARM_GCC_BIN")
    if base:
        for cand in (name + ".exe", name):
            p = os.path.join(base, cand)
            if os.path.isfile(p):
                return p
    p = shutil.which(name)
    if p:
        return p
    raise SystemExit(
        "找不到 %s：请安装 ARM GNU Toolchain，并把 bin 目录加入 PATH，"
        "或设置环境变量 ARM_GCC_BIN 指向 bin 目录。" % name
    )


CC = find_tool("arm-none-eabi-gcc")
LD = find_tool("arm-none-eabi-ld")
READELF = find_tool("arm-none-eabi-readelf")

WB = "build/p200menu"
os.makedirs(os.path.join(ROOT, WB), exist_ok=True)
os.makedirs(os.path.dirname(os.path.join(ROOT, OUT)), exist_ok=True)

FLAGS = ("-mthumb -mcpu=cortex-a5 -mfpu=vfpv3-d16 -mfloat-abi=softfp -Os -ffreestanding "
         "-fno-builtin -nostdlib -nostartfiles -fno-stack-protector -fomit-frame-pointer "
         "-Wno-unused-parameter -fpie -fvisibility=hidden").split()

KEYS = ["0x15010011", "0x15010012", "0x15010014",
        "0x15010041", "0x15010042", "0x15010051", "0x15010052", "0x15010061", "0x15010062",
        "0x15010071", "0x15010072", "0x15010081", "0x15010082", "0x15010092", "0x150100a2",
        "0x150100f1", "0x150100f2"]


def run(cmd, **kw):
    print("+", " ".join(cmd))
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace", **kw)
    if p.stdout.strip():
        print(p.stdout.rstrip())
    if p.returncode != 0:
        print(p.stderr.rstrip())
        raise SystemExit("FAILED: %s" % cmd[0])
    return p


o = WB + "/a.o"
run([CC] + FLAGS + ["-c", SRC, "-o", o])
to = WB + "/tramp.o"
run([CC, "-mthumb", "-mcpu=cortex-a5", "-c", TRAMP, "-o", to])

sec = run([READELF, "-S", o]).stdout
if "data.rel" in sec:
    raise SystemExit("!! .data.rel 段出现：源码里有指针数组")

elf = WB + "/a.elf"
run([LD, "--build-id=none", "-T", LINKER, o, to, "-o", elf])

pack = [sys.executable, PACK, "--elf", elf,
        "--name", NAME, "--on", "a7c2_life", "--off", "a7c2_life",
        "--bss", str(BSS), "--auto-on",
        "--hook", "0x065987fe:90b583b000af04467960:a7c2_evq_push_trampoline",
        "--reloc-layout", LAYOUT,
        "--data-symbol", "RAIL_TO_TAB",
        "--no-reloc", "0x05d00000"]
for k in KEYS:
    pack += ["--no-reloc", k]
pack += ["--out", OUT]
p = run(pack)
if p.stdout.strip():
    print(p.stdout.strip()[:400])

d = open(os.path.join(ROOT, OUT), "rb").read()
magic, ver, flags, name, clen, csum, bss, on, off, nh = struct.unpack_from("<III32s6I", d, 0)
print("\n== header ==")
print("magic=0x%08x ver=%d flags=0x%x name=%r code=%d bss=%d on=0x%x off=0x%x hooks=%d size=%d"
      % (magic, ver, flags, name.split(b"\0")[0].decode("utf-8", "replace"), clen, bss, on, off, nh, len(d)))
assert magic == 0x444F4D53 and ver == 2
assert flags & 0x8, "缺少 AUTO_ON(0x8)"
assert flags & 0x4, "缺少 RELOC(0x4)"
assert on == off and on & 1 and on < clen
print("sha256:", hashlib.sha256(d).hexdigest())

# ---- 重定位表概要（符号名解析需要 build/fw200/syms_*.csv，可选） ----
RELOC_MAGIC = 0x31434C52
pos = 68 + 40 * nh + clen
if pos + 8 <= len(d) and struct.unpack_from("<I", d, pos)[0] == RELOC_MAGIC:
    _, used, nrel = struct.unpack_from("<IHH", d, pos)
    print("== reloc: %d words, %d libs ==" % (nrel, used))
    sym_dir = os.path.join(ROOT, "build", "fw200")
    if all(os.path.isfile(os.path.join(sym_dir, "syms_%s.csv" % t)) for t in ("libObj", "viewUnified2", "CautionConfig")):
        q = pos + 8
        libs = []
        for _ in range(used):
            lo, hi, nm = struct.unpack_from("<II24s", d, q)
            libs.append((nm.split(b"\0")[0].decode(), lo, hi))
            q += 32
        code = d[68 + 40 * nh: 68 + 40 * nh + clen]
        symtab = {}
        for tag in ("libObj", "viewUnified2", "CautionConfig"):
            rows = list(csv.reader(io.open(os.path.join(sym_dir, "syms_%s.csv" % tag), encoding="utf-8")))[1:]
            symtab[tag] = sorted((int(v, 16) & ~1, int(sz), nm) for v, sz, sh, t, nm in rows if int(v, 16))

        def who(lib, v):
            t = lib[:-3]
            for b, sz, nm in symtab.get(t, []):
                if b <= v < b + sz:
                    return nm
            return "<no sym>"

        byname = {}
        for i in range(nrel):
            w = struct.unpack_from("<I", d, q)[0]
            q += 4
            off_ = w & 0xFFFFFF
            li = (w >> 24) & 0xFF
            v = struct.unpack_from("<I", code, off_)[0]
            lib = libs[li][0]
            rel = (v & ~1) - libs[li][1]
            nm = who(lib, rel)
            byname[nm] = v
        print("== unique targets ==")
        for nm, v in sorted(byname.items(), key=lambda kv: kv[1]):
            print("  0x%08x  %s" % (v, nm))
    else:
        print("（未附带符号表 CSV，跳过符号名解析）")
else:
    print("!! no RLC1 table found")