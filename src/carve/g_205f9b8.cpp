struct SpriteHandoffPrefix {unsigned short animation;unsigned char control,pad03,request,timer,direction;};
struct FireActorPrefix {
 unsigned char pad00[10],variant,aux;unsigned int animation;unsigned char pad10[4],state,phase,pad16,timer,pad18[4];
 union {unsigned int render;struct{unsigned int mode:2;unsigned int:12;unsigned int middle:2;unsigned int tile:4;unsigned int:10;unsigned int high:2;} bits;};
 unsigned char pad20[3],currentTile,pad24[4],pulse,frame,orientation,direction,pad2c[2],kind,pad2f[3];short pixelX;unsigned char pad34[2];short pixelY;unsigned char pad38[24];unsigned short palette;unsigned char slot,pad53[11],config,pad5f;
 union {unsigned int mask;SpriteHandoffPrefix* sprite;};unsigned int mask2,cell;
};
struct FireCameraPrefix {unsigned char pad00[24];unsigned short x,y;};
typedef char fire_int_width[(sizeof(int)==4)?1:-1];
typedef char fire_short_width[(sizeof(short)==2)?1:-1];
typedef char fire_ushort_width[(sizeof(unsigned short)==2)?1:-1];
typedef char fire_byte_width[(sizeof(unsigned char)==1)?1:-1];
typedef char fire_pointer_width[(sizeof(void*)==4)?1:-1];
typedef char fire_signed_short[((short)0x8000==-32768)?1:-1];
typedef char fire_signed_word[((int)0xffffffffu==-1)?1:-1];
typedef char fire_arithmetic_shift[((-32768>>4)==-2048)?1:-1];
typedef char fire_actor_minimum[(sizeof(FireActorPrefix)==0x6c)?1:-1];
typedef char fire_sprite_minimum[(sizeof(SpriteHandoffPrefix)==8)?1:-1];
typedef char fire_camera_minimum[(sizeof(FireCameraPrefix)==0x1c)?1:-1];
typedef char fire_render_width[(sizeof(((FireActorPrefix*)0)->bits)==4)?1:-1];
typedef char fire_FireActorPrefix_variant[((unsigned int)&(((FireActorPrefix*)0)->variant)==0xa)?1:-1];
typedef char fire_FireActorPrefix_aux[((unsigned int)&(((FireActorPrefix*)0)->aux)==0xb)?1:-1];
typedef char fire_FireActorPrefix_animation[((unsigned int)&(((FireActorPrefix*)0)->animation)==0xc)?1:-1];
typedef char fire_FireActorPrefix_state[((unsigned int)&(((FireActorPrefix*)0)->state)==0x14)?1:-1];
typedef char fire_FireActorPrefix_phase[((unsigned int)&(((FireActorPrefix*)0)->phase)==0x15)?1:-1];
typedef char fire_FireActorPrefix_timer[((unsigned int)&(((FireActorPrefix*)0)->timer)==0x17)?1:-1];
typedef char fire_FireActorPrefix_render[((unsigned int)&(((FireActorPrefix*)0)->render)==0x1c)?1:-1];
typedef char fire_FireActorPrefix_currentTile[((unsigned int)&(((FireActorPrefix*)0)->currentTile)==0x23)?1:-1];
typedef char fire_FireActorPrefix_pulse[((unsigned int)&(((FireActorPrefix*)0)->pulse)==0x28)?1:-1];
typedef char fire_FireActorPrefix_frame[((unsigned int)&(((FireActorPrefix*)0)->frame)==0x29)?1:-1];
typedef char fire_FireActorPrefix_orientation[((unsigned int)&(((FireActorPrefix*)0)->orientation)==0x2a)?1:-1];
typedef char fire_FireActorPrefix_direction[((unsigned int)&(((FireActorPrefix*)0)->direction)==0x2b)?1:-1];
typedef char fire_FireActorPrefix_kind[((unsigned int)&(((FireActorPrefix*)0)->kind)==0x2e)?1:-1];
typedef char fire_FireActorPrefix_pixelX[((unsigned int)&(((FireActorPrefix*)0)->pixelX)==0x32)?1:-1];
typedef char fire_FireActorPrefix_pixelY[((unsigned int)&(((FireActorPrefix*)0)->pixelY)==0x36)?1:-1];
typedef char fire_FireActorPrefix_palette[((unsigned int)&(((FireActorPrefix*)0)->palette)==0x50)?1:-1];
typedef char fire_FireActorPrefix_slot[((unsigned int)&(((FireActorPrefix*)0)->slot)==0x52)?1:-1];
typedef char fire_FireActorPrefix_config[((unsigned int)&(((FireActorPrefix*)0)->config)==0x5e)?1:-1];
typedef char fire_FireActorPrefix_mask[((unsigned int)&(((FireActorPrefix*)0)->mask)==0x60)?1:-1];
typedef char fire_FireActorPrefix_sprite[((unsigned int)&(((FireActorPrefix*)0)->sprite)==0x60)?1:-1];
typedef char fire_FireActorPrefix_mask2[((unsigned int)&(((FireActorPrefix*)0)->mask2)==0x64)?1:-1];
typedef char fire_FireActorPrefix_cell[((unsigned int)&(((FireActorPrefix*)0)->cell)==0x68)?1:-1];
typedef char fire_SpriteHandoffPrefix_animation[((unsigned int)&(((SpriteHandoffPrefix*)0)->animation)==0x0)?1:-1];
typedef char fire_SpriteHandoffPrefix_control[((unsigned int)&(((SpriteHandoffPrefix*)0)->control)==0x2)?1:-1];
typedef char fire_SpriteHandoffPrefix_request[((unsigned int)&(((SpriteHandoffPrefix*)0)->request)==0x4)?1:-1];
typedef char fire_SpriteHandoffPrefix_timer[((unsigned int)&(((SpriteHandoffPrefix*)0)->timer)==0x5)?1:-1];
typedef char fire_SpriteHandoffPrefix_direction[((unsigned int)&(((SpriteHandoffPrefix*)0)->direction)==0x6)?1:-1];
typedef char fire_FireCameraPrefix_x[((unsigned int)&(((FireCameraPrefix*)0)->x)==0x18)?1:-1];
typedef char fire_FireCameraPrefix_y[((unsigned int)&(((FireCameraPrefix*)0)->y)==0x1a)?1:-1];
extern "C" FireCameraPrefix g_0212c648;
extern "C" unsigned int g_02134954[];
typedef void (*FireStateHandler)(FireActorPrefix*);
extern "C" FireStateHandler data_020d9028[];
extern "C" void* state_handlers_021159ec[];
extern "C" void* state_handlers_02115a00[];
#include "region.h"

