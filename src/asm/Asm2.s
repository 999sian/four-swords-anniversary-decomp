; Asm2: custom delta/list/collision/RNG routines; metadata-only generation.
; Exact regional extents and all code/data labels: tools/romasm_recipes.tsv.
; C attempts compiled with pinned flags in PAL/USA/JPN; every attempt differs.
; Evidence and ABI caveats: docs/semantic_asm2_attempts.tsv.
; Generated includes preserve shared pools and tails at their original positions.
; Best-effort C below documents logical behavior; it is not an ABI-equivalence claim.
; C model: Record is 0x90 bytes (next, prev, owner, count, head, padding, collected[32]);
; PlayerActorView is 0x94 bytes. FIELD(T,p,o) reads typed actor data at byte offset o.
; TouchKind_C implements the shared touch tail described below.
        AREA |.text|, CODE, READONLY, ALIGN=2
        EXPORT func_020840c4
        EXPORT A6_DeltaX
        EXPORT A6_DeltaAdd
        EXPORT A6_DeltaXY
        EXPORT func_02084110
        EXPORT List_Insert
        EXPORT SDK_020841b0
        EXPORT SDK_02084200
        EXPORT SDK_02084228
        EXPORT func_02084250
        EXPORT func_0208427c
        EXPORT List_InsertHead
        EXPORT func_02084374
        EXPORT func_02084460
        EXPORT Rand32
        EXPORT func_02084570
        EXPORT |.L_020845b0|
        EXPORT Rand_Spread
        EXPORT Rand_Log2
        EXPORT |.L_02084670|
        IMPORT |.L_02083ed8|
        IMPORT lbl_0208ae78
        IMPORT func_02083fcc
        IMPORT En_table
        IMPORT En_fxTable
        IMPORT g_entSlots
        IMPORT data_02118154
        IMPORT data_0212c4c8
        IMPORT data_0212c550
        IMPORT data_0212c56c
        IMPORT data_0212cdb0
        IMPORT data_0212cec4
        IMPORT data_0212e590
        IMPORT data_0212ee90
        IMPORT data_0213490c

; rom: 0x020840c4 func_020840c4 (thumb; code 4, extent 4 bytes)
; Best-effort C: void noop(void) {}
; Matching issue: Pinned Makefile flags; Ghidra read-only; my_diff DIFF in every candidate;
; PAL/USA/JPN direct ELF comparison mismatch. Preserves flags but mwcc emits a leaf return, not the
; ROM stack return; compiler constraint confirmed docs/CODegen.md section9.
        INCLUDE romasm/asm/Asm2/func_020840c4.inc

; rom: 0x020840c8 A6_DeltaX (thumb; code 28, extent 28 bytes)
; Best-effort C: u64 delta(const ActorPosition*a,const ActorPosition*b,const s8*d){u32
; x=a->x-b->x-d[0],y=a->y-b->y-d[1];return (u64)y<<32|x;}
; Matching issue: Pinned Makefile flags; Ghidra read-only; my_diff DIFF in every candidate;
; PAL/USA/JPN direct ELF comparison mismatch. Ghidra confirms a,b,d arrive in r4,r5,r7 and outputs in
; r0/r1; conventional C receives args in r0/r1/r2 and saves extra registers. Final arithmetic flags
; are part of caller contract.
        INCLUDE romasm/asm/Asm2/A6_DeltaX.inc

; rom: 0x020840e4 A6_DeltaAdd (thumb; code 28, extent 28 bytes)
; Best-effort C: u64 delta(const ActorPosition*a,const ActorPosition*b,const s8*d){u32
; x=a->x-b->x+d[0],y=a->y-b->y+d[1];return (u64)y<<32|x;}
; Matching issue: Pinned Makefile flags; Ghidra read-only; my_diff DIFF in every candidate;
; PAL/USA/JPN direct ELF comparison mismatch. Ghidra confirms a,b,d arrive in r4,r5,r6 and outputs in
; r0/r1; conventional C arg placement and final flags do not satisfy caller contract.
        INCLUDE romasm/asm/Asm2/A6_DeltaAdd.inc

