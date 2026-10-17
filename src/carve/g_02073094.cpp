struct ScrollMapOrigin {unsigned char pad[24];unsigned short x,y;};
extern "C" ScrollMapOrigin g_0212c648;
extern "C" const unsigned char data_020dbb6f[],data_020dbb6c[];
extern "C" const unsigned short data_020dbb72[];
extern "C" void Obj_SetTile(struct ScrollActorState*,unsigned char);
extern "C" void Obj_Commit(struct ScrollActorState*);
extern "C" unsigned int Rand32(void);
extern "C" void A6_TileStore16(unsigned short,unsigned short,unsigned short);
struct ScrollActorState {
 unsigned char prefix[10],variant,aux,pad0c[8],state,phase,pad16,timer,pad18[4];
 union { unsigned int render; struct {unsigned int mode:2,pad:14,tile:4,mirrorTile:4,tail:8;} bits; };
 unsigned char pad20[8],pulse,frame,orientation,direction,pad2c[4];
 union {int x;struct{unsigned short fracX;short pixelX;};};
 union {int y;struct{unsigned short fracY;short pixelY;};};
 short z,heightOffset;unsigned char pad3c[20];unsigned short palette;unsigned char pad52[12];union{unsigned char config;struct{unsigned char low:2,rest:6;}configBits;};unsigned char pad5f[25];unsigned short tileId,pad7a;unsigned short* tileCell;
};
struct ScrollStageInfo { unsigned char pad00,mode,pad02[0x51],displayIndex; };
struct ScrollDirtyEntry {unsigned char dirty,pad[0x93];};
extern "C" ScrollStageInfo g_0212c7c8;
extern "C" unsigned int g_02134954;
extern "C" ScrollDirtyEntry En_dirtyByte[];
extern "C" unsigned short data_02116494[];
typedef char scroll_actor_aux[((unsigned int)&(((ScrollActorState*)0)->aux)==0xb)?1:-1];
typedef char scroll_actor_direction[((unsigned int)&(((ScrollActorState*)0)->direction)==0x2b)?1:-1];
typedef char scroll_int[(sizeof(int)==4)?1:-1];
typedef char scroll_short[(sizeof(short)==2)?1:-1];
typedef char scroll_unsigned_short[(sizeof(unsigned short)==2)?1:-1];
typedef char scroll_signed_short_conversion[((short)0x8000==-32768)?1:-1];
typedef char scroll_origin_size[(sizeof(ScrollMapOrigin)==0x1c)?1:-1];
typedef char scroll_stage_mode[((unsigned int)&(((ScrollStageInfo*)0)->mode)==1)?1:-1];
typedef char scroll_actor_size[(sizeof(ScrollActorState)==0x80)?1:-1];
typedef char scroll_actor_pointer[(sizeof(void*)==4)?1:-1];
typedef char scroll_actor_variant[((unsigned int)&(((ScrollActorState*)0)->variant)==0xa)?1:-1];
typedef char scroll_actor_state[((unsigned int)&(((ScrollActorState*)0)->state)==0x14)?1:-1];
typedef char scroll_actor_phase[((unsigned int)&(((ScrollActorState*)0)->phase)==0x15)?1:-1];
typedef char scroll_actor_timer[((unsigned int)&(((ScrollActorState*)0)->timer)==0x17)?1:-1];
typedef char scroll_actor_render[((unsigned int)&(((ScrollActorState*)0)->render)==0x1c)?1:-1];
typedef char scroll_stage_index[((unsigned int)&(((ScrollStageInfo*)0)->displayIndex)==0x53)?1:-1];
typedef char scroll_dirty_stride[(sizeof(ScrollDirtyEntry)==0x94)?1:-1];
typedef char scroll_actor_pulse[((unsigned int)&(((ScrollActorState*)0)->pulse)==0x28)?1:-1];
typedef char scroll_actor_frame[((unsigned int)&(((ScrollActorState*)0)->frame)==0x29)?1:-1];
typedef char scroll_actor_pixelX[((unsigned int)&(((ScrollActorState*)0)->pixelX)==0x32)?1:-1];
typedef char scroll_actor_pixelY[((unsigned int)&(((ScrollActorState*)0)->pixelY)==0x36)?1:-1];
typedef char scroll_actor_heightOffset[((unsigned int)&(((ScrollActorState*)0)->heightOffset)==0x3a)?1:-1];
typedef char scroll_actor_palette[((unsigned int)&(((ScrollActorState*)0)->palette)==0x50)?1:-1];
typedef char scroll_actor_config[((unsigned int)&(((ScrollActorState*)0)->config)==0x5e)?1:-1];
typedef char scroll_actor_tileId[((unsigned int)&(((ScrollActorState*)0)->tileId)==0x78)?1:-1];
typedef char scroll_actor_tileCell[((unsigned int)&(((ScrollActorState*)0)->tileCell)==0x7c)?1:-1];
typedef char scroll_origin_x[((unsigned int)&(((ScrollMapOrigin*)0)->x)==0x18)?1:-1];
typedef char scroll_origin_y[((unsigned int)&(((ScrollMapOrigin*)0)->y)==0x1a)?1:-1];
extern "C" void* state_handlers_020dbb78[];
extern "C" void* state_handlers_020dbcb4[];
extern "C" void* state_handlers_020dbd7c[];
extern "C" void* state_handlers_021164d4[];

