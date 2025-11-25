include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDSmcHDVICal

CPPOBJECTS := \
	$(LOCAL_DEST)/dcInterface.o \
	$(LOCAL_DEST)/CSCHDVITaskBase.o \
	$(LOCAL_DEST)/CSCHDVICalibrationTaskBase.o \
	$(LOCAL_DEST)/CSCHDVICSVSupport.o \
	$(LOCAL_DEST)/HDVICal/initHDVICal.o \
	$(LOCAL_DEST)/HDVICal/CSCHDVICalDataset.o \
	$(LOCAL_DEST)/HDVICal/CSCHDVICalUtilities.o \
	$(LOCAL_DEST)/HDVICal/CSCHDVICalibration.o \
	$(LOCAL_DEST)/HDVICal/CSCHDVIPASCalibration.o \
	$(LOCAL_DEST)/HDVICal/CSCHDVICalInfo.o

LIBS := \
	-lDMDDiagCommon \
	-lDMDDmm \
	-lpthread

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/library.mk
