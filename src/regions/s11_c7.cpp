// Slice 11, chunk 7 -- 0x02076CD4-0x020779B8 (the tail of the range).
//
// This is NOT the 0x94-byte record-handler cluster the earlier chunks cover.  It is three
// different subsystems that happen to be adjacent:
//
//   * 0x02076CD4          the per-frame "commit / retire an effect record" pass.
//   * 0x02076FE0          the record-kind *sound command* dispatcher (Sound_Stop wrapper at
//                         0x02076F0C, the 0x8001xxxx..0x800Dxxxx BGM command switch), plus
//                         the 0x020772F0 sprite-register allocator and the 0x02077368 /
//                         0x020775C4 / 0x02077684 card-deal shuffles that drive it.
//   * 0x02077834,         the MainMode10-style mode handlers and their per-tick leaves, which
//     0x0207790C         write a completely different set of globals (0x02115870, 0x02116458,
//                         0x0211646C, 0x0212C4DC, 0x0212C500, 0x0212C540, 0x0212C550,
//                         0x0212C554, 0x0212C558, 0x0212C5AC, 0x0212C5BC, 0x0212C75C).
//
// Every table address below is read out of this cluster's own literal pools (the `andseq`
// words at the tail of each function), never from a symbol file:
//
//   0x0212CED8  per-player record pointer   0x0212CEDC  per-player "active" record pointer
//   0x0212CEB3  per-player 0x94-stride flag byte
//   0x0212CECE  per-player 0x94-stride flag byte (the mate's)
//   0x021166F8  s8* speed tables, indexed by (f2A >> 1)
//   0x02176270  sound block: +0 unused, +2 current BGM id, +4 the "suppressed" mode byte
//   0x0212C4F8  the sound dispatcher master switch
//   0x020DD99C  BGM descriptor table (8 bytes each), 0x020DD9A0 BGM handle table (12 bytes)
//   0x02134C30  the 32-entry, 4-byte-stride sprite register queue
//   0x020DC65C  12 bytes of tile ids shuffled by 0x02077368
//   0x020DC623  2-byte (x,y) pairs consumed by 0x02077368
//   0x020DC620  spawn-kind table, 0x020DC63B  the 15 shuffled (x,y) pairs
//   0x02171D44  the shuffle cursors (+0 pick cursor, +1 last kind, +2.. the 15-byte deck)
//   0x0212C6B0  the 8-bucket node list (+0x20 is the circular sentinel's next slot)
//   0x0212C648  scroll origin, 12 s16 entries: [12] = x origin, [13] = y origin

#define EXTERN_C_DECL extern "C"

#include "s11_rec.h"
#include "../region.h"
#include "s11_shield.h"

extern "C" void _ZN9SoundData7stopAllEv(...);

extern "C" void _ZN9SoundData4stopEj(...);
extern "C" void func_0202a60c(...);

extern "C" void _Z10Sound_Stopjii(...);
extern "C" void func_020247b8(...);

extern "C" void _ZN9SoundData7fadeOutEji(...);
extern "C" void Pool_Reset(...);

extern "C" void _ZN9SoundData6fadeInEji(...);
extern "C" void func_02080e58(...);

extern "C" void _ZN9SoundData8setParamEji(...);
extern "C" void Msg_ClearCounters(...);

extern "C" void _ZN9SoundData8pauseAllEv(...);
extern "C" void func_0204e58c(...);

extern "C" void _ZN9SoundData9resumeAllEv(...);
extern "C" void func_0202a5f4(...);

extern "C" void _ZN9SoundData7playBgmEj(...);
extern "C" void func_0204a048(...);

extern "C" u8 En_fxTable[];
extern "C" void func_0208d260(...);
extern "C" u32 func_020774cc(u32 k0, u32 k1);
extern "C" void func_0204a0b4(...);

extern "C" s8* data_021166f8[];
extern "C" void func_02076f0c(u32, u32, u32, u32);
extern "C" void _Z10Sound_Stopjii(...);
extern "C" Rec* func_0204bd80(u32 kind);
extern "C" void func_02029a50(...);

