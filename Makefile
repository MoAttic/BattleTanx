# BattleTanx: matching build using CakeUnbakeFramework build helpers (`cakeunbake helpers`).
NAME := BattleTanx
VERSIONS := us
TOOLCHAIN := gcc_2_7_2_kmc
NM_DEFINE :=
LABEL := [A-Za-z_.]*auto_
ASFLAGS := -march=vr4300 -mabi=32 -EB --no-pad-sections -mips3 -G0
AS_CPPFLAGS := -D_LANGUAGE_ASSEMBLY -Dmips -D_MIPS_SIM_ABI32=1 -D_MIPS_SIM=1 -D_LANGUAGE_C -DF3DEX_GBI
# The tools and toolchains: a variable local.mk sets wins.
ifneq ($(filter default undefined,$(origin ABUMAS)),)
ABUMAS := tools/abumas/abumas
endif
ifneq ($(filter default undefined,$(origin AS)),)
AS := mips-linux-gnu-as
endif
ifneq ($(filter default undefined,$(origin CPP)),)
CPP := cpp
endif
ifneq ($(filter default undefined,$(origin LD)),)
LD := mips-linux-gnu-ld
endif
ifneq ($(filter default undefined,$(origin OBJCOPY)),)
OBJCOPY := mips-linux-gnu-objcopy
endif
ifneq ($(filter default undefined,$(origin SPLAT)),)
SPLAT := splat
endif
CC_gcc_2_7_2_kmc ?= tools/gcc-2.7.2-kmc/cc1
AS_gcc_2_7_2_kmc ?= $(AS)
TOOLCHAIN_gcc_2_7_2_kmc ?= tools/gcc-2.7.2-kmc/.stamp
CC_gcc_2_8_1_sn64 ?= tools/gcc-2.8.1-sn64/cc1
AS_gcc_2_8_1_sn64 ?= $(AS)
TOOLCHAIN_gcc_2_8_1_sn64 ?= tools/gcc-2.8.1-sn64/.stamp
CC_ido_5_3 ?= tools/ido-5.3/cc
AS_ido_5_3 ?= tools/ido-5.3/as1
TOOLCHAIN_ido_5_3 ?= tools/ido-5.3/.stamp
CC_ido_7_1 ?= tools/ido-7.1/cc
AS_ido_7_1 ?= tools/ido-7.1/as1
TOOLCHAIN_ido_7_1 ?= tools/ido-7.1/.stamp
CPPFLAGS_gcc_2_7_2_kmc := -P -undef -nostdinc -D_LANGUAGE_C -D__GNUC__=2 -D__STDARG_GCC -D_LANGUAGE_C -DF3DEX_GBI
CFLAGS_gcc_2_7_2_kmc := -G0 -mips3 -mgp32 -mfp32 -O2
CPPFLAGS_gcc_2_8_1_sn64 := -P -undef -nostdinc -D_LANGUAGE_C -D__GNUC__=2 -D__STDARG_GCC -D_LANGUAGE_C -DF3DEX_GBI
CFLAGS_gcc_2_8_1_sn64 := -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mgp32 -mfp64 -mno-fix4300
CPPFLAGS_ido_5_3 := -D__STDARG_IDO -D_LANGUAGE_C -DF3DEX_GBI
CFLAGS_ido_5_3 := -c -G0 -non_shared -mips2 -O2
CPPFLAGS_ido_7_1 := -D__STDARG_IDO -D_LANGUAGE_C -DF3DEX_GBI
CFLAGS_ido_7_1 := -c -G0 -non_shared -mips2 -O2
STAMPS := tools/abumas/.stamp $(TOOLCHAIN_gcc_2_7_2_kmc) $(TOOLCHAIN_gcc_2_8_1_sn64) $(TOOLCHAIN_ido_5_3) $(TOOLCHAIN_ido_7_1)
# The program of each toolchain in use (PASS runs a helper of MKTOOLS).
PASS = python3 -I $(MKTOOLS)/
define PREPROCESS_gcc_2_7_2_kmc
$(Q)$(PPUNIT) $@ $(call shq,$(PP_FLAGS)) $(HDRKEY) $(STAMPREC) $(CPP) $(CPPFLAGS) -MMD -MP -MF $(@:.i.ok=.d) -MT $@ $(DEFINES) $(INCLUDES) $<
endef
COMPILE_gcc_2_7_2_kmc = @rotate $(@:.o=.s) $(@:.o=.s.prev) '&&' @compile $(CC_gcc_2_7_2_kmc) -quiet $(CFLAGS) $(@:.o=.i) -o $(@:.o=.s) '&&' @nonempty $(@:.o=.s) $(if $(NOALIGN),'&&' $(PASS)strip_align.py $(@:.o=.s) $(NOALIGN)) $(if $(HILO),'&&' $(PASS)hilo_hazard.py $(@:.o=.s)) '&&' @settle $(@:.o=.s) $(@:.o=.s.prev) '&&' $(ABUMAS) asn64 --as $(AS_gcc_2_7_2_kmc) $(ASFLAGS) $(ASINC) $(@:.o=.s) -o $@ $(if $(UNRELOC),'&&' $(PASS)unreloc_pass.py $@) $(if $(TEXTCUT),'&&' $(PASS)textcut_pass.py $@ $(TEXTCUT))
define PREPROCESS_gcc_2_8_1_sn64
$(Q)$(PPUNIT) $@ $(call shq,$(PP_FLAGS)) $(HDRKEY) $(STAMPREC) $(CPP) $(CPPFLAGS) -MMD -MP -MF $(@:.i.ok=.d) -MT $@ $(DEFINES) $(INCLUDES) $<
endef
COMPILE_gcc_2_8_1_sn64 = @rotate $(@:.o=.s) $(@:.o=.s.prev) '&&' @compile $(CC_gcc_2_8_1_sn64) -quiet $(CFLAGS) $(if $(FSPLIT),-ffunction-sections) $(@:.o=.i) -o $(@:.o=.s) '&&' @nonempty $(@:.o=.s) $(if $(NOALIGN),'&&' $(PASS)strip_align.py $(@:.o=.s) $(NOALIGN)) $(if $(HILO),'&&' $(PASS)hilo_hazard.py $(@:.o=.s)) '&&' @jumptable $(@:.o=.s) 80000000 '&&' @settle $(@:.o=.s) $(@:.o=.s.prev) '&&' $(if $(FSPLIT),@out $(@:.o=.n.s) $(ABUMAS) asn64 $(@:.o=.s) '&&' $(PASS)fsplit_pass.py $(@:.o=.n.s) $(@:.o=.f.s) '&&' $(AS_gcc_2_8_1_sn64) $(ASFLAGS) $(ASINC) $(@:.o=.f.s) -o $@,$(ABUMAS) asn64 --as $(AS_gcc_2_8_1_sn64) $(ASFLAGS) $(ASINC) $(@:.o=.s) -o $@) '&&' $(OBJCOPY) --set-section-flags .rdata=alloc,load,readonly,data,contents $@ $(if $(UNRELOC),'&&' $(PASS)unreloc_pass.py $@) $(if $(TEXTCUT),'&&' $(PASS)textcut_pass.py $@ $(TEXTCUT))
define PREPROCESS_ido_5_3
$(Q)$(PPUNIT) $@ $(call shq,$(PP_FLAGS)) $(HDRKEY) $(STAMPREC) $(CPP) $(CPPFLAGS) -MMD -MP -MF $(@:.i.ok=.d) -MT $@ $(DEFINES) $(INCLUDES) $<
endef
COMPILE_ido_5_3 = @compile $(CC_ido_5_3) -Wab,-r4300_mul $(CFLAGS) -c $(@:.o=.i) -o $@ $(if $(RODATA_SIZE),'&&' python3 -I ci/trim_rodata.py $@ $(RODATA_SIZE))
build/us/src/sdk/libultra/resampler_parameter.c.o: RODATA_SIZE := 0x24
build/us/src/sdk/libultra/resampler_parameter.c.o: ci/trim_rodata.py
define PREPROCESS_ido_7_1
$(Q)$(PPUNIT) $@ $(call shq,$(PP_FLAGS)) $(HDRKEY) $(STAMPREC) $(CPP) $(CPPFLAGS) -MMD -MP -MF $(@:.i.ok=.d) -MT $@ $(DEFINES) $(INCLUDES) $<
endef
COMPILE_ido_7_1 = @compile $(CC_ido_7_1) -Wab,-r4300_mul $(CFLAGS) -c $(@:.o=.i) -o $@
# The [file] rows of config.toml.
FILE.src/game/sys_80076000/ai_status.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/audio_thread.c := gcc_2_7_2_kmc
CFLAGS.src/game/sys_80076000/audio_thread.c := -fno-expensive-optimizations
FILE.src/game/sys_80076000/code_800768e4.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_80078f60.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_8007ad2c.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_8007c58c.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_8007d2a0.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_80083394.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800863f4.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_80086b48.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_80088590.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_8008ade0.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_8008f040.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800942a8.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800949b8.c := ido_7_1
FILE.src/game/sys_80076000/code_80094c58.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_80096784.c := gcc_2_8_1_sn64
FILE.src/game/sys_80076000/code_80097c24.c := ido_7_1
FILE.src/game/sys_80076000/code_8009e39c.c := ido_7_1
FILE.src/game/sys_80076000/code_800a42bc.c := ido_7_1
FILE.src/game/sys_80076000/code_800a4d10.c := ido_7_1
FILE.src/game/sys_80076000/code_800a76a0.c := ido_7_1
FILE.src/game/sys_80076000/code_800ab91c.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800b1520.c := gcc_2_7_2_kmc
CPPFLAGS.src/game/sys_80076000/code_800b1520.c := -UF3DEX_GBI_2
CFLAGS.src/game/sys_80076000/code_800b1520.c := -G8
OMIT.src/game/sys_80076000/code_800b1520.c := -G0
FILE.src/game/sys_80076000/code_800b8750.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800bc448.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800bff68.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800c3730.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800ce214.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800d1ebc.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800df214.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e0b00.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e2acc.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e3c18.c := ido_7_1
FILE.src/game/sys_80076000/code_800e6c14.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e6ca4.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e76d0.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e867c.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e86c8.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e8740.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e8dfc.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e92f0.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e9538.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e99d4.c := ido_7_1
FILE.src/game/sys_80076000/code_800e9b9c.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800e9da4.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800ec3f0.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800f0738.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800f3490.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_800f3880.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_8010aa6c.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_8010bc08.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_8010bda0.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_8010befc.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/code_8010df90.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/effect_contact.c := gcc_2_7_2_kmc
FILE.src/game/sys_80076000/frame_limit.c := gcc_2_7_2_kmc
CFLAGS.src/game/sys_80076000/frame_limit.c := -O0
OMIT.src/game/sys_80076000/frame_limit.c := -O2
FILE.src/game/sys_80076000/frame_setup.c := gcc_2_7_2_kmc
CFLAGS.src/game/sys_80076000/frame_setup.c := -O0
OMIT.src/game/sys_80076000/frame_setup.c := -O2
FILE.src/game/sys_80076000/mesh_midpoint.c := gcc_2_7_2_kmc
CFLAGS.src/game/sys_80076000/mesh_midpoint.c := -fno-schedule-insns -fno-schedule-insns2
FILE.src/game/sys_80076000/video_fade.c := gcc_2_7_2_kmc
CFLAGS.src/game/sys_80076000/video_fade.c := -O0
OMIT.src/game/sys_80076000/video_fade.c := -O2
FILE.src/sdk/libgcc/code_80125450.c := gcc_2_8_1_sn64
FILE.src/sdk/libm/code_8011d190.c := gcc_2_7_2_kmc
CFLAGS.src/sdk/libm/code_8011d190.c := -ffast-math
FILE.src/sdk/libultra/audio_copy.c := ido_7_1
FILE.src/sdk/libultra/audio_save_stereo.c := ido_7_1
FILE.src/sdk/libultra/aux_source.c := ido_7_1
FILE.src/sdk/libultra/channel_reset.c := ido_7_1
FILE.src/sdk/libultra/code_80110480.c := ido_7_1
FILE.src/sdk/libultra/code_80110ca0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80110ca0.c := -O1
OMIT.src/sdk/libultra/code_80110ca0.c := -O2
FILE.src/sdk/libultra/code_80110ca0_80110d24.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80110ca0_80110d24.c := -O1
OMIT.src/sdk/libultra/code_80110ca0_80110d24.c := -O2
FILE.src/sdk/libultra/code_80110d50.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80110d50.c := -O1
OMIT.src/sdk/libultra/code_80110d50.c := -O2
FILE.src/sdk/libultra/code_80111510.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80111510.c := -O1
OMIT.src/sdk/libultra/code_80111510.c := -O2
FILE.src/sdk/libultra/code_80111fa0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80111fa0.c := -O1
OMIT.src/sdk/libultra/code_80111fa0.c := -O2
FILE.src/sdk/libultra/code_801120a0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801120a0.c := -O1
OMIT.src/sdk/libultra/code_801120a0.c := -O2
FILE.src/sdk/libultra/code_801121a0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801121a0.c := -O3
OMIT.src/sdk/libultra/code_801121a0.c := -O2
FILE.src/sdk/libultra/code_801131a0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801131a0.c := -mips3 -32 -O1
OMIT.src/sdk/libultra/code_801131a0.c := -mips2 -O2
FILE.src/sdk/libultra/code_80114520_801145d0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80114520_801145d0.c := -O1
OMIT.src/sdk/libultra/code_80114520_801145d0.c := -O2
FILE.src/sdk/libultra/code_80114520_801147a0.c := ido_7_1
FILE.src/sdk/libultra/code_801153b0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801153b0.c := -O1
OMIT.src/sdk/libultra/code_801153b0.c := -O2
FILE.src/sdk/libultra/code_801153b0_80115474.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801153b0_80115474.c := -O1
OMIT.src/sdk/libultra/code_801153b0_80115474.c := -O2
FILE.src/sdk/libultra/code_801153b0_80115c80.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801153b0_80115c80.c := -O1
OMIT.src/sdk/libultra/code_801153b0_80115c80.c := -O2
FILE.src/sdk/libultra/code_80116c70.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80116c70.c := -O1
OMIT.src/sdk/libultra/code_80116c70.c := -O2
FILE.src/sdk/libultra/code_801186e0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801186e0.c := -O1
OMIT.src/sdk/libultra/code_801186e0.c := -O2
FILE.src/sdk/libultra/code_80119020.c := ido_7_1
FILE.src/sdk/libultra/code_80119040.c := ido_7_1
FILE.src/sdk/libultra/code_80119240.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80119240.c := -O1
OMIT.src/sdk/libultra/code_80119240.c := -O2
FILE.src/sdk/libultra/code_80119380.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80119380.c := -O1
OMIT.src/sdk/libultra/code_80119380.c := -O2
FILE.src/sdk/libultra/code_801193e0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801193e0.c := -O1
OMIT.src/sdk/libultra/code_801193e0.c := -O2
FILE.src/sdk/libultra/code_80119530.c := ido_7_1
FILE.src/sdk/libultra/code_80119530_8011954c.c := ido_7_1
FILE.src/sdk/libultra/code_80119b60.c := ido_7_1
FILE.src/sdk/libultra/code_80119b60_80119ce8.c := ido_7_1
FILE.src/sdk/libultra/code_80119b60_80119f70.c := ido_7_1
FILE.src/sdk/libultra/code_80119b60_8011a134.c := ido_7_1
FILE.src/sdk/libultra/code_8011b4a0_8011b7bc.c := ido_7_1
FILE.src/sdk/libultra/code_8011b8b0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011b8b0.c := -O3
OMIT.src/sdk/libultra/code_8011b8b0.c := -O2
FILE.src/sdk/libultra/code_8011b8f0.c := ido_7_1
FILE.src/sdk/libultra/code_8011b920.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011b920.c := -O3
OMIT.src/sdk/libultra/code_8011b920.c := -O2
FILE.src/sdk/libultra/code_8011b960.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011b960.c := -O3
OMIT.src/sdk/libultra/code_8011b960.c := -O2
FILE.src/sdk/libultra/code_8011b9e0.c := ido_7_1
FILE.src/sdk/libultra/code_8011ba10.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011ba10.c := -O1
OMIT.src/sdk/libultra/code_8011ba10.c := -O2
FILE.src/sdk/libultra/code_8011ba90.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011ba90.c := -O1
OMIT.src/sdk/libultra/code_8011ba90.c := -O2
FILE.src/sdk/libultra/code_8011bb90.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011bb90.c := -O1
OMIT.src/sdk/libultra/code_8011bb90.c := -O2
FILE.src/sdk/libultra/code_8011bd50.c := ido_7_1
FILE.src/sdk/libultra/code_8011bde4.c := ido_7_1
FILE.src/sdk/libultra/code_8011c080.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011c080.c := -O1
OMIT.src/sdk/libultra/code_8011c080.c := -O2
FILE.src/sdk/libultra/code_8011c0b0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011c0b0.c := -O1
OMIT.src/sdk/libultra/code_8011c0b0.c := -O2
FILE.src/sdk/libultra/code_8011c150.c := ido_7_1
FILE.src/sdk/libultra/code_8011c300.c := ido_7_1
FILE.src/sdk/libultra/code_8011ca30.c := ido_7_1
FILE.src/sdk/libultra/code_8011caa0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011caa0.c := -O3
OMIT.src/sdk/libultra/code_8011caa0.c := -O2
FILE.src/sdk/libultra/code_8011cb00.c := ido_7_1
FILE.src/sdk/libultra/code_8011cc10.c := ido_7_1
FILE.src/sdk/libultra/code_8011cc60.c := ido_7_1
FILE.src/sdk/libultra/code_8011cce0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011cce0.c := -O1
OMIT.src/sdk/libultra/code_8011cce0.c := -O2
FILE.src/sdk/libultra/code_8011cfd0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011cfd0.c := -O1
OMIT.src/sdk/libultra/code_8011cfd0.c := -O2
FILE.src/sdk/libultra/code_8011d000.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011d000.c := -O1
OMIT.src/sdk/libultra/code_8011d000.c := -O2
FILE.src/sdk/libultra/code_8011d090.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011d090.c := -O1
OMIT.src/sdk/libultra/code_8011d090.c := -O2
FILE.src/sdk/libultra/code_8011d0d0.c := ido_7_1
FILE.src/sdk/libultra/code_8011d0d0_8011d0e0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011d0d0_8011d0e0.c := -O1
OMIT.src/sdk/libultra/code_8011d0d0_8011d0e0.c := -O2
FILE.src/sdk/libultra/code_8011d0d0_8011d180.c := ido_7_1
FILE.src/sdk/libultra/code_8011d1a0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011d1a0.c := -O1
OMIT.src/sdk/libultra/code_8011d1a0.c := -O2
FILE.src/sdk/libultra/code_8011d1a0_8011d3dc.c := ido_7_1
FILE.src/sdk/libultra/code_8011d450.c := ido_7_1
FILE.src/sdk/libultra/code_8011d830.c := ido_7_1
FILE.src/sdk/libultra/code_8011d8c0.c := ido_7_1
FILE.src/sdk/libultra/code_8011d950.c := ido_7_1
FILE.src/sdk/libultra/code_8011da00.c := ido_7_1
FILE.src/sdk/libultra/code_8011db80.c := ido_7_1
FILE.src/sdk/libultra/code_8011e3f0.c := ido_7_1
FILE.src/sdk/libultra/code_8011e3f0_8011e4dc.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011e3f0_8011e4dc.c := -O3
OMIT.src/sdk/libultra/code_8011e3f0_8011e4dc.c := -O2
FILE.src/sdk/libultra/code_8011e3f0_8011e564.c := ido_7_1
FILE.src/sdk/libultra/code_8011e3f0_8011e60c.c := ido_7_1
CFLAGS.src/sdk/libultra/code_8011e3f0_8011e60c.c := -O3
OMIT.src/sdk/libultra/code_8011e3f0_8011e60c.c := -O2
FILE.src/sdk/libultra/code_8011eb90.c := ido_7_1
FILE.src/sdk/libultra/code_8011ebb8.c := ido_7_1
FILE.src/sdk/libultra/code_8011eca4.c := ido_7_1
FILE.src/sdk/libultra/code_8011f7f0.c := ido_7_1
FILE.src/sdk/libultra/code_80120360.c := ido_7_1
FILE.src/sdk/libultra/code_801207b0.c := ido_7_1
FILE.src/sdk/libultra/code_80121400.c := ido_7_1
FILE.src/sdk/libultra/code_80121560.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80121560.c := -O1
OMIT.src/sdk/libultra/code_80121560.c := -O2
FILE.src/sdk/libultra/code_801219b0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801219b0.c := -O1
OMIT.src/sdk/libultra/code_801219b0.c := -O2
FILE.src/sdk/libultra/code_80121b60.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80121b60.c := -O1
OMIT.src/sdk/libultra/code_80121b60.c := -O2
FILE.src/sdk/libultra/code_80121f00.c := ido_7_1
FILE.src/sdk/libultra/code_80121f10.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80121f10.c := -O1
OMIT.src/sdk/libultra/code_80121f10.c := -O2
FILE.src/sdk/libultra/code_80122050.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80122050.c := -O1
OMIT.src/sdk/libultra/code_80122050.c := -O2
FILE.src/sdk/libultra/code_801220c0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801220c0.c := -O1
OMIT.src/sdk/libultra/code_801220c0.c := -O2
FILE.src/sdk/libultra/code_801222f0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801222f0.c := -O1
OMIT.src/sdk/libultra/code_801222f0.c := -O2
FILE.src/sdk/libultra/code_80124300.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80124300.c := -O1
OMIT.src/sdk/libultra/code_80124300.c := -O2
FILE.src/sdk/libultra/copy_bytes.c := ido_7_1
FILE.src/sdk/libultra/event_flush.c := ido_7_1
FILE.src/sdk/libultra/event_next.c := ido_7_1
FILE.src/sdk/libultra/filter_input.c := ido_7_1
CFLAGS.src/sdk/libultra/filter_input.c := -O1
OMIT.src/sdk/libultra/filter_input.c := -O2
FILE.src/sdk/libultra/leo_resume.c := ido_7_1
CFLAGS.src/sdk/libultra/leo_resume.c := -O1
OMIT.src/sdk/libultra/leo_resume.c := -O2
FILE.src/sdk/libultra/perspective_fixed.c := ido_7_1
FILE.src/sdk/libultra/pi_raw_io.c := ido_7_1
CFLAGS.src/sdk/libultra/pi_raw_io.c := -O1
OMIT.src/sdk/libultra/pi_raw_io.c := -O2
FILE.src/sdk/libultra/pi_read_io.c := ido_7_1
CFLAGS.src/sdk/libultra/pi_read_io.c := -O1
OMIT.src/sdk/libultra/pi_read_io.c := -O2
FILE.src/sdk/libultra/relocate_entries.c := ido_7_1
FILE.src/sdk/libultra/sequence_division.c := ido_7_1
FILE.src/sdk/libultra/set_timer.c := ido_7_1
CFLAGS.src/sdk/libultra/set_timer.c := -O1
OMIT.src/sdk/libultra/set_timer.c := -O2
FILE.src/sdk/libultra/signed_arithmetic.c := ido_7_1
CFLAGS.src/sdk/libultra/signed_arithmetic.c := -mips3 -32 -O1
OMIT.src/sdk/libultra/signed_arithmetic.c := -mips2 -O2
FILE.src/sdk/libultra/sp_task_start.c := ido_7_1
FILE.src/sdk/libultra/timer_interrupt.c := ido_7_1
CFLAGS.src/sdk/libultra/timer_interrupt.c := -O1
OMIT.src/sdk/libultra/timer_interrupt.c := -O2
FILE.src/sdk/libultra/timer_queue.c := ido_7_1
CFLAGS.src/sdk/libultra/timer_queue.c := -O1
OMIT.src/sdk/libultra/timer_queue.c := -O2
FILE.src/sdk/libultra/vi_init.c := ido_7_1
CFLAGS.src/sdk/libultra/vi_init.c := -O1
OMIT.src/sdk/libultra/vi_init.c := -O2
FILE.src/sdk/libultra/voice_lists.c := ido_7_1
FILE.src/sdk/libultra/voice_priority.c := ido_7_1
FILE.src/sdk/libultra/code_8011b4a0.c := ido_5_3
FILE.src/sdk/libultra/code_8011b9a0.c := ido_5_3
CFLAGS.src/sdk/libultra/code_8011b9a0.c := -O3
OMIT.src/sdk/libultra/code_8011b9a0.c := -O2
FILE.src/sdk/libultra/code_8011cb60.c := ido_5_3
FILE.src/sdk/libultra/code_8011d1a0_8011d404.c := ido_5_3
CFLAGS.src/sdk/libultra/code_8011d1a0_8011d404.c := -O3
OMIT.src/sdk/libultra/code_8011d1a0_8011d404.c := -O2
FILE.src/sdk/libultra/code_8011dc00.c := ido_5_3
FILE.src/sdk/libultra/audio_bus.c := ido_5_3
CFLAGS.src/sdk/libultra/audio_bus.c := -O3
OMIT.src/sdk/libultra/audio_bus.c := -O2
FILE.src/sdk/libultra/code_80123ed0.c := ido_5_3
FILE.src/sdk/libultra/code_80114520.c := ido_5_3
CFLAGS.src/sdk/libultra/code_80114520.c := -O1
OMIT.src/sdk/libultra/code_80114520.c := -O2
FILE.src/sdk/libultra/code_8011d6e0.c := ido_5_3
CFLAGS.src/sdk/libultra/code_8011d6e0.c := -O3
OMIT.src/sdk/libultra/code_8011d6e0.c := -O2
FILE.src/sdk/libultra/code_8011c2b0.c := ido_5_3
CFLAGS.src/sdk/libultra/code_8011c2b0.c := -O3
OMIT.src/sdk/libultra/code_8011c2b0.c := -O2
FILE.src/sdk/libultra/controller_init.c := ido_5_3
CFLAGS.src/sdk/libultra/controller_init.c := -O1
OMIT.src/sdk/libultra/controller_init.c := -O2
FILE.src/sdk/libultra/controller_start_read.c := ido_5_3
CFLAGS.src/sdk/libultra/controller_start_read.c := -O1
OMIT.src/sdk/libultra/controller_start_read.c := -O2
FILE.src/sdk/libultra/ai_next_buffer.c := ido_5_3
CFLAGS.src/sdk/libultra/ai_next_buffer.c := -O1
OMIT.src/sdk/libultra/ai_next_buffer.c := -O2
FILE.src/sdk/libultra/pak_select_bank.c := ido_5_3
CFLAGS.src/sdk/libultra/pak_select_bank.c := -O1
OMIT.src/sdk/libultra/pak_select_bank.c := -O2
FILE.src/sdk/libultra/resampler_parameter.c := ido_5_3
CFLAGS.src/sdk/libultra/resampler_parameter.c := -O3
OMIT.src/sdk/libultra/resampler_parameter.c := -O2
FILE.src/sdk/libultra/sequence_events.c := ido_5_3
CFLAGS.src/sdk/libultra/sequence_events.c := -O3
OMIT.src/sdk/libultra/sequence_events.c := -O2
FILE.src/sdk/libultra/controller_read.c := ido_5_3
CFLAGS.src/sdk/libultra/controller_read.c := -O1
OMIT.src/sdk/libultra/controller_read.c := -O2
FILE.src/sdk/libultra/code_80110fe0.c := ido_5_3
CFLAGS.src/sdk/libultra/code_80110fe0.c := -O1
OMIT.src/sdk/libultra/code_80110fe0.c := -O2
FILE.src/sdk/libultra/sp_task_load.c := ido_5_3
CFLAGS.src/sdk/libultra/sp_task_load.c := -O1
OMIT.src/sdk/libultra/sp_task_load.c := -O2
FILE.src/sdk/libultra/code_801185d0.c := ido_5_3
CFLAGS.src/sdk/libultra/code_801185d0.c := -O1
OMIT.src/sdk/libultra/code_801185d0.c := -O2
FILE.src/sdk/libultra/code_80116b60.c := ido_5_3
CFLAGS.src/sdk/libultra/code_80116b60.c := -O1
OMIT.src/sdk/libultra/code_80116b60.c := -O2
FILE.src/sdk/libultra/pi_raw.c := ido_5_3
CFLAGS.src/sdk/libultra/pi_raw.c := -O1
OMIT.src/sdk/libultra/pi_raw.c := -O2
FILE.src/sdk/libultra/pak_fill_page.c := ido_5_3
CFLAGS.src/sdk/libultra/pak_fill_page.c := -O1
OMIT.src/sdk/libultra/pak_fill_page.c := -O2
FILE.src/sdk/libultra/pak_free_space.c := ido_5_3
CFLAGS.src/sdk/libultra/pak_free_space.c := -O1
OMIT.src/sdk/libultra/pak_free_space.c := -O2
FILE.src/sdk/libultra/pak_decode_status.c := ido_5_3
CFLAGS.src/sdk/libultra/pak_decode_status.c := -O1
OMIT.src/sdk/libultra/pak_decode_status.c := -O2
FILE.src/sdk/libultra/pak_status_request.c := ido_5_3
CFLAGS.src/sdk/libultra/pak_status_request.c := -O1
OMIT.src/sdk/libultra/pak_status_request.c := -O2
FILE.src/sdk/libultra/code_8011cbb0.c := ido_5_3
CFLAGS.src/sdk/libultra/code_8011cbb0.c := -O3
OMIT.src/sdk/libultra/code_8011cbb0.c := -O2
FILE.src/sdk/libultra/code_80110490.c := ido_5_3
CFLAGS.src/sdk/libultra/code_80110490.c := -O1
OMIT.src/sdk/libultra/code_80110490.c := -O2
FILE.src/sdk/libultra/code_80122130.c := ido_5_3
CFLAGS.src/sdk/libultra/code_80122130.c := -O1
OMIT.src/sdk/libultra/code_80122130.c := -O2
FILE.src/sdk/libultra/vi_swap_context.c := ido_5_3
CFLAGS.src/sdk/libultra/vi_swap_context.c := -O1
OMIT.src/sdk/libultra/vi_swap_context.c := -O2
FILE.src/sdk/libultra/si_raw_dma.c := ido_5_3
CFLAGS.src/sdk/libultra/si_raw_dma.c := -O1
OMIT.src/sdk/libultra/si_raw_dma.c := -O2
FILE.src/sdk/libultra/pak_sum_page.c := ido_5_3
CFLAGS.src/sdk/libultra/pak_sum_page.c := -O1
OMIT.src/sdk/libultra/pak_sum_page.c := -O2
FILE.src/sdk/libultra/pak_follow_page.c := ido_5_3
CFLAGS.src/sdk/libultra/pak_follow_page.c := -O1
OMIT.src/sdk/libultra/pak_follow_page.c := -O2
FILE.src/sdk/libultra/code_80111540.c := ido_5_3
CFLAGS.src/sdk/libultra/code_80111540.c := -O1
OMIT.src/sdk/libultra/code_80111540.c := -O2
FILE.src/sdk/libultra/insert_timer.c := ido_5_3
CFLAGS.src/sdk/libultra/insert_timer.c := -O1
OMIT.src/sdk/libultra/insert_timer.c := -O2
FILE.src/sdk/libultra/code_80113e10.c := ido_5_3
CFLAGS.src/sdk/libultra/code_80113e10.c := -O1
OMIT.src/sdk/libultra/code_80113e10.c := -O2
FILE.src/sdk/libultra/code_80118410.c := ido_5_3
CFLAGS.src/sdk/libultra/code_80118410.c := -O1
OMIT.src/sdk/libultra/code_80118410.c := -O2
FILE.src/sdk/libultra/code_801181b0.c := ido_5_3
CFLAGS.src/sdk/libultra/code_801181b0.c := -O1
OMIT.src/sdk/libultra/code_801181b0.c := -O2
FILE.src/sdk/libultra/code_801153b0_80115a24.c := ido_5_3
CFLAGS.src/sdk/libultra/code_801153b0_80115a24.c := -O1
OMIT.src/sdk/libultra/code_801153b0_80115a24.c := -O2
FILE.src/sdk/libultra/code_80116110.c := ido_5_3
CFLAGS.src/sdk/libultra/code_80116110.c := -O1
OMIT.src/sdk/libultra/code_80116110.c := -O2
FILE.src/sdk/libultra/code_80116720.c := ido_5_3
CFLAGS.src/sdk/libultra/code_80116720.c := -O1
OMIT.src/sdk/libultra/code_80116720.c := -O2
FILE.src/sdk/libultra/pak_detect.c := ido_5_3
CFLAGS.src/sdk/libultra/pak_detect.c := -O1
OMIT.src/sdk/libultra/pak_detect.c := -O2
FILE.src/sdk/libultra/view_matrix_fixed.c := ido_5_3
CFLAGS.src/sdk/libultra/view_matrix_fixed.c := -O3
OMIT.src/sdk/libultra/view_matrix_fixed.c := -O2
FILE.src/sdk/libultra/code_801137f0.c := ido_5_3
CFLAGS.src/sdk/libultra/code_801137f0.c := -O1
OMIT.src/sdk/libultra/code_801137f0.c := -O2
FILE.src/sdk/libultra/code_80119b60_80119c34.c := ido_5_3
FILE.src/sdk/libultra/sequence_find_voice.c := ido_5_3
FILE.src/sdk/libultra/sequence_allocate_voice.c := ido_5_3
FILE.src/sdk/libultra/sequence_stop_oscillator.c := ido_5_3
FILE.src/sdk/libultra/sequence_release_check.c := ido_5_3
CFLAGS.src/sdk/libultra/sequence_release_check.c := -O3
OMIT.src/sdk/libultra/sequence_release_check.c := -O2
FILE.src/sdk/libultra/sequence_release.c := ido_5_3
CFLAGS.src/sdk/libultra/sequence_release.c := -O3
OMIT.src/sdk/libultra/sequence_release.c := -O2
FILE.src/sdk/libultra/sequence_next_event.c := ido_5_3
CFLAGS.src/sdk/libultra/sequence_next_event.c := -O3
OMIT.src/sdk/libultra/sequence_next_event.c := -O2
FILE.src/sdk/libultra/code_80119b60_80119d14.c := ido_5_3
FILE.src/sdk/libultra/code_80112140.c := ido_5_3
FILE.src/sdk/libultra/code_8011c210.c := ido_5_3
FILE.src/sdk/libultra/aux_pull.c := ido_5_3
CFLAGS.src/sdk/libultra/aux_pull.c := -O3
OMIT.src/sdk/libultra/aux_pull.c := -O2
FILE.src/sdk/libultra/delay_filter.c := ido_5_3
CFLAGS.src/sdk/libultra/delay_filter.c := -O3
OMIT.src/sdk/libultra/delay_filter.c := -O2
FILE.src/sdk/libultra/pak_count_references.c := ido_5_3
CFLAGS.src/sdk/libultra/pak_count_references.c := -O1
OMIT.src/sdk/libultra/pak_count_references.c := -O2
FILE.src/sdk/libultra/pak_map_references.c := ido_5_3
CFLAGS.src/sdk/libultra/pak_map_references.c := -O1
OMIT.src/sdk/libultra/pak_map_references.c := -O2
FILE.src/sdk/libultra/divide_short.c := ido_7_1
CFLAGS.src/sdk/libultra/divide_short.c := -mips3 -32 -O1
OMIT.src/sdk/libultra/divide_short.c := -mips2 -O2
FILE.src/sdk/libultra/code_80114520_801146a0.c := ido_5_3
FILE.src/sdk/libgcc/code_80124350.c := gcc_2_8_1_sn64
CFLAGS.src/sdk/libgcc/code_80124350.c := -msplit-addresses
FILE.src/sdk/libgcc/code_80124940.c := gcc_2_8_1_sn64
CFLAGS.src/sdk/libgcc/code_80124940.c := -msplit-addresses
FILE.src/sdk/libgcc/code_80124ec0.c := gcc_2_8_1_sn64
CFLAGS.src/sdk/libgcc/code_80124ec0.c := -msplit-addresses
FILE.src/sdk/libgcc/code_801254a0.c := gcc_2_8_1_sn64
CFLAGS.src/sdk/libgcc/code_801254a0.c := -msplit-addresses -mfp32
OMIT.src/sdk/libgcc/code_801254a0.c := -mfp64
FILE.src/sdk/libultra/sequence_reader.c := ido_5_3
CFLAGS.src/sdk/libultra/sequence_reader.c := -O3
OMIT.src/sdk/libultra/sequence_reader.c := -O2
FILE.src/sdk/libultra/bank_file.c := ido_5_3
CFLAGS.src/sdk/libultra/bank_file.c := -O3
OMIT.src/sdk/libultra/bank_file.c := -O2
FILE.src/sdk/libultra/timer_services.c := ido_7_1
CFLAGS.src/sdk/libultra/timer_services.c := -O1
OMIT.src/sdk/libultra/timer_services.c := -O2
FILE.src/sdk/libultra/code_801189f0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801189f0.c := -O1
OMIT.src/sdk/libultra/code_801189f0.c := -O2
FILE.src/sdk/libultra/code_801130a0.c := ido_7_1
CFLAGS.src/sdk/libultra/code_801130a0.c := -O1
OMIT.src/sdk/libultra/code_801130a0.c := -O2
FILE.src/sdk/libultra/vi_manager.c := ido_7_1
CFLAGS.src/sdk/libultra/vi_manager.c := -O1
OMIT.src/sdk/libultra/vi_manager.c := -O2
FILE.src/sdk/libultra/code_80118860.c := ido_7_1
CFLAGS.src/sdk/libultra/code_80118860.c := -O1
OMIT.src/sdk/libultra/code_80118860.c := -O2
FILE.src/sdk/libultra/mix_sources.c := ido_5_3
CFLAGS.src/sdk/libultra/mix_sources.c := -O3
OMIT.src/sdk/libultra/mix_sources.c := -O2
FILE.src/sdk/libultra/sequence_player_init.c := ido_5_3
tools/abumas/.stamp:
	$(Q)mkdir -p tools/abumas && curl -fsSL https://github.com/MoAttic/AbuMasN64/releases/download/v0.5.0/abumas-v0.5.0-linux-x86_64.tar.gz -o tools/abumas.tar.gz && echo '9173e4f2f3bad16d94eaf149cbe09e5363060dcdf72fa64f6f66fc7b7bdb9e03  tools/abumas.tar.gz' | sha256sum -c - >/dev/null && tar -xzf tools/abumas.tar.gz -C tools/abumas --strip-components=1 abumas-v0.5.0-linux-x86_64/abumas && rm -f tools/abumas.tar.gz && cd tools/abumas && printf '%s\n' '0fe945e19ccfb49b2b6cebd42d93de6de52c9bd811a8f4b0275c074050f6d418  abumas' | sha256sum -c - >/dev/null && touch .stamp