; rom: 0x02084100 A6_DeltaXY (thumb; code 16, extent 16 bytes)
; Best-effort C: u64 delta(const ActorPosition*a,const ActorPosition*b){u32
; x=a->x-b->x,y=a->y-b->y;return (u64)y<<32|x;}
; Matching issue: Pinned Makefile flags; Ghidra read-only; my_diff DIFF in every candidate;
; PAL/USA/JPN direct ELF comparison mismatch. Ghidra confirms pointers arrive in r4/r5; conventional C
; parameter locations change contract and compiler spills callee-saved registers.
        INCLUDE romasm/asm/Asm2/A6_DeltaXY.inc

; rom: 0x02084110 func_02084110 (thumb; code 112, extent 112 bytes)
; Best-effort C: u32 PlayerMask_C(Actor* actor) { u32 result=0; PlayerActorView* p=En_fxTable;
; if(p->object && FIELD(u16,p->object,0x3a)==0 && ActorAccept(actor,p->object)) result+=1; ++p;
; if(p->object && FIELD(u16,p->object,0x3a)==0 && ActorAccept(actor,p->object)) result+=2; ++p;
; if(p->object && FIELD(u16,p->object,0x3a)==0 && ActorAccept(actor,p->object)) result+=4; ++p;
; if(p->object && FIELD(u16,p->object,0x3a)==0 && ActorAccept(actor,p->object)) result+=8; return
; result; }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. Ghidra and source agree on four independently
; unrolled player eligibility checks; C changes actor/result register allocation, emits additional
; copies and moves the shared pointer literal.
        INCLUDE romasm/asm/Asm2/func_02084110.inc

; rom: 0x02084180 List_Insert (thumb; code 48, extent 48 bytes)
; Best-effort C: void ListInsert_C(Actor* actor) { for(Record* n=data_0212e590;n<data_0212e590+16;++n)
; if(!n->owner) { Record* head=data_0213490c; Record* next=head->next; n->next=next; n->prev=head;
; head->next=n; next->prev=n; n->owner=actor; FIELD(u8,actor,0x5e)|=16; return; } }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. C spells first-free 16-entry 0x90-byte list
; insertion. Added initial bounds test and pointer allocation change code; MWCC leaf bx lr cannot
; reproduce bare LR stack-return frame.
        INCLUDE romasm/asm/Asm2/List_Insert.inc

; rom: 0x020841b0 SDK_020841b0 (thumb; code 78, extent 80 bytes)
; Best-effort C: void ListRemove_C(Actor* actor) { for(Record* n=data_0212e590;n<data_0212e590+16;++n)
; { if(n->owner!=actor || !(FIELD(u8,actor,0x5e)&16)) continue; n->owner=0; n->count=0; u8
; wasHead=n->isHead; n->isHead=0; Record* next=n->next; Record* prev=n->prev; next->prev=prev;
; prev->next=next; if(wasHead==1 && next->isHead!=1) data_0213490c=prev; FIELD(u8,actor,0x5e)&=0xef;
; return; } }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. C spells owner/registration-bit lookup,
; unlink/head repair and bit clear. Compiler saves r3/r4 at entry instead of the ROM conditional r4
; save; ROM uses bare LR stack-return on every exit.
        INCLUDE romasm/asm/Asm2/SDK_020841b0.inc

; rom: 0x02084200 SDK_02084200 (thumb; code 40, extent 40 bytes)
; Best-effort C: void SweepMarked_C(Actor* actor) { const u8* box=FIELD(const u8*,actor,0x48); u8*
; record=En_table+0x14; TouchMarked_C(actor,box,record,1,0x50);record+=0x94;
; TouchMarked_C(actor,box,record,2,0x50);record+=0x94;
; TouchMarked_C(actor,box,record,4,0x50);record+=0x94; TouchMarked_C(actor,box,record,8,0x50); }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. Four explicit sweep calls preserve logical
; player bits and layer offset. ROM passes bits in r6 and offset in r7, assumes callees preserve
; r0/r1/r2; native C passes explicit fifth argument on stack, spills and reloads caller values.
        INCLUDE romasm/asm/Asm2/SDK_02084200.inc

