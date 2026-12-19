#include "common.h"
#include "asm_func.h"

/*
 * f32 func_00453928(f32 x): runs the resident VU0 micro program at 0xC78 on x
 * (in and out through $vf15) and returns the x lane.
 * Hand-written in the original: it uses $at as an ordinary register for the
 * COP1/VU0 transfers (mfc1 $at, $f12 / qmtc2.ni $at / qmfc2.i $at / mtc1 $at, $f0),
 * which SN GCC never allocates, and has no compiler prologue.
 */
ASM_FUNC(func_00453928,
    "    mfc1     $1, $f12\n"
    "    qmtc2.ni $1, $vf15\n"
    "    vcallms  0xC78\n"
    "    qmfc2.i  $1, $vf15\n"
    "    jr       $31\n"
    "    mtc1     $1, $f0\n");
