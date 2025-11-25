include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_PHX_QTMP
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/PHX/qtmp/$(IDRIVERS_REVISION)

CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS
CPPINCS :=\
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \

LIBS     := -lPhxAdaptXInfra
LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
