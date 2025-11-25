include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = fcs$(DBG_SUFFIX)

CPPSOURCES := \
	FcsIDriver.cpp \
	Fcs.cpp	\
	FcsBoard.cpp

CPPINCS := \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/core/testerbus \


CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \
	

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
