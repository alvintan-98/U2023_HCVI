include /vobs/lc-comp/cosmos/environment/make/base.mk

HELP_DEST := $(TARGET_BASE)/common/help

HELP_SOURCES := \
	inventory.xls

ALL_FILES := $(addprefix $(HELP_DEST)/, $(HELP_SOURCES))

# Our targets.

prebuild::	$(ARCH_DEST)/help

doc:: $(ALL_FILES)

clean::
	$(RM) -rf $(ALL_FILES)

# How we build everything...

$(ARCH_DEST)/help: $(TARGET_BASE)/common/help
	$(LN) -s ../../../common/help $(TARGET_DEST)/common/help
	$(LN) -s -f ../common/help $@

$(TARGET_BASE)/common/help:
	$(MKDIR) -p $@

$(HELP_DEST)/%:	%
	$(copy-file-or-directory-or-link)


