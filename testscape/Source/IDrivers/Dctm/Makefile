include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = dctm$(DBG_SUFFIX)

CPPSOURCES := \
	DctmIDriver.cpp	\
	DctmBoard.cpp \
	DctmGDT.cpp

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp/evx_include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers/ \
	-I/vobs/idrivers/support_lib \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

CPPFLAGS += \
	-Wno-write-strings \
	-w

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \
	

LIBS += -lInstrGeneric

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
