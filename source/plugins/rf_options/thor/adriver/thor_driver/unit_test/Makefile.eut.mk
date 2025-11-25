include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
    ThorEUT.cpp

UTSO_SOURCES := \
    ThorLib.cpp

COPY_FILES := $(wildcard *.uno *.err ThorCalibration/*_SITE_*)

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
    -I/vobs/testscape/Source/IDrivers \
    -I/vobs/testscape/Source/IDrivers/Inventory \
    -I/vobs/testscape/Source/Core/StiUtil \
    -I/vobs/testscape/Source/Core/SolarisPort \
    -I/vobs/source/plugins/include \
    -I/vobs/source/plugins/rf_options/thor/adriver \
    -I/vobs/release/include \

LIBS := -lplugins \

UTSO_LIBS += \
    $(LICENSING_LIBRARY_ARGS)

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk

