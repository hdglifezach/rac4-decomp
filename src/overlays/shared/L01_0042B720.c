/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x2C];
    f32 f2C;
    u8 pad30[0x40];
    vu0_q pos;
    vu0_q last;
    u8 pad90[0x1C];
    f32 dist;
} Sub;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Sub *sub;
} Obj;

extern vu0_q D_00242360;
extern s32 func_00441088(vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_0042B5A8(Obj *, vu0_q, f32);

/* When the path from the last position to the current one is blocked, reacts to D_00242360 and keeps its distance + 0.25; then records the position. */
void func_L01_0042B720(Obj *obj)
{
    Sub *s = obj->sub;
    vu0_q scratch[2];
    vu0_q ones;
    vu0_q d;

    if (func_00441088(&s->last, &obj->pos, 1, 0, 0)) {
        func_L01_0042B5A8(obj, D_00242360, s->f2C);
        /* ones = (1, 1, 1, 1) */
        ones = vu0_ones();
        /* d = target - pos */
        d = vu0_sub_xyz(D_00242360, s->pos);
        /* square each lane */
        d = vu0_mul(d, d);
        /* ones.x = d.x + d.y + d.z */
        ones = vu0_sum_xyz(d, ones);
        /* Q = sqrt(ones.x), keeping the squared length in scratch[0] */
        __asm__ __volatile__("vsqrt Q, %1x
	sqc2 %1, %0
	vwaitq" : "=m"(scratch[0]) : "j"(ones));
        /* d.x = Q */
        __asm__ __volatile__("vaddq.x %0, $vf0, Q" : "=j"(d));
        scratch[1] = d;
        /* move the root to an FPU register */
        s->dist = vu0_read_x(d) + 0.25f;
    }
    s->last = obj->pos;
}