extern "C" void List_InsertHead(Rec* r);
extern "C" void (* const data_02116708[6])();
extern "C" u8 data_020dd99c[];
extern "C" u8 data_020dc65c[12];
extern "C" const u8 data_020dc620[];
extern "C" void MM06_ResetAll(...);
extern "C" void Msg_ClearBank(...);

extern "C" void L_02085f98(Rec* r, u32 id);
extern "C" u8 data_020dd9a0[];
extern "C" const u8 data_020dc623[];
extern "C" const u8 data_020dc63b[];
extern "C" void En_table(...);
extern "C" void func_020280d0(...);
extern "C" u8* WmManager_instance(...);
// Cursor and kind are adjacent ROM bytes; integer offsets preserve their shared base.
extern "C" u8 data_02171d44;
extern "C" u8 data_02171d46[];
extern "C" u32 _Z11Game_IsBusyv(...);

extern "C" void SDK_020841b0(Rec* r);
extern "C" void _ZN9SoundData4nop1Ev(...);
extern "C" Rec* F_02076858(u32 kind, u32 sub, u32 flg);
extern "C" u8 func_02077650(void);
extern "C" void g_entTick(...);
extern "C" void func_0204bb9c(...);

extern "C" void Ent_Free(...);
extern "C" void _ZN9SoundData4playEj(...);
extern "C" void func_020772f0(...);
extern "C" void Ent_CommitDir(...);
extern "C" unsigned char g_mode500[0x5c];
extern "C" void func_0204bbb8(...);

// NOTE: s11_rec.h was found (by me) to be missing the two pad bytes at +0x30, between f2F and
// f32, which left every field from f32 onward two bytes short of the ROM while sizeof(Rec)
// stayed correctly 0x94.  That defect has since been fixed in the shared header, so this file
// uses Rec directly again and carries no local layout override.
// Historical: this file briefly restated the tail as struct RecTail7 behind an R7() macro for
// the fields at/after +0x32.  With the header corrected the override is redundant and gone.
//

// ---------------------------------------------------------------------------------------------
// data
// ---------------------------------------------------------------------------------------------

// 0x0212CED8 / 0x0212CEDC: one record pointer per player slot, indexed with a 0x94 byte stride.
extern u8 g_0212ced8[];
extern u8 g_0212cedc[];
extern u8 g_0212c504[];
// 0x0212CEB3 / 0x0212CECE: one flag byte per player slot, same 0x94 byte stride.
extern u8 g_0212ceb3[];
extern "C" u8 data_0212ceb3[];
extern "C" u8 data_0212cedc[];
extern "C" u8 data_0212cece[];
extern u8 g_0212cece[];
// 0x021166F8: rows of three-byte speed tables.
extern u8* g_021166f8[];
// 0x0212C4F8: master switch; non-zero silences the whole dispatcher.
extern "C" u8 data_0212c4f8[];

struct SndBlock {               // 0x02176270
    u16 v0;                    // +0  the id 0x02076F0C hands to the engine stop call
    u16 bgm;                   // +2  the BGM id the 0x02076FE0 commands act on
    u8  mode;                  // +4  non-zero => the 0x02076F0C mute shim is skipped
};
extern "C" struct SndBlock data_02176270;

// 0x020DD99C / 0x020DD9A0: BGM descriptor table and BGM handle table.
extern u8 g_020dd99c[];
extern u8 g_020dd9a0[];

// 0x02134C30: the sprite register queue.  32 entries of {u16 packed; u8 kind; u8 live;}.
struct SpriteReg { u16 packed; u8 kind; u8 live; };
extern struct SpriteReg g_02134c30[32];
// 0x0212C648: scroll origin.  [12] is the x origin, [13] the y origin.
extern u16 g_0212c648[];

// 0x020DC65C: 12 bytes shuffled by Deal_12 and then dealt onto twelve records.
extern u8 g_020dc65c[12];
// 0x020DC623: 2-byte (x, y) tile pairs.
extern u8 g_020dc623[];
// 0x020DC620: the spawn-kind table, indexed by the last dealt card.
extern u8 g_020dc620[];
// 0x020DC63B: the 15 shuffled (x, y) tile pairs the 0x02077684 spawner draws from.
extern u8 g_020dc63b[];

