#------------------------------------------------------------------------------
#
# Include this makefile if you need to build a simple stand-alone unit test.
#
# The CPPSOURCES, CPPOBJECTS and DIFFARGS variables may be set before
# including this file.
#
#------------------------------------------------------------------------------

# Variables.

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(wildcard *.cpp)
endif

ifndef CPPOBJECTS
    CPPOBJECTS := $(CPPSOURCES:%.cpp=$(LOCAL_DEST)/%.o)
endif

ifndef DIFFARGS
    DIFFARGS := -w -c -p
endif

LIBPATHS += \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath=/usr/$(LIB)/tls

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-strict-aliasing -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-maybe-uninitialized

# Log files must be created in the working directory, not in vob space

export LOG_DEST := $(subst /vobs/,$(WORKING_DEST)/test_logs/,$(CURDIR))

# Logfile name is created based on unit test name

UT_OUT := $(UT_NAME:%=$(LOG_DEST)/%-out.txt)

# Setting NO_VALGRIND in make files prevents this test case
# from running when DO_VALGRIND is set
ifdef DO_VALGRIND
ifdef NO_VALGRIND
NO_RUNTEST := yes
endif
endif

# Setting NO_HELGRIND in make files prevents this test case
# from running when DO_HELGRIND is set
ifdef DO_HELGRIND
ifdef NO_HELGRIND
NO_RUNTEST := yes
endif
endif


# By default we treat the test unit tests created here as SUT
ifeq "$(TEST_TYPE)" ""
    TEST_TYPE := SUT
endif

ifeq "$(TEST_DIR)" ""
    TEST_DIR := $(subst /unit_test,,$(subst /vobs/,,$(subst /view/$(TARGET_NAME),,$(shell pwd))))
endif

# Note: UNIT_TEST_DEST is defined is base.mk
TEST_DEST := $(UNIT_TEST_DEST)/$(TEST_TYPE)/$(TEST_DIR)


LOCAL_UT := $(LOCAL_DEST)/$(UT_NAME)

DEST_UT := $(addprefix $(TEST_DEST)/, $(LOCAL_UT))


ifneq "$(COPY_DATA)" ""
	COPY_CONTENT := $(addprefix $(TEST_DEST)/, $(COPY_DATA))
endif

#------------------------------------------------------------------------------
# Rules.
#------------------------------------------------------------------------------

#ut_filter.mk should be included before the runtest
include /vobs/lc-comp/cosmos/environment/make/ut_filter.mk

ifndef NO_BUILDTEST
buildtest:: $(DEST_UT) $(COPY_CONTENT)
endif

ifndef NO_RUNTEST
ifndef SERIALTEST_PHASE
runtest:: $(UT_OUT) 
else
SEQUENCER_ARGS += -serial

serialtest:: $(UT_OUT)
endif
endif

ifeq ($(origin EXTRA_RUNTEST_ARGS), undefined)
EXTRA_RUNTEST_ARGS := LD_LIBRARY_PATH='/vobs/release/$(ARCH_NAME)/$$LIB'
endif

$(DEST_UT): $(LOCAL_UT)
	$(copy-file)


$(LOCAL_UT) :	$(CPPOBJECTS)
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRELD) $(INSTR) $(LD) $(LDFLAGS) $(SANITIZER_HELPER) $(LIBPATHS) $^ $(LIBS) -o $@

$(LOCAL_DEST)/%.o:  %.cpp
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRECXX) $(CXX) $(CPPFLAGS) $(OPTIMIZATION_OPTIONS) $(WOPTIONS) $(CPPDEFS) $(CPPINCS) -c -o $@ $<

$(UT_OUT):	$(LOCAL_DEST)/$(UT_NAME) FORCE
	$(RM) -f $@ $(@:out.txt=err.txt) $(@:out.txt=diff.txt)
	$(MKDIR) -p $(dir $@)
	$(EXTRA_RUNTEST_ARGS) \
	CUSTOMER_DIR=$(ARCH_DEST) \
	$(ARCH_DEST)/bin/ut_sequencer $(SEQUENCER_ARGS) $< $(TESTARGS) 1> $@ 2> $(@:out.txt=err.txt)
	$(INHOUSE)/bin/SmartDiff $(DIFFARGS) $(notdir $<).gold $@ $(notdir $<).err_gold $(@:out.txt=err.txt) > $(@:out.txt=diff.txt)

$(TEST_DEST)/%: %
	$(TEST) -d $(TEST_DEST)
	$(MKDIR) -p $(TEST_DEST)
	$(CP) --preserve=mode -r --force $< $(dir $@)

clean::
	$(RM) -rf $(LOCAL_DEST)
	$(RM) -rf $(DEST_UT)
	$(RM) -rf $(COPY_CONTENT)
	$(RM) -f $(UT_OUT)
	$(RM) -f $(UT_OUT:out.txt=err.txt)
	$(RM) -f $(@:out.txt=diff.txt)

.PHONY: FORCE
FORCE:
