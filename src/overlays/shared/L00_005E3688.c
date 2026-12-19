#include "common.h"
#include "asm_func.h"

/*
 * func_L00_005E3688(void *obj, vu0_q *out): reads three byte indices from the
 * doubleword at obj+0x38 into the 64-byte table D_00245080; with a zero
 * blend weight (byte 2) copies entry a's vector, else writes
 * a * (1 - t) + b * t with t = weight as 12-bit fixed point (vitof12).
 * Hand-written in the original: $at is an ordinary register (andi/sll/add
 * $at), the trapping `add` (SN GCC only emits addu), a hand nop after the
 * table address, and no prologue. No C form can use $at or emit `add`.
 */
ASM_FUNC(func_L00_005E3688,
    "    ld       $4, 0x38($4)\n"
    "    lui      $6, %hi(D_00245080)\n"
    "    addiu    $6, $6, %lo(D_00245080)\n"
    "    nop\n"
    "    andi     $1, $4, 0xFF\n"
    "    srl      $2, $4, 8\n"
    "    srl      $3, $4, 16\n"
    "    andi     $2, $2, 0xFF\n"
    "    andi     $3, $3, 0xFF\n"
    "    sll      $1, $1, 6\n"
    "    bgtz     $3, .Lblend_005E3688\n"
    "    sll      $2, $2, 6\n"
    "    add      $1, $1, $6\n"
    "    lqc2     $vf15, 0x10($1)\n"
    "    jr       $31\n"
    "    sqc2     $vf15, 0x0($5)\n"
    ".Lblend_005E3688:\n"
    "    sll      $3, $3, 4\n"
    "    add      $1, $1, $6\n"
    "    qmtc2.ni $3, $vf17\n"
    "    add      $2, $2, $6\n"
    "    lqc2     $vf15, 0x10($1)\n"
    "    lqc2     $vf16, 0x10($2)\n"
    "    vitof12.x $vf17, $vf17\n"
    "    vsubx.w  $vf17, $vf0, $vf17x\n"
    "    vmulaw.xyz ACC, $vf15, $vf17w\n"
    "    vmaddx.xyz $vf15, $vf16, $vf17x\n"
    "    jr       $31\n"
    "    sqc2     $vf15, 0x0($5)\n");