// 0x02171D44: the deck cursor block.  [0] is the pick cursor, [1] the last kind dealt,
// [2 .. 16] the 15-byte shuffled deck.
extern u8 g_02171d44[];                  // 0x02171D44  [0] pick cursor, [1] last kind
extern u8 g_02171d46[];                  // 0x02171D46  the 15-byte shuffled deck

// 0x0212C6B0: the eight list buckets; [0x20] is the circular sentinel's next slot.
struct ListNode { u32 pad; struct ListNode* next; u8 k0; u8 k1; };
extern "C" u32 g_0212c6b0[];                // 0x0212C6B0  the eight two-word buckets
extern "C" u32 g_0212c6f0[];                // 0x0212C6F0  one past the last bucket
extern struct ListNode g_0212c6d0;      // the circular sentinel

// 0x0212C7C8: the number of characters in the shuffle pool.
extern u8 g_0212c7c8[];
// 0x02134954: cleared by Deal_12 once the deal is over.
extern u32 g_02134954;

// 0x0212C5AC: the mode handler's re-entry guard.
extern u8 g_0212c5ac[];
// 0x05000000 / 0x021355A0: two halfwords zeroed by the mode enter.
extern u16 g_05000000;
extern u16 g_021355a0;
// 0x0212CAF0: the block cleared through 0x02029A50.
extern u8 g_0212caf0[];
// 0x0212CEB0: the big shared record array the mode enter clears four bytes of.
// volatile: the ROM keeps the four +0x1C..+0x1D8 byte stores and the 0x0212C558 word store in
// source order; without this mwcc hoists the word store up between the first two.
extern volatile u8 g_0212ceb0[];
// 0x0212C558 / 0x0212C540 / 0x0212C5BC: more mode globals.
extern volatile u32 g_0212c558;
extern u16 g_0212c540;
extern u8  g_0212c5bc[];
// 0x0212C75C: the mode flag halfword (0x1000 is set on enter, cleared on leave).
extern volatile u16 g_0212c75c;
// 0x0212C500: the mode index byte.
extern u8 g_0212c500[];
// 0x0212C4DC: the per-tick sub-state byte.
extern u8 data_0212c4dc;
// 0x0212C550 / 0x0212C554: the saved / current RNG state words.
extern u32 data_0212c550;
extern u32 data_0212c554;

// The two single-bit groups of +0x1C.  s11_rec.h merges bits 3..13 into one 11-bit field,
// but the ROM copies bits 2 and 3 one at a time (`bic #4`, then `bic #8`), so this file needs
// its own one-bit view of bit 3.
union FLb {
    u32 raw;
    struct { u32 b00:2; u32 b02:1; u32 b03:1; u32 b04:10; } b;
};

// ---------------------------------------------------------------------------------------------
// ROM callees
// ---------------------------------------------------------------------------------------------

