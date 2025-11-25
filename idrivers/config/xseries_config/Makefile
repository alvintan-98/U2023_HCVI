include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/ltx_libs/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/embedded/include \
	-I/vobs/ltx_drivers/hss_driver \

TESTER_NAME:= Xseries
TARGET:= $(TESTER_NAME)Config
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/required/Xseries/$(IDRIVERS_REVISION)

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \
	-L/vobs/ltx_drivers/hss_driver/linux \

LIBS:= -lXseriesInfrastruc -lhss -lPhxInfrastruc -lTesterBus

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
