include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := Reddragon_rfCacheEUTLIB.cpp

COPY_FILES   := \
	Reddragon_rfCacheEUTLIB.utso \
	$(wildcard *.uno) \
	$(wildcard *.err) \
	$(wildcard *.err.*) \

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
	-lrfGenericCache \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