extern "C" {
u32   Rand32(void);                            // 0x0208455C
void  GetGlobalContext(void);                  // 0x0208DA4C
u32   Game_IsBusy(void);                       // 0x0208DE54
u8*   Game_CurPlayer(void);                    // 0x02093B5C
void  fn_0204BE88(Rec* r);                     // 0x0204BE88  leave state
Rec*  fn_0204BD80(u32 kind);                    // 0x0204BD80
Rec*  fn_02076858(u32 kind, u8 sub, u32 flg);   // 0x02076858  (claimed elsewhere)
void  fn_020768D8(Rec* r);                     // 0x020768D8  (claimed elsewhere)
void  fn_02085F98(Rec* r, u32 id);             // 0x02085F98 (thumb)
void  fn_020841B0(Rec* r);                     // 0x020841B0
void  fn_02084320(Rec* r);                     // 0x02084320

void  Snd_stopAll(void);                       // 0x0208D5B4
void  Snd_stop(u16 id);                        // 0x0208D52C
void  Snd_fadeIn(u16 id, u32 d);               // 0x0208D63C
void  Snd_fadeOut(u16 id, u32 d);              // 0x0208D790
void  Snd_pauseAll(void);                      // 0x0208D5D8
void  Snd_play(u16 id);                        // 0x0208D118
void  Snd_resumeAll(void);                     // 0x0208D5F4
void  Snd_playBgm(u16 id);                     // 0x0208D610
void  Snd_setBgm(u16 id);                      // 0x0208D260
void  Snd_nop1(void* p);                       // 0x0208D5D0
void  Snd_setParam(u16 id, u32 p);             // 0x0208D6A8
void  Snd_Stop(u32 a, u32 b, u32 c, u32 d);    // 0x0208D7C8

void  fn_0202A60C(void);                       // 0x0202A60C
void  fn_0204BBB8(void);                       // 0x0204BBB8
void  fn_0204BB9C(void);                       // 0x0204BB9C
void  fn_020247B8(void);                       // 0x020247B8
void  fn_02022DFC(void);                       // 0x02022DFC
void  fn_02080E58(void);                       // 0x02080E58
void  fn_02027DC4(void);                       // 0x02027DC4
void  fn_0204E58C(void);                       // 0x0204E58C
void  fn_0202A5F4(void);                       // 0x0202A5F4
void  fn_0204A048(void);                       // 0x0204A048
void  fn_0204A0B4(void);                       // 0x0204A0B4
void  fn_02029A50(void* p, u32 n);             // 0x02029A50
void  fn_02054A44(void);                       // 0x02054A44
void  fn_02028078(u32 n);                      // 0x02028078
u32   fn_020280D0(void);                       // 0x020280D0
}

// ---------------------------------------------------------------------------------------------

extern "C" void a5_sound(u32 cmd);
#define Sound_Dispatch_02076fe0 a5_sound

// rom: 0x02076cd4 func_02076cd4
// Per-frame commit of one effect record against its per-player lead record.  The 0x94 byte
// stride indexing of 0x0212CED8 / 0x0212CEB3 is what the ROM does; it is not a typo.
#define RB(r, o) (((u8*)(r))[o])
// Shield_Update: a push against the shield goes on to the player holding it, a blocked hit makes a sound and may stop
// the attacker, and the shield is freed once it's put away. Its frame follows the player's.
// Fields used here: f1B the sprite sheet, f21 the frame, f3C what it can touch, f3D frames of recoil, spd its hit box.
extern "C" void func_02076cd4(Rec* shield)
{
    Rec* player = *(Rec**)(En_fxTable + PLAYER_OFFSET(shield->id));
    if (player->f3D == 0 || player->f3D == 0x81) {
        player->f3D = shield->f3D;
        RB(player, REC_RECOIL) = RB(shield, REC_RECOIL);
        RB(player, REC_RECOIL_DIR) = RB(shield, REC_RECOIL_DIR);
        RB(shield, REC_RECOIL_DIR) = 0;
        RB(shield, REC_RECOIL) = 0;
        shield->f3D = 0;
    }

    u32 offset = PLAYER_OFFSET(shield->id);
    u8 state = gPlayerShieldState[offset];
    if (state != 0 && shield == *(Rec**)(gPlayerHeldObjects + offset)) {
        if (state & SHIELD_TURNED) {
            shield->spd = gShieldHitboxes[RB(player, REC_FACING) >> 1];
            gPlayerShieldState[offset] &= ~SHIELD_TURNED;
            shield->f3C = (player->f3C + 1) | 0x20;
            List_InsertHead(shield);
        } else if ((shield->f41 & SHIELD_HIT) && shield->mate->f1B != 0x2e) {
            if (RB(shield, REC_SFX_DELAY) == 0) {
                L_02085f98(player, SHIELD_SFX_BLOCK);
                RB(shield, REC_SFX_DELAY) = SHIELD_SFX_DELAY;
            }
            if (!(shield->f41 & SHIELD_HIT_KIND)) {
                // Hit by another player
                u32 attackerOffset = PLAYER_OFFSET(shield->mate->id);
                if (gPlayerActionState[attackerOffset] != 0) {
                    gPlayerActionState[attackerOffset] = 0;
                    shield->mate->f3D = 0;
                }
            }
        }
    } else {
        // Put away
        shield->f17 = 0;
        gPlayerShieldState[PLAYER_OFFSET(shield->id)] = 0;
        shield->f1C.raw = (shield->f1C.raw & ~SHIELD_PALETTE_MASK) | SHIELD_PALETTE;
        HitList_Remove(shield);
        shield->f3C = 0;
        offset = PLAYER_OFFSET(shield->id);
        if (*(Rec**)(gPlayerHeldObjects + offset) == shield) *(Rec**)(gPlayerHeldObjects + offset) = 0;
        Ent_Free(shield);
        return;
    }

    if (player->f1B == 0) {
        if (player->f21 >= PLAYER_FRAME_SHIELD_END || player->f21 < PLAYER_FRAME_SHIELD_FIRST) {
            shield->f21 = SHIELD_FRAME_NONE;
            return;
        }
        // Flipped like the player
        ((FLb*)&shield->f1C)->b.b02 = ((FLb*)&player->f1C)->b.b02;
        ((FLb*)&shield->f1C)->b.b03 = ((FLb*)&player->f1C)->b.b03;
        shield->f21 = player->f21 - PLAYER_FRAME_SHIELD_FIRST;
        shield->f28.v.f29 = player->f28.v.f29;
        shield->f2F = player->f2F;
    } else {
        shield->f21 = SHIELD_FRAME_NONE;
    }
}
#undef RB

