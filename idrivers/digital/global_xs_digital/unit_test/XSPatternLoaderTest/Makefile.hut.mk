include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := $(wildcard *HUT.cpp)

UTSO_SOURCES := $(wildcard *LIB.cpp)

COPY_FILES := $(wildcard *.err *.make *.qfc *.uno *.una) README.txt

UTSO_LIBS := -lxs_digital_support

CPPDEFS := -DC_PLUSPLUS -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB
CPPINCS := \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/support_lib/xs_digital \
	-I/vobs/idrivers/support_lib/xs_pattern_translator \
	-I/vobs/idrivers/support_lib/xs_digital/waveform_compiler \
	-I/vobs/idrivers/support_lib/include/xs \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/methods/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/diags/include \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
    -isystem $(BOOST_DIR)/include \

LIBPATHS:= \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \

UTSO_LIBS:= -lglobal_xs_digital

include /vobs/lc-comp/cosmos/environment/make/hut.mk

