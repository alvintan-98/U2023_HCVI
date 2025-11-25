include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDSmcDpin96Cal

CPPINCS := -I$(GPIB_DIR) \

CPPOBJECTS := \
	$(LOCAL_DEST)/initDpin96Cal.o \
	$(LOCAL_DEST)/dcInterface.o \
	$(LOCAL_DEST)/taskDpin96Cal.o \
	$(LOCAL_DEST)/CDPIN96PipelineCal.o \
	$(LOCAL_DEST)/CDCCalUtil.o \
	$(LOCAL_DEST)/CDCExtCal.o \
	$(LOCAL_DEST)/CDCResCal.o \
	$(LOCAL_DEST)/CDCAdcCal.o \
	$(LOCAL_DEST)/CDCVrefCal.o \
	$(LOCAL_DEST)/CDCCalCommon.o \
	$(LOCAL_DEST)/CDCGndLevelCal.o \
	$(LOCAL_DEST)/CDCDacCmpLevelCalParallel.o \
	$(LOCAL_DEST)/CDCDrvLevelCal.o \
	$(LOCAL_DEST)/CDCLevelFV16Cal.o \
	$(LOCAL_DEST)/CDCDrvLevelCalParallel.o \
	$(LOCAL_DEST)/CDCPpmuCalMV.o \
	$(LOCAL_DEST)/CDCPpmuCalFI.o \
	$(LOCAL_DEST)/CDCPpmuCalMI.o \
	$(LOCAL_DEST)/CDCPpmuCalMI_ls.o \
	$(LOCAL_DEST)/CSCDacCal.o \
	$(LOCAL_DEST)/CSCK2420Meter.o \
	$(LOCAL_DEST)/CDCPpmuCalMI_Comp.o \
	$(LOCAL_DEST)/CDCPpmuCalMI_Comp_ls.o \
	$(LOCAL_DEST)/CSCPathResistanceCal.o \
	$(LOCAL_DEST)/CDCDmmLevelChar.o

LIBS := \
	-lDMDacCalManager \
	-lDMDDmm \
	-lDMDDevice \
	-lDMDEEPROM \
	-lDMDServices \
	-lDMDDiags \
	-lDMDDiagCommon \
	$(ANTLR_DIR)/lib/libantlr.a \
	-lpthread \
	-lGpibWrapper \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/library.mk
