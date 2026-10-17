# SdkCrtMsl notes: 0x02004800-0x0200e000 (crt0, MSL C/C++, CW runtime)

Output: `out/SdkCrtMsl.tsv` (168 lines: 108 high / 39 med / 21 low; every dsd function start in 0x02004800-0x0200e000 has a line). Inner entry points not separately listed: 0x0200d750 (`_ll_sdiv`, inside `_ll_mod` 0x200d740), 0x0200d90c (`_ull_mod`, inside `_ll_udiv` 0x200d900), 0x0200db5c (`_u32_div_not_0_f`, inside `_u32_div_f`).
Method: line-by-line comparison against pret/pokediamond `arm9/asm/MSL_*.s`, `RUNTIME_*.s` and `arm9/lib/NitroSDK/src/crt0.c` (sparse clone in /tmp/sdk/CrtMsl_ref/pd). Most MSL/RUNTIME functions are instruction-identical to those references; naming of the C++ exception runtime is descriptive (prefix `__cweh_`) because no reference source was available.

## 1. Module map (start, end-exclusive, module)
| start | end | module |
|---|---|---|
| 0x02004800 | 0x02004fb0 | NitroSDK/TwlSDK `crt0.c` (`_start`, INITi_CpuClear32, init_cp15, protection regions, do_autoload, INITi_ShelterStaticInitializer/CallStaticInitializers, MIi_UncompressBackward, `_start_AutoloadDoneCallback`, NitroStartUp, OSi_ReferSymbol, OS_IsRunOnTwl, MI_CpuCopyFast/FillFast helpers) |
| 0x02004fb0 | 0x02005084 | crt0 data: TWL autoload/ModuleParams block (0x2004fb0..0x2004fc7: list 0x2404784..0x2404794, autoload start 0x2400004, TWL NITROCODE 0xdec01463/0x6314c0de), then copy of ARM autoload code (0x2004fc8, 0x2004fe4 = `_start_ModuleParams`), i.e. data, not functions |
| 0x02005084 | 0x02005470 | GAME: `NitroMain` (main loop; only entry from `_start`) |
| 0x02005470 | 0x02005488 | thumb stubs: TWL-guarded call (0x2005470, target 0x2187338 outside arm9.bin) + `b .` halt loop 0x2005484 (target of _start veneer 0x2004a28) |
| 0x02005488 | 0x02005610 | MSL `MSL_ARM_abort_exit`: abort, exit, __exit |
| 0x02005610 | 0x0200563c | free / operator delete (OS_FreeToHeap(0,-1,p)) - custom allocator glue |
| 0x0200563c | 0x020056a0 | MSL `ansi_files`: __flush_all |
| 0x020056a0 | 0x020056ac | MSL stdlib: abs |
| 0x020056ac | 0x020056e8 | MSL `assert`: __msl_assertion_failed |
| 0x020056e8 | 0x02005798 | MSL `buffer_io`: __convert_from_newlines, __prep_buffer, __flush_buffer (no fread/__load_buffer linked) |
| 0x02005798 | 0x02005a38 | MSL `direct_io`: __fwrite |
| 0x02005a38 | 0x02005b1c | MSL `file_io`: fflush |
| 0x02005b1c | 0x02005c3c | MSL `math`: __msl_generic_count_bits64, __signbitd, __fpclassifyd |
| 0x02005c3c | 0x02005dc0 | MSL `mbstring`: mbtowc, __mbtowc_noconv, __wctomb_noconv, wctomb, mbstowcs, wcstombs |
| 0x02005dc0 | 0x02005f38 | MSL `mem` / `mem_funcs`: memcpy, memset, memchr, __memrchr, memcmp, __fill_mem (no memmove) |
| 0x02005f38 | 0x02008110 | MSL `printf` (narrow): parse_format, long2str, longlong2str, double2hex, round_decimal, float2str, __pformatter, __FileWrite, __StringWrite, printf, vsnprintf, sprintf |
| 0x02008110 | 0x0200813c | MSL secure-lib runtime constraint handler: `__msl_runtime_constraint_violation_s`, `ignore_handler_s` (hook var at 0x21277b0) |
| 0x0200813c | 0x02008264 | MSL `signal`: raise (signal_funcs @0x21277b4, mutex __cs+0xa8) |
| 0x02008264 | 0x020083d0 | MSL `string`: strlen, strcpy, strncpy, strchr (only these linked) |
| 0x020083d0 | 0x02008440 | MSL `wchar_io`: fwide |
| 0x02008440 | 0x02008478 | MSL `wmem`: wmemcpy, wmemchr |
| 0x02008478 | 0x0200a3ac | MSL `wprintf`: parse_format_wchar ... __wpformatter, __wStringWrite, swprintf, vswprintf (wchar_t = 16 bit) |
| 0x0200a3ac | 0x0200a41c | MSL `wstring`: wcslen, wcscpy, wcschr |
| 0x0200a41c | 0x0200ada4 | MSL `fp_ansi`: __must_round, __dorounddecup, __rounddec, __ull2dec, __timesdec, __str2dec, __two_exp, __num2dec_internal, __num2dec |
| 0x0200ada4 | 0x0200b10c | MSL `DPMath`: copysign, fabs, frexp, ldexp |
| 0x0200b10c | 0x0200b1c8 | CW runtime `RUNTIME_NITRO_eabi_init` + `RUNTIME_ARM_semihosted_console_io` (stubbed): _ExitProcess, sys_writec/write0/readc/exit, __read_console, __write_console, __close_console |
| 0x0200b1c8 | 0x0200c4a8 | CW C++ exception runtime (table varint reader, function-table binary search, action interpreter, catch matching, throw core) |
| 0x0200c4a8 | 0x0200c594 | CW C++ runtime: __end_catch, __call_static_initializers, __destroy_global_chain, dthandler/duhandler, terminate, __register_global_object |
| 0x0200c594 | 0x0200c748 | exception type-name matcher (0x200c594) ... |
| 0x0200c748 | 0x0200c8c4 | operator delete[] wrapper, array helpers __construct_array/__destroy_arr (+ EH catch stubs) |
| 0x0200c8c4 | 0x0200c93c | RTTI: std::type_info and __cxxabiv1::__class_type_info dtors (vtables 0x20dfaf0/0x20dfae0, typeinfo strings at 0x20dfac8/0x20dfaf8/0x20dfb18) |
| 0x0200c93c | 0x0200cafc | CW EH frame helpers (restore regs, parse frame header, jump to handler, __rethrow) |
| 0x0200cafc | 0x0200de08 | CW `RUNTIME_*` float/int helpers: _dadd, _dsub, _dmul, _dls, _deq, _dneq, _ffltu, _ll_mod/_ll_sdiv, _ll_udiv/_ull_mod, _s32_div_f, _u32_div_f/_u32_div_not_0_f, _ffixu, _ll_ufrom_d, _fp_init |
| 0x0200de08 | 0x0200dedc | thumb TWL-guard stubs (`if(!OS_IsRunOnTwl()) OS_Terminate(); forward to 0x21876f4..0x2187720`) |
| 0x0200dedc | 0x0200e000 | NOT mine / next module (RTC-related, based on 0x2fffdec RTC shared-area read and PXI tag 0x14 callback setup); named `low` only so that the range is complete |

