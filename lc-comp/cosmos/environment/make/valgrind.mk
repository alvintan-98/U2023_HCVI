# This file depends on data defined in base.mk and paths.mk

# The suppression file is stored as
# This file copied to $(WORKING_DEST) at prebuild stage and used by valgrind
# from that location.

VALGRIND_SUPP_FILE := valgrind_suppressions
VALGRIND_SUPP_SRC := /vobs/build/scripts/$(VALGRIND_SUPP_FILE)
VALGRIND_SUPP_DST := $(WORKING_DEST)/$(VALGRIND_SUPP_FILE)

# Logs of valgrind are being created in $(WORKING_DEST)/valgrind
# This directory is created in prebuild stage

VALGRIND_LOG_DIR := $(WORKING_DEST)/valgrind

# Valgrind suppression mode - when yes or all, suppressions will be 
# generated. Please use man valgrind for more details on suppressions

ifdef VALGRIND_GEN_SUPPRESSIONS
	VALGRIND_SUPPRESS_MODE := --gen-suppressions=$(VALGRIND_GEN_SUPPRESSIONS)
endif

VALGRIND_ARGS_COMMON := --tool=memcheck --track-origins=yes $(VALGRIND_SUPPRESS_MODE) --suppressions=$(VALGRIND_SUPP_DST) --show-possibly-lost=no --num-callers=100 --trace-children=yes $(VALGRIND_TRACE_CHILDREN_SKIP)

ifeq "$(DO_VALGRIND)" "text"
        export PRE_UT := $(VALGRIND_DIR)/bin/valgrind $(VALGRIND_ARGS_COMMON) --log-file=valgrind_%v_%p.txt --leak-check=full
endif

ifeq "$(DO_VALGRIND)" "xml"
        export PRE_UT := $(VALGRIND_DIR)/bin/valgrind $(VALGRIND_ARGS_COMMON) --xml=yes --xml-file=$(WORKING_DEST)/valgrind/%v_%p.xml
endif

# Targets to copy the suppression file and to create valgrind log directory

prebuild:: $(VALGRIND_LOG_DIR) $(VALGRIND_SUPP_DST)

$(VALGRIND_LOG_DIR):
	$(TEST) -d $(TARGET_BASE)
	$(MKDIR) -p $@

$(VALGRIND_SUPP_DST): $(VALGRIND_SUPP_SRC)
	$(TEST) -d $(TARGET_BASE)
	$(MKDIR) -p $(dir $@)
	$(CP) --force --remove-destination --preserve=mode $< $@

