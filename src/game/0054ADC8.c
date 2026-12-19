/* Adapted from fork 3319de2f nonmatching/game/func_0054ADC8.c. */
#include "common.h"

typedef struct {
    s32 time;
    s32 type;
    s32 subtype;
    s32 level;
} State;

typedef struct {
    u8 initial[0x21];
    u8 challenge[5];
    u8 padding[0x10];
    s16 level;
} SaveProgress;

extern SaveProgress D_00171B40[];

s32 func_0054ADC8(const State *state) {
    if (state->type == 1 && D_00171B40->challenge[0] < state->subtype)
        return 0;
    if (state->type == 2 && D_00171B40->challenge[1] < state->subtype)
        return 0;
    if (state->type == 3 && D_00171B40->challenge[2] < state->subtype)
        return 0;
    if (state->type == 4 && D_00171B40->challenge[3] < state->subtype)
        return 0;
    if (state->type == 5 && D_00171B40->challenge[4] < state->subtype)
        return 0;
    return D_00171B40->level >= state->level;
}
