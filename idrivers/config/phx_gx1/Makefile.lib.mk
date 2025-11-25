include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_PHX_GX1
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/PHX/gx1/$(IDRIVERS_REVISION)

CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/src/include \
	-I/vobs/source/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/bifs/include/user \

LIBS     := -lPhxInfrastruc -lCoreLib -lgx_config_support
LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB)

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
