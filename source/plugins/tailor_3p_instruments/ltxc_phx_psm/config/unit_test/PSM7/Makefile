include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
    configPhxPsm7EUT.cpp

UTSO_SOURCES := \
    configPhxPsm7Lib.cpp

COPY_FILES := $(wildcard *.err *.uno)

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
    -I/vobs/testscape/Source/IDrivers \
    -I/vobs/testscape/Source/IDrivers/Inventory \
    -I/vobs/testscape/Source/Core/StiUtil \
    -I/vobs/testscape/Source/Core/SolarisPort \
    -I/vobs/source/plugins/include \
    -I/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_psm/adriver/

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
