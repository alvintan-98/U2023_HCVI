include /vobs/lc-comp/cosmos/environment/make/base.mk

#------------------------------------------------------------------------------
# Definitions.
#------------------------------------------------------------------------------
DOXYGEN := $(DOXYGEN_DIR)/bin/doxygen 
KEYFILE := html/index.html
API_HELP_PATH := $(TARGET_DEST)/3pdi/doc
API_HELP_BUILD_PATH := /vobs/release/3pdi/doc
export API_HELP_BUILD_PATH
REF_HELP_DIR = ../../../../../../common/unison_doc
API_GP_PATH := $(TARGET_BASE)/common/UnisonAPIGP
API_DOC_PATH := /vobs/sys/api_doc

# We include the config file to get the definition of $(INPUT)
include inputList.cfg

#------------------------------------------------------------------------------
# Rules.
#------------------------------------------------------------------------------

doc::	$(API_HELP_PATH)/$(KEYFILE)

$(API_HELP_PATH)/$(KEYFILE): $(API_HELP_BUILD_PATH)/$(KEYFILE) 
	$(TEST) -d $(TARGET_DEST)
	$(RM) -rf $(API_HELP_PATH)/html $(API_HELP_PATH)/man
	$(MKDIR) -p $(API_HELP_PATH)
	$(CP) --force --remove-destination --preserve=mode --recursive $(API_HELP_BUILD_PATH)/* $(API_HELP_PATH)
	$(TOUCH) $@

$(API_HELP_BUILD_PATH)/$(KEYFILE): $(INPUT)
	$(RM) -rf $(API_HELP_BUILD_PATH)/
	$(MKDIR) -p $(API_HELP_BUILD_PATH)/
	$(RM) -f doxy_warn.log
	$(DOXYGEN) 3PDIDocs.cfg # > /dev/null
	$(CAT) doxy_warn.log
	$(TEST) ! -s doxy_warn.log
	$(TOUCH) $@

clean::
	$(RM) -rf $(API_HELP_PATH) $(API_HELP_BUILD_PATH)
