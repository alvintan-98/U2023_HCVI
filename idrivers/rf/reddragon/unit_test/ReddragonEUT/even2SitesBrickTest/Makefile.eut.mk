include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT_*.cpp)
UTSO_SOURCES := TestReddragon2SitesLibEUT.cpp

COPY_FILES   := \
	TestReddragon2SitesLibEUT.utso \
	$(wildcard *EUT_*.uno) \
	$(wildcard *EUT_*.err.*) \
	RFCalSample.s2p \

CPPDEFS :=
CPPINCS := \
	-I/vobs/ltx_drivers \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \

LIBS := \
	-ldatabuffer \
	-lrfsupport \
	-lRedDragonSupport

UTSO_LIBS += \
	$(LICENSING_LIBRARY_ARGS)

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
