/* ARM7i network security, queue initialization and filesystem algorithms. */
#include "native_recovered_network.h"
#define F16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define FP(p, o) (*(u8 **)((u8 *)(p) + (o)))
#pragma thumb off

#if ARM7I_FUNCTION == 0x02fa8f10
extern int func_037c7798(const void *, const void *, u32);
extern int ARM7i_SetBlob174_02FA6564(u8 *, const void *, u32);
extern int ARM7i_SetBlob17C_02FA65D0(u8 *, const void *, u32);
extern int ARM7i_SetBlob180_02FA663C(u8 *, const void *, u32);
extern int ARM7i_02FA66A8(u8 *, struct SecurityInfo *);
extern const u8 data_02fcbd3c[6];
void ARM7I_02FA8F10(u8 *context, const struct NetworkElements *ies)
{
    {
        int remaining;
        int size;
        int found = 0;
        const u8 *p;
        p = ies->assoc;
        remaining = ies->assoc_len;
        struct SecurityInfo parsed;
        while (p != 0 && remaining >= 2) {
            size = p[1] + 2;
            if (size > remaining)
                break;
            if ((p[0] == 0xdd && p[1] >= 6 && func_037c7798(p + 2, data_02fcbd3c, 6) == 0) ||
                (p[0] == 0x30 && p[1] >= 2)) {
                if (ARM7i_SetBlob174_02FA6564(FP(context, 0xec), p, size) == 0) {
                    found = 1;
                    ARM7i_02FA66A8(FP(context, 0xec), &parsed);
                }
                break;
            }
            remaining -= size;
            p += size;
        }
        if (!found && ies->assoc != 0)
            ARM7i_SetBlob174_02FA6564(FP(context, 0xec), 0, 0);
    }
    {
        int found_wpa;
        int found_rsn;
        const u8 *p = ies->beacon;
        int remaining = ies->beacon_len;
        int size;
        found_rsn = 0;
        found_wpa = 0;
        while (p != 0 && remaining >= 2) {
            size = p[1] + 2;
            if (size > remaining)
                break;
            if (!found_wpa && p[0] == 0xdd && p[1] >= 6 &&
                func_037c7798(p + 2, data_02fcbd3c, 6) == 0) {
                found_wpa = 1;
                ARM7i_SetBlob17C_02FA65D0(FP(context, 0xec), p, size);
            }
            if (!found_rsn && p[0] == 0x30 && p[1] >= 2) {
                found_rsn = 1;
                ARM7i_SetBlob180_02FA663C(FP(context, 0xec), p, size);
            }
            remaining -= size;
            p += size;
        }
        if (!found_wpa && ies->beacon != 0)
            ARM7i_SetBlob17C_02FA65D0(FP(context, 0xec), 0, 0);
        if (!found_rsn && ies->beacon != 0)
            ARM7i_SetBlob180_02FA663C(FP(context, 0xec), 0, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02faa95c
struct PoolNode { struct PoolNode *next; u32 type; };
struct PoolQueue { struct PoolNode *head, *tail; u8 mutex[24]; };
extern u32 data_03043f50[];
extern void func_037c5770(void *);
extern void ARM7i_030417F8(struct PoolQueue *, struct PoolNode *);
extern struct PoolQueue data_0304401c, data_03043f5c, data_03043f7c, data_0304407c, data_0304405c;
extern struct PoolQueue data_0304403c, data_03043ffc, data_03043fdc, data_03043f9c, data_03043fbc;
extern u8 data_037ea9b4[], data_037e5e4c[], data_037e78dc[], data_037e5820[], data_037e8408[];
extern u8 data_037ec4a4[], data_037e6fa4[], data_037e9ca8[], data_037e8fc8[], data_037e66c4[];
void ARM7I_02FAA95C(void)
{
    u8 i;
    struct PoolNode *node;
    data_03043f50[0xd0/4] = 0;
    data_03043f50[0xcc/4] = 0;
    func_037c5770(data_0304401c.mutex);
    for (i = 0; i < 4; i++) {
        node = (struct PoolNode *)(data_037ea9b4 + i * 0x6bc);
        node->type = 0;
        ARM7i_030417F8(&data_0304401c, node);
    }
    data_03043f50[0x10/4] = 0;
    data_03043f50[0x0c/4] = 0;
    func_037c5770(data_03043f5c.mutex);
    for (i = 0; i < 2; i++) {
        node = (struct PoolNode *)(data_037e5e4c + i * 0x43c);
        node->type = 1;
        ARM7i_030417F8(&data_03043f5c, node);
    }
    data_03043f50[0x30/4] = 0;
    data_03043f50[0x2c/4] = 0;
    func_037c5770(data_03043f7c.mutex);
    for (i = 0; i < 5; i++) {
        node = (struct PoolNode *)(data_037e78dc + i * 0x23c);
        node->type = 2;
        ARM7i_030417F8(&data_03043f7c, node);
    }
    data_03043f50[0x130/4] = 0;
    data_03043f50[0x12c/4] = 0;
    func_037c5770(data_0304407c.mutex);
    for (i = 0; i < 5; i++) {
        node = (struct PoolNode *)(data_037e5820 + i * 0x13c);
        node->type = 3;
        ARM7i_030417F8(&data_0304407c, node);
    }
    data_03043f50[0x110/4] = 0;
    data_03043f50[0x10c/4] = 0;
    func_037c5770(data_0304405c.mutex);
    for (i = 0; i < 16; i++) {
        node = (struct PoolNode *)(data_037e8408 + i * 0xbc);
        node->type = 4;
        ARM7i_030417F8(&data_0304405c, node);
    }
    data_03043f50[0xf0/4] = 0;
    data_03043f50[0xec/4] = 0;
    func_037c5770(data_0304403c.mutex);
    for (i = 0; i < 5; i++) {
        node = (struct PoolNode *)(data_037ec4a4 + i * 0x71c);
        node->type = 6;
        ARM7i_030417F8(&data_0304403c, node);
    }
    data_03043f50[0xb0/4] = 0;
    data_03043f50[0xac/4] = 0;
    func_037c5770(data_03043ffc.mutex);
    for (i = 0; i < 2; i++) {
        node = (struct PoolNode *)(data_037e6fa4 + i * 0x49c);
        node->type = 7;
        ARM7i_030417F8(&data_03043ffc, node);
    }
    data_03043f50[0x90/4] = 0;
    data_03043f50[0x8c/4] = 0;
    func_037c5770(data_03043fdc.mutex);
    for (i = 0; i < 5; i++) {
        node = (struct PoolNode *)(data_037e9ca8 + i * 0x29c);
        node->type = 8;
        ARM7i_030417F8(&data_03043fdc, node);
    }
    data_03043f50[0x50/4] = 0;
    data_03043f50[0x4c/4] = 0;
    func_037c5770(data_03043f9c.mutex);
    for (i = 0; i < 8; i++) {
        node = (struct PoolNode *)(data_037e8fc8 + i * 0x19c);
        node->type = 9;
        ARM7i_030417F8(&data_03043f9c, node);
    }
    data_03043f50[0x70/4] = 0;
    data_03043f50[0x6c/4] = 0;
    func_037c5770(data_03043fbc.mutex);
    for (i = 0; i < 8; i++) {
        node = (struct PoolNode *)(data_037e66c4 + i * 0x11c);
        node->type = 10;
        ARM7i_030417F8(&data_03043fbc, node);
    }
    data_03043f50[0] = 0;
    data_03043f50[2] = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb8558
extern u8 *ARM7i_SplitDrive_02FB54A8(int *, const u8 *);
extern u8 *ARM7i_02FB28C0(int);
extern int ARM7i_Match_030435C8(const u8 *, int);
extern u8 *ARM7i_OpenRoot_02FB9104(u8 *);
extern u8 *ARM7i_02FB84A0(u8 *);
extern u8 *ARM7i_02FBD434(void);
extern void ARM7i_Release_02FBD48C(u8 *);
extern int ARM7i_Set_02FBE3F0(u32);
extern void ARM7i_02FB954C(void *);
extern u8 *ARM7i_02FBE754(u8 *);
extern u8 *ARM7i_CopyElement_02FB7484(u8 *, void *, const u8 *);
extern u8 *ARM7i_02FB8780(u8 *, u8 *, const u8 *, void *, u32);
extern u8 *ARM7i_02FB8848(u8 *);
#pragma always_inline on
static inline void release_entry(u8 *entry)
{
    if (entry != 0) {
        ARM7i_02FB954C(FP(entry, 4));
        ARM7i_02FBE754(entry);
    }
}
u8 *ARM7I_02FB8558(const u8 *path)
{
    int drive;
    u32 name_info;
    u8 *volume, *current, *parent, *entry, *scratch;
    path = ARM7i_SplitDrive_02FB54A8(&drive, path);
    if (path == 0) {
        ARM7i_Set_02FBE3F0(11);
        return 0;
    }
    volume = ARM7i_02FB28C0(drive);
    if (volume == 0) {
        ARM7i_Set_02FBE3F0(11);
        return 0;
    }
    if (ARM7i_Match_030435C8(path, '\\')) {
        path += 2;
        current = ARM7i_OpenRoot_02FB9104(volume);
    } else {
        current = ARM7i_02FB84A0(volume);
    }
    if (current == 0)
        return 0;
    scratch = ARM7i_02FBD434();
    if (scratch == 0)
        return 0;
    while (path[0] != 0 || path[1] != 0) {
        path = ARM7i_CopyElement_02FB7484(scratch + 0x1c, &name_info, path);
        if (path == 0) {
            ARM7i_Release_02FBD48C(scratch);
            ARM7i_Set_02FBE3F0(6);
            release_entry(current);
            return 0;
        }
        if (ARM7i_Match_030435C8(scratch + 0x1c, '.') &&
            scratch[0x1e] == 0 && scratch[0x1f] == 0)
            continue;
        entry = ARM7i_02FB8780(0, current, scratch + 0x1c, &name_info, 0);
        if (entry == 0) {
            ARM7i_Release_02FBD48C(scratch);
            release_entry(current);
            return 0;
        }
        if (ARM7i_Match_030435C8(scratch + 0x1c, '.') &&
            ARM7i_Match_030435C8(scratch + 0x1e, '.')) {
            parent = ARM7i_02FB8848(entry);
            release_entry(current);
            if (parent == 0) {
                ARM7i_Release_02FBD48C(scratch);
                release_entry(entry);
                return 0;
            }
            current = parent;
            release_entry(entry);
        } else {
            release_entry(current);
            current = entry;
        }
    }
    ARM7i_Release_02FBD48C(scratch);
    return current;
}
#pragma always_inline reset
#endif

#if ARM7I_FUNCTION == 0x02fa4c0c
extern void *ARM7i_Fill_02FA2288(void *dst, u32 value, u32 length);
extern int func_037c7798(const void* a, const void* b, u32 length);
extern const u8 data_02fcafe0[], data_02fcafe4[], data_02fcafa0[], data_02fcaf9c[];
int ARM7I_02FA4C0C(const u8* position, u32 length, struct ParsedNetworkElements* out)
{
    const u8* end;
    int status = 0;
    ARM7i_Fill_02FA2288(out, 0, 0x24);
    end = position + length;
    while (position + 1 < end) {
        u32 id = position[0];
        u32 n;
        if (id == 0xdd && (position == end - 1 || position[1] == 0))
            break;
        n = position[1];
        if (position + 2 + n > end) {
            status = -1;
            break;
        }
        if (id == 0x30) {
            out->rsnLength = n + 2;
            out->rsn = position;
        } else if (id == 0xdd) {
            if (n == 0) {
                status = 1;
            } else if (n >= 6 && func_037c7798(position + 2, data_02fcafe0, 4) == 0 &&
                       position[6] == 1 && position[7] == 0) {
                out->wpa = position;
                out->wpaLength = position[1] + 2;
                status = 0;
            } else if (position + 5 < end && position[1] >= 20 &&
                       func_037c7798(position + 2, data_02fcafe4, 4) == 0) {
                out->wmm = position + 6;
                status = 0;
            } else if (position[1] > 6 && func_037c7798(position + 2, data_02fcafa0, 4) == 0) {
                out->vendorA = position + 6;
                out->vendorALength = position[1] - 4;
                status = 0;
            } else if (position[1] > 6 && func_037c7798(position + 2, data_02fcaf9c, 4) == 0) {
                out->vendorB = position + 6;
                out->vendorBLength = position[1] - 4;
                status = 0;
            } else {
                status = 0;
            }
            if (status < 0) break;
            if (status > 0) { status = 0; break; }
        }
        position += position[1] + 2;
    }
    return status;
}
#endif

#if ARM7I_FUNCTION == 0x02fa7360
/* The parser writes the complete eight-word WPA/RSN result. */
extern int ARM7I_02FA44D0(const u8* ie, u32 length, struct SecurityInfo* out);
extern int ARM7i_02FA66A8(u8* security, struct SecurityInfo* out);
extern void *ARM7i_Fill_02FA2288(void *dst, u32 value, u32 size);
extern int ARM7i_SetParam_02FA61A0(u8* security, u32 id, u32 value);
extern int ARM7i_SetBlob17C_02FA65D0(u8* security, const void* ie, u32 length);
extern int ARM7i_SetBlob180_02FA663C(u8* security, const void* ie, u32 length);
extern int ARM7I_02FA6230(u8* security, const void* address, u32 flag);
extern void ARM7i_02FA6138(u8* security, const void* key, u32 length);

int ARM7I_02FA7360(u8* connection, u8* peer, u8* policy,
                   const void* address, u32 flag)
{
    struct SecurityInfo info;
    u32 protocol;
    u32 common;
    int result;

    if (peer != 0 && F32(peer, 0x80) != 0 && (F32(policy, 0x5c) & 2)) {
        if (ARM7I_02FA44D0(peer + 0x58, F32(peer, 0x80), &info) == 0 &&
            (info.group & F32(policy, 0x54)) &&
            (info.pairwise & F32(policy, 0x50)) &&
            (info.key_management & F32(policy, 0x58))) {
            protocol = 2;
            goto configure;
        }
    }
    if (peer != 0 && F32(peer, 0x54) != 0 && (F32(policy, 0x5c) & 1)) {
        if (ARM7I_02FA44D0(peer + 0x2c, F32(peer, 0x54), &info) == 0 &&
            (info.group & F32(policy, 0x54)) &&
            (info.pairwise & F32(policy, 0x50)) &&
            (info.key_management & F32(policy, 0x58))) {
            protocol = 1;
            goto configure;
        }
    }
    if (peer != 0)
        return -1;
    protocol = (F32(policy, 0x5c) & 2) ? 2 : 1;
    result = ARM7i_02FA66A8(FP(connection, 0xec), &info);
    if (result != 0)
        result = -1;
    else if (!(info.group & F32(policy, 0x54)))
        result = -1;
    else if (!(info.pairwise & F32(policy, 0x50)))
        result = -1;
    else if (!(info.key_management & F32(policy, 0x58)))
        result = -1;
    else
        result = 0;
    if (result < 0) {
        ARM7i_Fill_02FA2288(&info, 0, 0x20);
        info.group = F32(policy, 0x54);
        info.pairwise = F32(policy, 0x50);
        info.key_management = F32(policy, 0x58);
    } else {
        protocol = info.protocol;
    }
configure:
    ARM7i_SetParam_02FA61A0(FP(connection, 0xec), 3, protocol);
    if (ARM7i_SetBlob17C_02FA65D0(FP(connection, 0xec),
                                 peer ? peer + 0x2c : 0,
                                 peer ? F32(peer, 0x54) : 0) != 0 ||
        ARM7i_SetBlob180_02FA663C(FP(connection, 0xec),
                                 peer ? peer + 0x58 : 0,
                                 peer ? F32(peer, 0x80) : 0) != 0)
        return -1;

    common = info.group & F32(policy, 0x54);
    if (common & 0x10)
        F32(connection, 0xc4) = 0x10;
    else if (common & 8)
        F32(connection, 0xc4) = 8;
    else if (common & 4)
        F32(connection, 0xc4) = 4;
    else if (common & 2)
        F32(connection, 0xc4) = 2;
    else
        return -1;

    common = info.pairwise & F32(policy, 0x50);
    if (common & 0x10)
        F32(connection, 0xc0) = 0x10;
    else if (common & 8)
        F32(connection, 0xc0) = 8;
    else if (common & 1)
        F32(connection, 0xc0) = 1;
    else
        return -1;

    common = info.key_management & F32(policy, 0x58);
    if (common & 1)
        F32(connection, 0xc8) = 1;
    else if (common & 2)
        F32(connection, 0xc8) = 2;
    else if (common & 0x10)
        F32(connection, 0xc8) = 0x10;
    else
        return -1;

    ARM7i_SetParam_02FA61A0(FP(connection, 0xec), 6, F32(connection, 0xc8));
    ARM7i_SetParam_02FA61A0(FP(connection, 0xec), 4, F32(connection, 0xc0));
    ARM7i_SetParam_02FA61A0(FP(connection, 0xec), 5, F32(connection, 0xc4));
    if (ARM7I_02FA6230(FP(connection, 0xec), address, flag) != 0)
        return -1;
    if (F32(policy, 0x58) & 2)
        ARM7i_02FA6138(FP(connection, 0xec), policy + 0x28, 0x20);
    return 0;
}
#endif


#if ARM7I_FUNCTION == 0x02fbefc0
struct DiskFlags { u32 low:6, ready:1, bit7:1, high:24; };
typedef char disk_flags_size[sizeof(struct DiskFlags)==4 ? 1 : -1];
typedef int (*DiskIo)(u32,u32,void *,u32,int);
typedef int (*DiskControl)(int, int, void *);
extern u8 *data_02fdcd00;
extern u32 data_02fdd21c;
extern u8 data_02fcc1b4[];
extern u8 *ARM7i_02FB288C(int drive);
extern u8 *ARM7i_02FB28C0(int drive);
extern int ARM7i_02FB2910(int drive);
extern u32 ARM7i_02FC03E4(int drive);
extern int ARM7i_Lock_02FB6AB8(int drive);
extern int ARM7i_Unlock_02FB6B70(int drive);
extern int ARM7i_02FB6724(u8 *volume);
extern int ARM7i_Set_02FBE3F0(u32 error);
extern int ARM7i_Get_02FBE500(void);
extern int ARM7i_02FB4B70(u32 *file);
extern void ARM7i_02FBC81C(void *lock);
extern void ARM7i_Call_02FBC828(void *lock);
extern void ARM7i_Free_02FB95E0(void *object);
extern int ARM7i_02FBE910(u32,u32,void *,u32,int);
extern int ARM7i_02FBE950(int, int, void *);
extern int ARM7i_StrCopy_02FB5370(u8 *dst, const u8 *src);
int ARM7I_02FBEFC0(int drive)
{
    u8 *disk = ARM7i_02FB288C(drive);
    u8 *volume, *object;
    int i;
    DiskControl control;
    u32 *file;
    if (!disk) return 0;
    if (*(DiskIo *)(disk+0x4cc) == ARM7i_02FBE910 || !*(DiskIo *)(disk+0x4cc))
        return 0;
    if (ARM7i_02FC03E4(drive)) {
        if (data_02fdcd00) {
            ARM7i_Set_02FBE3F0(0);
            if (drive >= 0 && ARM7i_Lock_02FB6AB8(drive)) {
                volume = ARM7i_02FB28C0(drive);
                if (volume) {
                    if (ARM7i_02FB6724(volume))
                        (*(int (**)(int))(FP(volume,0x570)+0x10))(drive);
                    control = *(DiskControl *)(volume+0x4d0);
                    if (control) control(drive,7,0);
                }
                ARM7i_Unlock_02FB6B70(drive);
            }
        }
        ARM7i_Set_02FBE3F0(0);
        if (ARM7i_Lock_02FB6AB8(drive)) {
            file = (u32 *)FP(data_02fdcd00,0xf8);
            for (i=0; i<ARM7i_Get_02FBE500(); i++,file+=11) {
                if (F32(file,0x18) == 0) {
                    if (FP(file,0) == 0) {
                        ARM7i_02FBC81C(FP(data_02fdcd00,0x358));
                        F32(file,0x18) = 1;
                        ARM7i_Call_02FBC828(FP(data_02fdcd00,0x358));
                    } else if (F32(FP(FP(file,0),0),0x34) == (u32)drive) {
                        if (F16(file,4)&3) ARM7i_02FB4B70(file);
                        ARM7i_02FBC81C(FP(data_02fdcd00,0x358));
                        object = FP(file,0);
                        F32(file,0x18) = 1;
                        ARM7i_Call_02FBC828(FP(data_02fdcd00,0x358));
                        ARM7i_Free_02FB95E0(object);
                    }
                }
            }
            ARM7i_Unlock_02FB6B70(drive);
        }
        ARM7i_02FB2910(drive);
    }
    data_02fdd21c--;
    F32(disk,0x34) = drive;
    *(DiskIo *)(disk+0x4cc) = ARM7i_02FBE910;
    *(DiskControl *)(disk+0x4d0) = ARM7i_02FBE950;
    ARM7i_StrCopy_02FB5370(disk+0x4d8,data_02fcc1b4);
    F32(disk,0x4a8) = 0;
    F32(disk,0x4ac) = 0;
    F32(disk,0x4b4) = 0;
    F32(disk,0x4b8) = 0;
    F32(disk,0x4c4) = 0;
    F32(disk,0x4c8) = 0;
    F32(disk,0x4b0) = 0;
    ((struct DiskFlags *)(disk+0x4b0))->ready=1;
    ((struct DiskFlags *)(disk+0x4b0))->bit7=0;
    return 1;
}
#endif

