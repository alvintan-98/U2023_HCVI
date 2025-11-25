include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDSmcMultiWaveDiags

CPPSOURCES := \
	$(LOCAL_DEST)/initMultiWaveDiag.o \
	$(LOCAL_DEST)/dcInterface.o \
	$(LOCAL_DEST)/taskMultiWaveDiag.o \
	$(LOCAL_DEST)/taskMultiWaveDCDiag.o \
	$(LOCAL_DEST)/taskMultiWaveACDiag.o \
	$(LOCAL_DEST)/CMultiWaveDiagTools.o

LIBS := \
	-lDMDDmm \
	-lDMDDevice \
	-lDMDServices \
	-lDMDServicesMultiWave \
	-lDMDDiagCommon \
	-ldiags \
	-lpthread

include /vobs/lc-comp/cosmos/environment/make/library.mk
