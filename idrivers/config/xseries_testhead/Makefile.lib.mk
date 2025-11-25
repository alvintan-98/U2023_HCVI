include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_CX_BACKPLANE
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/Xseries/testhead/$(IDRIVERS_REVISION)

CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

LIBS     := -lXseriesInfrastruc -lXseriesInit
LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB)

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
