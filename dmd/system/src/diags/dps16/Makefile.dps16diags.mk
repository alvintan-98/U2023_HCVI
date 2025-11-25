include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDDps16Diags

CPPOBJECTS := \
	$(LOCAL_DEST)/CSCDpsCalADC.o \
	$(LOCAL_DEST)/CSCDpsCalDac.o \
	$(LOCAL_DEST)/CSCDpsCalILimit.o \
	$(LOCAL_DEST)/CSCDpsCalIMeasure.o \
	$(LOCAL_DEST)/CSCDpsCalNIST.o \
	$(LOCAL_DEST)/CSCDpsDiagPrintCal.o \
	$(LOCAL_DEST)/CSCDpsCharacterise.o \
	$(LOCAL_DEST)/CSCDpsDiagBaseClass.o \
	$(LOCAL_DEST)/CSCDpsDiagCalDacMonotocity.o \
	$(LOCAL_DEST)/CSCDpsDiagCurrentLimit.o \
	$(LOCAL_DEST)/CSCDpsDiagCurrentMeasure.o \
	$(LOCAL_DEST)/CSCDpsDiagForceVoltage.o \
	$(LOCAL_DEST)/CSCDpsDiagGangMode.o \
	$(LOCAL_DEST)/CSCDpsDiagGangMode_4A.o \
	$(LOCAL_DEST)/CSCDpsDiagGangMode_8A.o \
	$(LOCAL_DEST)/CSCDpsDiagGangMode_16A.o \
	$(LOCAL_DEST)/CSCDpsDiagIddq.o \
	$(LOCAL_DEST)/CSCDpsDiagMemTest.o \
	$(LOCAL_DEST)/CSCDpsDiagCleanUpTest.o \
	$(LOCAL_DEST)/CSCDpsDiagReadFPGA.o \
	$(LOCAL_DEST)/CSCDpsDiagSetGet.o \
	$(LOCAL_DEST)/CSCDpsDiagSequencer.o \
	$(LOCAL_DEST)/CSCDpsDiagSiteCtrl.o \
	$(LOCAL_DEST)/CSCDpsDiagVerifyADC.o \
	$(LOCAL_DEST)/CSCDpsManufactureSuppt.o \
	$(LOCAL_DEST)/CSCDpsCpDiagContinuity.o \
	$(LOCAL_DEST)/CSCDpsCpDiag_2A.o \
	$(LOCAL_DEST)/CSCDpsCpDiagGangMode_4A.o \
	$(LOCAL_DEST)/CSCDpsCpDiagGangMode_8A.o \
	$(LOCAL_DEST)/CSCDpsCpDiagGangMode_16A.o \
	$(LOCAL_DEST)/CSCDpsCpDiagGangMode.o \
	$(LOCAL_DEST)/CSCDpsCpDiag_16A_LoopLo.o \
	$(LOCAL_DEST)/CSCDpsCpDiag_16A_LoopHi.o \
	$(LOCAL_DEST)/CSCDpsCpDiag_32A_Loop.o \
	$(LOCAL_DEST)/CSCDpsCpDiagTr.o \
	$(LOCAL_DEST)/CSCDpsCpDiagIddq.o \
	$(LOCAL_DEST)/CSCDpsSeqTest.o \
	$(LOCAL_DEST)/CSCDps_DUT_IO_Test.o \

LIBS := \
	-lDMDDmm \
	-lDMDServices \
	-lDMDDiagCommon \
	-lpthread \
	-ldiags \
	$(ANTLR_DIR)/lib/libantlr.a

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/library.mk