// rom: 0x02076f0c func_02076f0c
// The four-argument mute shim.  Only the first two arguments reach the engine call; the third
// is the live BGM id and the fourth is forwarded untouched from the caller.
extern "C" void func_02076f0c(u32 a, u32 b, u32 c, u32 d)
{
    if (data_02176270.mode) _Z10Sound_Stopjii((u16)a, 0xffff, data_02176270.v0, d);
}

// rom: 0x02076f40 func_02076f40
extern "C" void func_02076f40(void)
{
    struct SndBlock* s = &data_02176270;
    func_02029a50(s, 8);
    s->bgm = 0;
    s->v0 = 0x7f;
}

// rom: 0x02076f6c func_02076f6c
// Play a record's sound, nudging the delay up by 200 when the record belongs to somebody else
// and the delay is still short.
extern "C" void func_02076f6c(Rec* p, u32 delay)
{
    u8 me = g_0212c504[0];
    GetGlobalContext();
    if (!_Z11Game_IsBusyv()) me = *WmManager_instance();
    if (((u8*)p)[8] == 1 && p->id != me) {
        u16 d = delay;
        if (d < 200) delay = (delay & 0xffff0000) | (d + 200);
    }
    a5_sound(delay);
}

// Play a sound, or control the background music (BGM). A plain `cmd` is a sound id; 0x190-0x1f3 are
// BGM and become the current one. With bit 31 set, the high half of `cmd` is one of the commands
// below, on the current BGM, and the low half its argument. Does nothing while sound is switched off.
extern "C" void a5_sound(u32 cmd)
{
    enum {
        CMD_STOP_ALL = 0x80010000,
        CMD_BGM_STOP = 0x80020000,
        CMD_NONE = 0x80030000,
        CMD_BGM_FADE_OUT = 0x80040000,      // argument: length, 0 for the default
        CMD_BGM_FADE_IN = 0x80050000,       // the same
        CMD_BGM_SET_PARAM = 0x80060000,
        CMD_PAUSE_ALL = 0x80070000,
        CMD_BGM_CUT = 0x80080000,           // fade out at once
        CMD_RESUME_ALL = 0x80090000,
        CMD_BGM_RESUME = 0x800a0000,
        CMD_BGM_START = 0x800b0000,         // argument: BGM id; from its beginning
        CMD_BGM_CONTINUE = 0x800c0000,      // argument: BGM id; goes on if it's already playing
        CMD_PLAY = 0x800d0000               // argument: sound id; doesn't become the current BGM
    };
    enum { DEFAULT_FADE = 4, ALL_TRACKS = 0xffff, FIRST_BGM = 0x190, LAST_BGM = 0x1f3 };
    // `mode` set: sounds play at the fixed volume v0, which func_02076f0c applies, and don't fade.
    // Sound_Stop really sets a volume: (id, tracks, volume).
    struct SndBlock* sound = &data_02176270;
    if (data_0212c4f8[0]) return;
    if (cmd & 0x80000000) {
        switch (cmd & 0xffff0000) {
        case CMD_STOP_ALL:
            sound->bgm = 0;
            _ZN9SoundData7stopAllEv();
            break;
        case CMD_BGM_STOP:
            _ZN9SoundData4stopEj(sound->bgm);
            break;
        case CMD_NONE:
            break;
        case CMD_BGM_FADE_OUT: {
            u16 fade = cmd;
            if (fade == 0) fade = DEFAULT_FADE;
            if (sound->mode) {
                _Z10Sound_Stopjii(sound->bgm, ALL_TRACKS, 0);
            } else {
                _ZN9SoundData7fadeOutEji(sound->bgm, fade);
            }
            break;
        }
        case CMD_BGM_FADE_IN: {
            u16 fade = cmd;
            if (fade == 0) fade = DEFAULT_FADE;
            _ZN9SoundData6fadeInEji(sound->bgm, fade);
            break;
        }
        case CMD_BGM_SET_PARAM:
            _ZN9SoundData8setParamEji(sound->bgm, (u16)cmd);
            break;
        case CMD_PAUSE_ALL:
            _ZN9SoundData8pauseAllEv();
            break;
        case CMD_BGM_CUT:
            _ZN9SoundData7fadeOutEji(sound->bgm, 0);
            break;
        case CMD_RESUME_ALL:
            _ZN9SoundData9resumeAllEv();
            // fall through
        case CMD_BGM_RESUME:
            if (sound->bgm) _ZN9SoundData7playBgmEj(sound->bgm);
            break;
        case CMD_BGM_START:
            sound->bgm = cmd;
            func_0208d260(sound->bgm);
            if (sound->mode) {
                ((void (*)(u32))func_02076f0c)(cmd);
            } else {
                // nop1 is empty: what's left of a lookup in the sound tables, all zero here.
                _ZN9SoundData4nop1Ev(*(void**)(data_020dd9a0 + *(u16*)(data_020dd99c + sound->bgm * 8) * 12));
                _Z10Sound_Stopjii(sound->bgm, ALL_TRACKS, 0);
                _ZN9SoundData6fadeInEji(sound->bgm, DEFAULT_FADE);
            }
            break;
        case CMD_BGM_CONTINUE:
            sound->bgm = cmd;
            _ZN9SoundData7playBgmEj(sound->bgm);
            if (sound->mode) {
                ((void (*)(u32))func_02076f0c)(cmd);
            } else {
                _ZN9SoundData4nop1Ev(*(void**)(data_020dd9a0 + *(u16*)(data_020dd99c + sound->bgm * 8) * 12));
                _Z10Sound_Stopjii(sound->bgm, ALL_TRACKS, 0);
                _ZN9SoundData6fadeInEji(sound->bgm, DEFAULT_FADE);
            }
            break;
        case CMD_PLAY:
            _ZN9SoundData4playEj((u16)cmd);
            ((void (*)(u32))func_02076f0c)(cmd);
            break;
        }
        return;
    }
    if (cmd == 0) return;
    if (cmd >= FIRST_BGM && cmd <= LAST_BGM) {
        sound->bgm = cmd;
        func_0208d260((u16)cmd);
    } else {
        _ZN9SoundData4playEj((u16)cmd);
    }
    ((void (*)(u32))func_02076f0c)(cmd);
}

