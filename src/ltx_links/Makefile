include /vobs/lc-comp/cosmos/environment/make/base.mk

LTXLINKS := \
	$(ARCH_DEST)/site \
	$(ARCH_DEST)/printers \
	$(ARCH_DEST)/testers \

# I found that most systems do not have this directory, nor a valid link
# so every incremental build was re-creating the $(ARCH_DEST)/site link
# Perhaps the $(ARCH_DEST)/site is no longer needed, so maybe this change
# is merely a bandage to be removed later. -brinaldo 2012-04-26

SITE_DIR := /opt/ltx/site

prebuild:: $(SITE_DIR) $(LTXLINKS)

$(ARCH_DEST)/%:
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	$(LN) -s -f /opt/ltx/$* $(ARCH_DEST)/

$(SITE_DIR):
	$(MKDIR) -p $@
	$(CHMOD) 777 $@
