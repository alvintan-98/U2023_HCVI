include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := AT1xCalApplicatorEUT.cpp
UTSO_SOURCES := AT1xCalApplicatorLIB.cpp

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

COPY_FILES := $(wildcard *.uno *unison_config *.xml)

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/support/at1x/$(AT1X_REVISION) \
    -Wl,-rpath-link=$(ARCH_DEST)/plugins/support/at1x/$(AT1X_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
