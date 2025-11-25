include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_QFVI_VI
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/Xseries/qfvi/$(IDRIVERS_REVISION)

CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Xseries/derived \

LIBS     := -lXseriesInfrastruc -lXseriesInit
LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB)

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
