/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 near;
    f32 far;
} Falloff;

typedef struct {
    u8 pad0[4];
    Falloff *falloff;
} Sound;

extern vu0_q D_00229BC0;
extern s32 func_004E0148(const Falloff *address, s32 force_quadratic, f32 distance, f32 near, f32 far);

/* Falloff of the sound at pos as heard from listener (default: the camera). */
s32 func_004E0248(Sound *sound, vu0_q *pos, vu0_q *listener, s32 force_quadratic)
{
    union { vu0_q q; f32 x; } saved, root;
    vu0_q sum, b, one;
    Falloff *f;

    if (listener == NULL) {
        listener = &D_00229BC0;
    }
    b = *listener;
    one = vu0_ones();
    sum = vu0_sum_xyz(vu0_square(vu0_sub_xyz(*pos, b)), one);
    /* start the square root of the squared distance */
    __asm__ __volatile__("vsqrt Q, %1x\n\tsqc2 %1, %0\n\tvwaitq" : "=m"(saved.q) : "j"(sum));
    f = sound->falloff;
    /* distance = Q */
    __asm__ __volatile__("vaddq.x %0, $vf0, Q" : "=j"(root.q));
    return func_004E0148(f, force_quadratic, vu0_read_x(root.q), f->near, f->far);
}
