include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DcCal

CPPINCS := \
	-I$(GPIB_DIR) \

CPPOBJECTS := \
	$(LOCAL_DEST)/CDCCalCommon.o \
	$(LOCAL_DEST)/CDCAdcCal.o \
	$(LOCAL_DEST)/CDCVrefCal.o \
	$(LOCAL_DEST)/CDCResCal.o \
	$(LOCAL_DEST)/CDCGndLevelCal.o \
	$(LOCAL_DEST)/CDCDrvLevelCal.o \
	$(LOCAL_DEST)/CDCLevelFV16Cal.o \
	$(LOCAL_DEST)/CDCDacCmpLevelCalParallel.o \
	$(LOCAL_DEST)/CDCDrvLevelCalParallel.o \
	$(LOCAL_DEST)/CDCPpmuCalMV.o \
	$(LOCAL_DEST)/CDCPpmuCalFI.o \
	$(LOCAL_DEST)/CDCPpmuCalMI.o \
	$(LOCAL_DEST)/CDCPpmuCalMI_ls.o \
	$(LOCAL_DEST)/CDCExtCal.o \
	$(LOCAL_DEST)/CSCVersionDcCal.o \
	$(LOCAL_DEST)/CParams.o \
	$(LOCAL_DEST)/CRedirect_cout.o \
	$(LOCAL_DEST)/CDCCalUtil.o \
	$(LOCAL_DEST)/dcInterface.o \
	$(LOCAL_DEST)/CSCK2420Meter.o \
	$(LOCAL_DEST)/initDpin96Cal.o \
	$(LOCAL_DEST)/taskDpin96Cal.o \
	$(LOCAL_DEST)/CSCCaldiagInit.o \
	$(LOCAL_DEST)/CSCDacCal.o \
	$(LOCAL_DEST)/CDCPpmuCalMI_Comp.o \
	$(LOCAL_DEST)/CDCPpmuCalMI_Comp_ls.o \
	$(LOCAL_DEST)/CSCPathResistanceCal.o \
	$(LOCAL_DEST)/CDCDmmLevelChar.o \
	$(LOCAL_DEST)/CDPIN96PipelineCal.o \

LIBS := \
	-lDMDacCalManager \
	-lDMDDmm \
	-lDMDDevice \
	-lDMDEEPROM \
	-lDMDServices \
	-lDMDDiagCommon \
	$(ANTLR_DIR)/lib/libantlr.a \
	-lpthread \
	-ldl \
	-lGpibWrapper \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \


include /vobs/lc-comp/cosmos/environment/make/library.mk
