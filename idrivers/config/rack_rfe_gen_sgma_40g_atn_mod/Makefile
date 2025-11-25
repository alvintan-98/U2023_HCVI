include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DGCC -DV3 -DC_PLUSPLUS=1
CPPINCS:=\
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

INFRASTRUCTURE_TYPE:= RACK
TARGET:= LTXC_RFE_GEN_SGMA_40G_ATN_MOD
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/rfe_gen_sgma_40g_atn_mod/$(RF_REVISION)

LIBS:= -lRackInfrastruc -lRfConfig
LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
