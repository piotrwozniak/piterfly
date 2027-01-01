#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Measure a sibling Tonitor checkout in isolation. Nothing is linked into piterfly."""
import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path

import build

PROBE = r"""
#define RING_PUBLISH() __asm__ volatile("" ::: "memory")
#define POOL __attribute__((section(".pool")))
#include <stdint.h>
extern void str_cpy(char *, const char *, unsigned);
extern unsigned str_len(const char *);
extern int str_eq(const char *,const char *);
#include "voice.c"
void start(unsigned speed) { vo_init(); vo_rate(speed); }
void say(const char *text, int now) { vo_begin(now); vo_text(text); vo_end(); }
int render(int32_t *p, unsigned n) { vo_block(p,n); return vce.dk; }
#ifdef SCREEN
void capture(const char *s, unsigned c, unsigned x, unsigned y, int on, unsigned ms) {
    sp_cap_begin(); sp_cap_text(s,c); sp_cap_commit(x,y); sp_tick(on,ms);
}
#endif
"""
BENCH = r"""
#include <time.h>
#define main selftest
#include "voice_demo.c"
#undef main
int main(void) {
    vo_init();
    for (unsigned rate=0; rate<5; rate++) {
        volatile long sum=0;
        unsigned long samples=0;
        vo_rate(rate);
        clock_t t=clock();
        for (unsigned j=0; j<200; j++) {
            vo_begin(1);
            vo_text("Track 7 drums kit 4. Tempo 124 beats per minute. Filter cutoff 75 percent");
            vo_end();
            do { vo_block(blk,64); samples+=64; sum+=blk[7]; } while (vo_busy());
        }
        double elapsed=(clock()-t)/(double)CLOCKS_PER_SEC;
        printf("rate %d: %lu samples %.4fs CPU %.2f ns/sample %.3f%% host core %ld\n",
               rate+1,samples,elapsed,elapsed*1e9/samples,elapsed*4410000/samples,sum);
    }
}
"""


def measure(root):
    out = build.OUT / "tonitor-probe"
    out.mkdir(parents=True, exist_ok=True)
    shutil.copy2(root / "firmware/src/voice.c", out)
    subprocess.run([sys.executable, root / "tools/gen_voice.py", root / "tools/voice_words.txt",
                    out / "voice_dict.h"], check=True)
    (out / "probe.c").write_text(PROBE)
    for name, options in (("voice", []), ("capture", ["-DSCREEN"])):
        obj = out / (name + ".o")
        build.tc("cc", *build.CFLAGS, "-mllvm", "-inline-threshold=0", "-mllvm",
                 "-jump-threading-threshold=0", *options, "-c", out / "probe.c", "-o", obj)
        raw = build.tc("common/bin/objdump", "-h", obj)
        (out / (name + ".sections")).write_text(raw)
        sizes = dict.fromkeys(("text", "rodata", "data", "bss", "pool"), 0)
        for section, size in re.findall(r"^\s*\d+\s+\.(\w+)\S*\s+([0-9a-f]+)", raw, re.M):
            if section in sizes:
                sizes[section] += int(size, 16)
        print(name, sizes, "flash", sum(sizes[k] for k in ("text", "rodata", "data")),
              "RAM", sum(sizes[k] for k in ("data", "bss", "pool")), flush=True)
    (out / "bench.c").write_text(BENCH)
    tests = root / "tests/host"
    for src, args in ((tests / "voice_demo.c", ["-c"]), (out / "bench.c", [])):
        exe = out / src.stem
        subprocess.run(["cc", "-O2", "-std=gnu99", "-I", out, "-I", tests, src, "-o", exe], check=True)
        subprocess.run([exe, *args], check=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("checkout", type=Path, nargs="?", default=build.SRC.parent / "tonitor")
    measure(parser.parse_args().checkout.resolve())
