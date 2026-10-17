#include "../region.h"

// Pool objects are constructed in storage growing backward from the end of the arena.
inline void* operator new(unsigned long, void* storage) { return storage; }
struct MessageTokenMethods { void (*destroy)(void*); };
struct MarkerToken {
    const MessageTokenMethods* methods;
    MarkerToken(const MessageTokenMethods* type) : methods(type) {}
};
struct ScalarToken {
    const MessageTokenMethods* methods;
    unsigned int value;
    ScalarToken(const MessageTokenMethods* type) : methods(type), value(0) {}
};

// The first three dispatch slots frame and consume text submitted by a cursor.
struct MessageBuilder {
    virtual void begin(int, const void*);
    virtual void end(int, const void*);
    virtual void consume(const void*);
    unsigned char pad04[0x10];
    char* data;
    unsigned int capacity, used;
    void** objects;
    int objectCount;
    void* current;
    unsigned int state2c, state30;
    int state34;
    unsigned char failed;
};

// Cursor descriptors carry the selected encoding, byte storage, and remaining length.
struct TextCursor { const void* encoding; const void* data; unsigned int bytes; };
struct MessageContext {
    virtual int value(int);
    virtual void text(int, TextCursor*);
};

extern "C" const void* _Z16getUtf16Encodingv();
extern "C" int _Z8isPluralii(int,int);
extern "C" unsigned int _ZN6Cursor5countEv(TextCursor*);
extern "C" void _ZN6CursorC2EPKt(TextCursor*,const unsigned short*);
extern "C" void _ZN6CursorC2Ev(TextCursor*);
extern "C" int buildFromText(MessageBuilder*,const void*);
extern "C" int copyText(MessageBuilder*,TextCursor*,const TextCursor*);
extern "C" int func_0208fd50(void*,unsigned int,const void*,int,int);
extern "C" void func_020a25f8(void*);
extern "C" void* memset(void*, int, unsigned int);
extern "C" void reset(MessageBuilder*);

struct CursorToken20 {
    const MessageTokenMethods* methods;
    TextCursor cursor;
    unsigned int count;
    CursorToken20(const MessageTokenMethods* type):methods(type) {
        _ZN6CursorC2Ev(&cursor);
        cursor.encoding=0;cursor.data=0;cursor.bytes=0;count=0;
    }
};
struct CursorToken16 {
    const MessageTokenMethods* methods;
    TextCursor cursor;
    CursorToken16(const MessageTokenMethods* type):methods(type) {
        _ZN6CursorC2Ev(&cursor);
        cursor.encoding=0;cursor.data=0;cursor.bytes=0;
    }
};


// rom: 0x0208e5c4 buildFromWstr
extern "C" int buildFromWstr(MessageBuilder* builder,const unsigned short* text)
{

    TextCursor cursor;
    _ZN6CursorC2EPKt(&cursor,text);
    return buildFromText(builder,&cursor);

}

// rom: 0x0208e5f0 buildFromText
extern "C" int buildFromText(MessageBuilder* builder,const void* text)
{

    reset(builder);
    int result=0;
    builder->state34=-1;builder->state30=0;builder->state2c=0;builder->current=0;
    builder->begin(0,text);
    builder->consume(text);
    builder->end(0,0);
    if(!builder->failed)result=1;
    return result;
}

// rom: 0x0208e670 func_0208e670
extern "C" void func_0208e670(MessageBuilder* builder,void* storage,unsigned int capacity)
{

    reset(builder);
    builder->data=(char*)storage;builder->capacity=capacity;builder->used=0;
    memset(storage,0,capacity);
    builder->objectCount=0;
    builder->objects=(void**)builder->data;
}

// rom: 0x0208e6b4 Cls_0211af74_vf00
extern "C" void Cls_0211af74_vf00(void* self, unsigned int value)
{ *(unsigned int*)((char*)self + 40) = value; }

