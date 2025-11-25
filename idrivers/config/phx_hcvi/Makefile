include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

INSTRUMENT:= hcvi
INFRASTRUCTURE_TYPE:= PHX
TARGET:= LTXC_PHX_HCVI
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/$(INSTRUMENT)/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS
CPPINCS:= \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

LIBS:= -lCosmLib -lCoreLib -lTesterBus -lInstrGeneric -lInfrastrucSupport -lPhxInfrastruc -lsupportViHcviConfig -lCap -lCapWorker

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \
	-L$(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../plugins/support/vi/$(IDRIVERS_REVISION) \

LDFLAGS+= -Wl,--no-undefined

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

# Extra library symbolic links
EXTRA_TARGETS:= LTXC_PHX_HCVI_EMUL
EXTRA_LIBRARIES:= $(patsubst %,$(PLUGIN_LIB_DEST)/lib%.so,$(EXTRA_TARGETS))

library:: $(EXTRA_LIBRARIES)

$(PLUGIN_LIB_DEST)/%:
	$(RM) -f $@
	ln -s lib$(TARGET).so $@

clean::
	$(RM) -f $(EXTRA_LIBRARIES)
