include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \

INFRASTRUCTURE_TYPE:= PHX
INSTRUMENT := hsb
TARGET:= LTXC_$(INFRASTRUCTURE_TYPE)_DIGHSB
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/dighsb/$(IDRIVERS_REVISION)

LIBS:= -lPhxAdaptXInfra -lRfConfig
LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
