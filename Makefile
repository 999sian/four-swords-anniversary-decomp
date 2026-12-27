# Four Swords Anniversary Edition - ARM9 decomp build (dsd delink + CodeWarrior)
#
#   make delink    dsd delink + lcf: build/delinks/**/*.o, build/arm9.lcf, build/objects.txt
#   make verify    relink the PURE delinked objects; must be byte-identical to the ROM
#   make objs      compile every src/**/<tu>.c|cpp|s that names a delinks.txt unit -> build/<tu>.o
#   make link-src  relink with the compiled objects swapped in for their delinked twins
#                  (SWAP=<unit>... restricts it to those TUs)
#   make objdiff   regenerate objdiff.json (one unit per carved TU that has a source)
#   make report    objdiff report -> build/report.json + per-unit / total percentages
#   make clean     remove what this Makefile produced (keeps build/build/arm9.bin)
#
# wibo cannot handle spaced compiler input paths. `wire` creates per-checkout,
# space-free aliases under the platform temporary directory; recipes use a
# process-wide Python lock at build/.make.lock instead of external `flock`.
# Details: docs/WORKFLOW.md, docs/TOOLCHAIN.md.

SHELL := /bin/bash
.DELETE_ON_ERROR:
.DEFAULT_GOAL := all
.NOTPARALLEL:
.PHONY: all delink verify objs link-src objdiff report clean wire delink-arm9i verify-arm9i claims sync-ghidra arm9i-source setup doctor ci-check

PROJ := $(CURDIR)
PYTHON ?= python3
ifneq ($(wildcard build/venv/bin),)
export PATH := $(PROJ)/build/venv/bin:$(PATH)
endif
PYTHON_AVAILABLE := $(shell command -v $(PYTHON) 2>/dev/null)
ifneq ($(PYTHON_AVAILABLE),)
TEMP_ROOT := $(shell $(PYTHON) tools/build_paths.py temp-root "$(PROJ)")
SHELL := $(TEMP_ROOT)/shell
LINK := $(TEMP_ROOT)/root
CCBIN := $(TEMP_ROOT)/bin
else
LINK := $(PROJ)
CCBIN := $(PROJ)/tools/bin
endif

REGION ?= pal
ifeq ($(filter $(REGION),pal usa jpn),)
$(error Invalid REGION '$(REGION)'; expected pal, usa or jpn)
endif
DSD ?= $(PROJ)/build/tools/ds-decomp/target/release-fast/dsd
ifneq ($(REGION),pal)
BUILD := build/$(REGION)
MODEL := dsd/arm9_$(REGION)
EXTRACT := extract_$(REGION)
OBJDIFF_CFG := build/$(REGION)/objdiff.json
else
BUILD := build
MODEL := dsd/arm9
EXTRACT := extract
OBJDIFF_CFG := objdiff.json
endif
ROM := $(EXTRACT)/arm9/arm9.bin
DSDCFG := $(MODEL)/config.yaml
DSDIN := $(MODEL)/delinks.txt $(MODEL)/symbols.txt $(MODEL)/relocs.txt $(DSDCFG) $(ROM)
SOURCE_LAYOUT := dsd/arm9/source_layout.json
REGION_FLAGS := -DREGION_$(shell echo $(REGION) | tr a-z A-Z)=1
AS_REGION_FLAGS := -DREGION_PAL=$(if $(filter pal,$(REGION)),1,0) \
                   -DREGION_USA=$(if $(filter usa,$(REGION)),1,0) \
                   -DREGION_JPN=$(if $(filter jpn,$(REGION)),1,0)

ifneq ($(REGION),pal)
# The USA/JPN models are generated from the PAL model by tools/region_port.py.
$(MODEL)/delinks.txt $(MODEL)/symbols.txt $(MODEL)/relocs.txt $(DSDCFG) &: tools/region_port.py tools/source_layout.py dsd/arm9/delinks.txt dsd/arm9/symbols.txt dsd/arm9/relocs.txt dsd/arm9/lcf_aliases.txt $(wildcard dsd/arm9/data_boundaries.tsv $(SOURCE_LAYOUT))
	@python3 tools/region_port.py --region $(REGION) --dsd "$(DSD)"
endif

# --- the ARM9i block, modelled as unknown autoload 0 of a throwaway 36-byte ARM9 carrier ----
# extract/config.yaml is untouched, so nothing here can affect the ARM9 build (docs/TWL.md).
ARM9I_ROM   := extract_twl/arm9i_autoload0_021870C0.bin
ARM9I_DSDCFG := dsd/arm9i/config.yaml
ARM9I_DSDIN := dsd/arm9i/autoload_0/delinks.txt dsd/arm9i/autoload_0/symbols.txt \
               dsd/arm9i/autoload_0/relocs.txt $(ARM9I_DSDCFG) $(ARM9I_ROM)