tools/gcc-2.7.2-kmc/.stamp:
	$(Q)mkdir -p tools/gcc-2.7.2-kmc && curl -fsSL https://github.com/decompals/mips-gcc-2.7.2/releases/download/main/gcc-2.7.2-linux.tar.gz -o tools/gcc-2.7.2-kmc.tar.gz && echo 'ff3e299c1d952c0a5cb39f7790a208d0c547cf93986eb5607f820c935cedc288  tools/gcc-2.7.2-kmc.tar.gz' | sha256sum -c - >/dev/null && tar -xzf tools/gcc-2.7.2-kmc.tar.gz -C tools/gcc-2.7.2-kmc cc1 && rm -f tools/gcc-2.7.2-kmc.tar.gz && cd tools/gcc-2.7.2-kmc && printf '%s\n' 'c4976e94ebf81d0ab1336f631fb752fbe6e0e0810e90a24da11e6ed1d5223b8a  cc1' | sha256sum -c - >/dev/null && touch .stamp

tools/gcc-2.8.1-sn64/.stamp:
	$(Q)mkdir -p tools/gcc-2.8.1-sn64 && curl -fsSL https://github.com/pmret/gcc-papermario/releases/download/master/linux.tar.gz -o tools/gcc-2.8.1-sn64.tar.gz && echo '1156cf0d6a88a64c20e2a10fc9445d99cb9a38518f432b1669528dfa82ebb45f  tools/gcc-2.8.1-sn64.tar.gz' | sha256sum -c - >/dev/null && tar -xzf tools/gcc-2.8.1-sn64.tar.gz -C tools/gcc-2.8.1-sn64 cc1 && rm -f tools/gcc-2.8.1-sn64.tar.gz && cd tools/gcc-2.8.1-sn64 && printf '%s\n' 'd1ddfe21dfa61840a83f833c8bd45ed7e2f606c3d9c351d2ec732fb6e4f97c89  cc1' | sha256sum -c - >/dev/null && touch .stamp

