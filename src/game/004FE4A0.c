#include "common.h"
#include "asm_func.h"

/*
 * func_004FE4A0: run the VU0 microprogram at 0xE90, load $s0-$s7 into
 * VF16-VF23 and run the one at 0xE10. Hand-written in the original: no
 * prologue, its inputs are the caller's callee-saved registers $s0-$s7
 * (no C argument lives there), and it pads with `nop` after each vcallms
 * and ends with a `vnop` in the delay slot.
 */
ASM_FUNC(func_004FE4A0,
    "    vcallms 0xE90\n"
    "    nop\n"
    "    qmtc2.ni $16, $vf16\n"
    "    qmtc2.ni $17, $vf17\n"
    "    qmtc2.ni $18, $vf18\n"
    "    qmtc2.ni $19, $vf19\n"
    "    qmtc2.ni $20, $vf20\n"
    "    qmtc2.ni $21, $vf21\n"
    "    qmtc2.ni $22, $vf22\n"
    "    qmtc2.ni $23, $vf23\n"
    "    vcallms 0xE10\n"
    "    nop\n"
    "    jr      $31\n"
    "    vnop\n");
