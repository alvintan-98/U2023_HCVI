include /vobs/lc-comp/cosmos/environment/make/paths.mk

SQUISHBINDIR := $(SQUISH_DIR)/bin
SQUISHLIBDIR := $(SQUISHLIB)/lib

SQUISHRUNNER := $(SQUISHBINDIR)/squishrunner
SQUISHSERVER := $(SQUISHBINDIR)/squishserver

export SQUISH_LICENSEKEY_DIR := /user/tools/Linux/Development/squish

# This is the directory where log file should be created
LOG_DEST := $(subst /vobs/,$(WORKING_DEST)/test_logs/,$(shell pwd))
LOG_FILE := $(LOG_DEST)/$(TEST_SUITE).out.txt
ifdef SQUISH_ALT_RELEASE
LOG_FILE_ALT_RELEASE := $(LOG_DEST)/$(TEST_SUITE)_$(SQUISH_ALT_RELEASE).out.txt
endif

export UNIT_TEST_RESTART_LOGFILE := $(LOG_DEST)/$(TEST_SUITE).restartLog.txt

buildtest:: $(SQUISH_UTILS_DEST) $(SQUISH_OBJECTS)

# add additional processes to skip for valgrind and helgrind
SQUISH_TRACE_CHILDREN_SKIP := $(VALGRIND_TRACE_CHILDREN_SKIP),/usr/bin/grep,/usr/bin/ldd,/usr/bin/git,/usr/bin/svn,/usr/bin/svnlook,/usr/bin/rsync,*QtWebEngineProcess,*utlrt,*utlmon,*faproc,*restart_tester

VALGRIND_ARGS_COMMON := --tool=memcheck --track-origins=yes $(VALGRIND_SUPPRESS_MODE) --suppressions=$(VALGRIND_SUPP_DST) --show-possibly-lost=no --num-callers=100 --trace-children=yes $(SQUISH_TRACE_CHILDREN_SKIP)

ifeq "$(DO_VALGRIND)" "text"
        export PRE_UT := $(VALGRIND_DIR)/bin/valgrind $(VALGRIND_ARGS_COMMON) --log-file=valgrind_%v_%p.txt --leak-check=full
endif

ifeq "$(DO_VALGRIND)" "xml"
        export PRE_UT := $(VALGRIND_DIR)/bin/valgrind $(VALGRIND_ARGS_COMMON) --xml=yes --xml-file=$(WORKING_DEST)/valgrind/%v_%p.xml
endif

# Custom helgrind arguments for squish testing
HELGRIND_ARGS_COMMON := --tool=helgrind $(HELGRIND_SUPPRESS_MODE) --suppressions=/vobs/ui/squish_utils/qt_helgrind_suppressions --track-lockorders=no --num-callers=100 --trace-children=yes $(SQUISH_TRACE_CHILDREN_SKIP)

ifeq "$(DO_HELGRIND)" "text"
		export PRE_UT := env QT_NO_GLIB=1 $(VALGRIND_DIR)/bin/valgrind $(HELGRIND_ARGS_COMMON) $(HELGRIND_ARGS_SLOW) --log-file=helgrind_%v_%p.txt
endif

ifeq "$(DO_HELGRIND)" "xml"
		export PRE_UT := env QT_NO_GLIB=1 $(VALGRIND_DIR)/bin/valgrind $(HELGRIND_ARGS_COMMON) $(HELGRIND_ARGS_SLOW) --xml=yes --xml-file=$(WORKING_DEST)/helgrind/%v_%p.xml
endif

# Setting NO_VALGRIND in make files prevents this test case
# from running when DO_VALGRIND is set
ifdef DO_VALGRIND
ifdef NO_VALGRIND
NO_RUNTEST := yes
endif
endif

# set PRE_UT (which is the setup for valgrind) and put it into
# PRE_UT_X. This will prevent valgrind from running on the squish
# infrastructure, but we use PRE_UT_X in a special wrapper to execute
# valgrind on the GUI itself
export PRE_UT_X := $(PRE_UT)
export PRE_UT := 

# Setting NO_HELGRIND in make files prevents this test case
# from running when DO_HELGRIND is set
ifdef DO_HELGRIND
ifdef NO_HELGRIND
NO_RUNTEST := yes
endif
endif

# Some tests can have NO_RUNTEST flag
ifndef NO_RUNTEST
ifndef SERIALTEST_PHASE
runtest:: $(LOG_FILE) $(LOG_FILE_ALT_RELEASE)
else
SEQUENCER_ARGS += -serial

serialtest:: $(LOG_FILE) $(LOG_FILE_ALT_RELEASE)
endif
endif

SQUISH_OPTIONS := -sim
ifndef SQUISH_FOREGROUND
SQUISH_OPTIONS +=  -vnc
endif

.PHONY: $(LOG_FILE)
$(LOG_FILE):
	$(MKDIR) -p $(dir $@)
	$(ARCH_DEST)/bin/ut_sequencer $(SEQUENCER_ARGS) $(SQUISH_OPTIONS) /vobs/ui/squish_utils/squishRunner $(TOOL_NAME) $(SUITE) >& $@

.PHONY: $(LOG_FILE_ALT_RELEASE)
$(LOG_FILE_ALT_RELEASE):
	$(MKDIR) -p $(dir $@)
	DEFAULT_RELEASE_OVERRIDE=$(SQUISH_ALT_RELEASE) $(ARCH_DEST)/bin/ut_sequencer $(SEQUENCER_ARGS) $(SQUISH_OPTIONS) /vobs/ui/squish_utils/squishRunner $(TOOL_NAME) $(SUITE) >& $@

clean::
	$(RM) -rf $(SQUISH_OBJECTS)
	$(RM) -rf $(LOG_FILE)
	$(RM) -rf $(wildcard *.log)

