include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *EutLIB.cpp)
COPY_FILES   := $(wildcard *EUT.err *EUT.uno)

LIBPATHS     := \
	-L$(ARCH_DEST)/plugins/idrivers/optional/digital/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/optional/digital/pd3x/$(PD3X_REVISION) \
	-L$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \

UTSO_LIBS:= \
	-lpd3x_digital \

CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/digital/pd3x_digital \
	-I/vobs/idrivers/support_lib/pd3x/runtime_manager \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk