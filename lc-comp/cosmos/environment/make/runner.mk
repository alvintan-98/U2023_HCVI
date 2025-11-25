#------------------------------------------------------------------------------
#
# This makefile is used to build and run test-runner style makefiles.
# But it can be used to run any testcase which invokes a Unison session.
#
#------------------------------------------------------------------------------

# Declare some standard locations

PWD := $(shell pwd)
TEST_NAME := $(notdir $(PWD))
TEST_DEST := $(subst /vobs/sys/unison_test,$(UNIT_TEST_DEST),$(PWD))

LOG_DEST := $(subst /vobs/,$(WORKING_DEST)/test_logs/,$(shell pwd))
LOG_FILE := $(LOG_DEST)/$(TEST_NAME).out.txt

# Setting NO_VALGRIND in make files prevents this test case
# from running when DO_VALGRIND is set
ifdef DO_VALGRIND
ifdef NO_VALGRIND
NO_RUNTEST := yes
endif
endif

# Copy stuff from the vob into the test directory.
# But before copying we have to make sure that the testprogram
# has been built so that we copy all the generated files too.

COPY_SOURCES    := $(filter-out Makefile,$(wildcard *))\
COPY_DEST_FILES := $(COPY_SOURCES:%=$(TEST_DEST)/%)

buildtest:: TestProgram/buildtest

buildtest:: $(COPY_DEST_FILES)

$(TEST_DEST)/%: %
	$(RM) -rf $@
	$(MKDIR) -p $(dir $@)
	$(CP) -pr $< $@

# Setting NO_GPROF in make files prevents this test case during a gprof build

ifdef DO_GPROF
ifdef NO_GPROF
NO_RUNTEST := yes
endif
endif

# Execute the testcase

ifndef NO_RUNTEST
runtest::
	$(MKDIR) -p $(dir $(LOG_FILE))
	CUSTOMER_DIR=$(ARCH_DEST) \
	LTXHOME=$(ARCH_DEST) \
	PATH=$(ARCH_DEST)/bin:$(PATH) \
	$(ARCH_DEST)/bin/ut_sequencer $(SEQUENCER_ARGS) -long $(TEST_DEST)/$(TEST_EXE) >& $(LOG_FILE)
endif

# Clean up everything

clean:: 
	$(RM) -rf $(TEST_DEST)
	$(RM) -f $(LOG_FILE)