extern "C" unsigned int Pad_BitMask(unsigned char);
extern "C" void func_0205f9b8(void* self);
extern "C" void func_0205f9d4(FireActorPrefix*);
extern "C" void func_0205fa50(FireActorPrefix*);
extern "C" void func_0205fa8c(FireActorPrefix*);
extern "C" void func_0205fadc(FireActorPrefix*);
extern "C" void func_0205fb38(FireActorPrefix*);
extern "C" void func_0205fb68(FireActorPrefix*);
extern "C" void func_0205fb9c(FireActorPrefix*);
extern "C" void func_0205fbd4(FireActorPrefix*);
extern "C" void func_0205fc3c(FireActorPrefix*);
extern "C" void func_0205fca4(void* self);
extern "C" void func_0205fcc0(FireActorPrefix*);
extern "C" void func_0205fcf8(FireActorPrefix*);

extern "C" int L_0208583c(FireActorPrefix*);

extern "C" void Ent_CommitDir(FireActorPrefix*);
extern "C" void func_02021df4(unsigned short,unsigned short);
extern "C" void func_0204fd40(FireActorPrefix*);

extern "C" void func_02021a94(unsigned int,unsigned short,unsigned short);
extern "C" void Ent_Free(FireActorPrefix*);
extern "C" void Obj_SetTile(FireActorPrefix*,unsigned char);
// The complete original16B helper consumes only actor r0 and animation r1.
// Extra variadic values preserve original incidental register setup and are unused.
extern "C" void func_0204fa60(FireActorPrefix*,int,...);
extern "C" unsigned int Rand32(void);
extern "C" void Obj_Commit(FireActorPrefix*);


