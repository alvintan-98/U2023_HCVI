include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

INFRASTRUCTURE_TYPE:= PHX
TARGET:= LTXC_D2P_CONVERTER
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/lbrd_d2pconverter/$(IDRIVERS_REVISION)

LIBS:= -lPhxInfrastruc -lDmdInfrastruc

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
