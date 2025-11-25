include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDSmcMultiWaveCalVer

CPPOBJECTS := \
	$(LOCAL_DEST)/initMultiWaveCal.o \
	$(LOCAL_DEST)/dcInterface.o \
	$(LOCAL_DEST)/taskMultiWaveCalibrationDiag.o \
	$(LOCAL_DEST)/CMultiWaveDiagTools.o

LIBS := \
	-lDMDDmm \
	-lDMDDevice \
	-lDMDServices \
	-lDMDServicesMultiWave \
	-lDMDDiagCommon \
	-lDMDcscCommon \
	-ldiags \
	-lDMDSmcMultiWaveDiags \
	-lDMDIndependentMultiWave \
	-lDMDawt_dsp_cpp \
	-lDCVDatalog \
	-lidrivers \
	-lvars \
	-lTesterBus \
	-lCosmLib \
	-lpthread \
	-lxerces-c \
	-lxs_diags \
	-lexec \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/library.mk
