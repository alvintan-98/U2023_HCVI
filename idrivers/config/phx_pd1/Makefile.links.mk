include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_PHX_PD1x
REL_DEST := plugins/config/optional/PHX/pd1/$(PIXEL_REVISION)
LIB_DEST := $(ARCH_DEST)/$(REL_DEST)

# Extra library symbolic links

EXTRA_TARGETS := \
	LTXC_PHX_PD2x

EXTRA_LIBRARIES := $(patsubst %,$(LIB_DEST)/lib%.so,$(EXTRA_TARGETS))

library:: $(EXTRA_LIBRARIES)

$(LIB_DEST)/%:
	$(RM) -f $@
	ln -s lib$(TARGET).so $@

clean::
	$(RM) -f $(EXTRA_LIBRARIES)
