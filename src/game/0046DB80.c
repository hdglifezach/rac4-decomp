#include "common.h"
#include "asm_func.h"

/*
 * void func_0046DB80(s32 first, s32 count, u16 *keep, u16 *extra): walks the
 * 64-byte scratchpad records from 0x70000000 + first * 0x40, clearing or
 * setting byte +0x3D per record (set when the record index is listed in the
 * keep table) and mirroring the flag into VU0 data memory with viswr.w at
 * $vi2; a second pass marks the indices listed in extra.
 * Hand-written in the original: no compiler prologue, $at used as a plain data
 * register (`addiu $at, $zero, 1` kept live across the loops, `sb $at`, ctc2
 * $at), and VU0 integer registers $vi1/$vi2 used as loop state.
 */
ASM_FUNC(func_0046DB80,
    "    lui         $3, 0x7000
"
    "    sll         $8, $4, 6
"
    "    ctc2.ni     $4, $vi2
"
    "    addiu       $1, $0, 0x1
"
    "    ctc2.ni     $1, $vi1
"
    "    addu        $3, $3, $8
"
    "    bne         $6, $0, .L0046DBC8_func_0046DB80
"
    "    addu        $5, $4, $5
"
    ".L0046DBA0_func_0046DB80:
"
    "    addiu       $4, $4, 0x1
"
    "    viswr.w     $vi0, ($vi2)
"
    "    sb          $0, 0x3D($3)
"
    "    viaddi      $vi2, $vi2, 0x1
"
    "    bne         $4, $5, .L0046DBA0_func_0046DB80
"
    "    addiu       $3, $3, 0x40
"
    "    sb          $1, 0x3D($3)
"
    "    nop         
"
    "    jr          $31
"
    "    viswr.w     $vi1, ($vi2)
"
    ".L0046DBC8_func_0046DB80:
"
    "    lhu         $2, 0x0($6)
"
    "    addu        $2, $2, $6
"
    "    lb          $9, 0x4($2)
"
    "    addiu       $2, $2, 0x1
"
    ".L0046DBD8_func_0046DB80:
"
    "    bne         $9, $4, .L0046DBF8_func_0046DB80
"
    "    addiu       $4, $4, 0x1
"
    "    lb          $9, 0x4($2)
"
    "    addiu       $2, $2, 0x1
"
    "    sb          $0, 0x3D($3)
"
    "    addiu       $3, $3, 0x40
"
    "    beq         $0, $0, .L0046DC08_func_0046DB80
"
    "    viswr.w     $vi0, ($vi2)
"
    ".L0046DBF8_func_0046DB80:
"
    "    sb          $1, 0x3D($3)
"
    "    nop         
"
    "    addiu       $3, $3, 0x40
"
    "    viswr.w     $vi1, ($vi2)
"
    ".L0046DC08_func_0046DB80:
"
    "    bne         $4, $5, .L0046DBD8_func_0046DB80
"
    "    viaddi      $vi2, $vi2, 0x1
"
    "    sb          $1, 0x3D($3)
"
    "    nop         
"
    "    bne         $7, $0, .L0046DC28_func_0046DB80
"
    "    viswr.w     $vi1, ($vi2)
"
    "    jr          $31
"
    "    nop         
"
    ".L0046DC28_func_0046DB80:
"
    "    lhu         $2, 0x0($7)
"
    "    lui         $3, 0x7000
"
    "    addu        $2, $2, $7
"
    "    lb          $9, 0x4($2)
"
    "    ctc2.ni     $9, $vi2
"
    "    sll         $8, $9, 6
"
    "    addu        $3, $3, $8
"
    "    addu        $4, $9, $0
"
    ".L0046DC48_func_0046DB80:
"
    "    bne         $9, $4, .L0046DC68_func_0046DB80
"
    "    addiu       $4, $4, 0x1
"
    "    lb          $9, 0x5($2)
"
    "    addiu       $2, $2, 0x1
"
    "    sb          $0, 0x3D($3)
"
    "    addiu       $3, $3, 0x40
"
    "    beq         $0, $0, .L0046DC70_func_0046DB80
"
    "    viswr.w     $vi0, ($vi2)
"
    ".L0046DC68_func_0046DB80:
"
    "    addiu       $3, $3, 0x40
"
    "    nop         
"
    ".L0046DC70_func_0046DB80:
"
    "    bgez        $9, .L0046DC48_func_0046DB80
"
    "    viaddi      $vi2, $vi2, 0x1
"
    "    jr          $31
"
    "    nop         
");
