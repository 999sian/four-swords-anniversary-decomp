/* Eighteen distinct token constructors in C6B_MsgBuilder select these
 * six-slot Value method tables. Each address point is eight bytes past its
 * ABI header. The pinned compiler independently proves header ordering:
 * signed offset-to-top first, RTTI pointer second. Both are zero here.
 * Existing method/head labels require retained link aliases on installation.
 * The array groups eighteen separately selected tables; no runtime table
 * index or guessed next-label count is assumed. */
struct MessageToken;
struct TextCursor;
struct MessageVisitor;
typedef void (*TokenCleanup)(struct MessageToken*);
typedef void* (*TokenRelease)(struct MessageToken*);
typedef int (*TokenVisitCount)(const struct MessageToken*);
typedef int (*TokenMarkerFlag)(const struct MessageToken*);
typedef int (*TokenCopyCursor)(const struct MessageToken*, struct TextCursor*);
typedef int (*TokenVisit)(struct MessageToken*, struct MessageVisitor*, int);
typedef struct MessageTokenMethodTable {
    int offsetToTop;
    const void* runtimeTypeInfo;
    TokenCleanup cleanup;
    TokenRelease release;
    TokenVisitCount visitCount;
    TokenMarkerFlag visitor1Or17Marker;
    TokenCopyCursor copyCursor;
    TokenVisit visit;
} MessageTokenMethodTable;
typedef char MessageTokenMethodTable_size_check[(sizeof(MessageTokenMethodTable)==32)?1:-1];
/* Stub definitions omit unused parameters. Casts describe their common
 * virtual call slots while retaining each original external linker name. */
