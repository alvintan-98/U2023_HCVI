include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
    tailorPsm1EUT.cpp

UTSO_SOURCES := \
    tailorPsm1Lib.cpp

COPY_FILES := $(wildcard *.err *.uno)

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
    -I/vobs/testscape/Source/IDrivers \
    -I/vobs/testscape/Source/IDrivers/Inventory \
    -I/vobs/testscape/Source/Core/StiUtil \
    -I/vobs/testscape/Source/Core/SolarisPort

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
