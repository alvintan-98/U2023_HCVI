include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_RED_DRAGON
REL_DEST := plugins/config/optional/Xseries/rd_brick/$(RF_REVISION)
LIB_DEST := $(ARCH_DEST)/$(REL_DEST)

# Extra library symbolic links

EXTRA_TARGETS := \
	LTXC_RED_DRAGON_6G

EXTRA_LIBRARIES := $(patsubst %,$(LIB_DEST)/lib%.so,$(EXTRA_TARGETS))

library:: $(EXTRA_LIBRARIES)

$(LIB_DEST)/%:
	$(RM) -f $@
	ln -s lib$(TARGET).so $@

clean::
	$(RM) -f $(EXTRA_LIBRARIES)