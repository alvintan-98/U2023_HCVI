include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = dsphr$(DBG_SUFFIX)

CPPSOURCES := \
	AwgHrIDriver.cpp \
	AwgHrPropertySet.cpp \
	DigHrIDriver.cpp \
	DspHrIDriver.cpp \
	AwgHr.cpp \
	DigHr.cpp \
	DspHr.cpp \
	DspHrBoard.cpp \
	DigHrPropertySet.cpp \
	AwgHrGDT.cpp \
	DigHrGDT.cpp

CPPINCS := \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp/evx_include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_mtp \

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-write-strings -Wno-unused-but-set-variable -Wno-maybe-uninitialized -Wno-deprecated-declarations

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