extern void Cls_0211ad74_vf04(void);
extern void Cls_0211ad74_vf05(void);
extern void _ZN12Cls_0211ad344vf00Ev(void);
extern void _ZN12Cls_0211ad344vf01Ev(void);
extern void _ZN12Cls_0211ad344vf02Ev(void);
extern void _ZN12Cls_0211ad344vf03Ev(void);
extern void _ZN12Cls_0211ad344vf04EP6Cursor(void);
extern void _ZN12Cls_0211ad344vf05EP7Visitori(void);
extern void _ZN12Cls_0211ad544vf00Ev(void);
extern void _ZN12Cls_0211ad544vf01Ev(void);
extern void _ZN12Cls_0211ad544vf02Ev(void);
extern void _ZN12Cls_0211ad544vf03Ev(void);
extern void _ZN12Cls_0211ad544vf04EP6Cursor(void);
extern void _ZN12Cls_0211ad544vf05EP7Visitori(void);
extern void _ZN12Cls_0211ad744vf00Ev(void);
extern void _ZN12Cls_0211ad744vf01Ev(void);
extern void _ZN12Cls_0211ad744vf02Ev(void);
extern void _ZN12Cls_0211ad744vf03Ev(void);
extern void _ZN12Cls_0211ad944vf00Ev(void);
extern void _ZN12Cls_0211ad944vf01Ev(void);
extern void _ZN12Cls_0211ad944vf02Ev(void);
extern void _ZN12Cls_0211ad944vf03Ev(void);
extern void _ZN12Cls_0211ad944vf04EP6Cursor(void);
extern void _ZN12Cls_0211ad944vf05EP7Visitori(void);
extern void _ZN12Cls_0211adb44vf00Ev(void);
extern void _ZN12Cls_0211adb44vf01Ev(void);
extern void _ZN12Cls_0211adb44vf02Ev(void);
extern void _ZN12Cls_0211adb44vf03Ev(void);
extern void _ZN12Cls_0211adb44vf04EP6Cursor(void);
extern void _ZN12Cls_0211adb44vf05EP7Visitori(void);
extern void _ZN12Cls_0211add44vf00Ev(void);
extern void _ZN12Cls_0211add44vf01Ev(void);
extern void _ZN12Cls_0211add44vf02Ev(void);
extern void _ZN12Cls_0211add44vf03Ev(void);
extern void _ZN12Cls_0211add44vf04EP6Cursor(void);
extern void _ZN12Cls_0211add44vf05EP7Visitori(void);
extern void _ZN12Cls_0211adf44vf00Ev(void);
extern void _ZN12Cls_0211adf44vf01Ev(void);
extern void _ZN12Cls_0211adf44vf02Ev(void);
extern void _ZN12Cls_0211adf44vf03Ev(void);
extern void _ZN12Cls_0211adf44vf04EP6Cursor(void);
extern void _ZN12Cls_0211adf44vf05EP7Visitori(void);
extern void _ZN12Cls_0211ae144vf00Ev(void);
extern void _ZN12Cls_0211ae144vf01Ev(void);
extern void _ZN12Cls_0211ae144vf02Ev(void);
extern void _ZN12Cls_0211ae144vf03Ev(void);
extern void _ZN12Cls_0211ae144vf04EP6Cursor(void);
extern void _ZN12Cls_0211ae144vf05EP7Visitori(void);
extern void _ZN12Cls_0211ae344vf00Ev(void);
extern void _ZN12Cls_0211ae344vf01Ev(void);
extern void _ZN12Cls_0211ae344vf02Ev(void);
extern void _ZN12Cls_0211ae344vf03Ev(void);
extern void _ZN12Cls_0211ae344vf04EP6Cursor(void);
extern void _ZN12Cls_0211ae344vf05EP7Visitori(void);
extern void _ZN12Cls_0211ae544vf00Ev(void);
extern void _ZN12Cls_0211ae544vf01Ev(void);
extern void _ZN12Cls_0211ae544vf02Ev(void);
extern void _ZN12Cls_0211ae544vf03Ev(void);
extern void _ZN12Cls_0211ae544vf04EP6Cursor(void);
extern void _ZN12Cls_0211ae544vf05EP7Visitori(void);
extern void _ZN12Cls_0211ae744vf00Ev(void);
extern void _ZN12Cls_0211ae744vf01Ev(void);
extern void _ZN12Cls_0211ae744vf02Ev(void);
extern void _ZN12Cls_0211ae744vf03Ev(void);
extern void _ZN12Cls_0211ae744vf04EP6Cursor(void);
extern void _ZN12Cls_0211ae744vf05EP7Visitori(void);
extern void _ZN12Cls_0211ae944vf00Ev(void);
extern void _ZN12Cls_0211ae944vf01Ev(void);
extern void _ZN12Cls_0211ae944vf02Ev(void);
extern void _ZN12Cls_0211ae944vf03Ev(void);
extern void _ZN12Cls_0211ae944vf04EP6Cursor(void);
extern void _ZN12Cls_0211ae944vf05EP7Visitori(void);
extern void _ZN12Cls_0211aeb44vf00Ev(void);
extern void _ZN12Cls_0211aeb44vf01Ev(void);
extern void _ZN12Cls_0211aeb44vf02Ev(void);
extern void _ZN12Cls_0211aeb44vf03Ev(void);
extern void _ZN12Cls_0211aeb44vf04EP6Cursor(void);
extern void _ZN12Cls_0211aeb44vf05EP7Visitori(void);
extern void _ZN12Cls_0211aed44vf00Ev(void);
extern void _ZN12Cls_0211aed44vf01Ev(void);
extern void _ZN12Cls_0211aed44vf02Ev(void);
extern void _ZN12Cls_0211aed44vf03Ev(void);
extern void _ZN12Cls_0211aed44vf04EP6Cursor(void);
extern void _ZN12Cls_0211aed44vf05EP7Visitori(void);
extern void _ZN12Cls_0211aef44vf00Ev(void);
extern void _ZN12Cls_0211aef44vf01Ev(void);
extern void _ZN12Cls_0211aef44vf02Ev(void);
extern void _ZN12Cls_0211aef44vf03Ev(void);
extern void _ZN12Cls_0211aef44vf04EP6Cursor(void);
extern void _ZN12Cls_0211aef44vf05EP7Visitori(void);
extern void _ZN12Cls_0211af144vf00Ev(void);
extern void _ZN12Cls_0211af144vf01Ev(void);
extern void _ZN12Cls_0211af144vf02Ev(void);
extern void _ZN12Cls_0211af144vf03Ev(void);
extern void _ZN12Cls_0211af144vf04EP6Cursor(void);
extern void _ZN12Cls_0211af144vf05EP7Visitori(void);
extern void _ZN12Cls_0211af344vf00Ev(void);
extern void _ZN12Cls_0211af344vf01Ev(void);
extern void _ZN12Cls_0211af344vf02Ev(void);
extern void _ZN12Cls_0211af344vf03Ev(void);
extern void _ZN12Cls_0211af344vf04EP6Cursor(void);
extern void _ZN12Cls_0211af344vf05EP7Visitori(void);
extern void _ZN12Cls_0211af544vf00Ev(void);
extern void _ZN12Cls_0211af544vf01Ev(void);
extern void _ZN12Cls_0211af544vf02Ev(void);
extern void _ZN12Cls_0211af544vf03Ev(void);
extern void _ZN12Cls_0211af544vf04EP6Cursor(void);
extern void _ZN12Cls_0211af544vf05EP7Visitori(void);