ARM9I_DELINKED = $$(find build/arm9i/delinks -name '*.o' | sort)

MWCC_VERSION := dsi/1.2p1
MWCC := $(CCBIN)/mwccarm/$(MWCC_VERSION)
WIBO := $(CCBIN)/wibo
CC   := $(WIBO) $(MWCC)/mwccarm.exe
AS   := $(WIBO) $(MWCC)/mwasmarm.exe
LD   := $(WIBO) $(MWCC)/mwldarm.exe

# Flags pinned by tools/codegen_matrix.py (docs/TOOLCHAIN.md).  Thumb: #pragma thumb on/off.
CC_FLAGS := -c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking \
            -Cpp_exceptions off -RTTI off -ipa file -gccinc -w off -msgstyle gcc
# Hand-written Thumb (src/asm/*.s, ADS syntax); same flags as codegen_matrix.compile_obj.
AS_FLAGS := -c -16 -ads -proc arm5TE
# Sources live in subdirectories and include each other's headers (src/state/*.cpp includes
# m2d headers, etc.), so every source directory is on the include path.
SRC_DIRS := src $(sort $(dir $(wildcard src/*/))) $(sort $(dir $(wildcard src/*/*/)))
INC      := $(foreach d,$(SRC_DIRS),-i $(d))
LD_FLAGS := -main _start -nodead

# Translation units = the file headers of delinks.txt (module sections are indented, files are not).
# A unit has a source when a file of that exact path exists; its compiled twin is build/<path>.o.
TUS = $(shell sed -n 's/^\([^ \#][^:]*\):$$/\1/p' $(MODEL)/delinks.txt)
# Registered emitters need not share their physical DSD owner headings.
SOURCE_TUS := $(sort $(shell sed -n 's/^\([^ \#][^:]*\):$$/\1/p' dsd/arm9/delinks.txt) $(if $(wildcard $(SOURCE_LAYOUT)),$(shell $(PYTHON) tools/source_layout.py sources --manifest $(SOURCE_LAYOUT))))
# Also compile the recovered regional switch, whose USA/PAL code differs,
# although its full TU has not yet earned a whole-source carve in either ROM.
SRC_TUS := $(wildcard $(SOURCE_TUS) src/regions/r3_c4.cpp src/asm/*.s)
SRC_OBJS := $(patsubst %.s,$(BUILD)/%.o,$(patsubst %.c,$(BUILD)/%.o,$(patsubst %.cpp,$(BUILD)/%.o,$(SRC_TUS))))
DELINKED = $$(find $(BUILD)/delinks -name '*.o' | sort)
HEADERS  := src/region.h
$(foreach d,$(wildcard src/*/*_decls.h),$(eval $(BUILD)/$(d:_decls.h=.o): $(d)))
-include build/.header_deps.mk

all: verify objs

# Refresh checkout-specific, space-free aliases for wibo and compiler paths.
wire:
	@python3 tools/build_paths.py wire --root "$(PROJ)"
	@python3 -c "import re,pathlib;s=pathlib.Path('src');hm={h.resolve():h.as_posix() for h in s.rglob('*.h')};rx=re.compile(r'^\s*#\s*include\s+\"([^\"]+)\"',re.M);hd={rel:{hm[p] for m in rx.findall(hp.read_text(errors='ignore')) if (p:=(hp.parent/m).resolve()) in hm} for hp,rel in hm.items()};[hd[k].update(*(hd.get(x,set()) for x in list(hd[k]))) for _ in range(4) for k in hd];out=pathlib.Path('build/.header_deps.mk');out.parent.mkdir(exist_ok=True);t='\n'.join(chr(36)+f'(BUILD)/{f.with_suffix(\".o\").as_posix()}: '+\" \".join(sorted(d)) for f in sorted([*s.rglob('*.c'),*s.rglob('*.cpp')]) if (d:={hm[p] for m in rx.findall(f.read_text(errors='ignore')) if (p:=(f.parent/m).resolve()) in hm}|{x for m in rx.findall(f.read_text(errors='ignore')) if (p:=(f.parent/m).resolve()) in hm for x in hd.get(hm[p],set())}))+'\n';out.write_text(t) if not out.exists() or out.read_text()!=t else None"

setup:
	@PYTHON="$(PYTHON)" tools/setup.sh

doctor:
	@if [ -z "$(PYTHON_AVAILABLE)" ]; then echo "doctor: MISSING Python 3.10 or newer"; exit 1; fi
	@DSD="$(DSD)" OBJCOPY="$(OBJCOPY)" ARM_OBJDUMP="$(ARM_OBJDUMP)" \
	 ROM_PAL="$(ROM_PAL)" ROM_USA="$(ROM_USA)" ROM_JPN="$(ROM_JPN)" \
	 "$(PYTHON)" tools/doctor.py

