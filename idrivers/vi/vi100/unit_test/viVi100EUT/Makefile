include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

ADDON := vi100
ifeq ($(origin EXTRA_FILES), undefined)
    EXTRA_FILES := viVi100EUTGoldAlarmReportGang1 viVi100EUTGoldAlarmReportGang2 viVi100EUTGoldAlarmReportGang3 viVi100EUTGoldAlarmReportGang4
else
    EXTRA_FILES += viVi100EUTGoldAlarmReportGang1 viVi100EUTGoldAlarmReportGang2 viVi100EUTGoldAlarmReportGang3 viVi100EUTGoldAlarmReportGang4
endif

CPPINCS := \
        -I/vobs/idrivers/include \
        -I/vobs/idrivers/include/dev \
        -I/vobs/lc-comp \
        -I/vobs/objects \

LIBPATHS := \
        -L$(ARCH_DEST)/plugins/support/$(ADDON)/$(VI100_REVISION) \
        -Wl,-rpath=$(ARCH_DEST)/plugins/support/$(ADDON)/$(VI100_REVISION) \

LIBS += \
        -lInstrGeneric \
        -lUTLSupport \
        -lVi100ConfigSupport

include /vobs/lc-comp/cosmos/environment/make/eut.mk