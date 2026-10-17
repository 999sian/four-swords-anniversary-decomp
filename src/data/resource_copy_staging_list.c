#include "resource_copy_records.h"
/* Consumer-derived record union, with writable destinations and size cache. */
#define gResourceCopyStagingList data_0210389c
MainVramResourceCopyRecord gResourceCopyStagingList[12] = {
    { 480, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x4000), 0, 0 }, /* record 0 */
    { 481, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x18000), 0, 0 }, /* record 1 */
    { 482, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x3000), 0, 0 }, /* record 2 */
    { 483, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x2000), 0, 0 }, /* record 3 */
    { 484, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x1000), 0, 0 }, /* record 4 */
    { 485, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x2c00), 0, 0 }, /* record 5 */
    { 487, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x5000), 0, 0 }, /* record 6 */
    { 488, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x5400), 0, 0 }, /* record 7 */
    { 175, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x5800), 0, 0 }, /* record 8 */
    { 180, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x6000), 0, 0 }, /* record 9 */
    { 4113, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x7000), 0, 0 }, /* record 10 */
    { 0, RESOURCE_COPY_STOP, 0, 0, 0, 0, 0 }, /* record 11 */
};
