include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	CSCDpsCalADC.cpp \
	CSCDpsCalDac.cpp \
	CSCDpsCalILimit.cpp \
	CSCDpsCalIMeasure.cpp \
	CSCDpsCalNIST.cpp \
	CSCDpsCharacterise.cpp \
	CSCDpsCpDiag_16A_LoopHi.cpp \
	CSCDpsCpDiag_16A_LoopLo.cpp \
	CSCDpsCpDiag_2A.cpp \
	CSCDpsCpDiag_32A_Loop.cpp \
	CSCDpsCpDiagContinuity.cpp \
	CSCDpsCpDiagGangMode_16A.cpp \
	CSCDpsCpDiagGangMode_4A.cpp \
	CSCDpsCpDiagGangMode_8A.cpp \
	CSCDpsCpDiagGangMode.cpp \
	CSCDpsCpDiagIddq.cpp \
	CSCDpsCpDiagTr.cpp \
	CSCDpsDiagBaseClass.cpp \
	CSCDpsDiagCalDacMonotocity.cpp \
	CSCDpsDiagCurrentLimit.cpp \
	CSCDpsDiagCurrentMeasure.cpp \
	CSCDpsDiagForceVoltage.cpp \
	CSCDpsDiagGangMode_16A.cpp \
	CSCDpsDiagGangMode_4A.cpp \
	CSCDpsDiagGangMode_8A.cpp \
	CSCDpsDiagGangMode.cpp \
	CSCDpsDiagIddq.cpp \
	CSCDpsDiagMemTest.cpp \
	CSCDpsDiagPrintCal.cpp \
	CSCDpsDiagPrintCal.cpp \
	CSCDpsDiagReadFPGA.cpp \
	CSCDpsDiagSequencer.cpp \
	CSCDpsDiagSetGet.cpp \
	CSCDpsDiagSiteCtrl.cpp \
	CSCDpsDiagVerifyADC.cpp \
	CSCDpsManufactureSuppt.cpp \
	CSCDpsSeqTest.cpp \
	CSCDps_DUT_IO_Test.cpp \
	dcInterface.cpp \
	initDps16Cal.cpp \
	initDps16Diag.cpp \
	taskDps16Cal.cpp \
	taskDps16Diag.cpp \
	CSCDpsDiagCleanUpTest.cpp

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/diags/include \
	-I/vobs/diags/libdiags/thctl_DcvPmu \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/idrivers/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/diags/dps16 \
	-I/vobs/dmd/system/include/diags/common \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/system/include/hpmeter \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/system/include/dc \


CPPDEFS := \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DLINUX \
	-DADC_9_TO_10_5_CHANGE

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk

library:: $(CPPOBJECTS)