ci-check:
	@tools/ci_check.sh

# --- dsd: delink + linker script ---------------------------------------------------------
# build/build/arm9.bin (main_module.object) is dsd's *input*; it must stay a copy of the ROM.
$(BUILD)/build/arm9.bin: $(ROM)
	@mkdir -p $(dir $@) && cp $< $@

.PHONY: input-fingerprint
# Content fingerprints catch changed flags/metadata even when timestamps are
# preserved. The per-region file stays untouched if inputs have not changed.
$(BUILD)/.inputs: input-fingerprint $(DSDIN)
	@mkdir -p $(BUILD)
	@{ sha256sum $(DSDIN); printf '%s\n' "$(REGION) $(CC_FLAGS) $(AS_FLAGS) $(REGION_FLAGS) $(INC)"; } >$@.new
	@cmp -s $@.new $@ && rm $@.new || mv $@.new $@

$(BUILD)/.delink.stamp: $(DSDIN) $(wildcard $(MODEL)/lcf_aliases.txt) $(BUILD)/build/arm9.bin $(BUILD)/.inputs
	@rm -rf $(BUILD)/delinks
	@"$(DSD)" delink -c $(DSDCFG) 2>&1 | grep -v -e 'WARN.*No module relocation' -e 'Loading ROM' ; test $${PIPESTATUS[0]} -eq 0
	@"$(DSD)" lcf -c $(DSDCFG) >/dev/null ; test $${PIPESTATUS[0]} -eq 0
	@test ! -f $(MODEL)/lcf_aliases.txt || python3 -c "import sys;p,a=sys.argv[1:];t=open(p).read();k='__OVERLAY_COUNT = 0;';add=''.join('    '+l for l in open(a) if l.strip() and not l.startswith('#'));open(p,'w').write(t.replace(k,k+'\\n'+add.rstrip('\\n'),1))" $(BUILD)/arm9.lcf $(MODEL)/lcf_aliases.txt
# Data and regional BSS owners may start at byte boundaries; respect their
# individual section alignment without adding global padding between owners.
	@python3 -c "from pathlib import Path;p=Path('$(BUILD)/arm9.lcf');s=p.read_text();k='ALIGNALL(4);';assert s.count(k)==1;p.write_text(s.replace(k,'ALIGNALL(1);',1))"
	@touch $@

delink: $(BUILD)/.delink.stamp

# --- verify: pure delinked objects must relink ROM --------------------------------
verify: $(BUILD)/.delink.stamp | wire
	@rm -rf $(BUILD)/verify && mkdir -p $(BUILD)/verify/build
	@cd $(LINK) && $(LD) $(LD_FLAGS) -o $(BUILD)/verify/arm9.elf $(BUILD)/arm9.lcf $(DELINKED) 2>&1 \
	  | grep -v -e 'Usage Warning' -e "Environment variable 'MW" ; test $${PIPESTATUS[0]} -eq 0
	@cmp $(BUILD)/verify/build/arm9.bin $(ROM) && echo "verify ($(REGION)): relink of $(words $(TUS)) carved unit(s) + gaps byte-identical to $(ROM)"
	@sed -e 's#^\( *object: \).*#\1$(PROJ)/$(BUILD)/verify/build/arm9.bin#' \
	     -e 's#^\( *\(delinks\|symbols\|relocations\): \)#\1$(PROJ)/$(MODEL)/#' \
	     -e 's#^rom_config: .*#rom_config: $(PROJ)/$(EXTRACT)/config.yaml#' $(DSDCFG) >$(BUILD)/verify/config.yaml
	@"$(DSD)" check modules -c $(BUILD)/verify/config.yaml --fail 2>&1 | grep -v 'Loading ROM' ; test $${PIPESTATUS[0]} -eq 0

# --- compile ---------------------------------------------------------------------------
objs: $(SRC_OBJS)

src/data/generated/fx_sincos.inc: tools/gen_fx_sincos.py
	@python3 tools/gen_fx_sincos.py

$(BUILD)/src/data/fx_sincos.o: src/data/generated/fx_sincos.inc

src/data/generated/sound_channel_amplitudes.inc: tools/gen_sound_channel_amplitudes.py
	@python3 $<

$(BUILD)/src/data/sound_channel_amplitudes.o: src/data/generated/sound_channel_amplitudes.inc

SCREEN10_DIR := build/private/$(REGION)
$(SCREEN10_DIR)/Screen10_TextTail.inc: tools/gen_screen10_tail.py $(ROM) $(BUILD)/.inputs
	@$(PYTHON) tools/gen_screen10_tail.py $(REGION)

