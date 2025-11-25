include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/system/phx/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS -DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include \
	-I/vobs/src/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/diags/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/dc \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/ltx_ui \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/idrivers/include/user \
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
	-I/vobs/ltx_mtp \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I$(XERCES_DIR)/include \
	-isystem $(BOOST_DIR)/include/

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION)/ \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/mp_digital/$(IDRIVERS_REVISION) \


LIBS:= \
	-ld96_digital_support \
	-lxs_digital_support \
	-lxs_pattern_translator \
	-lphx_digital_support \
	-lgx_digital_support \
	-lpd_digital_support \
	-lhsi_digital_support \
	-lmp_digital_support \
	-lDMDDiagCommon \
	-lPhxInfrastruc \
	-lTesterBus \
	-loem_g \
	-lcal_support \
	-ldcv_support \
	-lutl_digital \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