tools/ido-5.3/.stamp:
	$(Q)mkdir -p tools/ido-5.3
	$(Q)curl -fsSL https://github.com/decompals/ido-static-recomp/releases/download/v1.2/ido-5.3-recomp-linux.tar.gz -o tools/ido-5.3.tar.gz
	$(Q)echo 'ab5c741561f80913d58c8b074771f23941a3edd312505a8ebed6d1dfeb65e506  tools/ido-5.3.tar.gz' | sha256sum -c - >/dev/null
	$(Q)tar -xzf tools/ido-5.3.tar.gz -C tools/ido-5.3 acpp as0 as1 c++filt cc cfe copt crt1.o crtn.o err.english.cc ld libc.so libc.so.1 libexc.so libgen.so libm.so strip ugen ujoin uld umerge uopt upas usplit
	$(Q)cd tools/ido-5.3 && printf '%s\n' '7bfdf2f79010eb95bd47e165036cac04a69e5f1290fde11736e5f6934f3e9189  acpp' '72670d53952459fe5ac463e8844182cf4df9f6ccf469826c82ca858fdd665564  as0' '39c9750c189df37d4df0f33e5eddec9d4e743cbecad0326af3dda437826dc695  as1' '60791cf1d07ba780a4e8aa25d53c741d4b7d5427f891f7287b1bed0b6ba3e665  c++filt' '76d796c9591c9f5504949f85b29c32a6039a663791afe2f36f34ca18425b64d0  cc' '7033dfb267f39a6e5381c0769f4fc46bbde193cfec771314429d8367ace898f2  cfe' 'e62a2a7276d2f9fa7f5daac25e01abe92cf4765173391cb0b616434c9c8122b3  copt' '95bd24880e95e102bbdf2a1cfa2e10d391cb57784a42db19afd609c0904aee28  crt1.o' '62197e97a5e56e21c6a4e76ffe9f634cf90b47046ebe4841086108101ce496eb  crtn.o' '6f2d777730f0a70328bb932c116c1c195da765cb9bbdee8c6d3eaf7d6ad77e78  err.english.cc' '266c5a22192ce532a6dcdb7127c1da72faa37e7e71d44677ab91d723b8ed2113  ld' '803f8b127194a79d92c5caea62fd39097be16d3fcd9870b4470123cebd5d27fe  libc.so' '803f8b127194a79d92c5caea62fd39097be16d3fcd9870b4470123cebd5d27fe  libc.so.1' 'b59bf75bcbff1526ad4e3b2b49b313788a6e4c97df5b69b4bc2ddbd6726c5864  libexc.so' 'bb66dea1242000f648e890252cbe47037310559cc0ecda8ed212c0e545bf8063  libgen.so' '8acc66c2d1315b90f38a280fe04a26d0e61b5ca377976ed5d7f88bb064bd2e35  libm.so' 'bf39eca7d4357b699d59077078c657c5af428b0e57d5dd7835c3d0f915e801bf  strip' '1734564701d39db213d6fe9c8f2cff16b82b28939fb1418348de479b41b7ac72  ugen' '34a6fff6e693f8c9505777d2860b4795fe97a01e89ce8616f4a5b624b11c451d  ujoin' 'bc85b7963ac978af5a8c5902d1c3b868c01b09839c4f7e5c36a77960cbf61744  uld' '96ea21c084f4d4765562cd030ba2c9f314f5aefdd180b82d22e1ab5126fca913  umerge' '4e11956bdce9cac4c2934320cb29c55d1f3d3a0281ee594fafa5ebec88df4dd5  uopt' '7fa9be3c14bfe854bb539312af5f4f40c29b975996bdd6868f489f82fb427d5b  upas' 'f539dced35b1cfb8385a1431d7a7e0bc5a3223ea4c8347c884a9de850d89ab3b  usplit' | sha256sum -c - >/dev/null && touch .stamp

