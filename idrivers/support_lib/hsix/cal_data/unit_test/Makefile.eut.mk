include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := HSI2xCalDataEUT.cpp
UTSO_SOURCES := HSI2xCalDataLIB.cpp

CPPDEFS := \
	-DC_PLUSPLUS \

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/plugins/support/hsix/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../plugins/support/hsix/$(HSI1X_REVISION) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/plugins/support/hsix/$(HSI1X_REVISION) \

COPY_FILES := $(wildcard *.uno *unison_config *.xml)

include /vobs/lc-comp/cosmos/environment/make/eut.mk