; rom: 0x02084228 SDK_02084228 (thumb; code 40, extent 40 bytes)
; Best-effort C: void SweepAny_C(Actor* actor) { const u8* box=FIELD(const u8*,actor,0x48); u8*
; record=data_0212cec4; TouchAny_C(actor,box,record,1,0x50);record+=0x94;
; TouchAny_C(actor,box,record,2,0x50);record+=0x94; TouchAny_C(actor,box,record,4,0x50);record+=0x94;
; TouchAny_C(actor,box,record,8,0x50); }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. Four explicit sweep calls preserve logical
; player bits and layer offset. Same nonstandard r6/r7 input and r0/r1/r2-preservation contract as
; marked sweep; native C spills and rebuilds call arguments.
        INCLUDE romasm/asm/Asm2/SDK_02084228.inc

; rom: 0x02084250 func_02084250 (thumb; code 14, extent 44 bytes)
; Best-effort C: void TouchMarked_C(Actor* actor,const u8* box,u8* record,u32 playerBit,u32
; layerOffset) { Actor* object=FIELD(Actor*,record,0x14); if(object && (FIELD(u16,record,0x22)&0x80))
; TouchKind_C(actor,box,record,object,playerBit,layerOffset); }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. ROM reads playerBit/layerOffset from caller
; r6/r7 and branches across the pool directly into func_0208427c shared tail, preserving r0/r1/r2 on
; return; C wrapper requires conventional arguments and a helper call.
        INCLUDE romasm/asm/Asm2/func_02084250.inc

; rom: 0x0208427c func_0208427c (thumb; code 164, extent 164 bytes)
; Best-effort C: void TouchAny_C(Actor* actor,const u8* box,u8* record,u32 playerBit,u32 layerOffset)
; { Actor* object=FIELD(Actor*,record,0x14); if(object)
; TouchKind_C(actor,box,record,object,playerBit,layerOffset); }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. Meaningful full shared-tail helper implements
; kind/state/AABB/height/layer/mark tests. ROM inputs include caller r6/r7 and returns with r0/r1/r2
; preserved; C wrapper plus helper use native ABI and cannot be installed as this entry.
        INCLUDE romasm/asm/Asm2/func_0208427c.inc

; rom: 0x02084320 List_InsertHead (thumb; code 56, extent 84 bytes)
; Best-effort C: void ListInsertHead_C(Actor* actor) { for(Record*
; n=data_0212e590;n<data_0212e590+16;++n) if(!n->owner) { Record* old=data_0213490c; data_0213490c=n;
; Record* next=old->next; n->next=next; n->prev=old; old->next=n; next->prev=n; n->isHead=1;
; n->owner=actor; FIELD(u8,actor,0x5e)|=16; return; } }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. C spells first-free record claim, head update,
; splice and flag changes. Initial bounds branch/register ordering differ; MWCC leaf return differs
; from two bare LR stack-return paths. Actual instruction body is 56 bytes followed by seven shared
; pool words.
        INCLUDE romasm/asm/Asm2/List_InsertHead.inc

; rom: 0x02084374 func_02084374 (arm; code 228, extent 236 bytes)
; Best-effort C: void PairRecords_C(void) { Record* start=data_0213490c; Record* n=start;
; if(!n)return; while(n) { u32 entryCount=n->count; if(entryCount) { Actor* a=n->owner; u8
; flags=FIELD(u8,a,0x3c); if(flags>>7) for(u32 i=0;i<entryCount;++i) { Actor* b=n->collected[i]; u8
; bf=FIELD(u8,b,0x3c); if(bf<0x80)continue; if(!((bf|flags)&0x40)) { if(FIELD(u8,b,0x43) &&
; FIELD(u8,a,8)==1)continue; if(FIELD(u8,a,0x3d) || FIELD(u8,b,0x3d))continue; }
; if(!PairAccept(a,b))continue; FIELD(u8,b,0x41)=FIELD(u8,a,0x40)|0x80; FIELD(Actor*,b,0x4c)=a;
; FIELD(u8,a,0x41)=FIELD(u8,b,0x40)|0x80; FIELD(Actor*,a,0x4c)=b; } } n=n->prev; if(n==start)break; }
; }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. C captures each record count once, walks
; null-terminated or sentinel lists and records cross-links. ROM saves custom r3-r11 frame, tests bit6
; via shift carry and calls func_02083fcc with actor inputs in r4/r5 through a manual LR/PC return
; address; conventional PairAccept(a,b) changes that input contract.
        INCLUDE romasm/asm/Asm2/func_02084374.inc

