include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS := -lhsi2x

CPPSOURCES   := $(wildcard *BUT.cpp)
UTSO_SOURCES := \
        $(wildcard *LIB.cpp)

CPPDEFS := -DTC -DFORCE -DPHASE_EXEC_LIB=1 -DDIAMOND_LINUX
CPPINCS := \
	-I$(BOOST_DIR)/include \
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
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/helios_sv3 \


COPY_FILES := $(wildcard *.una *.uno CaptureDataGold* *unison_config) README.txt

TEST_DEST := $(UNIT_TEST_DEST)/BUT/HSI2xBUT

LIBPATHS :=  \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(ARCH_NAME)/$(LIB)/vendor \
	-L$(ARCH_DEST)/plugins/idrivers/optional/serdes/hsi2x/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(ARCH_NAME)/plugins/idrivers/optional/serdes/hsi2x/$(HSI1X_REVISION) \
	-L$(ARCH_DEST)/plugins/support/helios_sv3/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(ARCH_NAME)/plugins/support/helios_sv3/$(HSI1X_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/but.mk