$(BUILD)/src/state/c6_Screen10.o: private INC += -i $(SCREEN10_DIR)
$(BUILD)/src/state/c6_Screen10.o: $(SCREEN10_DIR)/Screen10_TextTail.inc
# The tile-propagation routine matches the retail bytes only under 2.0/base.
$(BUILD)/src/carve/g_02020fbc_tile.o: private CC := $(WIBO) $(CCBIN)/mwccarm/2.0/base/mwccarm.exe

ROMASM_DIR := build/romasm/$(REGION)
$(ROMASM_DIR)/.stamp: tools/gen_romasm.py tools/romasm_recipes.tsv $(ROM)
	@$(PYTHON) tools/gen_romasm.py --region $(REGION)

$(BUILD)/src/asm/Asm2.o: private AS_FLAGS += -i $(ROMASM_DIR)
$(BUILD)/src/asm/Asm2.o: $(ROMASM_DIR)/.stamp

$(BUILD)/%.o: %.c $(HEADERS) $(BUILD)/.inputs | wire
	@mkdir -p $(dir $@)
	@cd $(LINK) && $(CC) $(CC_FLAGS) $(REGION_FLAGS) $(INC) -o $@ $<
	@python3 tools/arm9_interworking.py --model $(MODEL) --objects $@

$(BUILD)/%.o: %.cpp $(HEADERS) $(BUILD)/.inputs | wire
	@mkdir -p $(dir $@)
	@cd $(LINK) && $(CC) $(CC_FLAGS) $(REGION_FLAGS) $(INC) -lang c++ -o $@ $<
	@python3 tools/arm9_interworking.py --model $(MODEL) --objects $@