## 2. Game code in range
- 0x02005084-0x02005470: `NitroMain` (calls into ntmv/game subsystems; reachable only through `_start` `ldr r1,=NitroMain`).
- Nothing else in 0x02004800-0x0200dedc is game code. The two thumb stubs 0x02005470 (bool wrapper around outside-of-file 0x2187338; only caller game code 0x020129a0) and the TWL thumb stubs 0x0200de08-0x0200dec0 forward into the autoload region (>0x02187000, beyond arm9.bin), so their targets are not decompilable from this ROM image.
- Unknown/undetermined (kept `low`): 0x02004a28/0x02005484 (halt-on-NTR veneer/loop), 0x0200c8c4-0x0200c920 (which class each dtor belongs to is inferred from vtables), C++ EH internals (names descriptive, behaviour understood), operator delete[] (0x200c748).

## 3. SDK/library version hints
- `_start_ModuleParams` @0x02004fe4: word[6] = 0x05057534 => SDK version id 5.5, relstep 30004 (0x7534) i.e. TwlSDK 5.5-era; words [7],[8] = 0xdec00621 / 0x2106c0de (NITRO code checkers). Second TWL params block @0x02004fb0 with 0xdec01463/0x6314c0de (TWL NITROCODE).
- TWL-limited (DSiWare) build: `_start` branches on OS_IsRunOnTwl (SCFG reg 0x04004000) and runs a second autoload list (TWL ex-blocks @0x2400004); when NOT on TWL it calls the veneer 0x2004a28 which loops forever (0x2005484). `0x02017fcc` (`mov r0,#1; bx lr`) is the limited-build OS_IsRunOnTwl stub used by the TWL guard wrappers.
- init_cp15 region setup uses two tables (NTR/TWL) - TwlSDK flavour, not plain NitroSDK crt0.c.
- MSL C is the newer "MSL C 2.x/3.x" with C99 bits: `__msl_runtime_constraint_violation_s` (Annex-K `_s` printf variants), `__fpclassifyd`, `__msl_generic_count_bits64`, wchar_t = 16-bit wprintf. C++ runtime is Itanium-style (`__cxxabiv1::__class_type_info`, `std::type_info`), mwccarm + mwldarm; exceptions are ENABLED (extab-like tables, __cweh_* interpreter) though `throw` only appears as rethrow (`__rethrow`).
- Semihost console stubs (sys_exit etc.) are compiled but neutered (bx lr).
- Static data anchors: `__files` 0x020df5dc (stride 0x4c; stdout 0x020df628), `__sinit__` list 0x020df56c, locale @0x020df74c, `__terminate_handler` 0x020dfaa0, `__unexpected_handler` 0x020dfaa4; RAM: exit globals 0x02127280 (+4 __stdio_exit, +8 atexit count, +0xc __aborting, atexit table 0x02127290), `__cs` mutex array 0x021273d8 (+0x48 printf 0x2127420, +0xa8 raise 0x2127480), `__cs_id` 0x02127390, `__cs_ref` 0x021273b4, constraint handler 0x021277b0, signal_funcs 0x021277b4, `__global_destructor_chain` 0x021277d0.

