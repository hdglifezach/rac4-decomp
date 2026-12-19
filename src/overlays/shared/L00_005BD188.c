#include "common.h"
#include "asm_func.h"

/*
 * s32 func_L00_005BD188(vu0_q *a, vu0_q *b, vu0_q *n): 1 when
 * dot((a - b).xyz, n.xyz) >= 0 (a on the front side of the plane through b
 * with normal n), else 0.
 * Hand-written in the original: no compiler prologue, $at ($1) used as a plain
 * register, the trapping `addi`/`sub` (SN GCC emits addiu/subu) and an explicit
 * nop before jr. The C form (try1.c, one VU0 block) gives SIZE 52/56 with
 * addiu/subu on $v0/$a0.
 */
ASM_FUNC(func_L00_005BD188,
    "    lqc2       $vf15, 0x0($4)\n"
    "    lqc2       $vf16, 0x0($5)\n"
    "    lqc2       $vf17, 0x0($6)\n"
    "    vsub.xyz   $vf15, $vf15, $vf16\n"
    "    vaddw.xyz  $vf18, $vf0, $vf0w\n"
    "    vmul.xyz   $vf15, $vf15, $vf17\n"
    "    vadday.x   ACC, $vf15, $vf15y\n"
    "    vmaddz.x   $vf15, $vf18, $vf15z\n"
    "    qmfc2.ni   $2, $vf15\n"
    "    addi       $1, $0, 0x1\n"
    "    srl        $2, $2, 31\n"
    "    nop\n"
    "    jr         $31\n"
    "    sub        $2, $1, $2\n");