$(BUILD)/%.o: %.s tools/gen_data_unit.py tools/region_port.py $(BUILD)/.inputs | wire
	@mkdir -p $(dir $@)
	@cd $(LINK) && $(AS) $(AS_FLAGS) $(AS_REGION_FLAGS) -o $@ $<
	@case "$<" in src/carve_data/*.s) python3 tools/gen_data_unit.py --trim-object "$@" --source "$<" --region $(REGION) ;; esac

# --- link-src: compiled objects replace their delinked twins ------------------------------
# Unregistered twins keep their normal layout; registered whole sections use the same LCF.
#   make link-src                               swap in every unit that has a source
#   make link-src SWAP=src/data/s7_Subtask.cpp  swap in one TU (the byte-identity proof)
SWAP      ?=
SWAP_TUS = $(if $(wildcard $(SOURCE_LAYOUT)),$(shell $(PYTHON) tools/source_layout.py select --model $(MODEL) --manifest $(SOURCE_LAYOUT) --swap $(SWAP)),$(if $(SWAP),$(SWAP),$(wildcard $(TUS))))
SWAP_OBJS = $(patsubst %.s,$(BUILD)/%.o,$(patsubst %.c,$(BUILD)/%.o,$(patsubst %.cpp,$(BUILD)/%.o,$(SWAP_TUS))))

link-src: $(BUILD)/.delink.stamp $(SWAP_OBJS) tools/arm9_interworking.py tools/source_layout.py $(wildcard $(SOURCE_LAYOUT)) | wire
	@rm -rf $(BUILD)/link-src && mkdir -p $(BUILD)/link-src/build
	@python3 tools/arm9_interworking.py --model $(MODEL) --objects $(SWAP_OBJS) --report $(BUILD)/link-src/interworking.json
	@$(PYTHON) tools/source_layout.py prepare --model $(MODEL) --manifest $(SOURCE_LAYOUT) --build $(BUILD) --output $(BUILD)/link-src --lcf $(BUILD)/arm9.lcf --swap $(SWAP)
	@python3 -c "from pathlib import Path;p=Path('$(BUILD)/link-src/arm9.lcf');s=p.read_text();k='ALIGNALL(4);';assert s.count(k)<=1;p.write_text(s.replace(k,'ALIGNALL(1);',1))"
	@cd $(LINK) && $(LD) $(LD_FLAGS) -o $(BUILD)/link-src/arm9.elf $(BUILD)/link-src/arm9.lcf \
		$$(cat $(BUILD)/link-src/objects.txt) 2>&1 \
		| grep -v -e 'Usage Warning' -e "Environment variable 'MW" ; test $${PIPESTATUS[0]} -eq 0
	@$(PYTHON) tools/source_layout.py verify --output $(BUILD)/link-src --elf $(BUILD)/link-src/arm9.elf
	@python3 tools/cmp_rom.py $(BUILD)/link-src/build/arm9.bin $(ROM)

# --- unit gate -----------------------------------------------------------------------------
# Fast check: all executable inputs and complete registered physical spans must fit.
# A conversion that changes the unit size cannot reproduce the image, even if it compiles.
.PHONY: unit-sizes
unit-sizes:
	@$(PYTHON) tools/check_unit_sizes.py --region $(REGION) $(UNIT_SIZE_FLAGS)

# Authoritative proof for one unit: byte-identical in all three regions.
.PHONY: proof
proof:
	@test -n "$(SWAP)" || { echo "proof: set SWAP=<src/path/unit>"; exit 2; }
	@for region in pal usa jpn; do \
	    echo "== proof $$region: $(SWAP)"; \
	    $(MAKE) --no-print-directory link-src REGION=$$region SWAP="$(SWAP)" || exit 1; \
	done

# --- objdiff ---------------------------------------------------------------------------
$(OBJDIFF_CFG): $(DSDIN) tools/fix_objdiff.py tools/source_layout.py $(wildcard $(SOURCE_LAYOUT))
	@mkdir -p $(dir $@)
	@"$(DSD)" objdiff -c $(DSDCFG) -o $(dir $@) --skip-absent-objects >/dev/null
	@python3 tools/fix_objdiff.py $@ --region $(REGION)

objdiff: $(OBJDIFF_CFG)

report: $(OBJDIFF_CFG) $(BUILD)/.delink.stamp | wire
	@$(MAKE) -j$$(nproc 2>/dev/null || echo 4) REGION=$(REGION) -k -s objs >$(BUILD)/objs.log 2>&1 || true
	@if grep -q "Error" $(BUILD)/objs.log; then \
	    echo "WARNING: unit(s) did not compile (excluded from report):"; \
	    grep -oE '^src[^:]*' $(BUILD)/objs.log | sort -u | sed 's/^/  /'; fi
	@"$(DSD)" objdiff -c $(DSDCFG) -o $(dir $(OBJDIFF_CFG)) --skip-absent-objects >/dev/null
	@python3 tools/fix_objdiff.py $(OBJDIFF_CFG) --region $(REGION)
	@$(CCBIN)/objdiff report generate -p $(dir $(OBJDIFF_CFG)) -o $(BUILD)/report.json
	@python3 tools/report.py $(BUILD)/report.json --region $(REGION)

# --- claims: re-prove MATCH rows in docs/decomp/*.tsv ---------------------------------
# Deliberately NOT a prerequisite of `verify`.  `verify` is the byte-identity check and the carve
# loop's own revert logic calls it, so coupling a claim failure into it would make one bad tsv
# revert a perfectly good carve.  Keep them separate and run this one yourself.
CLAIM_TSV ?=
claims:
	@python3 tools/verify_matches.py --region $(REGION) $(CLAIM_TSV)

# --- ARM9i: delink + relink proof (build/arm9i/, never build/delinks/) ---------------------
ifeq ($(REGION),pal)
build/arm9i/.delink.stamp: $(ARM9I_DSDIN)
	@mkdir -p build/arm9i
	@rm -rf build/arm9i/delinks
	@"$(DSD)" delink -c $(ARM9I_DSDCFG) 2>&1 | grep -v -e 'WARN.*No module relocation' -e 'Loading ROM' || true
	@"$(DSD)" lcf -c $(ARM9I_DSDCFG) >/dev/null ; test $${PIPESTATUS[0]} -eq 0
	@touch $@

delink-arm9i: build/arm9i/.delink.stamp

# mwldarm silently drops a module's sections unless the -main entry symbol is inside it, so the
# ARM9i entry is the local label _arm9i_start, not anything in the carrier.
verify-arm9i: build/arm9i/.delink.stamp | wire
	@rm -rf build/arm9i/verify && mkdir -p build/arm9i/verify/build
	@cd $(LINK) && $(LD) -main _arm9i_start -o build/arm9i/verify/arm9i.elf build/arm9i/arm9.lcf \
	   $(ARM9I_DELINKED) 2>&1 \
	  | grep -v -e 'Usage Warning' -e "Environment variable 'MW" ; test $${PIPESTATUS[0]} -eq 0
	@cmp build/arm9i/verify/build/autoload_0.bin $(ARM9I_ROM) \
	  && echo "verify-arm9i: relink of the ARM9i carved unit(s) is byte-identical to $(ARM9I_ROM)"
	@sed -e 's#^\(    object: \).*#\1../../../build/arm9i/verify/build/autoload_0.bin#' \
	     -e 's#^\(    \(delinks\|symbols\|relocations\): \).*#\1../../../dsd/arm9i/autoload_0/#' \
	     -e 's#^\(  \(delinks\|symbols\|relocations\): \).*#\1../../../dsd/arm9i/#' \
	     -e 's#^\(  object: \).*#\1../../../extract_twl/arm9i/carrier.bin#' \
	     $(ARM9I_DSDCFG) > build/arm9i/verify/config.yaml
	@"$(DSD)" check modules -c build/arm9i/verify/config.yaml --fail 2>&1 | grep -v 'Loading ROM' ; test $${PIPESTATUS[0]} -eq 0
else
delink-arm9i verify-arm9i:
	@echo "ERROR: standalone ARM9i delink/relink is only modeled for PAL; USA rom-rebuild carries its own original TWL binaries." >&2
	@exit 1
endif


# --- Source-owned ARM9i full block (native C and regional ADS gaps) --------------
ARM9I_IMAGE_DIR := $(if $(filter pal,$(REGION)),extract_twl,extract_twl/$(REGION))
ARM9I_IMAGE_ROM := $(ARM9I_IMAGE_DIR)/arm9i.bin
ARM9I_IMAGE_SRC := src/arm9i/arm9i_$(REGION).s
ARM9I_IMAGE_OBJ := $(BUILD)/src/arm9i/arm9i.o
ARM9I_IMAGE := $(BUILD)/arm9i/arm9i.bin
ARM9I_NATIVE_INPUTS := $(shell python3 tools/link_arm7.py --inputs --module arm9i --region $(REGION))
ARM9I_AUTOLOAD0_ADDR := $(if $(filter pal,$(REGION)),021870C0,$(if $(filter usa,$(REGION)),021870A0,02187180))
ARM9I_AUTOLOAD0_ROM := $(ARM9I_IMAGE_DIR)/arm9i_autoload0_$(ARM9I_AUTOLOAD0_ADDR).bin
ARM9I_AUTOLOAD0 := $(BUILD)/arm9i/arm9i_autoload0_$(ARM9I_AUTOLOAD0_ADDR).bin

src/arm9i/arm9i_pal.s src/arm9i/arm9i_usa.s src/arm9i/arm9i_jpn.s &: tools/gen_arm9i_source.py tools/arm7_blob_to_asm.py tools/link_arm7.py src/arm9i/static_gaps.inc dsd/arm9i/native_functions.tsv extract_twl/arm9i.bin extract_twl/usa/arm9i.bin extract_twl/jpn/arm9i.bin
	@python3 tools/gen_arm9i_source.py

$(ARM9I_IMAGE_OBJ): $(ARM9I_IMAGE_SRC) | wire
	@mkdir -p $(dir $@)
	@cd $(LINK) && $(AS) $(AS_FLAGS) -o $@ $<

$(ARM9I_IMAGE): $(ARM9I_IMAGE_OBJ) $(ARM9I_IMAGE_ROM) $(ARM9I_NATIVE_INPUTS) tools/link_arm7.py
	@mkdir -p $(dir $@)
	@python3 tools/link_arm7.py --module arm9i --raw-object $< --output $@ --region $(REGION)
	@cmp $@ $(ARM9I_IMAGE_ROM) && echo "ARM9i source bin byte-identical ($(REGION))"

$(ARM9I_AUTOLOAD0): $(ARM9I_IMAGE) $(ARM9I_AUTOLOAD0_ROM)
	@mkdir -p $(dir $@)
	@dd if=$(ARM9I_IMAGE) of=$@ bs=1 skip=4 count=18304 status=none
	@cmp $@ $(ARM9I_AUTOLOAD0_ROM) && echo "ARM9i autoload 0 source bin byte-identical ($(REGION))"

.PHONY: arm9i-source
arm9i-source: $(ARM9I_IMAGE) $(ARM9I_AUTOLOAD0)

# `build/` is shared with dsd (build/build/arm9.bin, build/delinks/, build/arm9.lcf are dsd's).
clean:
	@rm -rf $(BUILD)/verify $(BUILD)/link-src $(BUILD)/src $(BUILD)/report.json $(BUILD)/.delink.stamp $(BUILD)/.inputs $(if $(filter pal,$(REGION)),build/arm9i) $(if $(filter-out pal,$(REGION)),$(BUILD)/arm9i)

# Pinned pret SDK reference checkout; keep downloaded inputs with other ignored build data.
SDK_REF ?= $(PROJ)/build/sdk-ref/pd
SDK_REF_REV := 5bc4b1a3d8f100f77a4c64e59a0d544a0e29b3ec

.PHONY: sdk-ref
sdk-ref:
	@mkdir -p "$(SDK_REF)"
	@git -C "$(SDK_REF)" rev-parse --git-dir >/dev/null 2>&1 || git -C "$(SDK_REF)" init -q
	@git -C "$(SDK_REF)" remote get-url origin >/dev/null 2>&1 || git -C "$(SDK_REF)" remote add origin https://github.com/pret/pokediamond
	@git -C "$(SDK_REF)" config core.sparseCheckout true
	@printf 'arm9/lib/\ninclude/\ninclude-mw/\n' >"$(SDK_REF)/.git/info/sparse-checkout"
	@git -C "$(SDK_REF)" fetch -q --depth 1 origin "$(SDK_REF_REV)"
	@git -C "$(SDK_REF)" checkout -q FETCH_HEAD
	@echo "sdk ref ready at $(SDK_REF) @ $(SDK_REF_REV)"

# --- source-owned ARM7/ARM7i and secure-area images ---------------------------------
ARM7_BIN := $(BUILD)/arm7/arm7.bin
ARM7_OBJ := $(BUILD)/src/arm7/arm7.o
ARM7_ROM := $(EXTRACT)/arm7/arm7.bin
ARM7_NATIVE_INPUTS := $(shell python3 tools/link_arm7.py --inputs --module arm7 --region $(REGION))
ARM7I_BIN := $(BUILD)/arm7i/arm7i.bin
ARM7I_OBJ := $(BUILD)/src/arm7i/arm7i.o
ARM7I_NATIVE_INPUTS := $(shell python3 tools/link_arm7.py --inputs --module arm7i)
ARM7I_EXTRACT_DIR := $(if $(filter pal,$(REGION)),extract_twl,extract_twl/$(REGION))
ARM7I_ROM := $(ARM7I_EXTRACT_DIR)/arm7i.bin
ARM7I_AUTOLOAD0_BIN := $(BUILD)/arm7i/arm7i_autoload0_03040000.bin
ARM7I_AUTOLOAD1_BIN := $(BUILD)/arm7i/arm7i_autoload1_02F88000.bin
ARM7I_AUTOLOAD0_ROM := $(ARM7I_EXTRACT_DIR)/arm7i_autoload0_03040000.bin
ARM7I_AUTOLOAD1_ROM := $(ARM7I_EXTRACT_DIR)/arm7i_autoload1_02F88000.bin
OBJCOPY ?= $(shell python3 tools/build_paths.py tool objcopy)
ARM_OBJDUMP ?= $(shell python3 tools/build_paths.py tool objdump)
export OBJCOPY ARM_OBJDUMP
BLOB_BIN := $(BUILD)/blob/secure_area.bin
BLOB_OBJ := $(BUILD)/src/blob/secure_area.o

# Private KEY1 input; escape spaces only for Make's prerequisite parser.
ARM7_BIOS ?=
export ARM7_BIOS
empty :=
space := $(empty) $(empty)

src/blob/secure_area.s: tools/gen_blob_unit.py tools/decrypt_secure.py tools/rom_assets.py tools/build_paths.py tools/codegen_matrix.py src/blob/secure_stubs.s src/blob/secure_layout.tsv extract/arm9/arm9.bin extract_usa/arm9/arm9.bin extract_jpn/arm9/arm9.bin $(wildcard rom_assets/*/manifest.tsv) $(subst $(space),\ ,$(ARM7_BIOS))
	@python3 tools/gen_blob_unit.py --force

