include /vobs/lc-comp/cosmos/environment/make/base.mk

REVISION := 1.0

CPPSOURCES := \
    ViperEUT.cpp

UTSO_SOURCES := \
    ViperLib.cpp

COPY_FILES := $(wildcard *.err *.uno *.una)

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
    -I/vobs/testscape/Source/IDrivers \
    -I/vobs/testscape/Source/IDrivers/Inventory \
    -I/vobs/testscape/Source/Core/StiUtil \
    -I/vobs/testscape/Source/Core/SolarisPort \
    -I/vobs/source/plugins/include \
    -I/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_viper/adriver/include \
	-I/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_viper/config \
    -I/vobs/idrivers/XDB/Phoenix/derived/registers

LIBS := -lplugins

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk

dumpy:: 
	echo $(ARCH_NAME)
