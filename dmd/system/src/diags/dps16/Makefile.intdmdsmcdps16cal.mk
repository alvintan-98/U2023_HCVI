include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := IntDMDSmcDps16Cal

CPPOBJECTS := \
	$(LOCAL_DEST)/initDps16Cal.o \
	$(LOCAL_DEST)/dcInterface.o \
	$(LOCAL_DEST)/taskDps16Cal.o \
	$(LOCAL_DEST)/CSCDpsDiagBaseClass.o \
	$(LOCAL_DEST)/CSCDpsCalADC.o \
	$(LOCAL_DEST)/CSCDpsCalDac.o \
	$(LOCAL_DEST)/CSCDpsCalILimit.o \
	$(LOCAL_DEST)/CSCDpsCalIMeasure.o \
	$(LOCAL_DEST)/CSCDpsCalNIST.o \
	$(LOCAL_DEST)/CSCDpsDiagPrintCal.o

LIBS := \
	-lDMDDmm \
	-lDMDServices \
	-lDMDDiagCommon \
	-ldiags \
	$(ANTLR_DIR)/lib/libantlr.a \
	-lpthread

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/library.mk
