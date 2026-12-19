#include "common.h"
#include "asm_func.h"

/*
 * func_004FE148(f32 angle): runs the resident VU0 micro program at 0xC60 on
 * angle (in and out through $vf15) and returns its x and y lanes in $f1 and
 * $f2 (a sin/cos pair).
 * Hand-written in the original: results come back in $f1/$f2, outside the C
 * float return convention ($f0), the VU0 wait is padded by hand with
 * nop/vnop/nop and a nop after qmfc2.ni, and there is no compiler prologue.
 */
ASM_FUNC(func_004FE148,
    "    mfc1     $8, $f12\n"
    "    qmtc2.ni $8, $vf15\n"
    "    vcallms  0xC60\n"
    "    nop\n"
    "    vnop\n"
    "    nop\n"
    "    qmfc2.ni $8, $vf15\n"
    "    nop\n"
    "    mtc1     $8, $f1\n"
    "    prot3w   $9, $8\n"
    "    jr       $31\n"
    "    mtc1     $9, $f2\n");
