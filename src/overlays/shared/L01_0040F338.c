/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x40];
    vu0_q offset;
    u8 pad50[0x10];
    vu0_q original;
    u8 pad70[0x10];
    vu0_q direction;
    s32 lookup;
    u8 pad94[0xC];
    s32 id;
} Vars;
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Obj;
extern void func_004EA8D0(s32,vu0_q*,s32,s32);
extern void func_004EA490(s32,vu0_q*,vu0_q*);
extern f32 D_00220F70;

/* Offset the local object and integrate its position adjustment. */
void func_L01_0040F338(Obj *obj)
{
    Vars *state=obj->vars;
    vu0_q *where=&obj->position;
    vu0_q pos;
    vu0_q direction, previous, factor;
    f32 step;
    state->original=*where;
    // Offset only the XYZ lanes; preserve the object's existing W lane.
    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(*where), "j"(state->offset));
    *where=pos;
    func_004EA8D0(state->id,&state->offset,0,0);
    func_004EA490(state->lookup,where,&state->direction);
    direction=state->direction;
    previous=state->offset;
    step=-(D_00220F70 * 0.000277777785f);
    direction=vu0_scale_f(direction,step);
    // Integrate the adjusted direction over XYZ without changing W.
    __asm__("vadd.xyz %0, %0, %1" : "+j"(previous) : "j"(direction));
    state->direction=direction;
    state->offset=previous;
}
