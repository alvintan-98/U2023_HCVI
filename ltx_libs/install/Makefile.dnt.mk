include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(TARGET_DEST)/DNT/scripts
COPY_SOURCES := \
	set_os \
	cleanup_tmp \

include /vobs/lc-comp/cosmos/environment/make/copy.mk


#------------------------------------------------------------------------------
# Local rules.
#------------------------------------------------------------------------------

SCRIPTS_DIR := $(TARGET_DEST)/common/scripts

prebuild:: $(SCRIPTS_DIR)/set_os

$(SCRIPTS_DIR)/%:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f ../../DNT/scripts/$(notdir $@) $@