tools/ido-7.1/.stamp:
	$(Q)mkdir -p tools/ido-7.1 && curl -fsSL https://github.com/decompals/ido-static-recomp/releases/download/v1.2/ido-7.1-recomp-linux.tar.gz -o tools/ido-7.1.tar.gz && echo '0d411696e178fcca34c31c3bf02011b928d7fd9c1fa7f8bf45070e0781b58e15  tools/ido-7.1.tar.gz' | sha256sum -c - >/dev/null && tar -xzf tools/ido-7.1.tar.gz -C tools/ido-7.1 NCC acpp as0 as1 cc cfe edgcpfe err.english.cc ugen ujoin uld umerge uopt upas usplit && rm -f tools/ido-7.1.tar.gz && cd tools/ido-7.1 && printf '%s\n' 'd886205c468987e49d1b294cc01c3d6bc886a879f4babb2f5035728d1df6029b  NCC' 'fad6d749179e4c037ebdca99687fed6d759d37ab070a419a3362daabd9e82d79  acpp' '6734d45b9b92de4766dda32b9da88148e5445f3c1a7ea4862b2cd3dec9991b9c  as0' '52160d61a732d209eed15e0ce6736eee23118e1c34ca5b9ec61474fe1a4011e3  as1' 'd886205c468987e49d1b294cc01c3d6bc886a879f4babb2f5035728d1df6029b  cc' 'c264f0c1f3ece0d15c2cd2ff73fff20381e98ed09f630c8087e24010e2a5ce1a  cfe' 'a2505f76d1e225fc6173459214ba5a200ae45dbbfd58c68930570dadaa853806  edgcpfe' '1baa78a42fe732318b907b39e54ba602d7733b179995ba25f02a800d73638fea  err.english.cc' 'a8bcc5d4dad3b67428cde0dac6002c1e1ef3f98ea69746ff05300cdab913d227  ugen' '208bc5c76b64774ec2cfb29780f78cb3a4ecfbb143a74ca2c6c776a9f2c23e95  ujoin' 'c3386ae712ae203e1aafb0a1f042f098a2a5e4c8336b213329c525dd4ec43036  uld' 'c2700570d04abd42634e567573d5a6ca983c27bb85ca965c845eb3b9cc6a3761  umerge' 'b21294d653fa414ba97413dc2e17c17bb417f7699166b330ed00a6a3723f03a5  uopt' 'bfac232de2073a72e93d2836eea2c41e52f99252f973af4f94bc675088929495  upas' '83f0f4d50162e4f70503c2589cb3290b8ea252fa072ce7684e659dc061a0208e  usplit' | sha256sum -c - >/dev/null && touch .stamp


