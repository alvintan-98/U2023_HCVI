include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET:= LTXC_RF_HMM
REL_DEST := plugins/config/optional/Xseries/hmm/$(RF_REVISION)
LIB_DEST := $(ARCH_DEST)/$(REL_DEST)

# Extra library symbolic link to support prior User simulators.
EXTRA_TARGETS := \
	LTXC_RF32_HMM \

EXTRA_LIBRARIES := $(patsubst %,$(LIB_DEST)/lib%.so,$(EXTRA_TARGETS))

library:: $(EXTRA_LIBRARIES)

$(LIB_DEST)/%:
	$(RM) -f $@
	ln -s lib$(TARGET).so $@

clean::
	$(RM) -f $(EXTRA_LIBRARIES)
