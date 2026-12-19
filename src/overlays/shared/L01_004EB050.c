/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

vu0_q *D_002224E0 = 0;

// Transforms the global point by the object's matrix at 0xC0, translated by its position at 0x10.
vu0_q func_L01_004EB050(u8 *obj)
{
    vu0_q *m = (vu0_q *)(obj + 0xC0);
    vu0_q x = m[0];
    vu0_q r;

    /* matrix x point + translation */
    __asm__("lqc2 $vf1, 0x10(%3)\n\t"
            "vmulax.xyzw ACC, %1, %2x\n\t"
            "lqc2 %1, 0x20(%3)\n\t"
            "vmadday.xyzw ACC, $vf1, %2y\n\t"
            "vmaddaz.xyzw ACC, %1, %2z\n\t"
            "lqc2 $vf1, %4\n\t"
            "vmaddw.xyzw %1, $vf1, $vf0w\n\t"
            "qmfc2 %0, %1"
            : "=r"(r), "+&j"(x) : "j"(*D_002224E0), "r"(m), "m"(*(vu0_q *)(obj + 0x10)), "m"(m[1]), "m"(m[2]) : "vf1");
    return r;
}
