#include "common.h"
#include "asm_func.h"

/*
 * s32 func_L01_0055D570(vu0_q *a, vu0_q *b): sphere overlap test. With xyz
 * the centres and w the radii, returns 1 when |a - b|^2 < (a.w + b.w)^2,
 * else 0 (sign of the VU0 result lane).
 * Hand-written in the original: it returns through the trapping `addi`
 * (`addi $v0, $zero, 1` / `0`), which SN GCC never emits (it uses addiu),
 * leaves the bgez delay slot as a nop, pads the VU0 pipeline with a nop by
 * hand, and has no prologue. No C form emits `addi`.
 */
ASM_FUNC(func_L01_0055D570,
    "    lqc2     $vf15, 0x0($4)\n"
    "    lqc2     $vf16, 0x0($5)\n"
    "    vsub.xyz $vf17, $vf15, $vf16\n"
    "    vadd.w   $vf18, $vf15, $vf16\n"
    "    vaddw.xyz $vf19, $vf0, $vf0w\n"
    "    nop\n"
    "    vmul.xyz $vf17, $vf17, $vf17\n"
    "    vmul.w   $vf18, $vf18, $vf18\n"
    "    vaddax.y ACC, $vf17, $vf17x\n"
    "    vmaddaz.y ACC, $vf19, $vf17z\n"
    "    vmsubw.y $vf17, $vf19, $vf18w\n"
    "    qmfc2.ni $2, $vf17\n"
    "    bgez     $2, 1f\n"
    "    nop\n"
    "    jr       $31\n"
    "    addi     $2, $0, 1\n"
    "1:\n"
    "    jr       $31\n"
    "    addi     $2, $0, 0\n");
