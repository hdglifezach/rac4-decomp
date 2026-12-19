#include "common.h"
#include "asm_func.h"

/*
 * void func_L01_00652110(vu0_q m[4], f32 angle): builds a z-rotation matrix in m:
 * clears rows 0-2, row 3 = $vf0 (0, 0, 0, 1), m[2].z = 1.0, then gets the
 * sine/cosine from func_004FE148 (returned in $f1/$f2, not the C ABI) and
 * stores cos, sin / -sin, cos into rows 0 and 1.
 * Hand-written in the original: no compiler prologue, $ra saved in $t9 with
 * the trapping `addi` (SN GCC saves $ra on the stack with sd), a callee that
 * returns in $f1/$f2, and an explicit nop. No C form can keep $ra in $t9.
 */
ASM_FUNC(func_L01_00652110,
    "    addi    $25, $31, 0x0\n"
    "    sq      $0, 0x0($4)\n"
    "    lui     $5, 0x3F80\n"
    "    sq      $0, 0x10($4)\n"
    "    sq      $0, 0x20($4)\n"
    "    sqc2    $vf0, 0x30($4)\n"
    "    jal     func_004FE148\n"
    "    sw      $5, 0x28($4)\n"
    "    neg.s   $f4, $f1\n"
    "    swc1    $f2, 0x0($4)\n"
    "    swc1    $f1, 0x4($4)\n"
    "    nop\n"
    "    addi    $31, $25, 0x0\n"
    "    swc1    $f4, 0x10($4)\n"
    "    jr      $31\n"
    "    swc1    $f2, 0x14($4)\n");
