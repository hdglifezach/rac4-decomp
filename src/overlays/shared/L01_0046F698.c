/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x8B];
    vu0_q *vel;
} Object;

extern f32 D_002218EC[];
extern void func_004EA168(f32, vu0_q *, vu0_q *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, Object *, s32);

/* Moves the object by its velocity, then checks the step for a collision. */
void func_L01_0046F698(Object *obj)
{
    vu0_q old = obj->pos;
    vu0_q *vel = obj->vel;
    vu0_q pos;

    /* pos + vel (xyz) */
    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(old), "j"(*vel));
    obj->pos = pos;
    func_004EA168(D_002218EC[0] * 0.00027777778f * 0.1f, &obj->pos, vel);
    if (func_00441088(&old, &obj->pos, 0x1000, obj, 0)) {
        obj->state = 8;
    }
}
