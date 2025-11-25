include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := dmd_systemLIB.cpp systemDmdSyncLIB.cpp TestPinGroupLIB.cpp dmd_systemBusConnectLIB.cpp AdapterBoardValidationCheckLIB.cpp

COPY_FILES := $(wildcard *EUT.err *EUT.uno *Golden.txt)

CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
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
	-I/vobs/ltx_libs/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/utl_support \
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
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \

UTSO_LIBS := -lUTLSupport -lDMDServices -lTesterBus

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
