/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 ids[2];
    f32 phase;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xA0];
    vu0_q dir;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
} Object;

extern u8 *D_00222B14;
extern f32 func_00473C78(f32);

/* Places the two child mobys at the object's position plus their direction times 5.2 * func_00473C78(phase). */
void func_L05_003E50D8(Object *obj)
{
    Vars *vars = obj->vars;
    s32 *id = vars->ids;
    s32 i;

    for (i = 0; i < 2; i++) {
        Moby *m = (Moby *)(D_00222B14 + (*id++ << 8));
        vu0_q dir = m->dir;
        f32 s = func_00473C78(vars->phase) * 5.2f;
        vu0_q pos;

        dir = vu0_scale_f(dir, s);
        /* object position + scaled direction (xyz) */
        __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(obj->pos), "j"(dir));
        m->pos = pos;
    }
}
