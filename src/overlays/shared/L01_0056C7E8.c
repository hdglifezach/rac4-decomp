/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x[4]; } __attribute__((aligned(16))) Quad;

typedef struct {
    u8 pad0[0x180];
    vu0_q pos;
} Target;

extern f32 func_004539F0(f32, f32);
extern u8 *func_L01_0056C6C0(vu0_q arg0, Quad arg1, void *arg2, u8 *arg3, Target *arg4);

/* Calls func_L01_0056C6C0 at pos, rotated about z to face target. */
u8 *func_L01_0056C7E8(vu0_q pos, void *arg1, u8 *arg2, Target *target)
{
    Quad rot;
    vu0_q d;
    f32 angle;

    /* target - pos (xyz) */
    __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "0"(target->pos), "j"(pos));
    angle = func_004539F0(vec_x(d), vec_y(d));
    rot.x[0] = 0.0f;
    rot.x[1] = 0.0f;
    rot.x[2] = angle;
    rot.x[3] = 0.0f;
    return func_L01_0056C6C0(pos, rot, arg1, arg2, target);
}
