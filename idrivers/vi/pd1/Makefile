include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/vi/pd1/$(PIXEL_REVISION)

CPPINCS := \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/config/optional/PHX/pd1/$(PIXEL_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../config/optional/PHX/pd1/$(PIXEL_REVISION) \
    -L$(ARCH_DEST)/plugins/support/pd/$(PIXEL_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../support/pd/$(PIXEL_REVISION) \

LIBS:= -lTesterBus -lLTXC_PHX_PD1x -lpixelSupport

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/lc-comp/cosmos/environment/make/siblings.mk

