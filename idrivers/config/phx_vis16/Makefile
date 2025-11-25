include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \

INFRASTRUCTURE_TYPE:= PHX
INSTRUMENT := vis16
TARGET:= LTXC_$(INFRASTRUCTURE_TYPE)_VIS16
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/vi1_vis16/$(VI1_VIS16_REVISION)

LIBS:= -lPhxAdaptDInfra

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
