include /vobs/lc-comp/cosmos/environment/make/base.mk

#
#  The UTLSystemSupport.h and VirtArray.h are 
#  intentionally not copied over as they are
#  not intended for the 3PDI support.
#  See SPR 163274 and 163275
#
COPY_SOURCES := \
    DcvApiDiagSupport.h \
    UTL_BaseWrapper.h \
    UTLBurstSupport.h \
    UTLCommonBurstTypes.h \
    UTLCommonDigitalSupport.h \
    UTLCommonPatTypes.h \
    UTLFocusFrequencySupport.h \
    UTL_LevelsSupport.h \
    UTL_ModelSupport.h \
    UTLPatSetupSupport.h \
    UTLPatternSupport.h \
    UTLPatternTranslationSupport.h \
    UTLProgramSection.h \
    UTLSerMapIterSupport.h \
    UTLSyncReferenceSupport.h \
    UTLWaveformSupport.h \
    UTLWFCaptureSupport.h \

COPY_DEST    := $(TARGET_DEST)/3pdi/include/dev

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk
