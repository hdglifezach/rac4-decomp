/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x614];
    u8 raised;
} State;

typedef struct {
    u8 pad0[0xAC];
    State *state;
} Object;

extern void func_L01_005AB480(Object *obj, vu0_q pos, f32 a, f32 b);
extern void func_L00_0061E448(Object *obj, vu0_q pos, f32 a, f32 b);

// Spawns at pos: raised by 2 on z through func_L01_005AB480 when the state flag is set, else through func_L00_0061E448.
void func_L01_0045B068(Object *obj, vu0_q pos, f32 b)
{
    if (obj->state->raised) {
        /* pos.z += 2.0f (scratch $vf2) */
        __asm__("qmtc2 %1, $vf2\n\tvaddx.z %0, %0, $vf2x" : "+j"(pos) : "r"((s64)0x40000000) : "vf2");
        func_L01_005AB480(obj, pos, 0.18333334f, b);
    } else {
        func_L00_0061E448(obj, pos, 0.116666675f, b);
    }
}
