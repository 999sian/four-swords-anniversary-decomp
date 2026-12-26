#pragma once
struct A5ItemOam {
    u32 attr;
    u16 tile, pad;
    inline void set(s32 x, s32 y, u32 t, u32 a, u32 f) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t | 0x7400;
    }
    inline void setXFirst(s32 x, s32 y, u32 t, u32 a, u32 f) {
        u32 xs = ((u32)x << 23) >> 7;
        attr = f | (a | (y & 0xff) | xs);
        tile = t;
    }
    inline void setXYAFT(s32 x, s32 y, u32 a, u32 f, u32 t) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    inline void setRev(u32 f, u32 a, u32 t, s32 y, s32 x) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    inline void setYX(s32 y, s32 x, u32 t, u32 a, u32 f) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    inline void setTXY(u32 t, s32 x, s32 y, u32 a, u32 f) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    inline void setYTXAF(s32 y, u32 t, s32 x, u32 a, u32 f) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t | 0x7400;
    }
    // like setYTXAF, but the caller passes the tile with its 0x7400 bits already set
    inline void setYTXAFPre(s32 y, u32 t, s32 x, u32 a, u32 f) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    inline void setFAXTY(u32 f, u32 a, s32 x, u32 t, s32 y) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t | 0x7400;
    }
    // like setFAXTY, but the caller passes the tile with its 0x7400 bits already set
    inline void setFAXTYPre(u32 f, u32 a, s32 x, u32 t, s32 y) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    // like set, but only the attr word: hands back the tile halfword for the caller to store
    inline u32 setAttr(s32 x, s32 y, u32 t, u32 a, u32 f) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        return t | 0x7400;
    }
    // setYXFA with the arguments in other orders
    inline void setYTAFX(s32 y, u32 t, u32 a, u32 f, s32 x) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    inline void setYFAXT(s32 y, u32 f, u32 a, s32 x, u32 t) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    inline void setYAFXT(s32 y, u32 a, u32 f, s32 x, u32 t) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    inline void setYFATX(s32 y, u32 f, u32 a, u32 t, s32 x) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    inline void setYTFAX(s32 y, u32 t, u32 f, u32 a, s32 x) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    // y, x, flags, attr, then the finished tile halfword
    inline void setYXFA(s32 y, s32 x, u32 f, u32 a, u32 t) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        tile = t;
    }
    // setYXFA's attr word only; the caller stores the tile
    inline void setAttrYXFA(s32 y, s32 x, u32 f, u32 a) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
    }
    // tile first; stores the attr word and hands back the tile halfword
    inline u32 setAttrTYXFA(u32 t, s32 y, s32 x, u32 f, u32 a) {
        attr = f | (a | (u8)y | (((u32)x & 0x1ff) << 16));
        return t | 0x7400;
    }
    // like set, but reads the next piece's y before the stores and hands it back
    inline s32 setReadNext(s32 x, s32 y, u32 t, u32 a, u32 f, const s32* nextY) {
        u32 word = a | (u8)y | (((u32)x & 0x1ff) << 16);
        s32 next = *nextY;
        attr = f | word;
        tile = t | 0x7400;
        return next;
    }
    inline void setPiece(const struct A5ItemPiece* p, s32 x, s32 y, u32 f);
    inline void setPieceT(const struct A5ItemPiece* p, s32 x, s32 y, u32 f);
};
struct A5ItemPiece { s32 x, y; u32 tile, attr, flags; };
struct A5ItemDesc { A5ItemPiece piece[5]; };
struct A5ItemOffset { s32 x, y; };
inline void A5ItemOam::setPiece(const A5ItemPiece* p, s32 x, s32 y, u32 f) {
    attr = f | (p->attr | (u8)(y + p->y) | (((u32)(x + p->x) & 0x1ff) << 16));
    tile = p->tile | 0x7400;
}
inline void A5ItemOam::setPieceT(const A5ItemPiece* p, s32 x, s32 y, u32 f) {
    u32 t = p->tile | 0x7400;
    attr = f | (p->attr | (u8)(y + p->y) | (((u32)(x + p->x) & 0x1ff) << 16));
    tile = t;
}
// Draws piece p at (x, y), the y coordinate worked out first.
inline void A5ItemOam_setPieceY(A5ItemOam* o, const A5ItemPiece* p, s32 x, s32 y) {
    s32 py = y + p->y;
    u32 t = p->tile | 0x7400;
    o->attr = p->flags | (p->attr | (u8)py | (((u32)(x + p->x) & 0x1ff) << 16));
    o->tile = t;
}
// Draws piece p at (x, y): y and the tile first, x last.
inline void A5ItemOam_setPieceYTAFX(A5ItemOam* o, const A5ItemPiece* p, s32 x, s32 y) {
    s32 py = y + p->y;
    u32 t = p->tile | 0x7400;
    o->setYTAFX(py, t, p->attr, p->flags, x + p->x);
}
struct A5ItemTick { u8 pad00[0x11]; u8 f11; u8 pad12[2]; u8 f14; };
// The item descriptor tables as the const data they are (same symbols as a5_020de04c / a5_020ddcb8).
namespace a5item {
extern "C" const A5ItemDesc a5_020de04c[];
extern "C" const A5ItemOffset a5_020ddcb8[];
}
