/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
extern void func_00472798(vu0_q *, f32, f32);
extern f32 func_004725D8(f32, f32);
extern u32 func_00476518(u32, s32);
extern s32 func_00472590(s32, s32);
/* Accessed gp-relative outside a delay slot; this scalar belongs to small BSS. */
f32 D_00221344 __attribute__((section(".sbss"))) = 0.0f;
extern void func_00491FC8(vu0_q *,vu0_q *,u32,u32,s32,s32,s32,s32,f32,s32);

/* Emit a particle with randomized local drift, lifetime, and colors. */
void func_L01_0042EB40(vu0_q *origin) {
    vu0_q position, velocity;
    vu0_q offset, delta, base;
    u32 color1, color2;
    s32 lifetime;
    f32 size, speed;
    func_00472798(&position, 0.25f, 0.75f);
    base=*origin;
    // Translate the randomized particle offset to world coordinates, retaining its w component.
    __asm__("vadd.xyz %0, %1, %2" : "=j"(offset) : "0"(position), "j"(base));
    position=offset;
    // Recover the displacement from the origin in xyz without changing w.
    __asm__("vsub.xyz %0, %1, %2" : "=j"(delta) : "0"(offset), "j"(base));
    velocity=delta;
    speed=func_004725D8(1.0f,3.0f)*(1.0f/60.0f);
    size=D_00221344;
    velocity=vu0_scale_f(velocity,speed);
    color1=func_00476518(0x4F007FFF,0);
    color2=func_00476518(0x1F00007F,0);
    lifetime=func_00472590(20,35);
    func_00491FC8(origin,&velocity,color1,color2,lifetime,1,-1,-1,size*40000.0f,0);
}
