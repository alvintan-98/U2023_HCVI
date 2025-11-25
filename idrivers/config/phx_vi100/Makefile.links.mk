include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

INFRASTRUCTURE_TYPE:= PHX
INSTRUMENT := vi100
TARGET   := LTXC_PHX_VI100_16
REL_DEST := plugins/config/optional/$(INFRASTRUCTURE_TYPE)/$(INSTRUMENT)/$(VI100_REVISION)
LIB_DEST := $(ARCH_DEST)/$(REL_DEST)

# Extra library symbolic links

EXTRA_TARGETS := \
	LTXC_PHX_VI100_32 \

EXTRA_LIBRARIES := $(patsubst %,$(LIB_DEST)/lib%.so,$(EXTRA_TARGETS))

library:: $(EXTRA_LIBRARIES)

$(LIB_DEST)/%:
	$(RM) -f $@
	ln -s lib$(TARGET).so $@

clean::
	$(RM) -f $(EXTRA_LIBRARIES)
