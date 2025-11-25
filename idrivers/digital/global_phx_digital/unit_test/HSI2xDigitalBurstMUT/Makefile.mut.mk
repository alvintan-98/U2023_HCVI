include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS := -lhsi_digital_support -lgx_digital_support -ld96_digital_support -UTLSupport


CPPSOURCES   := $(wildcard *MUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/support_lib/hsi_digital/burst \
	-I/vobs/idrivers/support_lib/hsi_digital/pattern \
	-I/vobs/idrivers/support_lib/hsi_digital/waveform_compile \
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
	-I/vobs/idrivers/support_lib/hsi_digital/pattern \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \


COPY_FILES := $(wildcard *LIB.err *MUT.qfc *.una *.uno *unison_config) README.txt

LIBPATHS :=  \
    -L$(ARCH_DEST)/plugins/support/hsi_digital/$(IDRIVERS_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/hsi_digital/$(IDRIVERS_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/mut.mk

