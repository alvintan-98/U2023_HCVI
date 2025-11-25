include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS :=
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
    -I/vobs/idrivers \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos/ \


INFRASTRUCTURE_TYPE := PHX
INSTRUMENT := psm
TARGET := LTXC_PHX_PSM1
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/psm/$(PSM_REVISION)
LIB_DEST := $(PLUGIN_LIB_DEST)
COMMON_DIR := $(LIB_DEST)/fpga

LIBS := -lPhxTailorInfra

LIBPATHS:= \
    -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

#LDFLAGS += -Wl,--enable-new-dtags -Wl,--no-undefined
LDFLAGS += -O2 -Werror

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk

prebuild:: $(ARCH_DEST)/plugins/config/optional/PHX/psm/$(PSM_REVISION)/psm_969-1660.xml  $(ARCH_DEST)/plugins/config/optional/PHX/psm/$(PSM_REVISION)/psm_974-1799.xml $(ARCH_DEST)/plugins/config/optional/PHX/psm/$(PSM_REVISION)/psm_974-1799-01.xml $(ARCH_DEST)/plugins/config/optional/PHX/psm/$(PSM_REVISION)/psm_969-2015.xml $(ARCH_DEST)/plugins/config/optional/PHX/psm/$(PSM_REVISION)/psm_969-2016.xml

$(ARCH_DEST)/plugins/config/optional/PHX/psm/$(PSM_REVISION)/psm_969-1660.xml: psm_969-1660.xml
	$(copy-file)
$(ARCH_DEST)/plugins/config/optional/PHX/psm/$(PSM_REVISION)/psm_974-1799.xml: psm_974-1799.xml
	$(copy-file)
$(ARCH_DEST)/plugins/config/optional/PHX/psm/$(PSM_REVISION)/psm_974-1799-01.xml: psm_974-1799-01.xml
	$(copy-file)
$(ARCH_DEST)/plugins/config/optional/PHX/psm/$(PSM_REVISION)/psm_969-2015.xml: psm_969-2015.xml
	$(copy-file)
$(ARCH_DEST)/plugins/config/optional/PHX/psm/$(PSM_REVISION)/psm_969-2016.xml: psm_969-2016.xml
	$(copy-file)

# This makefile creates another library with is just a symbolic link

EXTRA_LIBRARY := libLTXC_$(INFRASTRUCTURE_TYPE)_PSM5.so

EXTRA_LIBRARY1 := libLTXC_$(INFRASTRUCTURE_TYPE)_PSM7.so

EXTRA_LIBRARY2 := libLTXC_$(INFRASTRUCTURE_TYPE)_PSM8.so

library:: $(PLUGIN_LIB_DEST)/$(EXTRA_LIBRARY) $(PLUGIN_LIB_DEST)/$(EXTRA_LIBRARY1) $(PLUGIN_LIB_DEST)/$(EXTRA_LIBRARY2)

$(PLUGIN_LIB_DEST)/$(EXTRA_LIBRARY): $(PLUGIN_LIB_DEST)/lib$(TARGET).so
	$(RM) -f $@
	$(LN) -s $(notdir $<) $@

$(PLUGIN_LIB_DEST)/$(EXTRA_LIBRARY1): $(PLUGIN_LIB_DEST)/lib$(TARGET).so
	$(RM) -f $@
	$(LN) -s $(notdir $<) $@

$(PLUGIN_LIB_DEST)/$(EXTRA_LIBRARY2): $(PLUGIN_LIB_DEST)/lib$(TARGET).so
	$(RM) -f $@
	$(LN) -s $(notdir $<) $@

clean::
	$(RM) -f $(PLUGIN_LIB_DEST)/$(EXTRA_LIBRARY)
	$(RM) -f $(PLUGIN_LIB_DEST)/$(EXTRA_LIBRARY1)
	$(RM) -f $(PLUGIN_LIB_DEST)/$(EXTRA_LIBRARY2)