#define gMessageTokenMethodTables Cls_0211ad34__vtable
MessageTokenMethodTable gMessageTokenMethodTables[18] = {
    /* Cls_0211ad34__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211aeb44vf00Ev, (TokenRelease)_ZN12Cls_0211aeb44vf01Ev, (TokenVisitCount)_ZN12Cls_0211af544vf03Ev, (TokenMarkerFlag)_ZN12Cls_0211af544vf04EP6Cursor, (TokenCopyCursor)_ZN12Cls_0211aeb44vf02Ev, (TokenVisit)_ZN12Cls_0211ad344vf05EP7Visitori },
    /* Cls_0211ad54__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211af344vf00Ev, (TokenRelease)_ZN12Cls_0211af344vf01Ev, (TokenVisitCount)_ZN12Cls_0211af344vf02Ev, (TokenMarkerFlag)_ZN12Cls_0211ae144vf03Ev, (TokenCopyCursor)_ZN12Cls_0211af344vf03Ev, (TokenVisit)_ZN12Cls_0211ad544vf05EP7Visitori },
    /* Cls_0211ad74__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211ad744vf00Ev, (TokenRelease)_ZN12Cls_0211ad744vf01Ev, (TokenVisitCount)_ZN12Cls_0211ad744vf02Ev, (TokenMarkerFlag)_ZN12Cls_0211ad744vf03Ev, (TokenCopyCursor)Cls_0211ad74_vf04, (TokenVisit)Cls_0211ad74_vf05 },
    /* Cls_0211ad94__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211aed44vf00Ev, (TokenRelease)_ZN12Cls_0211aed44vf01Ev, (TokenVisitCount)_ZN12Cls_0211ae344vf03Ev, (TokenMarkerFlag)_ZN12Cls_0211ae344vf04EP6Cursor, (TokenCopyCursor)_ZN12Cls_0211aed44vf02Ev, (TokenVisit)_ZN12Cls_0211ad944vf05EP7Visitori },
    /* Cls_0211adb4__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211ad344vf00Ev, (TokenRelease)_ZN12Cls_0211ad344vf01Ev, (TokenVisitCount)_ZN12Cls_0211aed44vf03Ev, (TokenMarkerFlag)_ZN12Cls_0211aed44vf04EP6Cursor, (TokenCopyCursor)_ZN12Cls_0211ad344vf02Ev, (TokenVisit)_ZN12Cls_0211adb44vf05EP7Visitori },
    /* Cls_0211add4__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211adf44vf00Ev, (TokenRelease)_ZN12Cls_0211adf44vf01Ev, (TokenVisitCount)_ZN12Cls_0211ad344vf03Ev, (TokenMarkerFlag)_ZN12Cls_0211ad344vf04EP6Cursor, (TokenCopyCursor)_ZN12Cls_0211adf44vf02Ev, (TokenVisit)_ZN12Cls_0211add44vf05EP7Visitori },
    /* Cls_0211adf4__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211af544vf00Ev, (TokenRelease)_ZN12Cls_0211af544vf01Ev, (TokenVisitCount)_ZN12Cls_0211adf44vf03Ev, (TokenMarkerFlag)_ZN12Cls_0211adf44vf04EP6Cursor, (TokenCopyCursor)_ZN12Cls_0211af544vf02Ev, (TokenVisit)_ZN12Cls_0211adf44vf05EP7Visitori },
    /* Cls_0211ae14__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211ae344vf00Ev, (TokenRelease)_ZN12Cls_0211ae344vf01Ev, (TokenVisitCount)_ZN12Cls_0211af344vf04EP6Cursor, (TokenMarkerFlag)_ZN12Cls_0211ae744vf02Ev, (TokenCopyCursor)_ZN12Cls_0211ae344vf02Ev, (TokenVisit)_ZN12Cls_0211ae144vf05EP7Visitori },
    /* Cls_0211ae34__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211ad944vf00Ev, (TokenRelease)_ZN12Cls_0211ad944vf01Ev, (TokenVisitCount)_ZN12Cls_0211aeb44vf03Ev, (TokenMarkerFlag)_ZN12Cls_0211aeb44vf04EP6Cursor, (TokenCopyCursor)_ZN12Cls_0211ad944vf02Ev, (TokenVisit)_ZN12Cls_0211ae344vf05EP7Visitori },
    /* Cls_0211ae54__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211add44vf00Ev, (TokenRelease)_ZN12Cls_0211add44vf01Ev, (TokenVisitCount)_ZN12Cls_0211ad544vf03Ev, (TokenMarkerFlag)_ZN12Cls_0211ad944vf03Ev, (TokenCopyCursor)_ZN12Cls_0211ad944vf04EP6Cursor, (TokenVisit)_ZN12Cls_0211ae544vf05EP7Visitori },
    /* Cls_0211ae74__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211af144vf00Ev, (TokenRelease)_ZN12Cls_0211af144vf01Ev, (TokenVisitCount)_ZN12Cls_0211ae544vf02Ev, (TokenMarkerFlag)_ZN12Cls_0211add44vf02Ev, (TokenCopyCursor)_ZN12Cls_0211add44vf03Ev, (TokenVisit)_ZN12Cls_0211ae744vf05EP7Visitori },
    /* Cls_0211ae94__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211adb44vf00Ev, (TokenRelease)_ZN12Cls_0211adb44vf01Ev, (TokenVisitCount)_ZN12Cls_0211add44vf04EP6Cursor, (TokenMarkerFlag)_ZN12Cls_0211af144vf02Ev, (TokenCopyCursor)_ZN12Cls_0211af144vf03Ev, (TokenVisit)_ZN12Cls_0211ae944vf05EP7Visitori },
    /* Cls_0211aeb4__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211ae944vf00Ev, (TokenRelease)_ZN12Cls_0211ae944vf01Ev, (TokenVisitCount)_ZN12Cls_0211af144vf04EP6Cursor, (TokenMarkerFlag)_ZN12Cls_0211adb44vf02Ev, (TokenCopyCursor)_ZN12Cls_0211adb44vf03Ev, (TokenVisit)_ZN12Cls_0211aeb44vf05EP7Visitori },
    /* Cls_0211aed4__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211ae144vf00Ev, (TokenRelease)_ZN12Cls_0211ae144vf01Ev, (TokenVisitCount)_ZN12Cls_0211adb44vf04EP6Cursor, (TokenMarkerFlag)_ZN12Cls_0211ae944vf02Ev, (TokenCopyCursor)_ZN12Cls_0211ae944vf03Ev, (TokenVisit)_ZN12Cls_0211aed44vf05EP7Visitori },
    /* Cls_0211aef4__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211ae744vf00Ev, (TokenRelease)_ZN12Cls_0211ae744vf01Ev, (TokenVisitCount)_ZN12Cls_0211ae944vf04EP6Cursor, (TokenMarkerFlag)_ZN12Cls_0211ae144vf02Ev, (TokenCopyCursor)_ZN12Cls_0211ae144vf04EP6Cursor, (TokenVisit)_ZN12Cls_0211aef44vf05EP7Visitori },
    /* Cls_0211af14__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211ad544vf00Ev, (TokenRelease)_ZN12Cls_0211ad544vf01Ev, (TokenVisitCount)_ZN12Cls_0211ae744vf03Ev, (TokenMarkerFlag)_ZN12Cls_0211ae744vf04EP6Cursor, (TokenCopyCursor)_ZN12Cls_0211ad544vf02Ev, (TokenVisit)_ZN12Cls_0211af144vf05EP7Visitori },
    /* Cls_0211af34__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211aef44vf00Ev, (TokenRelease)_ZN12Cls_0211aef44vf01Ev, (TokenVisitCount)_ZN12Cls_0211ad544vf04EP6Cursor, (TokenMarkerFlag)_ZN12Cls_0211aef44vf02Ev, (TokenCopyCursor)_ZN12Cls_0211aef44vf03Ev, (TokenVisit)_ZN12Cls_0211af344vf05EP7Visitori },
    /* Cls_0211af54__ct selects this table's method address point. */
    { 0, 0, (TokenCleanup)_ZN12Cls_0211ae544vf00Ev, (TokenRelease)_ZN12Cls_0211ae544vf01Ev, (TokenVisitCount)_ZN12Cls_0211aef44vf04EP6Cursor, (TokenMarkerFlag)_ZN12Cls_0211ae544vf03Ev, (TokenCopyCursor)_ZN12Cls_0211ae544vf04EP6Cursor, (TokenVisit)_ZN12Cls_0211af544vf05EP7Visitori },
};
