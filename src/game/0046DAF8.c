#include "common.h"
#include "asm_func.h"

/*
 * func_0046DAF8(s32 count): for each of count scratchpad vectors at
 * 0x70002000, write four quadwords at 0x70000000: VF0, (2^28, 2^28, 2^28, 0)
 * and twice the vector's xyz scaled by 65536. Hand-written in the original:
 * it moves the 2^28 constant into VF20 straight from $at
 * (`lui $at, 0x4D80; qmtc2.ni $at, $vf20`), which SN GCC never allocates
 * as a data register, and it uses fixed VF16/VF20/VF21 plus vmfir.
 */
ASM_FUNC(func_0046DAF8,
    "    lui     $1, 0x4D80\n"
    "    lui     $3, 0x7000\n"
    "    qmtc2.ni $1, $vf20\n"
    "    ori     $2, $3, 0x2000\n"
    "    vaddx.xyz $vf20, $vf0, $vf20x\n"
    "    addiu   $3, $3, -0x40\n"
    "    vmfir.w $vf20, $vi0\n"
    "    lui     $8, 0x4780\n"
    "    qmtc2.ni $8, $vf21\n"
    "    nop\n"
    ".L0046DB30:\n"
    "    lqc2    $vf16, 0x0($2)\n"
    "    addiu   $2, $2, 0x10\n"
    "    vmulx.xyz $vf16, $vf16, $vf21x\n"
    "    sqc2    $vf0, 0x40($3)\n"
    "    sqc2    $vf20, 0x50($3)\n"
    "    addiu   $4, $4, -0x1\n"
    "    sqc2    $vf16, 0x60($3)\n"
    "    addiu   $3, $3, 0x40\n"
    "    bne     $4, $0, .L0046DB30\n"
    "    sqc2    $vf16, 0x30($3)\n"
    "    jr      $31\n"
    "    nop\n");