// rom: 0x0208e6bc Cls_0211ad54__ct
extern "C" void Cls_0211ad54__ct(MessageBuilder* builder)
{

    if(builder->failed) goto fail;

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    int success;
    if(available<8) {success=0;} else {
        builder->used+=4;
        MarkerToken* token=new(end-4) MarkerToken((const MessageTokenMethods*)REGW(0x0211ad5c,0x0211ad3c,0x0211ae1c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success)goto done;
fail:
    builder->failed=1;
done:
    builder->current=0;

}

// rom: 0x0208e740 Cls_0211ad74__ct
extern "C" void Cls_0211ad74__ct(MessageBuilder* builder,const TextCursor* text)
{

    TextCursor cursor;
    _ZN6CursorC2Ev(&cursor);
    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    CursorToken20* token=0;
    int success;
    if(available<24) {success=0;} else {
        builder->used+=20;
        token=new(end-20) CursorToken20((const MessageTokenMethods*)REGW(0x0211ad7c,0x0211ad5c,0x0211ae3c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(!success) {func_020a25f8(builder->current);builder->failed=1;return;}
    if(!copyText(builder,&cursor,text)) {func_020a25f8(builder->current);builder->failed=1;return;}
    token->cursor=cursor;
    token->count=_ZN6Cursor5countEv(&token->cursor);

}

// rom: 0x0208e854 Cls_0211ae14__ct
extern "C" void Cls_0211ae14__ct(MessageBuilder* builder)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    int success;
    if(available<8) {success=0;} else {
        builder->used+=4;
        MarkerToken* token=new(end-4) MarkerToken((const MessageTokenMethods*)REGW(0x211ae1c,0x211adfc,0x211aedc));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success)return;
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208e8d4 Cls_0211ad94__ct
extern "C" void Cls_0211ad94__ct(MessageBuilder* builder,unsigned int value)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    ScalarToken* token=0;
    int success;
    if(available<12) {success=0;} else {
        builder->used+=8;
        token=new(end-8) ScalarToken((const MessageTokenMethods*)REGW(0x0211ad9c,0x0211ad7c,0x0211ae5c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success) {token->value=value;return;}
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208e960 Cls_0211adb4__ct
extern "C" void Cls_0211adb4__ct(MessageBuilder* builder,unsigned int value)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    ScalarToken* token=0;
    int success;
    if(available<12) {success=0;} else {
        builder->used+=8;
        token=new(end-8) ScalarToken((const MessageTokenMethods*)REGW(0x211adbc,0x211ad9c,0x211ae7c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success) {token->value=value;return;}
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208e9ec Cls_0211add4__ct
extern "C" void Cls_0211add4__ct(MessageBuilder* builder)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    int success;
    if(available<8) {success=0;} else {
        builder->used+=4;
        MarkerToken* token=new(end-4) MarkerToken((const MessageTokenMethods*)REGW(0x211addc,0x211adbc,0x211ae9c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success)return;
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208ea6c Cls_0211adf4__ct
extern "C" void Cls_0211adf4__ct(MessageBuilder* builder,unsigned int value)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    ScalarToken* token=0;
    int success;
    if(available<12) {success=0;} else {
        builder->used+=8;
        token=new(end-8) ScalarToken((const MessageTokenMethods*)REGW(0x211adfc,0x211addc,0x211aebc));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success) {token->value=value;return;}
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208eaf8 Cls_0211ad34__ct
extern "C" void Cls_0211ad34__ct(MessageBuilder* builder)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    int success;
    if(available<8) {success=0;} else {
        builder->used+=4;
        MarkerToken* token=new(end-4) MarkerToken((const MessageTokenMethods*)REGW(0x211ad3c,0x211ad1c,0x211adfc));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success)return;
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208eb78 Cls_0211ae34__ct
extern "C" void Cls_0211ae34__ct(MessageBuilder* builder,unsigned int value)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    ScalarToken* token=0;
    int success;
    if(available<12) {success=0;} else {
        builder->used+=8;
        token=new(end-8) ScalarToken((const MessageTokenMethods*)REGW(0x211ae3c,0x211ae1c,0x211aefc));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success) {token->value=value;return;}
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208ec04 Cls_0211ae54__ct
extern "C" void Cls_0211ae54__ct(MessageBuilder* builder,unsigned int value)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    ScalarToken* token=0;
    int success;
    if(available<12) {success=0;} else {
        builder->used+=8;
        token=new(end-8) ScalarToken((const MessageTokenMethods*)REGW(0x211ae5c,0x211ae3c,0x211af1c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success) {token->value=value;return;}
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208ec90 Cls_0211af74_vf11
extern "C" void Cls_0211af74_vf11(MessageBuilder* builder,int id)
{

    int value=((MessageContext*)builder->state2c)->value(id);
    const void* encoding=_Z16getUtf16Encodingv();
    unsigned char buffer[64];
    int bytes=func_0208fd50(buffer,sizeof(buffer),encoding,builder->state34,value);
    TextCursor cursor;
    _ZN6CursorC2Ev(&cursor);
    cursor.encoding=_Z16getUtf16Encodingv();
    cursor.data=buffer;
    cursor.bytes=bytes;
    builder->consume(&cursor);

}

// rom: 0x0208ed0c Cls_0211ae74__ct
extern "C" void Cls_0211ae74__ct(MessageBuilder* builder,unsigned int value)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    ScalarToken* token=0;
    int success;
    if(available<12) {success=0;} else {
        builder->used+=8;
        token=new(end-8) ScalarToken((const MessageTokenMethods*)REGW(0x211ae7c,0x211ae5c,0x211af3c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success) {token->value=value;return;}
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208ed98 Cls_0211ae94__ct
extern "C" void Cls_0211ae94__ct(MessageBuilder* builder,unsigned int value)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    ScalarToken* token=0;
    int success;
    if(available<12) {success=0;} else {
        builder->used+=8;
        token=new(end-8) ScalarToken((const MessageTokenMethods*)REGW(0x211ae9c,0x211ae7c,0x211af5c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success) {token->value=value;return;}
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208ee24 Cls_0211af74_vf14
extern "C" void Cls_0211af74_vf14(MessageBuilder* builder,int id)
{

    TextCursor cursor;
    _ZN6CursorC2Ev(&cursor);
    ((MessageContext*)builder->state2c)->text(id,&cursor);
    builder->consume(&cursor);

}

// rom: 0x0208ee74 Cls_0211af74_vf15
extern "C" void Cls_0211af74_vf15(MessageBuilder* builder,int id,const TextCursor* singular,const TextCursor* plural)
{

    TextCursor cursor;
    _ZN6CursorC2Ev(&cursor);
    int value=((MessageContext*)builder->state2c)->value(id);
    if(!_Z8isPluralii(builder->state34,value))cursor=*singular;else cursor=*plural;
    builder->consume(&cursor);

}

// rom: 0x0208ef00 Cls_0211aeb4__ct
extern "C" void Cls_0211aeb4__ct(MessageBuilder* builder)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    int success;
    if(available<8) {success=0;} else {
        builder->used+=4;
        MarkerToken* token=new(end-4) MarkerToken((const MessageTokenMethods*)REGW(0x211aebc,0x211ae9c,0x211af7c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success)return;
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208ef80 Cls_0211aed4__ct
extern "C" void Cls_0211aed4__ct(MessageBuilder* builder)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    int success;
    if(available<8) {success=0;} else {
        builder->used+=4;
        MarkerToken* token=new(end-4) MarkerToken((const MessageTokenMethods*)REGW(0x211aedc,0x211aebc,0x211af9c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success)return;
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208f000 Cls_0211aef4__ct
extern "C" void Cls_0211aef4__ct(MessageBuilder* builder,unsigned int value)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    ScalarToken* token=0;
    int success;
    if(available<12) {success=0;} else {
        builder->used+=8;
        token=new(end-8) ScalarToken((const MessageTokenMethods*)REGW(0x211aefc,0x211aedc,0x211afbc));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success) {token->value=value;return;}
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208f08c Cls_0211af14__ct
extern "C" void Cls_0211af14__ct(MessageBuilder* builder,unsigned int value)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    ScalarToken* token=0;
    int success;
    if(available<12) {success=0;} else {
        builder->used+=8;
        token=new(end-8) ScalarToken((const MessageTokenMethods*)REGW(0x211af1c,0x211aefc,0x211afdc));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success) {token->value=value;return;}
    func_020a25f8(builder->current);
    builder->failed=1;

}

// rom: 0x0208f118 Cls_0211af34__ct
extern "C" void Cls_0211af34__ct(MessageBuilder* builder,const TextCursor* text)
{

    TextCursor cursor;
    _ZN6CursorC2Ev(&cursor);
    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    CursorToken16* token=0;
    int success;
    if(available<20) {success=0;} else {
        builder->used+=16;
        token=new(end-16) CursorToken16((const MessageTokenMethods*)REGW(0x0211af3c,0x0211af1c,0x0211affc));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(!success) {func_020a25f8(builder->current);builder->failed=1;return;}
    if(!copyText(builder,&cursor,text)) {func_020a25f8(builder->current);builder->failed=1;return;}
    token->cursor=cursor;

}

// rom: 0x0208f21c Cls_0211af54__ct
extern "C" void Cls_0211af54__ct(MessageBuilder* builder)
{

    unsigned int remaining=builder->capacity-builder->used;
    unsigned int available=remaining-builder->objectCount*4;
    char* end=builder->data+remaining;
    int success;
    if(available<8) {success=0;} else {
        builder->used+=4;
        MarkerToken* token=new(end-4) MarkerToken((const MessageTokenMethods*)REGW(0x211af5c,0x211af3c,0x211b01c));
        builder->objects[builder->objectCount]=token;
        builder->objectCount++;
        success=1;
    }
    if(success)return;
    func_020a25f8(builder->current);
    builder->failed=1;

}

