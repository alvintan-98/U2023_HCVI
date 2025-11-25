#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an ART "as_tool" test.
#
#------------------------------------------------------------------------------

ifeq ($(origin ART_TOOLS), undefined)
    ART_TOOLS := $(wildcard *.as_tool)
endif

TOOL_EXES  := $(ART_TOOLS:%.as_tool=$(LOCAL_DEST)/%.test)

LOG_DEST := $(subst /vobs/,$(WORKING_DEST)/test_logs/,$(shell pwd))

RESULTS := \
	$(TOOL_EXES:%.test=$(LOG_DEST)/%.test-out.txt)

LIBS := $(LIBS) \
	-lXm \
	-lXt \
	-lX11 \
	-lXext \
	-lObjProc \
	-lenv_debug \
	-lenvision \
	-lltx_main \
	-lev_com \
	-lltx_com \
	-lvars \
	-levxa \
	-lltx_mtp \
	-lclasslib \
	-lltx_util \
	-lltx_eal_client_rpc \
	-lltx_eim_proc_client_rpc \
	-lltx_faproc_client_rpc \
	-lltx_evxio_client_rpc \
	-lltx_nicif_client_rpc \
	-lltx_notify_client_rpc \
	-lltx_led_client_rpc \
	-lnsl \
	-ldl \
	-lcrypt \
	-lrt \
	-lXpm \
	-lexpat \
	-ll \
	-lm \
	-lgenutil \
	-lrt \
	-lyxx \
	-lz \
	-ldl \
	-lsys \

LIBPATHS := $(LIBPATHS) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/src/LicenseMgr/i686 \
	-L/usr/X11R6/lib

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-strict-aliasing -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable

#------------------------------------------------------------------------------
# Rules to build a testcase.
#------------------------------------------------------------------------------

prebuild:: $(LOCAL_DEST)/

buildtest::	$(TOOL_EXES)

$(LOCAL_DEST)/%.test: $(LOCAL_DEST)/%.o
	$(RM) -f $@
	$(PRELD) $(INSTR) $(LD) $(LDFLAGS) $< $(LIBPATHS) $(LIBS) -o $@


$(LOCAL_DEST)/%.o: %.as_tool
	$(RM) -f $@
	$(PRECXX) $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(OPTIMIZATION_OPTIONS) $(WOPTIONS) $(CPPDEFS) $(CPPINCS) -c -x c++ -o $@ $<

%/:
	$(MKDIR) -p $@ 


#------------------------------------------------------------------------------
# Rules to run a testcase.
# FORCE forces the testcase to be run every time.
#------------------------------------------------------------------------------

runtest::	$(RESULTS) 
.NOTPARALLEL: $(RESULTS) 

$(LOG_DEST)/%.test-out.txt:	%.test FORCE
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	CUSTOMER_DIR=$(ARCH_DEST) \
	PATH=$(ARCH_DEST)/bin:$(ARCH_DEST)/bin/$(TESTER):$(PATH) \
	LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/$(LIB) \
	$(PURIFY_OPTS_TEST) $(PURECOV_OPTS_TEST) \
	/vobs/build/scripts/run_ut $< >& $@
	$(GREP) -q ART_PASS $@
	(! $(GREP) -q ART_FAIL $@)

.PHONY: FORCE
FORCE:


#------------------------------------------------------------------------------
# Cleanup
#------------------------------------------------------------------------------

clean::
	$(RM) -rf $(LOCAL_DEST)
	$(RM) -rf $(RESULTS)

