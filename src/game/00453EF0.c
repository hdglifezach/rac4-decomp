#include "common.h"
#include "asm_func.h"

/*
 * s32 func_00453EF0(vu0_q *m, vu0_q *point, vu0_q *out): transforms
 * (point - m[3]) by the rotation rows m[4..6], stores it in out when
 * out > 0, and returns 1 when the result lies inside the clip cube
 * (vclipw.xyz against w = 1, clip flags read back from $vi18).
 * Hand-written in the original: no compiler prologue, the trapping `add`
 * (SN GCC emits addu/daddu), explicit nop padding between every VU0 op,
 * and ctc2/cfc2 on the clip flag register $vi18, which C cannot reach.
 */
ASM_FUNC(func_00453EF0,
    "    lqc2         $vf24, 0x30($4)\n"
    "    nop\n"
    "    lqc2         $vf25, 0x0($5)\n"
    "    nop\n"
    "    vsub.xyzw    $vf26, $vf25, $vf24\n"
    "    nop\n"
    "    lqc2         $vf21, 0x40($4)\n"
    "    nop\n"
    "    lqc2         $vf22, 0x50($4)\n"
    "    nop\n"
    "    lqc2         $vf23, 0x60($4)\n"
    "    nop\n"
    "    vmulax.xyzw  ACC, $vf21, $vf26x\n"
    "    ctc2.ni      $0, $vi18\n"
    "    vmadday.xyzw ACC, $vf22, $vf26y\n"
    "    nop\n"
    "    vmaddz.xyzw  $vf27, $vf23, $vf26z\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    vclipw.xyz   $vf27, $vf0w\n"
    "    nop\n"
    "    bgtzl        $6, .L00453EF0_skip\n"
    "    sqc2         $vf27, 0x0($6)\n"
    ".L00453EF0_skip:\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    cfc2.ni      $8, $vi18\n"
    "    add          $2, $0, $0\n"
    "    beql         $8, $0, .L00453EF0_out\n"
    "    ori          $2, $2, 0x1\n"
    ".L00453EF0_out:\n"
    "    jr           $31\n"
    "    nop\n");
