include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS := -DV3 -DC_PLUSPLUS=1
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp \

TARGET:= LTXC_PHX_DIGHB
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/PHX/dighb/$(RF_REVISION)

LIBS:= -lPhxInfrastruc -lRfConfig

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk	
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
