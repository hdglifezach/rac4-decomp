#include "common.h"
#include "asm_func.h"

/*
 * f32 func_00453940(f32 x): passes x to the resident VU0 microprogram at
 * 0xC88 in VF15 and returns its x lane. Hand-written in the original: no
 * prologue, and it uses $at as an ordinary register for both transfers
 * (mfc1/qmtc2.ni and qmfc2.i/mtc1), which SN GCC never allocates.
 */
ASM_FUNC(func_00453940,
    "    mfc1    $1, $f12\n"
    "    qmtc2.ni $1, $vf15\n"
    "    vcallms 0xC88\n"
    "    qmfc2.i $1, $vf15\n"
    "    jr      $31\n"
    "    mtc1    $1, $f0\n");
