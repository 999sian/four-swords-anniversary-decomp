struct FollowActorPrefix {
 unsigned char pad00[10],variant,aux,pad0c[8],state,pad15[7];
 struct {unsigned int mode:2;unsigned int:12;unsigned int middle:2;unsigned int tile:4;unsigned int:10;unsigned int high:2;} flags;
 unsigned char pad20[18];short pixelX;unsigned char pad34[2];short pixelY;unsigned char pad38[32];FollowActorPrefix* follow;
};
struct FollowSlotPrefix {FollowActorPrefix* actor;unsigned char pad04[0x90];};
struct FollowStagePrefix {unsigned char pad00[0x80];short pixelX,pixelY;};
extern "C" FollowSlotPrefix En_fxTable[];
extern "C" FollowStagePrefix g_0212c7c8;
extern "C" void Obj_SetTile(FollowActorPrefix*,unsigned char);
extern "C" void Obj_Commit(FollowActorPrefix*);
typedef char follow_int_width[(sizeof(int)==4)?1:-1];
typedef char follow_short_width[(sizeof(short)==2)?1:-1];
typedef char follow_byte_width[(sizeof(unsigned char)==1)?1:-1];
typedef char follow_pointer_width[(sizeof(void*)==4)?1:-1];
typedef char follow_signed_short[((short)0x8000==-32768)?1:-1];
typedef char follow_arithmetic_shift[((-32768>>4)==-2048)?1:-1];
typedef char follow_actor_minimum[(sizeof(FollowActorPrefix)==0x5c)?1:-1];
typedef char follow_slot_stride[(sizeof(FollowSlotPrefix)==0x94)?1:-1];
typedef char follow_stage_minimum[(sizeof(FollowStagePrefix)==0x84)?1:-1];
typedef char follow_flag_width[(sizeof(((FollowActorPrefix*)0)->flags)==4)?1:-1];
typedef char follow_FollowActorPrefix_variant[((unsigned int)&(((FollowActorPrefix*)0)->variant)==0xa)?1:-1];
typedef char follow_FollowActorPrefix_aux[((unsigned int)&(((FollowActorPrefix*)0)->aux)==0xb)?1:-1];
typedef char follow_FollowActorPrefix_state[((unsigned int)&(((FollowActorPrefix*)0)->state)==0x14)?1:-1];
typedef char follow_FollowActorPrefix_flags[((unsigned int)&(((FollowActorPrefix*)0)->flags)==0x1c)?1:-1];
typedef char follow_FollowActorPrefix_pixelX[((unsigned int)&(((FollowActorPrefix*)0)->pixelX)==0x32)?1:-1];
typedef char follow_FollowActorPrefix_pixelY[((unsigned int)&(((FollowActorPrefix*)0)->pixelY)==0x36)?1:-1];
typedef char follow_FollowActorPrefix_follow[((unsigned int)&(((FollowActorPrefix*)0)->follow)==0x58)?1:-1];
typedef char follow_FollowSlotPrefix_actor[((unsigned int)&(((FollowSlotPrefix*)0)->actor)==0x0)?1:-1];
typedef char follow_FollowStagePrefix_pixelX[((unsigned int)&(((FollowStagePrefix*)0)->pixelX)==0x80)?1:-1];
typedef char follow_FollowStagePrefix_pixelY[((unsigned int)&(((FollowStagePrefix*)0)->pixelY)==0x82)?1:-1];
extern "C" void* state_handlers_020da888[];
#include "region.h"
extern "C" void EntA_Follow(FollowActorPrefix*);
extern "C" void EntA_Stick(FollowActorPrefix*);
extern "C" void EntA_Stick2(FollowActorPrefix*);
extern "C" void EntA_Stick3(FollowActorPrefix*);
extern "C" void func_0206a0c8(void* self);





// rom: 0x2069e44 EntA_Follow
#define EXTERN_C_DECL extern "C"

extern "C" void EntA_Follow(FollowActorPrefix* self)
{
    if (!self->state) {
        ++self->state;self->flags.mode=2;self->flags.tile=0;self->flags.middle=1;self->flags.high=0;
        Obj_SetTile(self,self->variant);
    }
    self->pixelX=self->follow->pixelX;self->pixelY=self->follow->pixelY;
}

// rom: 0x2069ea0 EntA_Stick
extern "C" FollowActorPrefix* data_0212c54c;
extern "C" void EntA_Stick(FollowActorPrefix* self)
{
    if (!self->state) {
        ++self->state;self->flags.tile=self->flags.middle=self->flags.high=0;
        Obj_SetTile(self,self->variant);
    }
    self->flags.mode=0;
    if (data_0212c54c==0 || data_0212c54c->state==3) return;
    self->flags.mode=2;
    self->pixelX=((data_0212c54c->pixelX>>4)&63)+0x58;
    self->pixelY=((data_0212c54c->pixelY>>4)&63)+0x30;
}

// rom: 0x2069f5c EntA_Stick2
extern "C" void EntA_Stick2(FollowActorPrefix* self)
{
    if (!self->state) {
        ++self->state;self->flags.mode=2;self->flags.tile=self->aux+7;self->flags.middle=1;self->flags.high=0;
        Obj_SetTile(self,self->variant);
    }
    FollowActorPrefix* source=En_fxTable[self->aux].actor;
    self->pixelX=((source->pixelX>>4)&63)+0x58;
    self->pixelY=((source->pixelY>>4)&63)+0x30;
    Obj_Commit(self);
}

// rom: 0x2069ffc EntA_Stick3
extern "C" void EntA_Stick3(FollowActorPrefix* self)
{
    if (!self->state) {
        ++self->state;self->flags.tile=0;self->flags.middle=1;self->flags.high=0;
        self->pixelX=((g_0212c7c8.pixelX>>4)&63)+0x58;
        self->pixelY=((g_0212c7c8.pixelY>>4)&63)+0x30;
        Obj_SetTile(self,self->variant);
    }
    if (g_0212c7c8.pixelX==0) self->flags.mode=0;
    else {
        self->flags.mode=2;
        self->pixelX=((g_0212c7c8.pixelX>>4)&63)+0x58;
        self->pixelY=((g_0212c7c8.pixelY>>4)&63)+0x30;
    }
    Obj_Commit(self);
}

// rom: 0x206a0c8 func_0206a0c8
extern "C" void func_0206a0c8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020da888)[((unsigned char*)self)[20]](self); }