# The matching build rules using CakeUnbakeFramework helpers: project facts live above them
# and each version's facts live in versions/<version>/text_sizes.mk.
#
# make check             builds every version ROM from the committed sources and verifies its SHA-1.
# make check CHECK=tree  verifies only that the committed generated files are present (no ROMs needed).
# make extract           splits every baserom into asm/<version>/ with splat; a data file's section is its stand-in's.
#                        A build extracts a version that has no asm/<version>/ yet on its own.
# make nm                (or NON_MATCHING=1) links one ROM per version with every draft compiled in (see below).
# make V=1               echoes every command; JOBS (local.mk) sets the parallel jobs.
# local.mk (machine-local, gitignored) may override tools: compilers, CAKEUNBAKE, CCPY, MKTOOLS (the folder
# of the CakeUnbakeFramework build helpers), SPLAT, CPP...
SHELL := /bin/sh
.SUFFIXES:
.DELETE_ON_ERROR:
.SECONDARY:
.SECONDEXPANSION:
.DEFAULT_GOAL := all
Q = $(if $(filter 1,$(V)),,@)
CHECK ?= rom
-include local.mk
ifneq ($(JOBS),)
ifeq ($(filter -j% --jobserver%,$(MAKEFLAGS)),)
MAKEFLAGS += -j$(JOBS)
endif
endif
ifeq ($(CHECK),rom)
CAKEUNBAKE ?= cakeunbake
ifndef MKTOOLS
MKTOOLS := $(shell $(CAKEUNBAKE) helpers 2>/dev/null)
endif
ifeq ($(strip $(MKTOOLS)),)
$(error MKTOOLS is not set: install cakeunbake from requirements.txt or set MKTOOLS in local.mk)
endif
ifndef CCPY
CC_CACHE := $(shell $(CAKEUNBAKE) helpers --cc-cache 2>/dev/null)
ifeq ($(strip $(CC_CACHE)),)
$(error CCPY is not set: install cakeunbake from requirements.txt or set CCPY in local.mk)
endif
CCPY := python3 -I $(CC_CACHE)
endif
PPUNIT ?= $(CCPY) --unit ''
endif
HOSTCC ?= cc

