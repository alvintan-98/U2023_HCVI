# This file depends on data defined in base.mk and paths.mk

PURE_TOOL := valgrind

# Logs of callgrind are being created in $(WORKING_DEST)/callgrind
# This directory is created in prebuild stage

CALLGRIND_LOG_DIR := $(WORKING_DEST)/callgrind

# Skip anything we don't care about, but make sure not to skip things like
# shells/gmake/perl/etc which can invoke things we do care about
VALGRIND_ARGS_COMMON := --tool=callgrind --trace-children=yes --log-file=$(CALLGRIND_LOG_DIR)/callgrind_%v_%p.log $(VALGRIND_TRACE_CHILDREN_SKIP)
CALLGRIND_ARGS :=  --collect-systime=yes --callgrind-out-file=$(CALLGRIND_LOG_DIR)/callgrind_%v_%p.out


export PRE_UT := $(VALGRIND_DIR)/bin/valgrind $(VALGRIND_ARGS_COMMON)  $(CALLGRIND_ARGS)

# Targets to create callgrind log directory

prebuild:: $(CALLGRIND_LOG_DIR)

$(CALLGRIND_LOG_DIR):
	$(TEST) -d $(TARGET_BASE)
	$(MKDIR) -p $@
