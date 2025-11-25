include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core -I/vobs/lc-comp/core/{corelib,instrument_generic,testerbus} \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-isystem $(BOOST_DIR)/include \

INFRASTRUCTURE_TYPE:= ICPI
INSTRUMENT := wdsp_dig
TARGET:= LTXC_WDSP
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/$(INSTRUMENT)/$(RF_REVISION)

LIBS:= -lPhxAdaptXInfra -lWDSPDIGSupport

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \
	-L$(ARCH_DEST)/plugins/support/$(INSTRUMENT)/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/$(INSTRUMENT)/$(RF_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
MY_EXTRA_LIBRARIES := \
	$(PLUGIN_LIB_DEST)/libLTXC_WDSP_DIG.so \

# this rule must be after the one in library.mk
library:: $(MY_EXTRA_LIBRARIES)

$(PLUGIN_LIB_DEST)/libLTXC_WDSP_DIG.so: $(PLUGIN_LIB_DEST)/lib$(TARGET).so
	$(RM) -f $@
	ln -s $(notdir $<) $@

clean::
	$(RM) -f $(MY_EXTRA_LIBRARIES)

COPY_SOURCES := $(wildcard firmwareLoader/*.xml firmwareLoader/*.txt)

COPY_DEST := $(PLUGIN_LIB_DEST)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
