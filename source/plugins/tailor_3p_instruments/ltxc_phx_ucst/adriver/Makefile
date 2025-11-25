include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Workaround for an incorrect compiler warning

CPPDEFS:=
CPPINCS:= \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/source/plugins/include \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \

TARGET:= ucst
PROJECT_NAME:= UCST for Microchip
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/generic/required/ucst/$(UCST_REVISION)

LIBS:= \
	-lCosmLib -lInstrGeneric -lTesterBus -lplugins \
	-lltx_com -lvars -lexec -lobjects -lidrivers \
	-lPhxInfrastruc \
	-lUcstConfigSupport \

LIBPATHS:= \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \
	-L$(ARCH_DEST)/plugins/support/ucst/$(UCST_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../plugins/support/ucst/$(UCST_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

prebuild:: $(ARCH_DEST)/plugins/generic/required/ucst/$(UCST_REVISION)/include/Ucst.h

$(ARCH_DEST)/plugins/generic/required/ucst/$(UCST_REVISION)/include/Ucst.h: include/Ucst.h
	$(copy-file-without-doxygen)

DOC_REVISION := $(UCST_REVISION)
include /vobs/lc-comp/cosmos/environment/make/driver_doc.mk

#------------------------------------------------------------------------------
# Rules to clean up.
#------------------------------------------------------------------------------
clean::
	$(RM) -rf $(DOC_DEST) $(LIB_DEST)
