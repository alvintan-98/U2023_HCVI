include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)
COPY_FILES   := $(wildcard *HUT.una) README.txt

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/vi100/$(VI100_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/vi100/$(VI100_REVISION)  \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../../../$(ARCH_NAME)/plugins/support/vi100/$(VI100_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../../../$(ARCH_NAME)/$(LIB64) \

LIBS += \
	-lVi100ConfigSupport

UTSO_LIBS += -lVi100ConfigSupport

include /vobs/lc-comp/cosmos/environment/make/hut.mk

