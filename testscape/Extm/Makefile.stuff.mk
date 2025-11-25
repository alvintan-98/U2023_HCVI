include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

target=linux

HOSTTYPE = UNIX
OEM_SRC = /vobs/testscape
export OEM_SRC
export HOSTTYPE

# instruct the libltxgpib.so library not to search for the native gpib lib (invoked via dltest et al)
LTX_GPIB_NATIVE_API=NONE
export LTX_GPIB_NATIVE_API

EXTM_DIR := $(OEM_SRC)/Extm/extm
DTDEST := $(EXTM_DIR)/ddp/tools
DTSRC := $(SOURCE_PATH)/DdpTools
QTLIB := $(OEM_SRC)/Lib/Qt/$(target)


# When you add new driver libraries below, add them also into the 
# /vobs/ltx_drivers/msd/etic/Makefile file.

LDFLAGS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/ltx_sys/rfftw/linux \
	-L/vobs/ltx_sys/fftw/linux \
	-lovi_g \
	-lhvvi_g \
	-ldsphr_g \
	-lhcovi_g \
	-ldighsb_g \
	-lawghsb_g \
	-lltxrfftw \
	-lltxfftw \
	-lqtmu_g \
	-lqfvi_g \
	-ldctm_g \
	-lddp_g \
	$(LIB_DDP_CORE) \
	-loem_g 

LDFLAGS += \
	-L/vobs/ltx_drivers/msd/lib \
	-Wl,-rpath='$$ORIGIN'/../../../$(LIB) \
	-lMsdPattern \
	-lMsdClassUtils \
	-lMsdMemUtils

LDFLAGS += \
	-L/vobs/ltx_drivers/ltxgpib/linux \
	-lltxgpib \
	-lm \
	-lpthread \
	-lnsl

LDFLAGS += -Wl,-rpath,'$$ORIGIN' 

LDEXTMFLAG = -lextm_g

INCDIRS = \
	-I$(IDRIVERS_PATH) \
	-I$(IDRIVERS_PATH)/Inventory \
	-I$(IDRIVERS_PATH)/DynamicDigital/Include \
	-I$(SOURCE_PATH)/Core/StepDll \
	-I$(SOURCE_PATH)/Core/SolarisPort \
	-I$(SOURCE_PATH)/Core/StiUtil \
	-I$(SOURCE_PATH)/Core/MathLib \
	-I/vobs/testscape \
	-I/vobs/testscape/Extm \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_drivers/msd/Core/Include \
	-I/vobs/ltx_mtp/evx_include \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/lc-comp/core -I/vobs/lc-comp/core/testerbus \
	-I/vobs/diags/include \
	-I/vobs/ltx_mtp \

CFLAGS = \
	-DWS6 \
	-fPIC \
	-fno-builtin

CFLAGS += \
	-DHOME_COMPILE \
	-DCX_WRAPPER

CPPFLAGS += -Wno-deprecated-declarations

CPPFLAGS += $(CDEBUG) ${CFLAGS}

SHARED_OPT = -shared
SHARED = $(SHARED_OPT)

DEFINES = \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \
	-DUNIX \
	-Dlinux \

CINCDEFS= $(INCDIRS) $(DEFINES)

EXTMCOMMONOBJS = \
	extm_common.o \
	extm_ddpmap.o

WRAPPERS = \
	extm/ovi/lib/extm_wrappers \
	extm/cx/lib/extm_wrappers \
	extm/hvvi/lib/extm_wrappers

OPENWRAPPERS = \
	extm/dighsb/lib	\
	extm/qtmu/lib \
	extm/qfvi/lib \
	extm/dctm/lib \
	extm/dighr/doc \
	extm/dighsb/doc \
	extm/hcovi/doc \
	extm/qfvi/doc \
	extm/awghr/doc \
	extm/awghsb/doc \
	extm/qtmu/doc \
	extm/dctm/doc \
	extm/dighr/inventory \
	extm/dighsb/inventory \
	extm/hcovi/inventory \
	extm/qfvi/inventory	\
	extm/awghr/inventory \
	extm/awghsb/inventory \
	extm/qtmu/inventory	\
	extm/dctm/inventory

DIR_TARGETS := \
	$(WRAPPERS:extm/%/lib/extm_wrappers=extm/%/lib) \
	$(WRAPPERS:extm/%/lib/extm_wrappers=extm/%/doc) \
	$(WRAPPERS:extm/%/lib/extm_wrappers=extm/%/inventory)

