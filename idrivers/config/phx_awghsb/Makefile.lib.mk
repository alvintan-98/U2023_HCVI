include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_PHX_AWGHSB
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/PHX/awghsb/$(IDRIVERS_REVISION)

CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \

LIBS     := -lPhxAdaptXInfra -lRfConfig
LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
