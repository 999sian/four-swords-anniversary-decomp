#include "resource_copy_records.h"
/* Consumer-derived record union, with writable destinations and size cache. */
#define gResourceCopySingleLists data_020d491c
MainVramResourceCopyRecord gResourceCopySingleLists[8] = {
    { 156, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_BG_VRAM+0x14000), 0, 0 }, /* record 0 */
    { 0, RESOURCE_COPY_STOP, 0, 0, 0, 0, 0 }, /* record 1 */
    { 488, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_OBJ_VRAM+0x5400), 0, 0 }, /* record 2 */
    { 494, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_OBJ_VRAM+0x7000), 0, 0 }, /* record 3 */
    { 153, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_OBJ_VRAM+0x0), 0, 0 }, /* record 4 */
    { 186, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_BG_VRAM+0x13f00), 0, 0 }, /* record 5 */
    { 187, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_BG_VRAM+0x13f00), 0, 0 }, /* record 6 */
    { 182, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_OBJ_VRAM+0x5c00), 0, 0 }, /* record 7 */
};
