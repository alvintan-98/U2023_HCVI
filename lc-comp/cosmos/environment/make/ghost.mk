#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an ART "as_ghost" test.
#
#------------------------------------------------------------------------------

ifeq ($(origin ART_GHOSTS), undefined)
    ART_GHOSTS := $(wildcard *.as_ghost)
endif


GHOST_EXES := $(ART_GHOSTS:%.as_ghost=$(LOCAL_DEST)/%.test)
GHOST_OBJS := $(ART_GHOSTS:%.as_ghost=$(LOCAL_DEST)/%.o)

LOG_DEST := $(subst /vobs/,$(WORKING_DEST)/test_logs/,$(shell pwd))

RESULTS := $(GHOST_EXES:%.test=$(LOG_DEST)/%.test-out.txt)

# Setting NO_VALGRIND in make files prevents this test case
# from running when DO_VALGRIND is set
ifdef DO_VALGRIND
ifdef NO_VALGRIND
NO_RUNTEST := yes
RESULTS :=
endif
endif

# Setting NO_HELGRIND in make files prevents this test case
# from running when DO_HELGRIND is set
ifdef DO_HELGRIND
ifdef NO_HELGRIND
NO_RUNTEST := yes
RESULTS :=
endif
endif


LIBS := $(LIBS) \
	-lXm \
	-lXt \
	-lX11 \
	-lXext \
	-lenv_debug \
	-lexec \
	-lexec_hw \
	-lxs_exec \
	-lxs_diags \
	-ltpa \
	-ltpa_hw \
	-lltx_main \
	-lCoreLib \
	-lCap \
	-lCosmLib \
	-lltxcstdf \
	-lDCVDatalog \
	-lev_com \
	-lltx_com \
	-lmsdETIC_hw \
	-lMsdPattern \
	-lMsdClassUtils \
	-lMsdMemUtils \
	-ltc \
	-ltc_drivers \
	-lhss \
	-ledt \
	-lbussem \
	-ltpa \
	-ltpa_hw \
	-lpwrup \
	-linventory \
	-lltx_mtp_exec \
	-ldebug_vars -lvars \
	-lbifs \
	-lltxcmath \
	-lidrivers \
	-lutlResource \
	-lsys \
	-lobjects \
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
	-lz \
	-ldl \
	-lltxfftw \
	-lltxrfftw \
	-lltxgpib \
	-lgenutil \
	-loem_g \
	-lyxx \
	-luiiRt \
	-lstgcore_uxi \

LIBPATHS := $(LIBPATHS) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-L/vobs/release/$(ARCH_NAME)/extm/ovi/lib \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/extm/ovi/lib \
	-L$(BOOST_LIB_DIR) \
	-L/vobs/ltx_drivers/hss_driver/linux \
	-L/vobs/src/LicenseMgr/i686 \
	-L/usr/X11R6/lib

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-strict-aliasing -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable

#------------------------------------------------------------------------------
# Rules to build a testcase.
#------------------------------------------------------------------------------

prebuild:: $(LOCAL_DEST)/

buildtest::	$(GHOST_EXES)

$(LOCAL_DEST)/%.test: $(LOCAL_DEST)/%.o
	$(RM) -f $@
	$(PRELD) $(INSTR) $(LD) $(LDFLAGS) $< $(LIBPATHS) $(LIBS) $(MALLOC_LIBS) -o $@

$(LOCAL_DEST)/%.o: %.as_ghost
	$(RM) -f $@
	$(PRECXX) $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(OPTIMIZATION_OPTIONS) $(WOPTIONS) $(CPPDEFS) $(CPPINCS) -c -x c++ -o $@ $<

%/:
	$(MKDIR) -p $@


#------------------------------------------------------------------------------
# Rules to run a testcase.
# FORCE forces the testcase to be run every time.
#------------------------------------------------------------------------------

#ut_filter.mk should be included before the runtest
include /vobs/lc-comp/cosmos/environment/make/ut_filter.mk

ifndef NO_RUNTEST
ifndef SERIALTEST_PHASE
runtest::	$(RESULTS) 
else
serialtest::	$(RESULTS)
endif
endif

.NOTPARALLEL: $(RESULTS) 


$(LOG_DEST)/%.test-out.txt:	%.test FORCE
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	CUSTOMER_DIR=$(ARCH_DEST) \
	PATH=$(ARCH_DEST)/bin:$(ARCH_DEST)/bin/$(TESTER):$(PATH) \
	LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/$(LIB):/vobs/release/$(ARCH_NAME)/extm/ovi/lib \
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

