include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := viPD3xBUT.cpp
UTSO_SOURCES := viPD3xLIB.cpp
COPY_FILES := viPD3xBUT.una README.txt
UTSO_LIBS  := -lpd3x
TEST_DEST := $(UNIT_TEST_DEST)/BUT/pd3xViBUT
LIBPATHS     := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(ARCH_NAME)/$(LIB)/vendor \
	-L$(ARCH_DEST)/plugins/idrivers/optional/vi/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(ARCH_NAME)/plugins/idrivers/optional/vi/pd3x/$(PD3X_REVISION) \
	-L$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(ARCH_NAME)/plugins/support/pd3x/$(PD3X_REVISION) \

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/but.mk
