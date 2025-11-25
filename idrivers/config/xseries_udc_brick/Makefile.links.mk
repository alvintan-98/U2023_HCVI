include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET:= LTXC_RF_UDC
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/Xseries/udc/$(RF_REVISION)

# Extra library symbolic links

EXTRA_TARGETS := \
	LTXC_MMW_SLOT \
#	LTXC_MMW_MBRD \

EXTRA_LIBRARIES := $(patsubst %,$(PLUGIN_LIB_DEST)/lib%.so,$(EXTRA_TARGETS))

library:: $(EXTRA_LIBRARIES)

$(PLUGIN_LIB_DEST)/%:
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(LN) -s lib$(TARGET).so $@

clean::
	$(RM) -f $(EXTRA_LIBRARIES)
