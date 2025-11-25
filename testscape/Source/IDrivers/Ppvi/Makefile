include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = ppvi$(DBG_SUFFIX)

CPPSOURCES := \
	PpviIDriver.cpp	\
	PpviPropertySet.cpp	\
	Ppvi.cpp \
	PpviBoard.cpp \
	GDT_Ppvi.cpp

CPPINCS := \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/testscape/Source/Envision/Include \
	-I/vobs/ltx_mtp \
	-I/vobs/src/include \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/core/testerbus \


CPPFLAGS += \
	-Wno-write-strings

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \
	

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