// rom: 0x020772f0 SpriteReg_Queue_020772f0
// Append one record's tile position to the 32-entry sprite register queue.  The packed word is
// `yCell * 64 | xCell` against the scroll origin, both computed with a signed shift.
void SpriteReg_Queue_020772f0(Rec* p, u8 kind) {
    struct SpriteReg* e = g_02134c30;
    s32 i = 0;
    do {
        if (e->packed == 0xFFFF) {
            s32 yc = ((s16)p->f36 - g_0212c648[13]) >> 4;
            s32 xc = ((s16)p->f32 - g_0212c648[12]) >> 4;
            e->packed = (u16)(yc * 64 | xc);
            e->kind = kind;
            e->live = 1;
            return;
        }
        e++;
    } while (++i < 32);
}

// rom: 0x02077368 Deal_12_02077368
// Shuffle the 12-byte tile list 128 times, pick two distinct cells, and deal one record per
// cell.  The two picked cells get a double-length queue entry.
struct Deal12Cells { u8 cell[12]; };
struct Deal12XY { u8 x, y; };
void Deal_12_02077368(void)
{
    Deal12Cells t = *(Deal12Cells*)data_020dc65c;
    s32 i;
    u32 p, q;
    u32 j;
    for (i = 0; i < 0x80; i++) {
        u32 a = Rand32() % 12;
        u32 b = Rand32() % 12;
        if (a != b) {
            u8 x = t.cell[a];
            t.cell[a] = t.cell[b];
            t.cell[b] = x;
        }
    }
    p = Rand32() % 12;
    do {
        q = Rand32() % 12;
    } while (p == q);
    for (j = 0; j < 12; j++) {
        Rec* r = F_02076858(12, (u8)((s32)j / 2), 1);
        if (r) {
            u8 c = t.cell[j];
            u8 x = data_020dc623[c * 2];
            u8 y = data_020dc623[c * 2 + 1];
            r->f32 = x << 4;
            r->f36 = y << 4;

            ((u8*)r)[0x2b] = 0xff;
            r->f50 = 0x4000;
            ((u8*)r)[0x52] = 0;
            SpriteReg_Queue_020772f0(r, (j == p || j == q) ? 8 : 4);
        }
    }
    g_02134954 = 0;
}

