/* cflags: @ee29 -O2 -G0 */
#include "common.h"
typedef struct { u8 padding[8]; u32 value; u8 rest[72]; } Entry5D8120;
extern Entry5D8120 D_0031B2F8[];
u32 func_L01_005D8120(u32 idx) {
    if (idx >= 4) return 0;
    return D_0031B2F8[idx].value;
}
