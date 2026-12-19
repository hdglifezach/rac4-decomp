/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q point;
} Target;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Target *target;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Object;

// Transforms the target's point by the object's matrix, then offsets it by the object's position.
vu0_q func_0047AAE8(Object *obj)
{
    vu0_q *m = obj->matrix;
    vu0_q x = m[0];
    vu0_q r;

    /* matrix x point (w through vf0) + position.xyz */
    __asm__("vmulax.xyzw ACC, %1, %2x\n\t"
            "lqc2 $vf1, 0x10(%3)\n\t"
            "vmadday.xyzw ACC, $vf1, %2y\n\t"
            "lqc2 %1, 0x20(%3)\n\t"
            "vmaddaz.xyzw ACC, %1, %2z\n\t"
            "lqc2 $vf4, %4\n\t"
            "vmaddw.xyzw $vf1, $vf0, %2w\n\t"
            "vadd.xyz $vf1, $vf1, $vf4\n\t"
            "qmfc2 %0, $vf1"
            : "=&r"(r), "+&j"(x) : "j"(obj->target->point), "r"(m), "m"(obj->position), "m"(m[1]), "m"(m[2]) : "vf1", "vf4");
    return r;
}