src/arm7/arm7.s: tools/arm7_blob_to_asm.py tools/link_arm7.py src/arm7/static_gaps.inc dsd/arm7/native_functions.tsv $(ARM7_ROM)
	@python3 tools/arm7_blob_to_asm.py --image $(ARM7_ROM) --region $(REGION)

src/arm7i/arm7i.s: tools/gen_arm7i_source.py tools/arm7_blob_to_asm.py tools/link_arm7.py src/arm7i/static_gaps.inc dsd/arm7i/native_functions.tsv extract_twl/arm7i.bin extract_twl/usa/arm7i.bin extract_twl/jpn/arm7i.bin
	@python3 tools/gen_arm7i_source.py

# Raw ARM7 gaps need only the assembler: no ARM9 model, inputs fingerprint or romasm stamp.
$(ARM7_OBJ): src/arm7/arm7.s | wire
	@mkdir -p $(dir $@)
	@cd $(LINK) && $(AS) $(AS_FLAGS) -o $@ $<

$(ARM7_BIN): $(ARM7_OBJ) $(ARM7_NATIVE_INPUTS) tools/link_arm7.py $(ARM7_ROM)
	@mkdir -p $(dir $@)
	@python3 tools/link_arm7.py --module arm7 --raw-object $< --output $@ --region $(REGION)

