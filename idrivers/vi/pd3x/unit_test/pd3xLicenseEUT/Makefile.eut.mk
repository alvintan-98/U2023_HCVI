include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)
COPY_FILES   := $(wildcard *EUT.err *.una  unison_config.*)
UTSO_LIBS    := -lpd3x
LIBPATHS     := \
	-L$(ARCH_DEST)/plugins/idrivers/optional/vi/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/optional/vi/pd3x/$(PD3X_REVISION) \
	-L$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \

CPPDEFS := -DC_PLUSPLUS

UTSO_LIBS += \
	$(LICENSING_LIBRARY_ARGS)

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/vi/pd3x \
	-I/vobs/lc-comp/core \
	-I/vobs/release/include \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
