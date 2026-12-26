#pragma once
extern "C" void a5_alloc(...);
struct GlyphRGB {
    unsigned char r, g, b;
    GlyphRGB() {}
    GlyphRGB(int rr, int gg, int bb) : r(rr), g(gg), b(bb) {}
    GlyphRGB(unsigned short c) { set(c & 31, (c >> 5) & 31, (c >> 10) & 31); }
    GlyphRGB(const GlyphRGB& c) { set(c.r, c.g, c.b); }
    ~GlyphRGB() {}
    void set(int rr, int gg, int bb) { r = rr; g = gg; b = bb; }
    GlyphRGB scaled(int n, int d) const {
        unsigned char rr = ((unsigned long long(*)(int,int))a5_alloc)(r*n,d);
        unsigned char gg = ((unsigned long long(*)(int,int))a5_alloc)(g*n,d);
        unsigned char bb = ((unsigned long long(*)(int,int))a5_alloc)(b*n,d);
        return GlyphRGB(rr,gg,bb);
    }
    GlyphRGB mulDiv(int n, int d) const {
        unsigned char rr = r * n / d;
        unsigned char gg = g * n / d;
        unsigned char bb = b * n / d;
        return GlyphRGB(rr, gg, bb);
    }
    GlyphRGB scaledBy(int n, int d) const;
    GlyphRGB blendScaled(int n, int d) const;
    GlyphRGB add(GlyphRGB c) const {
        int rr=r+c.r, gg=g+c.g, bb=b+c.b;
        return GlyphRGB(rr < 31 ? rr : 31, gg < 31 ? gg : 31, bb < 31 ? bb : 31);
    }
    unsigned short packed() const { return r | (g << 5) | (b << 10); }
};

static inline GlyphRGB operator*(GlyphRGB c, int n) { return GlyphRGB(c.r*n,c.g*n,c.b*n); }
static inline GlyphRGB operator/(GlyphRGB c, int n) { return GlyphRGB(c.r/n,c.g/n,c.b/n); }
static inline GlyphRGB GlyphRGBScale(GlyphRGB c, int n, int d) { return c.scaled(n,d); }
static inline GlyphRGB GlyphRGBFromColor(unsigned short c) { return GlyphRGB(c); }
static inline GlyphRGB GlyphRGBMulDiv(GlyphRGB c, int n, int d) { return c.mulDiv(n, d); }
static inline unsigned short GlyphRGBBlend(GlyphRGB bg, int n, int d, const GlyphRGB& shade) { return GlyphRGBScale(bg, n, d).add(shade).packed(); }
inline GlyphRGB GlyphRGB::scaledBy(int n, int d) const { return GlyphRGBMulDiv(*this, n, d); }
inline GlyphRGB GlyphRGB::blendScaled(int n, int d) const { return GlyphRGBScale(*this, n, d); }
