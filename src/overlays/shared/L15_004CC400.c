/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Target *target;
} Object;

// True when the object is in state 2 and within distance 1 of its target.
s32 func_L15_004CC400(Object *obj)
{
    union { vu0_q q; f32 x; } slot0;
    union { vu0_q q; f32 x; } slot1;
    vu0_q d;
    vu0_q sum;
    Target *target = obj->target;

    if (obj->state == 2) {
        /* d = target position - position (xyz) */
        d = vu0_sub_xyz(target->position, obj->position);
        /* sum.x = d . d */
        sum = vu0_sum_xyz(vu0_mul(d, d), vu0_ones());
        /* Q = sqrt(sum.x), the squared length saved in slot0 */
        __asm__ __volatile__("vsqrt Q, %1x\n\tsqc2 %1, %0\n\tvwaitq" : "=m"(slot0.q) : "j"(sum));
        /* slot1.x = Q */
        __asm__ __volatile__("vaddq.x %0, $vf0, Q" : "=j"(slot1.q));
        if (vu0_read_x(slot1.q) < 1.0f) {
            return 1;
        }
    }
    return 0;
}