.PHONY: arm7-source
arm7-source: $(ARM7_BIN)

$(ARM7I_BIN): $(ARM7I_OBJ) $(ARM7I_NATIVE_INPUTS) tools/link_arm7.py $(ARM7I_ROM)
	@mkdir -p $(dir $@)
	@python3 tools/link_arm7.py --module arm7i --raw-object $< --output $@ --region $(REGION)

$(ARM7I_AUTOLOAD0_BIN): $(ARM7I_BIN) $(ARM7I_AUTOLOAD0_ROM)
	@dd if=$< of=$@ bs=1 skip=4 count=16208 status=none
	@cmp $@ $(ARM7I_AUTOLOAD0_ROM) && echo "ARM7i autoload 0 source bin byte-identical ($(REGION))"

$(ARM7I_AUTOLOAD1_BIN): $(ARM7I_BIN) $(ARM7I_AUTOLOAD1_ROM)
	@dd if=$< of=$@ bs=1 skip=16212 count=284572 status=none
	@cmp $@ $(ARM7I_AUTOLOAD1_ROM) && echo "ARM7i autoload 1 source bin byte-identical ($(REGION))"

$(BLOB_BIN): $(BLOB_OBJ)
	@mkdir -p $(dir $@)
	@"$(OBJCOPY)" -O binary -j .blob $< $@

