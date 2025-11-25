include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/system/dmd/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS -DDIAMOND_LINUX -DEXCLUDE_DATACORE

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/dc \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/diags/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/dmd/system/src/support_lib/vis16/services/include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/ltx_libs \

LIBS:= \
	-ld96_digital_support \
	-lUTLSupport \
	-lDMDDiagCommon \
	-ldcv_support \
	-lTesterBus \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
