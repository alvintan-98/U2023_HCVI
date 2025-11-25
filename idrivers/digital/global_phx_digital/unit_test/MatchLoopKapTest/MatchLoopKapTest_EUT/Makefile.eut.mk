include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TEST_EXES   := 	LoopKapMatchTestEUT.ut \
		LoopKapMatchTestNullGXPinsEUT.ut \
		LoopKapMatchNegTestEUT.ut

UTSO_LIBS := -lmp_digital_support -lgx_digital_support -ld96_digital_support

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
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
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers/config/phx_mp1 \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/d96 \
	-I/vobs/idrivers/support_lib/mp_digital/burst_support \
	-I/vobs/idrivers/support_lib/mp_digital/pattern_support \
	-I/vobs/idrivers/support_lib/gx_digital/pattern \
	-I/vobs/idrivers/support_lib/gx_digital/burst_support \
	-I/vobs/idrivers/support_lib/gx_digital/pattern_support \
	-I/vobs/idrivers/support_lib/gx_digital/waveform_compile \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/utl_support \


COPY_FILES := $(wildcard *.err *.una *.uno *.gold) unison_config

LIBPATHS :=  \
    -L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

# Temporarily disabled helgrind for this test case unless
# it is either fixed or permanently removed from helgrind runs 
# (please see SPR 161604)
NO_HELGRIND := yes

include /vobs/lc-comp/cosmos/environment/make/eut.mk








