include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = awghs$(DBG_SUFFIX)

CPPSOURCES := \
	AwgHs.cpp \
	AwgHsIDriver.cpp \
	AwgHsSupport.cpp \
	AwgHsBoard.cpp \
	AwgHsPropertySet.cpp \
	AwgHsGDT.cpp

CPPINCS := \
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

CPPFLAGS += \
	-Wno-write-strings

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \
	

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
