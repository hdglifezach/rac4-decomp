/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

static __inline__ f32 range_xy(vu0_q a,vu0_q b) {
    vu0_q scratch[2],v,q;
    // Find the horizontal squared separation of the positions.
    v=vu0_sub_xyz(a,b);q=vu0_sum_xy(vu0_square(v));
    // Extract the positive square root while saving the VU scratch pair.
    __asm__ __volatile__("vsqrt Q, %0x\n\tsqc2 %0, %1\n\tvwaitq\n\tvaddq.x %0, $vf0, Q" : "+j"(q), "=m"(scratch[0]));v=q;scratch[1]=v;
    // Return just the X result as the scalar distance.
    return vu0_read_x(v);
}

typedef struct {u8 g[0x123];u8 flag;u8 g2[0x4a4-0x124];s32 timer,state;u8 g3[0x4bd-0x4ac];u8 latch;u8 g4[0x4e0-0x4be];vu0_q point;} Motion;
typedef struct {u8 p[0x10];vu0_q pos;u8 g[0xac-0x20];Motion *motion;} Actor;
extern s32 func_004534D0(s32 *);
extern void func_00473A88(Actor *,s32,s32);
s32 func_L01_004C3A58(Actor *a,s32 start){
    Motion *m=a->motion;
    if(start){
       if(m->latch){if(!m->state && !m->flag){func_00473A88(a,3,-1);return 1;}}
    }else if(!m->latch){
       if(func_004534D0(&m->timer) || range_xy(a->pos,m->point)<3.0f){func_00473A88(a,1,-1);return 1;}
    }
    return 0;
}