# ---------------------------------------------------------------- paths and facts
# build/<version>/<source path>.o is a matching object; build/nmraw/<version>/ holds the objects of a NON_MATCHING
# compile and build/nm/<version>/ the ones the NM link uses. The version is the first path word that is neither.
ver = $(firstword $(filter-out nm nmraw,$(subst /, ,$1)))
src = $(patsubst $(call ver,$1)/%,%,$(patsubst nmraw/%,%,$(patsubst nm/%,%,$1)))
# The [file] row of a source: its own path, else its longest directory with a row (FILE.<key> names its toolchain).
parents = $(if $(findstring /,$1),$(dir $1) $(call parents,$(patsubst %/,%,$(dir $1))))
row = $(firstword $(foreach k,$1 $(call parents,$1),$(if $(FILE.$k),$k)))
# Looked up once per source and once per target stem: make reads each object's row many times (its flags, its
# passes) for every version. Only the row is kept so: a value that holds a target-specific variable (FSPLIT) is not.
rowof = $(if $(filter undefined,$(origin ROWOF.$1)),$(eval ROWOF.$1 := $(call row,$1)))$(ROWOF.$1)
ROW = $(if $(filter undefined,$(origin ROW@$*)),$(eval ROW@$* := $(call rowof,$(call src,$*))))$(ROW@$*)
# A row's toolchain and flags: the toolchain's flags and the project's, less the row's OMIT, plus the row's own.
TC = $(or $(FILE.$(ROW)),$(TOOLCHAIN))
CPPFLAGS = $(strip $(CPPFLAGS_$(TC)) $(CPPFLAGS.$(ROW)))
CFLAGS = $(strip $(filter-out $(OMIT.$(ROW)),$(CFLAGS_$(TC))) $(CFLAGS.$(ROW)))
HILO = $(HILO.$(ROW))
UNRELOC = $(UNRELOC.$(ROW))
DEFINES = -D$(VMACRO_$(call ver,$*)) $(if $(filter nmraw/%,$*),-D$(NM_DEFINE))
INCLUDES = -Iinclude -I$(dir $<)
ASINC = -Iasm/$(call ver,$*)
# Every version macro for the assembler, 1 for the version built and 0 for the others: library assembly keeps the
# lines its versions disagree on in `.if VERSION_A || VERSION_B` blocks
ASDEFS = $(foreach w,$(VERSIONS),--defsym $(VMACRO_$(w))=$(if $(filter $(w),$(call ver,$*)),1,0))
# Each version's facts (VMACRO_, SHA1_, ROM0_, ROM_SECTIONS_) and the size each object's .text has in the ROM: a
# compiler may pad the section past its last function, and a zero tail past that size is cut before the object links.
-include $(VERSIONS:%=versions/%/text_sizes.mk)
# Compare each object's last successful size with its own target-specific value during second expansion.
# A shared text_sizes.mk timestamp would rebuild every object; removed sizes must also invalidate the old trim.
text_size_changed = $(if $(filter x$(TEXTSIZE),x$(file <$@.textsize)),,text-size-changed)
.PHONY: text-size-changed
text-size-changed:
TRIM_TEXT = $(CCPY) --trim

.PHONY: all check extract
all: check
ifeq ($(CHECK),tree)
check:
	$(Q)for f in Makefile $(NAME).ld include/include_asm.h $(VERSIONS:%=versions/%/splat.yaml); do test -s $$f || { echo "$$f is missing" >&2; exit 1; }; done
else ifeq ($(CHECK),rom)
check: $(VERSIONS:%=build/%/$(NAME).z64)
else
$(error CHECK must be rom or tree)
endif

# ---------------------------------------------------------------- extraction
# A data file holds the ROM bytes from its symbol to the next one, in the section its stand-in names: its own
# section line goes, no .align asks more than its first address has (alignment counts from the section start),
# and a .double, which the assembler would align, is written as its two words.
DATA_SED := -e '/^\.section /d' -e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8})([0-9A-F]{8}) \*/\s*)\.double .*@\1.word 0x\2, 0x\3@'
# An instruction splat marks handwritten (a 64-bit load in 32-bit code, a coprocessor move) is written as the word it
# is: the assembler would expand or re-encode it. So is a 64-bit load, store or divide with no symbol operand: under
# the 32-bit ABI the assembler expands it into several instructions; one with a %lo(symbol) operand keeps the
# relocation on the word, whose low half the link fills. A `b` is spelled as the branch its word is: an
# assembler may encode `b` as either beq or bgez. A handwritten line that carries a relocation (%hi, %lo, %gp_rel)
# keeps its symbol: as a .word the link has no operand to fill, and the %lo of a lui/addiu pair is left unpaired.
CODE_SED := -e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/\s*)[^%]*/\* handwritten instruction \*/$$@\1.word 0x\2@' \
	-e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{4})[0-9A-F]{4} \*/\s*)(ld|sd|ldl|ldr|sdl|sdr|lld|scd)\s[^%]*%lo\(([A-Za-z0-9_.]+)\).*@\1.reloc ., R_MIPS_LO16, \4\n    .word 0x\20000@' \
	-e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/\s*)(ld|sd|ldl|ldr|sdl|sdr|lld|scd|ddiv|ddivu)\s[^%]*$$@\1.word 0x\2@' \
	-e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} 1000[0-9A-F]{4} \*/\s*)b(\s+)@\1beq\2$$zero, $$zero, @' \
	-e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} 0401[0-9A-F]{4} \*/\s*)b(\s+)@\1bgez\2$$zero, @'
