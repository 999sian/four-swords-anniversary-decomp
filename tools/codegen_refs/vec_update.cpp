// rom: 0x0208ee74 Update   (virtual calls through [r4+0x2c], 12-byte struct on the stack, if/else)
struct Vec3 { int x, y, z; Vec3(); };
struct Src { virtual int Get(int); };
struct Other;
int Check(Other*, int);
class Foo {
public:
    virtual void A(); virtual void B(); virtual void Set(const Vec3* v);
    char pad[0x2c - 4]; Src* m_src; int pad2; Other* m_other;
    void Update(int key, const Vec3& a, const Vec3& b);
};
void Foo::Update(int key, const Vec3& a, const Vec3& b) {
    Vec3 v;
    if (!Check(m_other, m_src->Get(key))) v = a; else v = b;
    Set(&v);
}
