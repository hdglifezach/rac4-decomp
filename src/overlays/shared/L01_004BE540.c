/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

/* Compare XYZ differences against the local render-position tolerance. */
s32 func_L01_004BE540(const vu0_q *left, const vu0_q *right)
{
    s32 flags;
    u32 epsilonBits;
    vu0_q diff;
    vu0_q rightVec,leftVec;
    // Load the right-hand position into the vector unit.
    __asm__ __volatile__("lqc2 %0, 0(%1)" : "=j"(rightVec) : "r"(right) : "memory");
    epsilonBits = 0x3A83126FU;
    // Load the left-hand position into the vector unit.
    __asm__ __volatile__("lqc2 %0, 0(%1)" : "=j"(leftVec) : "r"(left) : "memory");
    // Subtract the XYZ components before comparing their magnitudes.
    __asm__("vsub.xyz %0, %1, %2" : "=j"(diff) : "0"(leftVec), "j"(rightVec));
    // Compare absolute XYZ differences with epsilon and read the VU0 math flags.
    __asm__ __volatile__(
        "qmtc2.ni %2, $vf2\n"
        "vabs.xyz %1, %1\n"
        "vsubx.xyz $vf0, %1, $vf2x\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2.ni %0, $vi17"

        : "=r"(flags), "+j"(diff) : "r"(epsilonBits) : "vf2");
    return ((flags | (flags >> 4)) & 0xE) == 0xE;
}
