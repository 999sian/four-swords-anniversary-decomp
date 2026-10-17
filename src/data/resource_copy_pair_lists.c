#include "resource_copy_records.h"
/* Consumer-derived record union, with writable destinations and size cache. */
#define gResourceCopyPairLists data_020d4a1c
MainVramResourceCopyRecord gResourceCopyPairLists[16] = {
    { 473, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x3000), 0, 0 }, /* record 0 */
    { 476, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_BG_VRAM+0x2000), 0, 0 }, /* record 1 */
    { 474, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x3000), 0, 0 }, /* record 2 */
    { 477, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_BG_VRAM+0x2000), 0, 0 }, /* record 3 */
    { 475, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x3000), 0, 0 }, /* record 4 */
    { 478, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_BG_VRAM+0x2000), 0, 0 }, /* record 5 */
    { 494, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x1c00), 0, 0 }, /* record 6 */
    { 435, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_OBJ_VRAM+0x6000), 0, 0 }, /* record 7 */
    { 436, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x400), 0, 0 }, /* record 8 */
    { 437, RESOURCE_COPY_ALWAYS, 0, 0, (void*)MM06_HALFWORD_PLANE_B, 0, 0 }, /* record 9 */
    { 4108, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x0), 0, 0 }, /* record 10 */
    { 0, RESOURCE_COPY_STOP, 0, 0, 0, 0, 0 }, /* record 11 */
    { 502, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x8000), 0, 0 }, /* record 12 */
    { 503, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_BG_VRAM+0x0), 0, 0 }, /* record 13 */
    { 180, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x6000), 0, 0 }, /* record 14 */
    { 4096, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_OBJ_VRAM+0x7f40), 0, 0 }, /* record 15 */
};
