include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_CX_BACKPLANE
REL_DEST := plugins/config/optional/Xseries/testhead/$(IDRIVERS_REVISION)
LIB_DEST := $(ARCH_DEST)/$(REL_DEST)

# Extra library symbolic links

EXTRA_TARGETS := \
	LTXC_DX_BACKPLANE \
	LTXC_RX_BACKPLANE \
	LTXC_EX_BACKPLANE \
	LTXC_EX_BACKPLANE_FX1 \
	LTXC_MX_BACKPLANE \
	LTXC_MX20C_BACKPLANE \
	LTXC_POKY_BACKPLANE \
	LTXC_LX_BACKPLANE \

EXTRA_LIBRARIES := $(patsubst %,$(LIB_DEST)/lib%.so,$(EXTRA_TARGETS))

library:: $(EXTRA_LIBRARIES)

$(LIB_DEST)/%:
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(LN) -s lib$(TARGET).so $@

clean::
	$(RM) -f $(EXTRA_LIBRARIES)
