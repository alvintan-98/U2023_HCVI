include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := AT1xCalDataHUT.cpp
UTSO_SOURCES := AT1xCalDataLIB.cpp

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

COPY_FILES := $(wildcard *.una *README.txt)

LIBPATHS := \
    -L/vobs/release/$(ARCH_NAME)/plugins/support/at1x/$(AT1X_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../../release/$(ARCH_NAME)/plugins/support/at1x/$(AT1X_REVISION) \
    -Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/plugins/support/at1x/$(AT1X_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
