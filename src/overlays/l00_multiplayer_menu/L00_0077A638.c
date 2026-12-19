#include "common.h"
typedef struct { char pad[0x15f0]; short levels[10]; } Profile;
extern Profile D_00172160;
float func_L00_0077A638(int level)
{
    if(level==1) return 0.0f;
    return (float)D_00172160.levels[level-2];
}