TARGETS = \
	extm/ovi/lib/libextm_g.so \
	$(WRAPPERS:extm/%/lib/extm_wrappers=%_syntax.o) \
	$(WRAPPERS)	\
	$(OPENWRAPPERS)

EXE_TARGETS := \
	extm/ovi/inventory/extm_inventory.rules \
	extm/ovi/inventory/extm_name_filter_bin

GCC_LIBS := $(wildcard /lib/libgcc_s.s*)
GCC_TARGETS := $(subst /lib/,extm/ovi/lib/,$(GCC_LIBS))

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable

prebuild:: $(DIR_TARGETS) $(GCC_TARGETS)

extm/ovi/lib/libgcc_s.s%: /lib/libgcc_s.s%
	$(copy-file)

postbuild:: $(TARGETS) $(EXE_TARGETS) install_uic_cfg install_objects

#############################

extm/%/inventory:
	$(MKDIR) -p $@

extm/%/lib:
	$(MKDIR) -p $@

extm/%/doc:
	$(MKDIR) -p $@

CX_UIC := $(wildcard cx_*.uic)
CX_UIC_TARGETS := $(addprefix extm/ovi/uic/,$(CX_UIC))
EXTMSTI := $(wildcard ExtmSti*.cfg)
EXTMSTI_TARGETS := $(addprefix extm/cx/bin/,$(EXTMSTI))

install_uic_cfg: $(CX_UIC_TARGETS) $(EXTMSTI_TARGETS)

extm/ovi/uic/%.uic: %.uic
	$(copy-file)

extm/cx/bin/%.cfg: %.cfg
	$(copy-file)

SYNTAX_TARGETS := \
	extm/ovi/lib/ovi_syntax.o \
	extm/cx/lib/cx_syntax.o \
	extm/hvvi/lib/hvvi_syntax.o \

install_objects: $(SYNTAX_TARGETS)

extm/ovi/lib/ovi_syntax.o: ovi_syntax.o
	$(copy-file)

extm/cx/lib/cx_syntax.o: cx_syntax.o
	$(copy-file)

extm/hvvi/lib/hvvi_syntax.o: hvvi_syntax.o
	$(copy-file)

extm/ovi/lib/libextm_g.so: extm_shared.o 
	$(CXX) $(MBITS) -o $@ $(SHARED) $(LDFLAGS) $<

extm/%/lib/extm_wrappers: extm_%_wrapper.o extm_%_status.o $(EXTMCOMMONOBJS)
	$(CXX) $(MBITS) -o $@ $(SHARED) $(LDFLAGS) $(LDEXTMFLAG) $^

%_syntax.o: %_syntax.c extm_%_wrapper.o extm_%_status.o extm_shared.o $(EXTMCOMMONOBJS)
	$(CC) $(MBITS) $(CFLAGS) $(CINCDEFS) $(SHARED) $(LDFLAGS) $(LDEXTMFLAG) $^  -o $@

%_syntax.c: %_syntax.def
	/vobs/release/$(ARCH_NAME)/com/extm $<

.SUFFIXES: .o .cpp
.cpp.o:
	$(PRECXX) $(CXX) $(MBITS) $(CFLAGS) $(CPPFLAGS) $(CXXFLAGS) $(WOPTIONS) $(CINCDEFS) -c -o $@ $<

.SUFFIXES: .o .c
.c.o:
	$(PRECXX) $(CC) $(MBITS) $(CFLAGS) $(CINCDEFS) -c -o $@ $<

RULES_COMPILER := /vobs/release/$(ARCH_NAME)/com/rules_compiler
NAME_FILTER_COMPILER := /vobs/ltx_sys/inventory/$(LOCAL_DEST)/name_filter_compiler

extm/ovi/inventory/extm_inventory.rules: extm_configurator_rules
	$(RULES_COMPILER) $< $@

extm/ovi/inventory/extm_name_filter_bin: extm_name_filter_list
	$(NAME_FILTER_COMPILER) -a2b $< $@

clean::
	rm -f lib*.so
	rm -f *_syntax.c
	rm -f *.o
	find . -name extm_wrappers_\* ! -name \*.so -exec rm -f  {} \;
	rm -rf dighr
	rm -rf dighsb
	rm -rf hcovi
	rm -rf qfvi
	rm -rf awghr
	rm -rf awghsb
	rm -rf qtmu
	rm -rf dctm
