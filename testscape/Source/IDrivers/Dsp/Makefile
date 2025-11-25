include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = dsp$(DBG_SUFFIX)

CPPSOURCES := \
	DigIDriver.cpp \
	DspIDriver.cpp \
	Dsp.cpp	\
	DspBoard.cpp \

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
	-I/vobs/ltx_mtp \

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-but-set-variable -Wno-write-strings -Wno-maybe-uninitialized -Wno-deprecated-declarations

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
