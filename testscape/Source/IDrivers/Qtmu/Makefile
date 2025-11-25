include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = qtmu$(DBG_SUFFIX)

CPPSOURCES := \
	QtmuIDriver.cpp	\
	Qtmu.cpp \
	QtmuBoard.cpp \
    GDT_Qtmu.cpp		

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
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \

HOSTTYPE=unix
OSTYPE=$(shell uname)

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \
	-D${HOSTTYPE} \
	-D${OSTYPE}

WOPTIONS := -Wno-parentheses -Wno-switch -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
