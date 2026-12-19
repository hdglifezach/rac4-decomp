/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x60];
    vu0_q m[4];
} Object;

extern f32 func_004539F0(f32, f32);
extern void func_00475C68(f32, f32, s32);

static __inline__ vu0_q transform(vu0_q *m, vu0_q *v)
{
    vu0_q p = *v;
    vu0_q t, last;

    // Form the x and y matrix products in the VU accumulator, loading column one between them.
    __asm__ __volatile__("vmulax.xyzw ACC, %0, %1x\n\tlqc2 $vf1, %2\n\tvmadday.xyzw ACC, $vf1, %1y"
                         : : "j"(m[0]), "j"(p), "m"(m[1]) : "vf1");
    // Load the last two columns, complete the z and w terms, and return the transformed vector.
    __asm__ __volatile__("lqc2 $vf2, %2\n\tlqc2 $vf1, %3\n\tvmaddaz.xyzw ACC, $vf2, %1z\n\t"
                         "vmaddw.xyzw $vf2, $vf1, %1w\n\tqmfc2 %0, $vf2"
                         : "=r"(t) : "j"(p), "m"(m[2]), "m"(m[3]) : "vf1","vf2");
    return t;
}

/* Transforms v by the object's matrix and passes the angle of its xy to func_00475C68. */
void func_0051FC38(Object *obj, vu0_q *v, s32 arg)
{
    union { vu0_q q; f32 f[4]; } r;

    r.q = transform(obj->m, v);
    func_00475C68(func_004539F0(vec_x(r.q), vec_y(r.q)), 0.0f, arg);
}
