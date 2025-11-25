# Create a release-specific link to the unison add-ons directory;
# the target file appears in the INPUT macro used both by docs and
# guided programming.

DOX_DIR := /vobs/sys/api_doc
ADDONS_DIR := $(DOX_DIR)/AddOns
LINK_DOC := $(ADDONS_DIR)/AddOnsDocLink.dox
LINK_TMPL := $(ADDONS_DIR)/AddOnsLinkTemplate.dox

$(LINK_DOC): $(LINK_TMPL) /vobs/source/include/user/UnisonRelease.h
	$(DOX_DIR)/html/footer_updater.ksh $(LINK_TMPL) | sed "s/ARCH_NAME/$(ARCH_NAME)/" > $@

clean::
	$(RM) -rf $(LINK_DOC) 
