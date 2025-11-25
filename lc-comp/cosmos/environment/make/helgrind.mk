# This file depends on data defined in base.mk and paths.mk

# The global suppression file can be augmented with a local file
HELGRIND_SUPPRESSIONS := --suppressions=/vobs/build/scripts/helgrind_suppressions

ifneq ($(wildcard helgrind_suppressions*),)
PWD := $(shell pwd)
HELGRIND_SUPPRESSIONS += --suppressions=$(PWD)/$(wildcard helgrind_suppressions*)
endif

# Helgrind logs are stored in this directory
HELGRIND_LOG_DIR := $(WORKING_DEST)/helgrind

# Valgrind suppression mode - when yes or all, suppressions will be
# generated. Please use man valgrind for more details on suppressions
ifdef HELGRIND_GEN_SUPPRESSIONS
HELGRIND_SUPPRESS_MODE := --gen-suppressions=$(HELGRIND_GEN_SUPPRESSIONS)
else
# Default is no (do not generate any suppression lines)
HELGRIND_SUPPRESS_MODE := --gen-suppressions=no
endif

ifndef HELGRIND_MODE
HELGRIND_MODE := slow
endif

HELGRIND_MODE_ARGS := 

ifeq "$(HELGRIND_MODE)" "lite"
HELGRIND_MODE_ARGS := --check-stack-refs=no --history-level=none --track-lockorders=no
endif
ifeq "$(HELGRIND_MODE)" "quick"
HELGRIND_MODE_ARGS := --check-stack-refs=no --history-level=none
endif
ifeq "$(HELGRIND_MODE)" "medium"
HELGRIND_MODE_ARGS := --check-stack-refs=yes --history-level=approx
endif
ifeq "$(HELGRIND_MODE)" "slow"
HELGRIND_MODE_ARGS := --check-stack-refs=yes --history-level=full
endif

HELGRIND_ARGS := --tool=helgrind $(HELGRIND_SUPPRESS_MODE) $(HELGRIND_SUPPRESSIONS) --trace-children=yes $(VALGRIND_TRACE_CHILDREN_SKIP) $(HELGRIND_MODE_ARGS)

ifeq "$(DO_HELGRIND)" "text"
        export PRE_UT := $(VALGRIND_DIR)/bin/valgrind $(HELGRIND_ARGS) --log-file=helgrind_%v_%p.txt
endif

ifeq "$(DO_HELGRIND)" "xml"
        export PRE_UT := $(VALGRIND_DIR)/bin/valgrind $(HELGRIND_ARGS) --xml=yes --xml-file=$(WORKING_DEST)/helgrind/%v_%p.xml
endif

# Targets to copy the suppression file and to create valgrind log directory
prebuild:: $(HELGRIND_LOG_DIR)

$(HELGRIND_LOG_DIR):
	$(TEST) -d $(TARGET_BASE)
	$(MKDIR) -p $@

dumpy::
	echo $(wildcard hg-sup*)
	echo $(HELGRIND_SUPPRESSIONS)
