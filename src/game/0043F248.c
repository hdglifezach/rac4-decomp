/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q origin;
    u8 pad20[0x10];
    vu0_q *points;
    u8 pad34[0x25];
    u8 path[3];
    u8 count;
} Rig;

typedef struct {
    u8 pad0[0xAC];
    Rig *rig;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Object;

extern void func_0043F308(Object *obj, s32 index);
extern void func_0043F8B8(Object *obj, vu0_q *origin, vu0_q *dir, vu0_q *matrix);

// Appends point to the rig's path; from the second point on, passes the rotated direction between the first two.
u8 func_0043F248(Object *obj, u8 point)
{
    Rig *rig = obj->rig;
    vu0_q dir;

    rig->path[rig->count] = point;
    rig->count++;
    func_0043F308(obj, rig->count - 1);
    if (rig->count != 1) {
        vu0_q *m = obj->matrix;
        vu0_q x = m[0];
        vu0_q r;

        vu0_q b = rig->points[rig->path[1]];
        vu0_q a = rig->points[rig->path[0]];
        /* dir = points[path[0]] - points[path[1]] (xyz) */
        dir = vu0_sub_xyz(a, b);
        /* r = matrix x dir, w through vf0 */
        __asm__("vmulax.xyzw ACC, %1, %3x
	"
                "lqc2 %0, 0x10(%2)
	"
                "lqc2 %1, 0x20(%2)
	"
                "vmadday.xyzw ACC, %0, %3y
	"
                "vmaddaz.xyzw ACC, %1, %3z
	"
                "vmaddw.xyzw %0, $vf0, %3w"
                : "=&j"(r), "+&j"(x), "+r"(m) : "j"(dir), "m"(m[1]), "m"(m[2]));
        dir = r;
        func_0043F8B8(obj, &rig->origin, &dir, m);
    }
    return rig->count;
}
