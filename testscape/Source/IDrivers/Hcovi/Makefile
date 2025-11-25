include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = hcovi$(DBG_SUFFIX)

CPPSOURCES := \
	HcoviIDriver.cpp \
	HcoviPropertySet.cpp \
	Hcovi.cpp \
	HcoviBoard.cpp \
	GDT_Hcovi.cpp

CPPINCS := \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/testscape/Source/Envision/Include \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_mtp \
	-I/vobs/src/include \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs \

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-write-strings

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
