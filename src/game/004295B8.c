/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

/* Extrapolate the next XYZ point from the preceding pair, preserving the W lane. */
void func_004295B8(vu0_q *points, s32 index)
{
    u32 rowAddress = ((u32)index * sizeof(vu0_q)) + (u32)points;
    vu0_q *row = (vu0_q *)rowAddress;

    vu0_q next;
    // Load the previous pair and extrapolate its XYZ direction, keeping the current W lane.
    __asm__ __volatile__(
        "lqc2 %0, -0x20(%1)\n"
        "lqc2 $vf3, -0x30(%1)\n"
        "vmove.xyzw $vf1, %0\n"
        "vsub.xyz $vf1, $vf1, $vf3\n"
        "vadd.xyz %0, %0, $vf1"
        : "=j"(next) : "r"(row) : "memory", "vf1", "vf3");
    row[-1] = next;
}
