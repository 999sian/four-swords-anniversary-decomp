; Maintained Thumb SVC stubs; ADS spells the supervisor-call instruction SWI.
; tools/gen_blob_unit.py places these position-independent bodies at the addresses
; in secure_layout.tsv and combines them with private non-executable gap data.
; The encrypted .blob transport is generated separately as DATA.
 AREA |.secure_stubs|, CODE, READONLY, ALIGN=1
 CODE16

; PAL 0x0200444a; USA 0x0200443c; JPN 0x02004726.
 EXPORT secure_svc_00
secure_svc_00
 SWI 0x00
 BX lr

; PAL 0x020046b8; USA 0x02004146; JPN 0x020042ea.
 EXPORT secure_svc_03
secure_svc_03
 SWI 0x03
 BX lr

; PAL 0x0200436e; USA 0x02004558; JPN 0x0200456c.
 EXPORT secure_svc_04
secure_svc_04
 SWI 0x04
 BX lr

; PAL 0x0200472c; USA 0x020046be; JPN 0x0200464a.
 EXPORT secure_svc_05
secure_svc_05
 SWI 0x05
 BX lr

; PAL 0x02004234; USA 0x02004640; JPN 0x0200419a.
 EXPORT secure_svc_06
secure_svc_06
 SWI 0x06
 BX lr

; PAL 0x02004150; USA 0x020040d8; JPN 0x02004490.
 EXPORT secure_svc_09
secure_svc_09
 SWI 0x09
 BX lr

; PAL 0x020045e8; USA 0x02004224; JPN 0x02004140.
 EXPORT secure_svc_0b
secure_svc_0b
 SWI 0x0b
 BX lr

; PAL 0x02004654; USA 0x020042a4; JPN 0x020046ba.
 EXPORT secure_svc_0c
secure_svc_0c
 SWI 0x0c
 BX lr

; PAL 0x02004522; USA 0x02004728; JPN 0x0200420c.
 EXPORT secure_svc_0d
secure_svc_0d
 SWI 0x0d
 BX lr

; PAL 0x0200457c; USA 0x020044aa; JPN 0x0200434c.
 EXPORT secure_svc_0e
secure_svc_0e
 SWI 0x0e
 BX lr

; PAL 0x020042b0; USA 0x020045c6; JPN 0x02004064.
 EXPORT secure_svc_0f
secure_svc_0f
 SWI 0x0f
 BX lr

; PAL 0x020043e2; USA 0x0200406e; JPN 0x020040e8.
 EXPORT secure_svc_10
secure_svc_10
 SWI 0x10
 BX lr

; PAL 0x020041c8; USA 0x02004798; JPN 0x02004500.
 EXPORT secure_svc_11
secure_svc_11
 SWI 0x11
 BX lr

; PAL 0x0200430c; USA 0x020043d4; JPN 0x020045d8.
 EXPORT secure_svc_12
secure_svc_12
 SWI 0x12
 BX lr

; PAL 0x02004080; USA 0x02004302; JPN 0x02004420.
 EXPORT secure_svc_13
secure_svc_13
 SWI 0x13
 BX lr

; PAL 0x02004100; USA 0x0200437a; JPN 0x0200428c.
 EXPORT secure_svc_14
secure_svc_14
 SWI 0x14
 BX lr

; PAL 0x0200478c; USA 0x020041a6; JPN 0x020043bc.
 EXPORT secure_svc_15
secure_svc_15
 SWI 0x15
 BX lr

 END
