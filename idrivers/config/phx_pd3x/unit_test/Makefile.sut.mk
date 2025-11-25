include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := $(wildcard *SUT.cpp)

COPY_FILES := \
	$(wildcard SUT.una) \

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-isystem $(BOOST_DIR)/include \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/config/optional/PHX/pd3x/$(PD3X_REVISION) \
	-L$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \

LIBS := \
	-lLTXC_PHX_PD3x \
	-lPD3xCalSupport \
	-lInstrGeneric

#.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
