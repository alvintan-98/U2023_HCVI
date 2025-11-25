include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = awghsb$(DBG_SUFFIX)

CPPSOURCES := \
	AwgHsb.cpp \
	AwgHsbIDriver.cpp \
	AwgHsbPropertySet.cpp \
	AwgHsbBoard.cpp \
	GDT_AwgHsb.cpp 

CPPINCS := \
	-I/vobs/testscape \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/testscape/Source/Envision/Include \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/src/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/idrivers/include\
	-I/vobs/idrivers/include/user\
	-I/vobs/idrivers/include/dev\
	-I/vobs/vars\
	-I/vobs/vars/include\
	-I/vobs/vars/include/dev\
	-I/vobs/vars/include/user\
	-I/vobs/objects/include/user\
	-I/vobs/idrivers\
	-I/vobs/bifs/include/user\
	-I/vobs/lc-comp/core\
	-I/vobs/lc-comp/cosmos\

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-maybe-uninitialized
LIBS := -lRfConfig

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
