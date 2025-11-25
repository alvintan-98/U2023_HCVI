include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
CPPDEFS := -DC_PLUSPLUS \
	-DEXCLUDE_DATACORE \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp \
	-I/vobs/objects/include/ \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/dc \
	-I/vobs/dmd/system/include/services \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/diags/include \
	-I/vobs/sys/include \
	-I/vobs/ltx_libs \

TARGET:= dcv_support

LIBS:= -lTesterBus \
	-lDMDDiagCommon \
	-loem_g \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-but-set-variable -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

