#include "common.h"
#include "asm_func.h"

/*
 * void func_L04_0049CBF0(u8 *obj, s32 axis): moves the angle at obj+0x400+axis*4
 * towards obj+0x3F0+axis*4 by at most 1/6 (stops once within 0.0005), then
 * builds the half-angle rotation quaternion about the matching axis (VU0
 * microprogram 0xC60 = sin/cos in $vf15) into the 64-byte slot at
 * obj+0x430+(2, 3 or 0 for axis 2/3/other)*0x40.
 * Hand-written in the original (an asm sequence inlined into the function):
 * trapping `addi $v0, $v1, -1` (SN GCC emits addiu), a switch on the
 * constant 1 kept as live beq tests no compiler leaves unfolded, and a dead
 * `qmtc2.ni $v0, $vf21` after the store. No C form emits these.
 */
ASM_FUNC(func_L04_0049CBF0,
    "    daddu       $6, $4, $0
"
    "    sll         $2, $5, 2
"
    "    addu        $3, $6, $2
"
    "    lui         $1, 0x3A03
"
    "    ori         $1, $1, 0x126F
"
    "    mtc1        $1, $f1
"
    "    daddu       $2, $3, $0
"
    "    lwc1        $f2, 0x400($3)
"
    "    lwc1        $f3, 0x3F0($2)
"
    "    sub.s       $f0, $f3, $f2
"
    "    abs.s       $f0, $f0
"
    "    c.lt.s      $f0, $f1
"
    "    nop         
"
    "    bc1t        .L0049CCE0_func_L04_0049CBF0
"
    "    nop         
"
    "    sub.s       $f0, $f2, $f3
"
    "    lui         $1, 0x3E2A
"
    "    ori         $1, $1, 0xAAAB
"
    "    mtc1        $1, $f1
"
    "    nop         
"
    "    c.lt.s      $f1, $f0
"
    "    nop         
"
    "    bc1tl       .L0049CC50_func_L04_0049CBF0
"
    "    sub.s       $f3, $f2, $f1
"
    ".L0049CC50_func_L04_0049CBF0:
"
    "    addiu       $2, $0, 0x2
"
    "    bne         $5, $2, .L0049CC64_func_L04_0049CBF0
"
    "    addiu       $4, $0, 0x3
"
    "    beq         $0, $0, .L0049CC6C_func_L04_0049CBF0
"
    "    addiu       $4, $0, 0x2
"
    ".L0049CC64_func_L04_0049CBF0:
"
    "    xori        $2, $5, 0x3
"
    "    movn        $4, $0, $2
"
    ".L0049CC6C_func_L04_0049CBF0:
"
    "    lui         $1, 0x3F19
"
    "    ori         $1, $1, 0x999A
"
    "    mtc1        $1, $f0
"
    "    sll         $2, $5, 2
"
    "    lui         $1, 0x3F00
"
    "    mtc1        $1, $f1
"
    "    addu        $2, $6, $2
"
    "    mul.s       $f0, $f3, $f0
"
    "    swc1        $f3, 0x400($2)
"
    "    sll         $4, $4, 6
"
    "    addiu       $3, $0, 0x1
"
    "    vsub.xyzw   $vf1, $vf0, $vf0
"
    "    addu        $4, $4, $6
"
    "    mul.s       $f0, $f0, $f1
"
    "    mfc1        $2, $f0
"
    "    qmtc2.ni    $2, $vf15
"
    "    vcallms     0xC60
"
    "    beq         $3, $0, .L0049CCD0_func_L04_0049CBF0
"
    "    addi        $2, $3, -0x1
"
    "    beq         $2, $0, .L0049CCC8_func_L04_0049CBF0
"
    "    nop         
"
    "    beq         $0, $0, .L0049CCD4_func_L04_0049CBF0
"
    "    vaddx.z     $vf1, $vf1, $vf15x
"
    ".L0049CCC8_func_L04_0049CBF0:
"
    "    beq         $0, $0, .L0049CCD4_func_L04_0049CBF0
"
    "    vaddx.y     $vf1, $vf1, $vf15x
"
    ".L0049CCD0_func_L04_0049CBF0:
"
    "    vaddx.x     $vf1, $vf1, $vf15x
"
    ".L0049CCD4_func_L04_0049CBF0:
"
    "    vsuby.w     $vf1, $vf1, $vf15y
"
    "    sqc2        $vf1, 0x430($4)
"
    "    qmtc2.ni    $2, $vf21
"
    ".L0049CCE0_func_L04_0049CBF0:
"
    "    jr          $31
"
    "    nop         
");
