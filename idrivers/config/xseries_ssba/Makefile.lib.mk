include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_STEPBUSII_ADAP_NEW
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/Xseries/ssba/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_libs \
	-isystem $(BOOST_DIR)/include \

LIBS     := -lXseriesInfrastruc
LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB)

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