# One extraction per input: a version whose baserom, splat.yaml, symbol_addrs.txt, splat and extract recipe are those of its last
# extraction (build/.extract-key-<v>) is not split again, so a build or probe extracts only a version whose inputs it changed.
# `make extract-force-<v>` (or removing asm/<v>/.extracted) splits regardless. One recipe, no sub-make (parallel sub-makes raced
# on remaking the included files). Bump rev1 when the recipe changes.
export EXTRACT_RECIPE := rev1 $(DATA_SED) $(CODE_SED)
EXTRACT_KEY = { cat roms/baserom.$*.z64 versions/$*/splat.yaml versions/$*/symbol_addrs.txt; $(SPLAT) --version 2>&1; printf %s "$$EXTRACT_RECIPE"; } | sha1sum | cut -d" " -f1
# asm/<v>/.extracted has only the ROM as prerequisite: a rebase that changed symbol_addrs.txt or splat.yaml left stale asm. A version whose
# two files differ from build/.extract-src-<v> (or have no record) gets the phony extract-stale: the full key is checked once, then recorded.
SRC_KEY = cat versions/$*/splat.yaml versions/$*/symbol_addrs.txt 2>/dev/null | sha1sum | cut -d" " -f1
.PHONY: extract-stale
$(foreach v,$(VERSIONS),$(if $(wildcard build/.extract-key-$(v)),$(if $(filter $(shell cat versions/$(v)/splat.yaml versions/$(v)/symbol_addrs.txt 2>/dev/null | sha1sum | cut -d" " -f1),$(shell cat build/.extract-src-$(v) 2>/dev/null)),,$(eval asm/$(v)/.extracted: extract-stale))))
# asm/<v>/.extracted holds the hash of the facts it was made from; an object of other facts is refused (an empty mark is not checked).
$(foreach v,$(VERSIONS),$(eval FACTS_NOW_$(v) := $(shell cat versions/$(v)/symbol_addrs.txt versions/$(v)/splat.yaml 2>/dev/null | sha1sum | cut -d' ' -f1)))
extract: $(VERSIONS:%=extract-%)
extract-force-%:
	$(Q)rm -f build/.extract-key-$* && $(MAKE) --no-print-directory extract-$*
# Records the inputs asm/<v>/ holds the extraction of (the tool that extracts runs it too).
extract-stamp-%:
	$(Q)mkdir -p build && { $(EXTRACT_KEY); } > build/.extract-key-$* && { $(SRC_KEY); } > build/.extract-src-$*
extract-%:
	$(Q)mkdir -p build; flock build/.extract-lock-$* $(MAKE) --no-print-directory extract-do-$*
# keep_dates.py gives a file splat wrote again with the same bytes its old date back; fill_data.py rewrites each data
# file as its ROM slice (splat drops string padding, a partial last word and whole tiny pieces).
extract-do-%:
	$(Q)mkdir -p build; if test -f asm/$*/.extracted && test "$$($(EXTRACT_KEY))" = "$$(cat build/.extract-key-$* 2>/dev/null)"; then rm -f build/.extract-run-$*; echo "extract-$*: inputs unchanged, not split again (make extract-force-$* splits)"; { $(SRC_KEY); } > build/.extract-src-$*; else touch build/.extract-run-$*; fi
	$(Q)test -e build/.extract-run-$* || exit 0; python3 -I $(MKTOOLS)/keep_dates.py asm build save $*
	$(Q)test -e build/.extract-run-$* || exit 0; $(SPLAT) split versions/$*/splat.yaml
	$(Q)test -e build/.extract-run-$* || exit 0; find asm/$* \( -name '*.data.s' -o -name '*.rodata.s' \) | while read f; do \
		case $$(grep -m1 -oE '^ */\* [0-9A-F]+ [0-9A-F]{8}' "$$f" | tail -c 2) in \
		0*) c='';; 8*) c='s/^\.align [4-9]/.align 3/';; [4C]*) c='s/^\.align [3-9]/.align 2/';; \
		[26AE]*) c='s/^\.align [2-9]/.align 1/';; *) c='s/^\.align [1-9]/.align 0/';; esac; \
		sed -E $(DATA_SED) -e "$$c" "$$f" > "$${f%.*.s}.s" && rm "$$f"; done
	$(Q)test -e build/.extract-run-$* || exit 0; python3 -I $(MKTOOLS)/fill_data.py asm roms versions/$* $*
	$(Q)test -e build/.extract-run-$* || exit 0; find asm/$*/nonmatchings -name '*.s' -exec sed -i -E $(CODE_SED) {} +
	$(Q)test -e build/.extract-run-$* || exit 0; printf '%s\n' $(FACTS_NOW_$*) > asm/$*/.extracted
	$(Q)test -e build/.extract-run-$* || exit 0; python3 -I $(MKTOOLS)/keep_dates.py asm build restore $*
	$(Q)test -e build/.extract-run-$* || exit 0; { $(EXTRACT_KEY); } > build/.extract-key-$* && { $(SRC_KEY); } > build/.extract-src-$* && rm -f build/.extract-run-$*
# An object assembles extracted files its source only names through a macro: every object follows the extraction.
asm/%/.extracted: | roms/baserom.%.z64
	+$(Q)$(MAKE) --no-print-directory extract-$*

# ---------------------------------------------------------------- what make reads before any date
# Both run before make reads a directory of build/: make keeps the listing it first read, so a stamp the sweep removes
# later would still look present. asm_deps.py: every object depends on the extracted files its INCLUDE_ASM,
# INCLUDE_RODATA and INCLUDE_DATA lines name (build/asm.deps). stamp_sweep.py: a stamp or object whose inputs' bytes
# changed while its date did not (a tree copied, rebased or fast-forwarded) is dated long ago or removed. Only the
# top-level make sweeps: a recursive one (extract-<v> from a recipe) would drop an object its parent is about to link.
ifeq ($(CHECK),rom)
$(shell mkdir -p build)
$(shell python3 -I $(MKTOOLS)/asm_deps.py asm build src build/asm.deps $(VERSIONS))
-include build/asm.deps
$(if $(filter 0,$(MAKELEVEL)),$(shell python3 -I $(MKTOOLS)/stamp_sweep.py build sweep $(VERSIONS) >&2))
endif
# The link script names every object, so no rule here lists a file: build/<version>/objs.mk is its list, made again
# (and make restarted) only when the script changes.
build/%/objs.mk: $(NAME).ld
	$(Q)mkdir -p $(@D)
	$(Q){ printf 'OBJS_$* :='; $(CPP) -P -undef -D$(VMACRO_$*) $< | grep -oE '[[:alnum:]_./+-]+[.]o' | sort -u | sed 's@^@ build/$*/@' | tr -d '\n'; echo; } > $@
ifeq ($(CHECK),rom)
-include $(VERSIONS:%=build/%/objs.mk)
endif
-include $(foreach v,$(VERSIONS),$(OBJS_$(v):.o=.d))

# ---------------------------------------------------------------- objects
# An object follows the text its source preprocesses to, not the time its headers were written: the .i is replaced only
# when its bytes change, so a header edit that leaves a source's text alone preprocesses that source again and compiles
# nothing. The stamp (.i.ok) carries the header times; the object compiles when its .i is newer than it or another input
# (the extraction, the text size) changed, else it is only touched. A row's flags that change remake the objects it
# reaches: each object keeps the flags it was made with beside it (`.flags`, `.i.ok.flags`) and, when its own flags
# differ, make sees one more prerequisite that is out of date. hdrkey (the compile key of a unit: the .i without the
# declarations it never names) and stamprec (the input record each made output appends to build/.inputs.log) are
# small C tools; without a C compiler the .i is compared byte for byte and the python record runs instead.
HDRKEY := build/hdrkey
STAMPREC := build/stamprec
build/hdrkey build/stamprec: build/%: $(MKTOOLS)/%.c
	$(Q)mkdir -p build
	$(Q)$(HOSTCC) -O2 -o $@ $< 2>/dev/null || rm -f $@
RECORD = { [ -x $(STAMPREC) ] && $(STAMPREC) record $(1); } || python3 -I $(MKTOOLS)/stamp_sweep.py build record $(1)
shq = '$(subst ','\'',$(1))'
CC_FLAGS = $(TC) $(CC_$(TC)) $(CFLAGS) $(ASFLAGS) $(DEFINES) $(FSPLIT)
PP_FLAGS = $(TC) $(CPPFLAGS) $(DEFINES)
same_flags = $(and $(findstring $(1),$(2)),$(findstring $(2),$(1)))
flags_changed = $(if $(wildcard $@.flags),$(if $(call same_flags,$(CC_FLAGS),$(file <$@.flags)),,flags-changed))
pp_flags_changed = $(if $(wildcard $@.flags),$(if $(call same_flags,$(PP_FLAGS),$(file <$@.flags)),,flags-changed))
.PHONY: flags-changed
flags-changed:
build/%.i.ok: $$(call src,$$*) $$(pp_flags_changed) | $(STAMPS) $(HDRKEY) $(STAMPREC)
	$(PREPROCESS_$(TC))
# The extracted files an object assembles are an input by their bytes (`.asm`, their sum before the object is made; a
# make that extracts as it builds reads dates it cached): a different sum removes the object. The object rule's one
# command (stamprec `object`, else cc_cache.py's): the extracted facts it was made from, whether it stands, the compile
# (COMPILE_<toolchain>) when it does not, the flags/size/sum files and the input record.
OBJECT_ARGS = $@ asm/$(call ver,$*) $(FACTS_NOW_$(call ver,$*)) $(call shq,$(filter-out %.i.ok,$?)$(flags_changed)) $(call shq,$(TEXTSIZE)) \
	$(call shq,$(CC_FLAGS)) $(STAMPREC) $(filter-out %/.extracted,$(filter asm/%,$^)) -- $(COMPILE_$(TC))
build/%.o: build/%.i.ok asm/$$(call ver,$$*)/.extracted $$(text_size_changed) $$(flags_changed) | $(STAMPS) $(STAMPREC)
	$(Q)if [ -x $(STAMPREC) ]; then exec $(STAMPREC) object $(OBJECT_ARGS); fi; exec $(CCPY) --object $(OBJECT_ARGS)
