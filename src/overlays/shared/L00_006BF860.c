/* cflags: @divpad -ffast-math -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

/* Returns the length of v's xyz, clamped to at most 1. */
f32 func_L00_006BF860(void *self, vu0_q *v)
{
    union { vu0_q q; f32 x; } saved, root;
    vu0_q sum;
    f32 len;

    sum = vu0_sum_xyz(vu0_square(*v), vu0_ones());
    /* start the square root of the squared length */
    __asm__ __volatile__("vsqrt Q, %1x\n\tsqc2 %1, %0\n\tvwaitq" : "=m"(saved.q) : "j"(sum));
    /* length = Q */
    __asm__ __volatile__("vaddq.x %0, $vf0, Q" : "=j"(root.q));
    len = vu0_read_x(root.q);
    return len < 1.0f ? len : 1.0f;
}
