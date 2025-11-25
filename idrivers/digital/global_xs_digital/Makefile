include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DPHASE_EXEC_LIB \
	-DPHASE_XS_EXEC \
	-DEXCLUDE_DATACORE \
	-DENABLE_DEBUG \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/source/include/user \
	-I/vobs/src/include/FX1 \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/xs \
	-I/vobs/idrivers/support_lib/xs_digital/waveform_compiler \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/src/include \
	-I/vobs/diags/include \
	-I/vobs/bifs/include/user \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers/include \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \

LIBS := \
	-lxs_digital_support \
	-lxs_pattern_translator\
	-lutl_digital\
	-lxs_diags\
	-loem_g\

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

