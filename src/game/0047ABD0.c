/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern vu0_q func_0047AA40(void *);

/* Returns the xy length of the vector func_0047AA40(arg) gives. */
f32 func_0047ABD0(void *arg)
{
    vu0_q v = func_0047AA40(arg);
    union { vu0_q q; f32 x; } saved, root;
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    /* square root of x*x + y*y into x (Q register) */
    __asm__ __volatile__("vsqrt Q, %2x\n\tsqc2 %2, %1\n\tvwaitq\n\tvaddq.x %0, $vf0, Q" : "=j"(root.q), "=m"(saved.q) : "j"(sum));
    return vu0_read_x(root.q);
}