// rom: 0x205f9b8 func_0205f9b8
#define EXTERN_C_DECL extern "C"

extern "C" void func_0205f9b8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_021159ec)[((unsigned char*)self)[20]](self); }

// rom: 0x205f9d4 func_0205f9d4
extern "C" void func_0205f9d4(FireActorPrefix* self)
{
    ++self->state;
    self->mask=Pad_BitMask(self->variant);
    self->mask2=Pad_BitMask(self->aux);
    self->cell=(((self->pixelY-g_0212c648.y)>>4)*64) | ((self->pixelX-g_0212c648.x)>>4);
    if (self->variant==255) {func_0205fa50(self);self->state=2;}
}

// rom: 0x205fa50 func_0205fa50
extern "C" void func_0205fa50(FireActorPrefix* self)
{
    if (L_0208583c(self)) Ent_CommitDir(self);
    func_02021a94(0x136,(unsigned short)self->cell,self->palette);
}

// rom: 0x205fa8c func_0205fa8c
extern "C" void func_0205fa8c(FireActorPrefix* self)
{
    if ((self->mask & g_02134954[self->slot])!=self->mask) return;
    func_0205fa50(self);++self->state;
    if (self->aux==255) Ent_Free(self);
}

// rom: 0x205fadc func_0205fadc
extern "C" void func_0205fadc(FireActorPrefix* self)
{
    if ((self->mask2 & g_02134954[self->slot])!=self->mask2) return;
    if (L_0208583c(self)) Ent_CommitDir(self);
    func_02021df4((unsigned short)self->cell,self->palette);
    Ent_Free(self);
}

// rom: 0x205fb38 func_0205fb38
extern "C" void func_0205fb38(FireActorPrefix* self)
{
    func_0205fb68(self);data_020d9028[self->state](self);func_0205fb9c(self);
}

// rom: 0x205fb68 func_0205fb68
extern "C" void func_0205fb68(FireActorPrefix* self)
{
    SpriteHandoffPrefix* sprite=self->sprite;
    if (self->state && sprite->request) {
        self->state=sprite->request;self->phase=0;sprite->request=0;sprite->control=1;
    }
}

// rom: 0x205fb9c func_0205fb9c
extern "C" void func_0205fb9c(FireActorPrefix* self)
{
    unsigned char frame=self->sprite->animation;
    if (frame<8) {frame+=(unsigned short)((unsigned int)self->orientation>>1);}
    if (self->currentTile!=frame) Obj_SetTile(self,frame);
}

// rom: 0x205fbd4 func_0205fbd4
extern "C" void func_0205fbd4(FireActorPrefix* self)
{
    self->bits.mode=1;self->bits.middle=2;self->bits.high=2;
    self->kind=3;self->animation=0x100;
    int config=(self->config&~12)|4;
    self->config=config;self->orientation=4;
    func_0204fa60(self,0,4,config);++self->state;
}

// rom: 0x205fc3c func_0205fc3c
extern "C" void func_0205fc3c(FireActorPrefix* self)
{
    if (!self->phase) {
        func_0204fa60(self,0);++self->phase;self->sprite->control=0;return;
    }
    Obj_Commit(self);
    if (!(self->frame&128)) return;
    Obj_SetTile(self,self->currentTile);self->pulse=(Rand32()&0xf0)+1;
}

// rom: 0x205fca4 func_0205fca4
extern "C" void func_0205fca4(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115a00)[((unsigned char*)self)[21]](self); }

// rom: 0x205fcc0 func_0205fcc0
extern "C" void func_0205fcc0(FireActorPrefix* self)
{
    ++self->phase;
    self->timer=self->sprite->timer;self->direction=self->sprite->direction;self->sprite->control=2;
    func_0204fa60(self,4);
}

// rom: 0x205fcf8 func_0205fcf8
extern "C" void func_0205fcf8(FireActorPrefix* self)
{
    func_0204fd40(self);Obj_Commit(self);
    if (!--self->timer) self->sprite->request=1;
}
