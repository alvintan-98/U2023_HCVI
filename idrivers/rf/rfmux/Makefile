include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/rf/rfmux/$(RF_REVISION)

CPPINCS := \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/XDB/Xseries \
	-I/vobs/lc-comp/ \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/testscape/Source/Core/RF16Lib \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/vendor \
	-I$(RSSGS_DIR)/InstrumentDriver \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/sys/include \
	-I/vobs/src/include \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/rf/$(RF_REVISION) \

LIBS:= \
	-lusb \
	-lRfCore \
	-lRfConfig \
	-lrfsupport \
	-lRedDragonSupport \
    	-ldatabuffSupport \
	
# needed for utl_PinML.h include
WOPTIONS := -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