// rom: 0x020774cc List_Count_020774cc
// Count the live nodes carrying the (k0, k1) key across all eight buckets.
u32 List_Count_020774cc(u32 k0, u32 k1) {
    u32* e;
    u32 n;
    u32* b;
    b = g_0212c6b0;
    e = g_0212c6f0;
    n = 0;
    for (; b < e; b += 2) {
        struct ListNode* p = (struct ListNode*)b[1];
        while (p != (struct ListNode*)b) {
            if (p->k0 == k0 && p->k1 == k1)
                n++;
            p = p->next;
        }
    }
    return n;
}

// rom: 0x0207752c List_Find_0207752c
// Find the first live node carrying the (k0, k1) key, or null.
struct ListNode* List_Find_0207752c(u32 k0, u32 k1) {
    u32* e;
    u32* b;
    struct ListNode* p;
    b = g_0212c6b0;
    e = g_0212c6f0;
    for (; b < e; b += 2) {
        p = (struct ListNode*)b[1];
        while (p != (struct ListNode*)b) {
            if (p->k0 == k0 && p->k1 == k1)
                return p;
            p = p->next;
        }
    }
    return 0;
}

// rom: 0x0207758c Deck_Reseed_0207758c
void Deck_Reseed_0207758c(u8 kind)
{
    u8* c = &data_02171d44;
    *(u8*)((u32)c + 1) = kind;
    c[0] = Rand32() % 15;
}

// rom: 0x020775c4 Deck_Shuffle_020775c4
void Deck_Shuffle_020775c4(void)
{
    s32 j;
    u32 a, b;
    s32 i;
    Deck_Reseed_0207758c(0);
    for (i = 0; i < 15; i++) data_02171d46[i] = i;
    for (j = 0; j < 128; j++) {
        a = Rand32() % 15;
        b = Rand32() % 15;
        if (a != b) {
            u8 t = data_02171d46[a];
            data_02171d46[a] = data_02171d46[b];
            data_02171d46[b] = t;
        }
    }
}

// rom: 0x02077650 Deck_Pick_02077650
u8 Deck_Pick_02077650(void)
{
    u8 cur = data_02171d44;
    data_02171d44 = cur + 1;
    u8 result = data_02171d46[cur];
    if (data_02171d44 >= 15)
        data_02171d44 = 0;
    return result;
}

