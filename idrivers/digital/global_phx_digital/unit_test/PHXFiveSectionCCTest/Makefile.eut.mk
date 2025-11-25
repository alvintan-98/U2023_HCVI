include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -ld96_digital_support -lPHXCCTestFiveSectionsAppsLIB.un
LIBPATHS  := -L$(LOCAL_DEST) -Wl,-rpath='$$ORIGIN' -Wl,-rpath='$$ORIGIN'/$(ARCH_NAME)

CPPSOURCES   := $(wildcard *EUT.cpp)

UTSO_SOURCES := \
	PHXCCTestFiveSectionsHUTLIB.cpp

UNSO_SOURCES := \
        PHXCCTestFiveSectionsAppsLIB.cpp

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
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
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/d96 \
	-I/vobs/idrivers/digital/global_dmd_digital \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \


COPY_FILES := $(wildcard *.err *.uno *.una *user_config) README.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