# A hand-written .s source is preprocessed first (its #include and #if VERSION_ lines); its .d names the headers.
build/%.s.o: $$(call src,$$*).s $$(text_size_changed) | $(STAMPS)
	$(Q)mkdir -p $(@D)
	$(Q)$(CPP) -P -undef -x assembler-with-cpp $(AS_CPPFLAGS) -D$(VMACRO_$(call ver,$*)) -Iinclude -I$(dir $<) \
	-MMD -MP -MT $@ -MF $(@:.o=.d) $< -o $(@:.o=.pp.s)
	$(Q)$(AS) $(ASFLAGS) $(ASDEFS) $(ASINC) -Iinclude $(@:.o=.pp.s) -o $@
	$(Q)$(if $(TEXTSIZE),$(TRIM_TEXT) $@ $(TEXTSIZE))
	$(Q)printf '%s\n' '$(TEXTSIZE)' > $@.textsize
build/%.bin.o: asm/%.bin
	$(Q)mkdir -p $(@D)
	$(Q)$(OBJCOPY) -I binary -O elf32-tradbigmips -B mips $< $@
# splat writes a binary piece while it extracts the version.
asm/%.bin: | asm/$$(call ver,$$*)/.extracted
	$(Q)test -f $@ || { echo "$@ is missing: run make extract-$(call ver,$*)" >&2; exit 1; }

# ---------------------------------------------------------------- the ROM
# The whole ROM links once per version, from build/<version>/, so object paths in the script stay short.
build/%/link.ld: $(NAME).ld
	$(Q)mkdir -p $(@D)
	$(Q)$(CPP) -P -undef -D$(VMACRO_$*) $< > $@
# Every fact of symbol_addrs.txt and aliases.txt and every name splat left undefined, PROVIDEd: what no object defines
# (data outside the ROM). So is every name splat made up (LABEL) that the extracted assembly or a preprocessed source
# spells, at the address the name carries: a .L label the assembler keeps out of the object, or a label inside bytes
# a C file compiles. Every object of the version is a prerequisite (the .i/.s the grep reads are complete once it is
# built) but never an input of the sed.
build/%/undefined_syms.ld: versions/%/symbol_addrs.txt build/%/undefined_syms_auto.txt build/%/undefined_funcs_auto.txt asm/%/.extracted $$(wildcard versions/$$*/aliases.txt)
	$(Q)sed -nE 's/^([A-Za-z_.][A-Za-z0-9_.$$]*)[[:space:]]*=[[:space:]]*(0x[0-9A-Fa-f]+);.*/PROVIDE(\1 = \2);/p' $(filter-out %.o,$^) > $@
	$(Q)grep -rhoE --include='*.s' --include='*.i' '$(LABEL)[0-9A-F]{8}\b' asm/$* build/$* | sort -u | sed -E 's/^($(LABEL)(.*))$$/PROVIDE(\1 = 0x\2);/' >> $@
# The objects are prerequisites of each version's list by a plain rule, not by the pattern rule's second expansion:
# GNU make 4.4.1 segfaults expanding $(OBJS_$*) there once build/<v>/undefined_syms_auto.txt exists.
$(foreach v,$(VERSIONS),$(eval build/$(v)/undefined_syms.ld: $(OBJS_$(v))))
# splat writes these while it extracts the version.
build/%/undefined_syms_auto.txt build/%/undefined_funcs_auto.txt: | asm/%/.extracted
	$(Q)test -f $@ || { echo "$@ is missing: run make extract-$*" >&2; exit 1; }
# IDO marks the 64 bit arithmetic helpers as MIPS III without tagging the
# 32 bit ABI. GNU ld otherwise rejects them alongside the O32 game objects.
build/%/$(NAME).elf: $$(OBJS_$$*) build/%/link.ld build/%/undefined_syms.ld
	$(Q)cd build/$* && $(LD) --no-warn-mismatch -T link.ld -o $(NAME).elf
build/%/$(NAME).bin: build/%/$(NAME).elf
	$(Q)$(OBJCOPY) $(ROM_SECTIONS_$*) -O binary --gap-fill 0 $< $@
build/%/$(NAME).z64: build/%/$(NAME).bin roms/baserom.%.z64
	$(Q){ head -c $(ROM0_$*) roms/baserom.$*.z64; cat $<; } > $@
	$(Q)truncate -s $$(wc -c < roms/baserom.$*.z64) $@
	$(Q)test "$$(sha1sum < $@ | cut -d' ' -f1)" = $(SHA1_$*) || { echo "$@: SHA-1 is not $(SHA1_$*)" >&2; exit 1; }

# ---------------------------------------------------------------- NON_MATCHING
# make NON_MATCHING=1 (or make nm): every draft compiles in (-D$(NM_DEFINE)) and one ROM per version links under
# build/nm/<version>/. The drafts compile into a second tree build/nmraw/<version>/ with the matching build's rules
# and flags. A unit whose NON_MATCHING object keeps the unit's size (nm_pick.py: the same sections, a text no longer
# than the ROM's, zero-filled to it) takes the matching object's place in the link; any other unit keeps its matching
# object. The ROM so keeps its size and every unit's address, and matches no SHA-1, so nothing here checks one.
# build/nm/<version>/report.txt names the units whose draft is in (and how many symbols move in them) and the ones
# left out (and the section that grew).
ifneq ($(NM_DEFINE),)
ifeq ($(NON_MATCHING),1)
.DEFAULT_GOAL := nm
endif
.PHONY: nm
nm: $(VERSIONS:%=build/nm/%/$(NAME).z64)
$(foreach v,$(VERSIONS),$(eval OBJS_nm_$(v) := $(patsubst build/$(v)/%,build/nm/$(v)/%,$(OBJS_$(v)))))
-include $(foreach v,$(VERSIONS),$(patsubst build/$(v)/%,build/nmraw/$(v)/%,$(OBJS_$(v):.o=.d)))
# A raw object follows the extracted files its matching twin names, and takes the same text sizes.
ifeq ($(CHECK),rom)
$(shell sed -E 's@^build/@build/nmraw/@' build/asm.deps > build/asm-nmraw.deps.$$$$ && mv build/asm-nmraw.deps.$$$$ build/asm-nmraw.deps)
-include build/asm-nmraw.deps
$(shell cat $(VERSIONS:%=versions/%/text_sizes.mk) | sed -nE 's@^build/@build/nmraw/@p' > build/text_sizes_nmraw.mk.$$$$ && mv build/text_sizes_nmraw.mk.$$$$ build/text_sizes_nmraw.mk)
-include build/text_sizes_nmraw.mk
endif
build/nm/%.o: build/nmraw/%.o build/%.o
	$(Q)mkdir -p $(@D)
	$(Q)python3 -I $(MKTOOLS)/nm_pick.py $^ $@ $(OBJCOPY) $(LD)
# An assembly or binary piece is the matching build's.
build/nm/%.s.o: build/%.s.o
	$(Q)mkdir -p $(@D)
	$(Q)cp -p $< $@
build/nm/%.bin.o: build/%.bin.o
	$(Q)mkdir -p $(@D)
	$(Q)cp -p $< $@
# Static pattern rules: build/%/link.ld would also match build/nm/<version>/link.ld and write an empty script.
$(VERSIONS:%=build/nm/%/link.ld): build/nm/%/link.ld: build/%/link.ld
	$(Q)mkdir -p $(@D)
	$(Q)cp $< $@
$(VERSIONS:%=build/nm/%/undefined_syms.ld): build/nm/%/undefined_syms.ld: build/%/undefined_syms.ld
	$(Q)mkdir -p $(@D)
	$(Q)cp $< $@
# A draft may define a name that this version's ROM keeps as data, or the other way round: the first definition in link
# order wins and link.err lists every such name; any other link error stops the build.
$(VERSIONS:%=build/nm/%/$(NAME).elf): build/nm/%/$(NAME).elf: $$(OBJS_nm_$$*) build/nm/%/link.ld build/nm/%/undefined_syms.ld
	$(Q)cd build/nm/$* && { $(LD) --no-warn-mismatch -T link.ld -o $(NAME).elf 2> link.err \
	|| $(LD) --no-warn-mismatch -T link.ld --allow-multiple-definition -o $(NAME).elf 2>> link.err; } \
	|| { cat build/nm/$*/link.err >&2; exit 1; }
$(VERSIONS:%=build/nm/%/$(NAME).bin): build/nm/%/$(NAME).bin: build/nm/%/$(NAME).elf
	$(Q)$(OBJCOPY) $(ROM_SECTIONS_$*) -O binary --gap-fill 0 $< $@
$(VERSIONS:%=build/nm/%/$(NAME).z64): build/nm/%/$(NAME).z64: build/nm/%/$(NAME).bin roms/baserom.%.z64
	$(Q){ head -c $(ROM0_$*) roms/baserom.$*.z64; cat $<; } > $@
	$(Q)truncate -s $$(wc -c < roms/baserom.$*.z64) $@
	$(Q)cat $(addsuffix .pick,$(OBJS_nm_$*)) 2>/dev/null | grep -v '^same ' | sort > build/nm/$*/report.txt; \
	echo "NM ROM $*: $$(grep -c '^draft' build/nm/$*/report.txt) unit(s) with drafts in," \
	"$$(grep -c '^left-out' build/nm/$*/report.txt) left out (build/nm/$*/report.txt)"
endif
