#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an application for an AGUT.
#
#------------------------------------------------------------------------------


ifeq ($(origin UNA_SOURCE), undefined)
	UNA_SOURCE := $(wildcard *.una)
endif

buildtest:: 
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -into $(ARCH_NAME) -f "$(UNA_SOURCE)"
	CUSTOMER_DIR=$(ARCH_DEST) \
	LTXHOME=$(ARCH_DEST) \
	PATH=$(ARCH_DEST)/bin:$(ARCH_DEST)/bin/$(TESTER):$(PATH) \
	/vobs/release/$(ARCH_NAME)/bin/upc -c "$(UNA_SOURCE)"

#------------------------------------------------------------------------------
# Rule to clean up everything that we made.
#------------------------------------------------------------------------------

clean::
	$(RM) -rf $(LOCAL_DEST)

clean_patterns::
	$(RM) -f $(wildcard *.upf */*.upf)

