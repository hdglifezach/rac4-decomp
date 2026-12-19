/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q point;
    u8 pad30[0x24];
    s32 mode;
} Target;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Target *target;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Object;

extern vu0_q D_0023EB70;
extern s32 func_004420A0(vu0_q *point, s32 kind, s32 mode, f32 range);

// Moves the object so that its target's world point lands on D_0023EB70, if func_004420A0 accepts that point.
s32 func_0043F1A8(Object *obj)
{
    vu0_q world;
    Target *t = obj->target;
    vu0_q x = obj->matrix[0];

    /* world = matrix x target point (w through vf0), then + position.xyz */
    __asm__("lqc2 $vf1, 0x10(%3)\n\t"
            "vmulax.xyzw ACC, %0, %2x\n\t"
            "lqc2 %0, 0x20(%3)\n\t"
            "vmadday.xyzw ACC, $vf1, %2y\n\t"
            "vmaddaz.xyzw ACC, %0, %2z\n\t"
            "lqc2 $vf4, %4\n\t"
            "vmaddw.xyzw $vf1, $vf0, %2w\n\t"
            "sqc2 $vf1, %1\n\t"
            "vadd.xyz $vf1, $vf1, $vf4\n\t"
            "sqc2 $vf1, %1"
            : "+&j"(x), "=m"(world) : "j"(t->point), "r"(obj->matrix), "m"(obj->position), "m"(obj->matrix[1]), "m"(obj->matrix[2]) : "vf1", "vf4", "memory");
    if (func_004420A0(&world, 2, t->mode, ((f32 *)&t->point)[3])) {
        /* position += D_0023EB70 - world (xyz) */
        obj->position = vu0_add_xyz(obj->position, vu0_sub_xyz(D_0023EB70, world));
        return 1;
    }
    return 0;
}
