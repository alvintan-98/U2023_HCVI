include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

ADDON        := vi100
CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)
COPY_FILES   := $(wildcard *HUT.una) $(wildcard *HUT.uno) $(wildcard *HUTLIB*.err) README.txt

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/$(ADDON)/$(VI100_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/$(ADDON)/$(VI100_REVISION)  \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/$(LIB64) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/plugins/support/$(ADDON)/$(VI100_REVISION) \

LIBS += \
	-lVi100ConfigSupport \
    -lVi100SharkfinSupport

UTSO_LIBS += -lVi100ConfigSupport \
             -lVi100SharkfinSupport


include /vobs/lc-comp/cosmos/environment/make/hut.mk

