#include "resource_copy_records.h"
/* Consumer-derived record union, with writable destinations and size cache. */
#define gResourceCopyObjSingleLists data_020d4988
MainVramResourceCopyRecord gResourceCopyObjSingleLists[3] = {
    { 184, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_OBJ_VRAM+0x5c00), 0, 0 }, /* record 0 */
    { 183, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_OBJ_VRAM+0x5c00), 0, 0 }, /* record 1 */
    { 185, RESOURCE_COPY_ALWAYS, 0, 0, (void*)(MAIN_OBJ_VRAM+0x5c00), 0, 0 }, /* record 2 */
};
