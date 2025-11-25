include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
    Psm8EUT.cpp

UTSO_SOURCES := \
    Psm8Lib.cpp

COPY_FILES := $(wildcard *.err *.uno *.una)

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
    -I/vobs/testscape/Source/IDrivers \
    -I/vobs/testscape/Source/IDrivers/Inventory \
    -I/vobs/testscape/Source/Core/StiUtil \
    -I/vobs/testscape/Source/Core/SolarisPort \
    -I/vobs/source/plugins/include \
    -I/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_psm/adriver/

LIBS := -lplugins

.NOTPARALLEL: %.ut-out.txt

TEST_DIR := $(subst /unit_test,,$(subst /vobs/,,$(subst /view/$(TARGET_NAME),,$(shell pwd))))

include /vobs/lc-comp/cosmos/environment/make/eut.mk

