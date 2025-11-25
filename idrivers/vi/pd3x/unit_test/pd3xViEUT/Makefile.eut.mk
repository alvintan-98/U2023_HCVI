include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)
COPY_FILES   := $(wildcard *EUT.uno) $(wildcard *EUT.err)
UTSO_LIBS    := -lpd3x
LIBPATHS     := \
	-L$(ARCH_DEST)/plugins/idrivers/optional/vi/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/optional/vi/pd3x/$(PD3X_REVISION) \
	-L$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
