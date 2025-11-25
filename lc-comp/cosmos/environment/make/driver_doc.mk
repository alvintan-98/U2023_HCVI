#------------------------------------------------------------------------------
# Build the plugin documentation.
#------------------------------------------------------------------------------

export INPUT := ../doc ./include
export IMAGE_PATH := $(INPUT) ../doc/img

DOC_DEST = $(UNISON_DOC_DEST)/plugins/$(TARGET)/$(DOC_REVISION)
CUSTOMER_DIR := $(ARCH_DEST)

export OUTPUT_DIRECTORY := $(DOC_DEST)
export GENERATE_TAGFILE := $(DOC_DEST)/html/default.tags

ifndef GPDB_INCLUDE_DIR
    GPDB_INCLUDE_DIR := include
endif

ifndef INPUT
export INPUT := $(GPDB_INCLUDE_DIR)
endif

ifndef IMAGE_PATH
export IMAGE_PATH := $(INPUT)
endif

# Support for optional inhouse LTXC docgen
-include /vobs/sys/3pdi/make/inhouse/plugin.mk

ifdef PROJECT_NAME
doc:: $(ARCH_DEST)/plugins/generic/required/$(TARGET)/$(DOC_REVISION)/include/$(TARGET).gpdb
else
doc::
endif

export PROJECT_NAME
export WARN_LOGFILE := UnisonAddons_doxy_warn.log

%.gpdb: $(wildcard *.cpp *.h)
	$(MKDIR) -p $(dir $@)
	$(MKDIR) -p $(OUTPUT_DIRECTORY)
	@echo Input: \"$(INPUT)\" - $(GPDB_INCLUDE_DIR) - IMG: \"$(IMAGE_PATH)\"
	$(CUSTOMER_DIR)/bin/gp_db_generator -s -external-doxy /vobs/sys/3pdi/make/plugin.doxyfile $@ $(OUTPUT_DIRECTORY)
	touch $(WARN_LOGFILE)
	cat $(WARN_LOGFILE)
	test ! -s $(WARN_LOGFILE)
