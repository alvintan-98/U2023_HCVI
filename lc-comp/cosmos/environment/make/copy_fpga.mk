include /vobs/build/make/revisions.mk

ifneq ($(origin PLUGIN_LIB_DEST), undefined)
    LIB_DEST := $(PLUGIN_LIB_DEST)
endif

DEST_DIR := $(LIB_DEST)/fpga

prebuild::  $(DEST_DIR)/CdbInstrumentDepends.xml 

$(DEST_DIR)/CdbInstrumentDepends.xml: CdbInstrumentDepends.xml
	$(MKDIR) -p $(DEST_DIR)
	$(RM) -rf $@
	$(SED) -e 's/$$PHX_REVISION/$(PHX_REVISION)/g' $< | $(SED) -e 's/$$CLIPON_REVISION/$(CLIPON_REVISION)/g' > $@

clean:: 
	$(RM) -rf $(DEST_DIR)/CdbInstrumentDepends.xml