## 4. Proposed dsd-signature candidates (address + size)
1. `_u32_div_f` 0x0200db54 size 0x1e4 (also 0x200db5c `_u32_div_not_0_f`; unrolled divider, very distinctive)
2. `_s32_div_f` 0x0200d948 size 0x20c
3. `MIi_UncompressBackward` 0x02004e28 size 0xb4 (ldmdb header + flag-bit decode)
4. `_dadd` 0x0200cafc size 0x318 / `_dmul` 0x0200d1e0 size 0x364 (double-float helpers, contain constants 0x7ff00000 & umull pattern)
5. `__pformatter` 0x02007638 size 0x8b0 (or `raise` 0x0200813c size 0x128 with `__cs+0xa8`)
6. `_ll_udiv/_ull_mod` 0x0200d900 size 0x48 and `_ll_mod/_ll_sdiv` 0x0200d740 size 0x1c0

## 5. Top uncertainties
- Exact names inside the CW EH runtime (0x200b1c8-0x200c4a8, 0x200c594, 0x200c93c-0x200cafc): behaviour is clear (frame table interpreter), original symbol names unknown (`__cweh_*` are descriptive).
- 0x02005610/0x02005628/0x0200c748: `free` / `operator delete` / `operator delete[]` assignment (all three are thin OS_FreeToHeap wrappers; order inferred from callers 1/1/43).
- 0x02004a28/0x02005484/0x02005470 thumb stubs semantic in the TWL-limited crt0.
- 0x02004acc could be named differently in TwlSDK (protection-unit init); 0x02004d84/0x02004dd4 names (`INITi_ShelterStaticInitializer`/`INITi_CallStaticInitializers`) are recalled from TwlSDK crt0.c, shape-matched but not byte-compared.
- 0x200dedc-0x200e000 belong to the next module (RTC/PXI); only low-confidence placeholder names given.
