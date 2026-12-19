#include "common.h"
#include "asm_func.h"

/*
 * func_004DF848: load the VU0 register state for the following microcode:
 * VF20-VF23 = the matrix at D_00323280 transformed by the matrix at
 * D_00229A80 + 0x100 (VF10-VF13), VF26/VF27 from D_00237240 (+0x190, xy
 * scaled by +0x1D0), VF28-VF31 = the matrix at D_003D9D20, VF24 = 0.
 * Hand-written in the original: no prologue, it uses $at as an ordinary
 * base register (lui/addiu $at), and its results are a VF-register ABI
 * (fixed VF10-VF31 left set for the caller), which C cannot express.
 */
ASM_FUNC(func_004DF848,
    "    .set noreorder\n"
    "    la      $1, D_00229A80\n"
    "    la      $2, D_00237240\n"
    "    lqc2    $vf10, 0x100($1)\n"
    "    lqc2    $vf11, 0x110($1)\n"
    "    lqc2    $vf12, 0x120($1)\n"
    "    lqc2    $vf13, 0x130($1)\n"
    "    la      $1, D_00323280\n"
    "    lqc2    $vf20, 0x0($1)\n"
    "    lqc2    $vf21, 0x10($1)\n"
    "    lqc2    $vf22, 0x20($1)\n"
    "    lqc2    $vf23, 0x30($1)\n"
    "    vmulax.xyzw ACC, $vf10, $vf20x\n"
    "    vmadday.xyzw ACC, $vf11, $vf20y\n"
    "    vmaddaz.xyzw ACC, $vf12, $vf20z\n"
    "    vmaddw.xyzw $vf20, $vf13, $vf20w\n"
    "    vmulax.xyzw ACC, $vf10, $vf21x\n"
    "    vmadday.xyzw ACC, $vf11, $vf21y\n"
    "    vmaddaz.xyzw ACC, $vf12, $vf21z\n"
    "    vmaddw.xyzw $vf21, $vf13, $vf21w\n"
    "    vmulax.xyzw ACC, $vf10, $vf22x\n"
    "    vmadday.xyzw ACC, $vf11, $vf22y\n"
    "    vmaddaz.xyzw ACC, $vf12, $vf22z\n"
    "    vmaddw.xyzw $vf22, $vf13, $vf22w\n"
    "    vmulax.xyzw ACC, $vf10, $vf23x\n"
    "    vmadday.xyzw ACC, $vf11, $vf23y\n"
    "    vmaddaz.xyzw ACC, $vf12, $vf23z\n"
    "    vmaddw.xyzw $vf23, $vf13, $vf23w\n"
    "    lqc2    $vf1, 0x1D0($2)\n"
    "    lqc2    $vf26, 0x190($2)\n"
    "    lqc2    $vf27, 0x1A0($2)\n"
    "    vmul.xy $vf26, $vf26, $vf1\n"
    "    la      $1, D_003D9D20\n"
    "    lqc2    $vf28, 0x0($1)\n"
    "    lqc2    $vf29, 0x10($1)\n"
    "    lqc2    $vf30, 0x20($1)\n"
    "    lqc2    $vf31, 0x30($1)\n"
    "    jr      $31\n"
    "    qmtc2.ni $0, $vf24\n");
