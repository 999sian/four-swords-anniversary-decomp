#include "resource_copy_records.h"
/* Consumer-derived record union, with writable destinations and size cache. */
#define gResourceCopyIconPageList data_02103abc
MainVramResourceCopyRecord gResourceCopyIconPageList[25] = {
    { 447, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x8000), 0, 0 }, /* record 0 */
    { 448, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x0), 0, 0 }, /* record 1 */
    { 449, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x1000), 0, 0 }, /* record 2 */
    { 450, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x2000), 0, 0 }, /* record 3 */
    { 451, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x3000), 0, 0 }, /* record 4 */
    { 447, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x10000), 0, 0 }, /* record 5 */
    { 4103, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0xd800), 0, 0 }, /* record 6 */
    { 4103, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_BG_VRAM+0x15800), 0, 0 }, /* record 7 */
    { 465, RESOURCE_COPY_ALWAYS, 0, 1, 0, 0, 0 }, /* record 8 */
    { 466, RESOURCE_COPY_ALWAYS, 0, 1, 0, 0, 0 }, /* record 9 */
    { 461, RESOURCE_COPY_ALWAYS, 0, 1, 0, 0, 0 }, /* record 10 */
    { 462, RESOURCE_COPY_ALWAYS, 0, 1, 0, 0, 0 }, /* record 11 */
    { 463, RESOURCE_COPY_ALWAYS, 0, 1, 0, 0, 0 }, /* record 12 */
    { 460, RESOURCE_COPY_ALWAYS, 0, 1, 0, 0, 0 }, /* record 13 */
    { 4099, RESOURCE_COPY_ALWAYS, 0, 1, (void*)ICON_TILE_PAGE_0, 0, 0 }, /* record 14 */
    { 4100, RESOURCE_COPY_ALWAYS, 0, 1, 0, 0, 0 }, /* record 15 */
    { 4101, RESOURCE_COPY_ALWAYS, 0, 1, (void*)ICON_TILE_PAGE_1, 0, 0 }, /* record 16 */
    { 4102, RESOURCE_COPY_ALWAYS, 0, 1, 0, 0, 0 }, /* record 17 */
    { 4098, RESOURCE_COPY_ALWAYS, 0, 1, 0, 0, 0 }, /* record 18 */
    { 4104, RESOURCE_COPY_ALWAYS, 0, 1, (void*)ICON_TILE_PAGE_2, 0, 0 }, /* record 19 */
    { 4105, RESOURCE_COPY_ALWAYS, 0, 1, 0, 0, 0 }, /* record 20 */
    { 4097, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x1000), 0, 0 }, /* record 21 */
    { 464, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x0), 0, 0 }, /* record 22 */
    { 459, RESOURCE_COPY_ALWAYS, 0, 1, (void*)(MAIN_OBJ_VRAM+0x1800), 0, 0 }, /* record 23 */
    { 458, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_OBJ_VRAM+0x4000), 0, 0 }, /* record 24 */
};
