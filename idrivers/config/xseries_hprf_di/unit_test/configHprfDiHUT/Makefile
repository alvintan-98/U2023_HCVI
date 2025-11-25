include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)
COPY_FILES   := $(wildcard *HUT.una) README.txt

LIBPATHS += \
	-L$(ARCH_DEST)/plugins/config/optional/Xseries/hprf_di/$(THOR_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/plugins/config/optional/Xseries/hprf_di/$(THOR_REVISION) \

UTSO_LIBS += -lLTXC_HPRF_DI \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
