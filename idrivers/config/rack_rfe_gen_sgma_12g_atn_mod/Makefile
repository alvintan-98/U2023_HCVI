include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DGCC -DV3 -DC_PLUSPLUS
CPPINCS:=\
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/vendor \
	-I/vobs/vendor/rohde-schwarz/SGS/InstrumentDriver \

TARGET:= LTXC_RFE_GEN_SGMA_12G_ATN_MOD
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/RACK/rfe_gen_sgma_12g_atn_mod/$(RF_REVISION)

LIBS:= -lRackInfrastruc -lRfConfig
LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
