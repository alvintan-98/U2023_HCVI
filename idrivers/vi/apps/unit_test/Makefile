include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	TestVi.cpp

UTSO_SOURCES := \
	TestViLib.cpp

COPY_FILES := $(wildcard *.err *.uno)

CPPDEFS := \
	-DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/ltx_drivers \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
