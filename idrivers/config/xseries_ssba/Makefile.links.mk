include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_STEPBUSII_ADAP_NEW
REL_DEST := /plugins/config/optional/Xseries/ssba/$(IDRIVERS_REVISION)
LIB_DEST := $(ARCH_DEST)/$(REL_DEST)

# Extra library symbolic links

EXTRA_TARGETS := \
	LTXC_STEPBUSII_ADAP_TERM\
	LTXC_STEPBUSII_ADAP\
	LTXC_CX_SBC\

EXTRA_LIBRARIES := $(patsubst %,$(LIB_DEST)/lib%.so,$(EXTRA_TARGETS))

library:: $(EXTRA_LIBRARIES)

$(LIB_DEST)/%:
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(LN) -s lib$(TARGET).so $@

clean::
	$(RM) -f $(EXTRA_LIBRARIES)