#include "region.h"

extern "C" int Scroll_Update(ScrollActorState*);

extern "C" void a5_sound(int);
extern "C" ScrollActorState* func_020769d4(ScrollActorState*, int);

extern "C" void Scroll_SetTarget(ScrollActorState*, const unsigned short*, int);
extern "C" void Ent_Free(void*);
extern "C" unsigned char* Func_02056f30(unsigned short);

// rom: 0x02073094 func_02073094
extern "C" void func_02073094(void* self) { typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_021164d4)[((unsigned char*)self)[21]](self); }

// rom: 0x020730b0 func_020730b0
extern "C" void func_020730b0(ScrollActorState* self)
{
    Scroll_SetTarget(self,data_02116494,120);
    self->timer = 120;
    ++self->phase;
}

// rom: 0x020730e0 func_020730e0
extern "C" void func_020730e0(ScrollActorState* self)
{
    self->bits.mode = 1;
    Scroll_Update(self);
    if (--self->timer) return;
    ++self->phase;
    self->timer = 60;
    if (!self->variant) {
        self->bits.mode = 1;
        self->bits.tile = g_0212c7c8.displayIndex + 7;
        self->bits.mirrorTile = self->bits.tile;
        a5_sound(0x208);
    } else Ent_Free(self);
}

// rom: 0x0207318c func_0207318c
extern "C" void func_0207318c(ScrollActorState* self)
{
    if (--self->timer) return;
    g_02134954 |= 8;
    En_dirtyByte[self->variant].dirty = 2;
}

// rom: 0x020731d4 func_020731d4
extern "C" void func_020731d4(void* self) { typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020dbb78)[((unsigned char*)self)[20]](self); }

// rom: 0x020731f0 func_020731f0
extern "C" void func_020731f0(ScrollActorState* self)
{
    self->state = 1;
    self->configBits.low = 0;
    self->bits.tile = data_020dbb6f[self->variant];
    if (g_0212c7c8.mode == 2) {
        self->bits.mode = 1;
        self->pixelX += 4;
        self->pixelY -= 2;
    }
    Obj_SetTile(self,0);
    self->pulse = (Rand32() & 0xf0) + 1;
    unsigned char* tileMap = Func_02056f30(self->palette);
    unsigned short index = (((self->pixelY-g_0212c648.y)>>4)*64) | ((self->pixelX-g_0212c648.x)>>4);
    unsigned short tile = data_020dbb72[self->variant];
    self->tileCell = (unsigned short*)(tileMap + 4) + index;
    self->tileId = tile;
    A6_TileStore16(tile,index,self->palette);
}

// rom: 0x020732f4 func_020732f4
extern "C" void func_020732f4(ScrollActorState* self)
{
    if (self->tileId == *self->tileCell) {
        Obj_Commit(self);
        if (!(self->frame & 0x80)) return;
        Obj_SetTile(self,0);
        self->pulse = (Rand32() & 0xf0) + 1;
    } else {
        ScrollActorState* child = func_020769d4(self,data_020dbb6c[self->variant]);
        if (child) {
            child->aux = 4;
            child->pixelY += 8;
            child->heightOffset -= 8;
            child->direction = 0x90;
        }
        Ent_Free(self);
    }
}

// rom: 0x02073390 func_02073390
extern "C" void func_02073390(void* self) { typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020dbd7c)[((unsigned char*)self)[10]](self); }

// rom: 0x020733ac Cls_020dbcac__vptr_user1
extern "C" void Cls_020dbcac__vptr_user1(void* self) { typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020dbcb4)[((unsigned char*)self)[20]](self); }
