include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDSmcDibuDiag

CPPSOURCES := \
	initDibuDiag.cpp \
	dcInterface.cpp \
	taskDibuDiag.cpp \
	CSCBpmDiagSetGet-smc.cpp \
	CSCDibuCalBusTest.cpp \
	CSCDibuCalBusLeakageTest.cpp \
	CSCDibuDiagBaseClass-smc.cpp \
	CSCDibuDiagBpmVerify.cpp \
	CSCDibuDiagMisc.cpp \
	CSCDibuDiagSpiVerify.cpp \
	CSCDibuDiagVerify-smc.cpp \
	CSCDibuGeoAddr.cpp \
	CSCDibuGndSenseCheck.cpp \
	CSCDibuDmcDutClkTest.cpp \
	CSCDibuDiagI2C.cpp \
	CSCBpmFanDiag.cpp \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/diags/dibu \
	-I/vobs/dmd/system/include/diags/common \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/system/include/hpmeter \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/system/include/dc \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/diags/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/src/include \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \


CPPDEFS := \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DLINUX \
	-DADC_9_TO_10_5_CHANGE \
	-DNO_XML_SERIALIZATION

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

LIBS := \
	-lDMDDmm \
	-lDMDDevice \
	-lDMDServices \
	-lDMDDiagCommon \
	-lDMDcscCommon \
	-lDCVDatalog \
	-lidrivers \
	-lvars \
	-lTesterBus \
	-lCosmLib \
	-lpthread \
	-lxs_diags \
	-lexec \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
