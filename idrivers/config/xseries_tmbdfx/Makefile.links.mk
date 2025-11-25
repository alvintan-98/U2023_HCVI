include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_TH_TMBDFX
REL_DEST := plugins/config/optional/Xseries/tmbdfx/$(IDRIVERS_REVISION)
LIB_DEST := $(ARCH_DEST)/$(REL_DEST)

# Extra library symbolic links

EXTRA_TARGETS:=\
	LTXC_TH_TMBDFX_DIR \
	LTXC_TH_TMBDFX_DIR_REFCLK \
	LTXC_TH_TMBDFX_DIR_TMP \
	LTXC_TH_TMBDFX_DIR_TMP_REFCLK \
	LTXC_TH_TMBDFX_REFCLK \
	LTXC_TH_TMBDFX_TMU \
	LTXC_TH_TMBDFX_TMU_REFCLK \

EXTRA_LIBRARIES := $(patsubst %,$(LIB_DEST)/lib%.so,$(EXTRA_TARGETS))

library:: $(EXTRA_LIBRARIES)

$(LIB_DEST)/%:
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(LN) -s lib$(TARGET).so $@

clean::
	$(RM) -f $(EXTRA_LIBRARIES)
