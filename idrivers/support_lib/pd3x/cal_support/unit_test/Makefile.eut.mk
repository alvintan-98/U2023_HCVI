include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := PD3xCalDataEUT.cpp
UTSO_SOURCES := PD3xCalDataLIB.cpp

CPPDEFS := \
	-DC_PLUSPLUS \

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/plugins/support/pd3x/$(PD3X_REVISION) \

LIBS := \
	-lPhxInfrastruc \

UTSO_LIBS := \
	-lPD3xRuntimeManager \

COPY_FILES := $(wildcard *.uno *unison_config *.xml)

include /vobs/lc-comp/cosmos/environment/make/eut.mk