// The record view the deck spawner touches: list link, byte kind keys and signed tile coords.
struct DeckRec {
    u8 pad00[4];
    DeckRec* next;   // +0x04
    u8 kind;         // +0x08
    u8 sub;          // +0x09
    u8 id;           // +0x0A
    u8 pad0B[0x20];
    u8 f2B;          // +0x2B
    u8 pad2C[6];
    s16 x;           // +0x32
    u8 pad34[2];
    s16 y;           // +0x36
    u8 pad38[0x18];
    u16 f50;         // +0x50
};
// rom: 0x02077684 Spawn_FromDeck_02077684
// Spawn one record from the shuffled deck.  Kind 9 records retry until they land on a tile no
// other kind-9 record already occupies.
void Spawn_FromDeck_02077684(u32 forceNull)
{
    DeckRec* r;
    if (forceNull != 0 && func_020774cc(3, 9) <= g_0212c7c8[0] * 2 + 1) {
        r = (DeckRec*)func_0204bd80(9);
        if (r != 0)
            r->id = *(u8*)((u32)&data_02171d44 + 1);
    } else {
        r = (DeckRec*)F_02076858(0, data_020dc620[*(u8*)((u32)&data_02171d44 + 1)], 0);
    }
    if (r == 0)
        return;
    if (r->kind == 3 && r->sub == 9) {
        u32 found;
        do {
            found = 0;
            u8 i = func_02077650();
            r->x = data_020dc63b[i * 2] * 16 + 7;
            r->y = data_020dc63b[i * 2 + 1] * 16 + 7;
            for (DeckRec* p = (DeckRec*)g_0212c6b0[9]; p != (DeckRec*)&g_0212c6b0[8]; p = p->next) {
                if (p == r)
                    continue;
                if (p->kind == 3 && p->sub == 9 && p->x == r->x && p->y == r->y) {
                    found = 1;
                    break;
                }
            }
        } while (found);
    } else {
        u8 i = func_02077650();
        r->x = data_020dc63b[i * 2] * 16 + 8;
        r->y = data_020dc63b[i * 2 + 1] * 16 + 8;
    }
    r->f2B = 0xff;
    r->f50 = 0x4000;
    Ent_CommitDir(r);
}



// rom: 0x02077810 MainMode10
extern "C" void MainMode10(void) { data_02116708[g_mode500[0]](); }
extern "C" u8 data_0212caf0[];
extern "C" u32 data_0212c558;
extern "C" u16 data_0212c540;
// rom: 0x02077834 MainMode_Enter_02077834
// The mode enter: one-shot guarded, clears every per-mode global and advances the mode index.
void MainMode_Enter_02077834(void)
{
    if (g_0212c5ac[0])
        return;
    func_0202a60c();
    *(volatile u16*)0x05000000 = 0;
    g_021355a0 = 0;
    func_0204bbb8();
    func_0204bb9c();
    func_020247b8();
    Pool_Reset();
    func_02080e58();
    Msg_ClearCounters();
    func_0204e58c();
    func_0202a5f4();
    func_0204a048();
    func_0204a0b4();
    func_02029a50(data_0212caf0, 0x1c0);
    MM06_ResetAll();
    u8* actors = (u8*)En_table;
    actors[0x1c] = actors[0xb0] = actors[0x144] = actors[0x1d8] = 0;
    data_0212c558 = 0;
    data_0212c540 = 0;
    ((u8*)g_entTick)[0x12] = 0;
    g_0212c75c |= 0x1000;
    g_mode500[0]++;
}

// rom: 0x0207790c MainMode_Tick_0207790c
// per-tick sub-state: wait one frame, then ask mode driver and, on its OK, advance.
void MainMode_Tick_0207790c(void)
{
    switch (data_0212c4dc) {
    case 0:
        Msg_ClearBank(4);
        ++data_0212c4dc;
        return;
    case 1:
        if (((s32 (*)(void))func_020280d0)() != 1)
            return;
        data_0212c554 = data_0212c550;
        g_mode500[0]++;
        data_0212c4dc = 0;
        func_0204bb9c();
        func_0204bbb8();
        g_0212c75c &= 0xefff;
        Msg_ClearBank(5);
        return;
    default:
        return;
    }
}
