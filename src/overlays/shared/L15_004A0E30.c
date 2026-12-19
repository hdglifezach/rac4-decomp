#include "common.h"

extern s32 D_0021DE10;

s32 func_L15_004A0E30(const u8 *obj) {
    const u8 *p = *(const u8 **)(obj + 0xAC);

    if (*(const s32 *)(p + 0x70))
        goto blocked;
    if (D_0021DE10 == 15 && *(const s32 *)(p + 0x78))
        goto blocked;
    return 1;

blocked:
    return 0;
}
