#include "common.h"
#include "asm_func.h"

/*
 * void func_004DFDD8(vu0_q *pts, s32 count, u8 *out): transforms each 32-byte
 * point (xyz position, w extent) by the camera matrix at D_002374C0 combined
 * with the matrix at D_00323280 and writes one byte per point: the sign bits
 * of |p.xy| - p.z * D_002374C0[4].xy + w * D_002374C0[6].xy (an outside-screen
 * test for x and y).
 * Hand-written in the original: no compiler prologue, $at used as a plain
 * data register (qmfc2.ni $at, srl/or on $at, sb $at), trapping `addi` on the
 * counters (SN GCC emits `addiu`), software-pipelined loop with `pref`, and
 * fixed VF registers $vf6-$vf28 kept across the loop (no C VU0 allocation
 * reaches $vf20-$vf28). 14 identical overlay copies.
 */
ASM_FUNC(func_004DFDD8,
    "    lui         $1, %hi(D_002374C0)
"
    "    addiu       $1, $1, %lo(D_002374C0)
"
    "    lqc2        $vf24, 0x30($1)
"
    "    lqc2        $vf6, 0x0($1)
"
    "    lqc2        $vf7, 0x10($1)
"
    "    lqc2        $vf8, 0x20($1)
"
    "    lqc2        $vf20, 0x40($1)
"
    "    lqc2        $vf22, 0x60($1)
"
    "    lui         $1, %hi(D_00323280)
"
    "    addiu       $1, $1, %lo(D_00323280)
"
    "    lqc2        $vf11, 0x0($1)
"
    "    lqc2        $vf12, 0x10($1)
"
    "    lqc2        $vf13, 0x20($1)
"
    "    lqc2        $vf14, 0x30($1)
"
    "    vmulax.xyz  ACC, $vf6, $vf11x
"
    "    vmadday.xyz ACC, $vf7, $vf11y
"
    "    vmaddz.xyz  $vf25, $vf8, $vf11z
"
    "    vmulax.xyz  ACC, $vf6, $vf12x
"
    "    vmadday.xyz ACC, $vf7, $vf12y
"
    "    vmaddz.xyz  $vf26, $vf8, $vf12z
"
    "    vmulax.xyz  ACC, $vf6, $vf13x
"
    "    vmadday.xyz ACC, $vf7, $vf13y
"
    "    vmaddz.xyz  $vf27, $vf8, $vf13z
"
    "    vmulax.xyz  ACC, $vf6, $vf14x
"
    "    vmadday.xyz ACC, $vf7, $vf14y
"
    "    vmaddz.xyz  $vf28, $vf8, $vf14z
"
    "    lqc2        $vf10, 0x0($4)
"
    "    addi        $6, $6, -0x1
"
    "    vmulax.xyz  ACC, $vf25, $vf10x
"
    "    vmadday.xyz ACC, $vf26, $vf10y
"
    "    vmaddaz.xyz ACC, $vf27, $vf10z
"
    "    vmaddw.xyz  $vf11, $vf28, $vf0w
"
    "    vmulw.xy    $vf12, $vf22, $vf10w
"
    "    vmulz.xy    $vf13, $vf20, $vf11z
"
    "    vabs.xy     $vf14, $vf11
"
    "    nop         
"
    ".L004DFE68_loop:
"
    "    lqc2        $vf10, 0x20($4)
"
    "    addiu       $4, $4, 0x20
"
    "    vsub.xy     $vf3, $vf14, $vf12
"
    "    nop         
"
    "    vmulax.xyz  ACC, $vf25, $vf10x
"
    "    vmadday.xyz ACC, $vf26, $vf10y
"
    "    vmaddaz.xyz ACC, $vf27, $vf10z
"
    "    vmaddw.xyz  $vf11, $vf28, $vf0w
"
    "    vsub.xy     $vf3, $vf13, $vf3
"
    "    vmulw.xy    $vf12, $vf22, $vf10w
"
    "    vnop        
"
    "    vmulz.xy    $vf13, $vf20, $vf11z
"
    "    qmfc2.ni    $1, $vf3
"
    "    addi        $5, $5, -0x1
"
    "    vabs.xy     $vf14, $vf11
"
    "    pref        0x00, 0x20($4)
"
    "    dsrl32      $2, $1, 31
"
    "    srl         $1, $1, 31
"
    "    or          $1, $1, $2
"
    "    addiu       $6, $6, 0x1
"
    "    bne         $5, $0, .L004DFE68_loop
"
    "    sb          $1, 0x0($6)
"
    "    jr          $31
"
    "    nop         
");
