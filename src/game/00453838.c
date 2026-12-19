#include "common.h"
#include "asm_func.h"

/*
 * void func_00453838(vu0_q *dst, vu0_q *a, vu0_q *b, s32 size): dst = a | b,
 * one quadword at a time, for size bytes.
 * Hand-written in the original: no compiler prologue, pointer steps with the
 * trapping `addi` (SN GCC emits `addiu`), and a `qmtc2.ni $zero, $vf0` in the
 * loop that no C source produces.
 */
ASM_FUNC(func_00453838,
    ".L00453838_loop:\n"
    "    lq        $2, 0x0($5)\n"
    "    addi      $5, $5, 0x10\n"
    "    lq        $3, 0x0($6)\n"
    "    addi      $6, $6, 0x10\n"
    "    addi      $4, $4, 0x10\n"
    "    addi      $7, $7, -0x10\n"
    "    por       $2, $2, $3\n"
    "    qmtc2.ni  $0, $vf0\n"
    "    bgtz      $7, .L00453838_loop\n"
    "    sq        $2, -0x10($4)\n"
    "    jr        $31\n"
    "    nop\n");