# --- rom-rebuild: reassemble the full DSiWare ROM and diff it against the original dump ------
# Uses source-linked ARM9 and source-owned ARM7/ARM9i/ARM7i/blob binaries; remaining
# regional ROM assets are captured under `rom_assets/`. Re-encrypts both crypto layers.
# `ROM_ORIG=...` enables byte-for-byte comparison. `rom_rebuild.py capture <original.nds>`
# creates `rom_assets/<region>/` manifests/payloads and legacy `extract_raw/` pieces.
ifeq ($(REGION),jpn)
ROM_ORIG_DEFAULT := 00000001.nds
else ifeq ($(REGION),usa)
ROM_ORIG_DEFAULT := Legend of Zelda, The - Four Swords Anniversary Edition (USA) (En,Fr,Es).nds
else
ROM_ORIG_DEFAULT := Zelda-_Four_Swords-Anniversary_Edition-Nintendo (EUR).nds
endif
ROM_ORIG ?= $(ROM_ORIG_DEFAULT)
.PHONY: rom-rebuild
rom-rebuild: link-src $(ARM7_BIN) $(BUILD)/arm9i/arm9i.bin $(BLOB_BIN) \
	$(ARM7I_BIN) $(ARM7I_AUTOLOAD0_BIN) $(ARM7I_AUTOLOAD1_BIN)
	@python3 tools/rom_rebuild.py build --region $(REGION) \
	  --arm9 $(BUILD)/link-src/build/arm9.bin \
	  --arm7 $(ARM7_BIN) --arm9i $(BUILD)/arm9i/arm9i.bin --arm7i $(ARM7I_BIN) \
	  --blob $(BLOB_BIN) \
	  $(if $(ROM_ORIG),--orig "$(ROM_ORIG)") --out $(BUILD)/rom

.PHONY: sync-ghidra
sync-ghidra:
	@tools/resync_ghidra.sh
# --- Rebuild local ROM-derived inputs and generated source from BYOR ROMs -------------
ROM_PAL ?= Zelda-_Four_Swords-Anniversary_Edition-Nintendo (EUR).nds
ROM_USA ?= Legend of Zelda, The - Four Swords Anniversary Edition (USA) (En,Fr,Es).nds
ROM_JPN ?= 00000001.nds

.PHONY: assets
assets: tools/generated_units.txt
	@python3 tools/gen_fx_sincos.py
	@python3 tools/gen_sound_channel_amplitudes.py
	@python3 tools/region_port.py --region pal --extract "$(ROM_PAL)" --dsd "$(DSD)"
	@python3 tools/region_port.py --region usa --extract "$(ROM_USA)" --dsd "$(DSD)"
	@python3 tools/region_port.py --region usa --dsd "$(DSD)"
	@python3 tools/region_port.py --region jpn --extract "$(ROM_JPN)" --dsd "$(DSD)"
	@python3 tools/region_port.py --region jpn --dsd "$(DSD)"
	@$(PYTHON) tools/gen_screen10_tail.py pal usa jpn
	@cmp extract/arm7/arm7.bin extract_usa/arm7/arm7.bin
	@cmp extract/arm7/arm7.bin extract_jpn/arm7/arm7.bin
	@python3 tools/arm7_blob_to_asm.py
	@python3 tools/gen_arm7i_source.py
	@python3 tools/gen_arm9i_source.py
	@python3 tools/gen_blob_unit.py --force
	@python3 tools/gen_data_unit.py --all --force
	@python3 tools/gen_bss_unit.py --force
	@python3 tools/w3_data_gen.py --sources-only
	@$(PYTHON) tools/gen_ads_unit.py tools/generated_units.txt
	@$(PYTHON) tools/gen_romasm.py
