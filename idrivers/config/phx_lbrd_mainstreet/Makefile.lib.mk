include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_PHX_MAINSTREET
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION)

CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

LIBS     := -lPhxInfrastruc
LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB)

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
