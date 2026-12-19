/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[2];
    u8 state;
    u8 style;
    u8 pad4[0x4C];
    vu0_q offset;
    vu0_q next;
    u8 pad70[0x50];
    vu0_q composed;
    vu0_q following;
} LocalVectors;

typedef struct {
    u8 pad0[0x1C0];
    vu0_q origin;
    u8 pad1D0[0xE0];
    LocalVectors item;
    u8 pad390[0xE0];
} Slot;

extern Slot D_00229C80[];

/* Copy a local effect's vectors; style two adds the slot origin in xyz. */
void func_0043B648(s32 i) {
    LocalVectors *entry = &D_00229C80[i].item;
    if (entry->state == 0) {
        vu0_q offset = entry->offset;
        entry->composed = offset;
        if (entry->style == 2) {
            vu0_q sum;
            // Add the origin to xyz while preserving the origin's w lane.
            __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "0"(D_00229C80[i].origin), "j"(offset));
            entry->composed = sum;
        }
        entry->following = entry->next;
    }
}
