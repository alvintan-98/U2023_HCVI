include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

INSTRUMENT:= fpvi
INFRASTRUCTURE_TYPE:= PHX
TARGET:= LTXC_PHX_FPVI
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/$(INSTRUMENT)/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS
CPPINCS:= \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

LIBS:= -lCosmLib -lCoreLib -lTesterBus -lInstrGeneric -lInfrastrucSupport -lPhxInfrastruc

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \
#	-L$(ARCH_DEST)/plugins/support/$(INSTRUMENT)/$(IDRIVERS_REVISION)/ \
#	-Wl,-rpath='$$ORIGIN'/../../../../../../plugins/support/$(INSTRUMENT)/$(IDRIVERS_REVISION) \

LDFLAGS+= -Wl,--no-undefined

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
