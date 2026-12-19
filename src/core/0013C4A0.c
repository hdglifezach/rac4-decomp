#include "common.h"
#include "asm_func.h"

/*
 * func_0013C4A0: VU0 library routine with a register interface: input angle
 * in $vf6 (rotated to w), result in $vf4, sign selected by $a3. Evaluates a
 * polynomial with the coefficient vector at D_00167C70 and finishes with
 * sqrt(1 - x^2).
 * Hand-written in the original: it takes and returns its values in VU0
 * registers ($vf6, $vf4), which no C calling convention can express, has no
 * compiler prologue, and ends with an explicit nop. No C form can match.
 */
ASM_FUNC(func_0013C4A0,
    "    lui         $8, %hi(D_00167C70)\n"
    "    addiu       $8, $8, %lo(D_00167C70)\n"
    "    lqc2        $vf5, 0x0($8)\n"
    "    vmr32.w     $vf6, $vf6\n"
    "    vaddx.x     $vf4, $vf0, $vf6x\n"
    "    vmul.x      $vf6, $vf6, $vf6\n"
    "    vmulx.yzw   $vf4, $vf4, $vf0x\n"
    "    vmulw.xyzw  $vf8, $vf5, $vf6w\n"
    "    vsub.xyzw   $vf5, $vf0, $vf0\n"
    "    vmulx.xyzw  $vf8, $vf8, $vf6x\n"
    "    vmulx.xyz   $vf8, $vf8, $vf6x\n"
    "    vaddw.x     $vf4, $vf4, $vf8w\n"
    "    vmulx.xy    $vf8, $vf8, $vf6x\n"
    "    vaddz.x     $vf4, $vf4, $vf8z\n"
    "    vmulx.x     $vf8, $vf8, $vf6x\n"
    "    vaddy.x     $vf4, $vf4, $vf8y\n"
    "    vaddx.x     $vf4, $vf4, $vf8x\n"
    "    vaddx.xy    $vf4, $vf5, $vf4x\n"
    "    vmul.x      $vf7, $vf4, $vf4\n"
    "    vsubx.w     $vf7, $vf0, $vf7x\n"
    "    vsqrt       Q, $vf7w\n"
    "    vwaitq\n"
    "    bne         $7, $0, .L0013C508\n"
    "    vaddq.x     $vf7, $vf0, Q\n"
    "    beq         $0, $0, .L0013C50C\n"
    "    vaddx.x     $vf4, $vf5, $vf7x\n"
    ".L0013C508:\n"
    "    vsubx.x     $vf4, $vf5, $vf7x\n"
    ".L0013C50C:\n"
    "    jr          $31\n"
    "    nop\n");
