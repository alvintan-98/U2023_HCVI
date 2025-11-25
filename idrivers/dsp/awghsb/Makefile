include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/dsp/awghsb/$(IDRIVERS_REVISION)
#PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/dsp/awghsb/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\
	-DEXCLUDE_DATACORE\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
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
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers/support_lib \
	-I/vobs/src/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \

LIBS := -ldsphr_g -loem_g

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