; rom: 0x02084460 func_02084460 (arm; code 244, extent 252 bytes)
; Best-effort C: u32 CollectRecords_C(Actor* actor) { u32 count=0; if(FIELD(u8,actor,0x3c)>=0x80) {
; u16 cls=FIELD(u16,actor,0x5c); u32 x=FIELD(u16,actor,0x32)+56, y=FIELD(u16,actor,0x36)+56; u16
; layer=FIELD(u16,actor,0x50); Record* start=data_0213490c;Record* n=start; while(n){ Actor*
; other=n->owner; if(other && FIELD(u8,other,0x3c)>=0x80 && (g_entSlots[FIELD(u8,other,0x3c)&15]&cls)
; && x-FIELD(u16,other,0x32)<113 && y-FIELD(u16,other,0x36)<113 && ((FIELD(u16,other,0x50)&layer)>>14)
; && other!=actor) { ++count; u8 index=n->count;
; if(index<32){n->count=index+1;n->collected[index]=actor;} } n=n->prev; if(n==start)break; } }
; if(FIELD(u8,actor,8)==3)FIELD(u8,actor,0x6b)=(u8)count; return count; }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. C implements flagged/class/layer/AABB
; filtering, capacity32 insertion and class3 count store. ROM preserves actor r0 and returns count in
; r2; candidate returns logical count in r0. Different prologue, live registers and pool slots.
        INCLUDE romasm/asm/Asm2/func_02084460.inc

; rom: 0x0208455c Rand32 (thumb; code 18, extent 20 bytes)
; Best-effort C: u32 random(void){u32 x=*state;x=x+(x<<1);x=(x>>13)|(x<<19);*state=x;return x;}
; Matching issue: Pinned Makefile flags; Ghidra read-only; my_diff DIFF in every candidate;
; PAL/USA/JPN direct ELF comparison mismatch. C uses two shifts and OR for fixed rotate; missing ROM
; stack-return frame and pool-slot placement differs. Ghidra void return is wrong: r0 holds the new
; state used by callers.
        INCLUDE romasm/asm/Asm2/Rand32.inc

; rom: 0x02084570 func_02084570 (thumb; code 64, extent 64 bytes)
; Best-effort C: u32 Divide_C(u32 numerator,u32 denominator) { if(!denominator) return ~0u; u32
; result=0,bit=1; while(!(denominator&0x80000000u)){denominator<<=1;bit<<=1;} do
; {if(numerator>=denominator){numerator-=denominator;result+=bit;}denominator>>=1;bit>>=1;}
; while(bit); return result; }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. C implements unsigned shift/subtract division,
; explicitly retaining ROM denominator-zero result ~0u without division UB. Code generation uses a
; standard leaf return, different normalization, branch layout and register allocation.
        INCLUDE romasm/asm/Asm2/func_02084570.inc

; rom: 0x020845b0 .L_020845b0 (thumb; code 78, extent 80 bytes)
; Best-effort C: void AppendRecord_C(u32 word0,u32 word1,u16 halfword) { u8*
; end=data_0212c4c8?En_table:data_0212cdb0; u8* p=data_0212c56c; if(p+11>=end) return; *p++=0; for(u32
; i=0;i<4;++i){*p++=(u8)word1;word1>>=8;} for(u32 i=0;i<4;++i){*p++=(u8)word0;word0>>=8;}
; *p++=(u8)halfword; *p++=(u8)(halfword>>8); data_0212c56c=p; }
; Matching issue: Pinned Makefile flags; read-only Ghidra; native C compiled successfully and direct
; ELF instruction comparison mismatches in PAL/USA/JPN. C implements strict end check and bytewise
; record format: zero, little-endian word1, word0, halfword. Native loop frame saves r4/r5 without ROM
; outer LR push, changes count register and spills/place literals differently.
        INCLUDE romasm/asm/Asm2/.L_020845b0.inc

