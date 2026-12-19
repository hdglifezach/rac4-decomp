/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x40];
    vu0_q position;
} Body;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    Body *body;
} Object;

extern s32 D_0021DDB8;
extern void func_0046C978(Object *obj, s32 index, vu0_q *out);
extern void func_L01_00466310(Object *obj);
extern void func_L01_00466350(Object *obj, vu0_q pos, f32 phase, f32 dist);

// Updates the object from the point func_0046C978 gives: a phase from the frame counter and
// the distance to the body position over 40.
void func_L01_00466838(Object *obj)
{
    union { vu0_q q; f32 x; } slot0;
    union { vu0_q q; f32 x; } slot1;
    vu0_q point;
    vu0_q d;
    vu0_q sum;
    Body *body;
    f32 phase;
    f32 dist;

    if (obj == 0 || obj->state == 0xFE || obj->state == 0xFD) {
        return;
    }
    body = obj->body;
    func_0046C978(obj, 0, &point);
    phase = (f32)(D_0021DDB8 % 7) / 7.0f;
    /* d = body position - point (xyz) */
    d = vu0_sub_xyz(body->position, point);
    /* sum.x = d . d */
    sum = vu0_sum_xyz(vu0_mul(d, d), vu0_ones());
    /* Q = sqrt(sum.x), the squared length saved in slot0 */
    __asm__("vsqrt Q, %1x\n\tsqc2 %1, %0" : "=m"(slot0.q) : "j"(sum));
    /* slot1.x = Q once ready */
    __asm__ __volatile__("vwaitq\n\tvaddq.x %0, $vf0, Q" : "=j"(slot1.q));
    dist = vu0_read_x(slot1.q) / 40.0f;
    func_L01_00466310(obj);
    func_L01_00466350(obj, point, phase, dist);
}
