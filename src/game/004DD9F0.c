#include "common.h"
#include "asm_func.h"

/*
 * func_004DD9F0(vu0_q *m, s32 count): transforms count points in the
 * scratchpad at 0x70000000 in place by the 4x4 built from the row at
 * D_00222C40 scaled by m's x/y/z/w lanes (results written 0x20 apart).
 * Hand-written in the original: $at is an ordinary register (lq $at /
 * qmtc2.ni $at), a software-pipelined loop whose ACC chain spans the
 * back edge, a 16-byte object read through $gp (only possible with an
 * explicit gp-relative operand, never from SN GCC at -G8), a hand nop
 * after the first loads, and no prologue. No C form can use $at.
 */
__asm__(".extern D_00222C40__gp, 4\n");
ASM_FUNC(func_004DD9F0,
    "    lqc2     $vf17, 0x0($4)\n"
    "    lui      $10, 0x7000\n"
    /* lqc2 $vf18 from D_00222C40 through $gp, spelt as its opcode twin ldc2 (only that macro takes a gp symbol) */
    "    ldc2     $18, D_00222C40__gp\n"
    "    nop\n"
    "    vmulx.xyz $vf20, $vf18, $vf17x\n"
    "    vmuly.xyz $vf21, $vf18, $vf17y\n"
    "    vmulz.xyz $vf22, $vf18, $vf17z\n"
    "    vmulw.xyz $vf23, $vf18, $vf17w\n"
    "    lqc2     $vf15, 0x0($10)\n"
    "    addiu    $10, $10, -0x20\n"
    "    vsuba.xyz ACC, $vf15, $vf23\n"
    "    vmsubax.xyz ACC, $vf20, $vf15x\n"
    ".Lloop_004DD9F0:\n"
    "    vmsubay.xyz ACC, $vf21, $vf15y\n"
    "    lq       $1, 0x40($10)\n"
    "    vmsubz.xyz $vf16, $vf22, $vf15z\n"
    "    addiu    $10, $10, 0x20\n"
    "    qmtc2.ni $1, $vf15\n"
    "    vsuba.xyz ACC, $vf15, $vf23\n"
    "    vmsubax.xyz ACC, $vf20, $vf15x\n"
    "    addiu    $5, $5, -0x1\n"
    "    bne      $5, $0, .Lloop_004DD9F0\n"
    "    sqc2     $vf16, 0x0($10)\n"
    "    jr       $31\n"
    "    nop\n");