; rom: 0x02084600 Rand_Spread (thumb; code 50, extent 52 bytes)
; Best-effort C: u32 popcount(u32
; x){x=(x&0x55555555u)+((x>>1)&0x55555555u);x=(x&0x33333333u)+((x>>2)&0x33333333u);x=(x&0x0f0f0f0fu)+((x>>4)&0x0f0f0f0fu);x=(x&0x00ff00ffu)+((x>>8)&0x00ff00ffu);return
; (x+(x<<16))>>16;}
; Matching issue: Pinned Makefile flags; Ghidra read-only; my_diff DIFF in every candidate;
; PAL/USA/JPN direct ELF comparison mismatch. Two actual source shapes tried; register-temporary
; spelling reduces size but still adds copies, changes register allocation, lacks stack-return frame
; and relocates four shared mask slots.
        INCLUDE romasm/asm/Asm2/Rand_Spread.inc

; rom: 0x02084634 Rand_Log2 (thumb; code 60, extent 60 bytes)
; Best-effort C: u32 trailing_ones(u32 x){u32
; n=255;x=~x;if(x){n=0;if(!(x&0xffff)){n=16;x>>=16;}if(!(x&255)){n+=8;x>>=8;}if(!(x&15)){n+=4;x>>=4;}if(!(x&3)){n+=2;x>>=2;}if(!(x&1))++n;}return
; n;}
; Matching issue: Pinned Makefile flags; Ghidra read-only; my_diff DIFF in every candidate;
; PAL/USA/JPN direct ELF comparison mismatch. Second C shape reaches equal total size but differs at
; entry, uses r1 for count instead of r2, tests low16 via shifts instead of shared pool constant, and
; uses leaf return; not a match.
        INCLUDE romasm/asm/Asm2/Rand_Log2.inc

; rom: 0x02084670 .L_02084670 (thumb; code 20, extent 64 bytes)
; Best-effort C: u32 bit(const u32*words,u32 index){return (words[index>>5]>>(index&31))&1;}
; Matching issue: Pinned Makefile flags; Ghidra read-only; my_diff DIFF in every candidate;
; PAL/USA/JPN direct ELF comparison mismatch. Both source shapes have equal total size but different
; register allocation and immediate mask versus rotate-pair mask; missing stack-return frame.
; Following44bytes are eleven pool words shared across preceding functions, not bit-probe
; instructions.
        INCLUDE romasm/asm/Asm2/.L_02084670.inc

; Shared logical touch tail (explicit C inputs replace caller r6/r7):
; extern "C" void TouchKind_C(Actor* actor,const u8* box,u8* record,Actor* object,u32 playerBit,u32 layerOffset) {
;     if(FIELD(u16,record,-12)!=0x1ac && (FIELD(u16,record,0x22)&0x1051)) return;
;     if(FIELD(u8,object,0x14)==3) return;
;     u32 dx=(u32)FIELD(u16,object,0x32)-FIELD(u16,actor,0x32)+box[6];
;     if(dx>=(u32)box[6]*2) return;
;     u32 dy=(u32)FIELD(u16,object,0x36)+3-FIELD(u16,actor,0x36)+box[7];
;     if(dy>=(u32)box[7]*2) return;
;     if(!(record[data_02118154]&16) && !(FIELD(u8,record,-0x14+2)&0x20) && FIELD(s16,object,0x3a)+5<0) return;
;     u16 own=FIELD(u16,actor,layerOffset),other=FIELD(u16,object,layerOffset);
;     if(!((own&other)>>14) || record[0]) return;
;     record[0]=1; FIELD(u32,actor,0x60)|=playerBit;
;     FIELD(u16,object,layerOffset)=(own&0xc000)|(other&0x3fff);
;     ActorTouched(object);
; }

        END
