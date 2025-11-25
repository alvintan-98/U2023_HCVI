include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section for Config support
#==Cannot have Unison include or lib dependencies==
CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I$(RSSGS_DIR)/InstrumentDriver \

TARGET := RfConfig
# Must live in Unison core lib directory for now (maybe forever).
#  UTLRFConnectionMap and UTLRFSetupManager are dependent on RfConfig
#  Only when UTLRFConnectionMap is deleted and 
##   the UTLRFSetupManager is moved to be RF specific can RfConfig be moved.
##LIB_DEST:= $(ARCH_DEST)/plugins/support/rf/$(RF_REVISION)
##LIBPATHS := \
##	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

LIBS:= -lInstrGeneric -lTesterBus -lCoreLib -lCosmLib -lInfrastrucSupport

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk


