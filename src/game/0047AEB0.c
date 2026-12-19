/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "common.h"
#include "vu0.h"

extern s32 D_0021EE2C;
extern vu0_q D_002212C0;
extern vu0_q D_002212D0;

static __inline__ f32 distance(vu0_q p, vu0_q *to)
{
    union { vu0_q q; f32 x; } saved, root;
    vu0_q one, sum;

    one = vu0_ones();
    sum = vu0_sum_xyz(vu0_square(vu0_sub_xyz(p, *to)), one);
    /* start the square root of the squared distance */
    __asm__ __volatile__("vsqrt Q, %1x\n\tsqc2 %1, %0\n\tvwaitq" : "=m"(saved.q) : "j"(sum));
    /* distance = Q */
    __asm__ __volatile__("vaddq.x %0, $vf0, Q" : "=j"(root.q));
    return vu0_read_x(root.q);
}

/* Distance from p to the first point, or 100 minus the distance to the second. */
f32 func_0047AEB0(vu0_q p)
{
    f32 d;

    if (D_0021EE2C == 0) {
        d = distance(p, &D_002212C0);
    } else {
        d = 100.0f - distance(p, &D_002212D0);
    }
    return d;
}
