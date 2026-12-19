/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
} Node;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Object;

extern u16 **D_0021E6F4;
extern Node *D_00223190;

// Index of the node in list idx nearest to the object (within 9999), or -1.
s32 func_L14_005592F8(Object *obj, s32 idx)
{
    union { vu0_q q; f32 x; } slot0;
    union { vu0_q q; f32 x; } slot1;
    s32 best = -1;
    f32 bestDist;
    u16 *p;
    Node *node;
    vu0_q d;
    vu0_q sum;
    f32 dist;

    if (idx != -1) {
        bestDist = 9999.0f;
        for (p = D_0021E6F4[idx]; p != 0; p++) {
            if ((s16)p[-1] < 0 && p != D_0021E6F4[idx]) {
                break;
            }
            node = &D_00223190[*p & 0x7FFF];
            if (node == 0) {
                break;
            }
            /* d = node position - object position (xyz) */
            d = vu0_sub_xyz(node->position, obj->position);
            /* sum.x = d . d */
            sum = vu0_sum_xyz(vu0_mul(d, d), vu0_ones());
            /* Q = sqrt(sum.x), the squared length saved in slot0 */
            __asm__ __volatile__("vsqrt Q, %1x\n\tsqc2 %1, %0\n\tvwaitq" : "=m"(slot0.q) : "j"(sum));
            /* slot1.x = Q */
            __asm__ __volatile__("vaddq.x %0, $vf0, Q" : "=j"(slot1.q));
            dist = vu0_read_x(slot1.q);
            if (dist < bestDist) {
                bestDist = dist;
                best = *p & 0x7FFF;
            }
        }
    }
    return best;
}
