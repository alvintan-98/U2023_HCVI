include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := viPD3xTestTime.cpp viPD3xTestTime8Slots.cpp
UTSO_SOURCES := viPD3xTestTimeLIB.cpp
COPY_FILES := viPD3xTestTime.una viPD3xTestTime8Slots.una PatStart.uno PatBattery.uno README.txt
UTSO_LIBS    := -lpd3x
LIBPATHS     := \
	-L$(ARCH_DEST)/plugins/idrivers/optional/vi/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/plugins/idrivers/optional/vi/pd3x/$(PD3X_REVISION) \
	-L$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/plugins/support/pd3x/$(PD3X_REVISION) \

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
