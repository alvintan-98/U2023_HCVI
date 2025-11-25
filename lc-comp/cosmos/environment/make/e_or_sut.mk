#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an SUT or an EUT.
#
#------------------------------------------------------------------------------

# Variables.

UNSO_SOURCES := $(UNSO_SOURCES)
UTSO_SOURCES := $(UTSO_SOURCES)

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(filter-out $(UNSO_SOURCES) $(UTSO_SOURCES), $(wildcard *.cpp))
endif

ifndef ALLOBJECTS
    CPPOBJECTS := $(CPPSOURCES:%.cpp=$(LOCAL_DEST)/%.o)
    UNSO_OBJECTS := $(UNSO_SOURCES:%.cpp=$(LOCAL_DEST)/%.o)
    ALLOBJECTS := $(CPPOBJECTS) $(UNSO_OBJECTS) $(UTSO_OBJECTS)
endif

ifndef TEST_EXES
    TEST_EXES := $(CPPSOURCES:%.cpp=%.ut)
endif

SKIP_FILES := $(wildcard *.contrib*) $(wildcard *.merge*) $(wildcard *.keep*) $(wildcard *.distrib*) $(wildcard *~)
ifeq ($(origin COPY_FILES), undefined)
    COPY_FILES := $(wildcard *.err* *.uno *.una)
endif

COPY_FILES := $(filter-out $(SKIP_FILES), $(COPY_FILES))

ifeq ($(origin UNISON_CONFIG), undefined)
    UNISON_CONFIG := $(wildcard *unison_config*)
endif

UNISON_CONFIG := $(filter-out $(SKIP_FILES), $(UNISON_CONFIG))

ifeq ($(origin USER_CONFIG), undefined)
    USER_CONFIG := $(wildcard *user_config*)
endif

USER_CONFIG := $(filter-out $(SKIP_FILES), $(USER_CONFIG))

ifeq "$(TEST_DIR)" ""
    TEST_DIR := $(subst /unit_test,,$(subst /vobs/,,$(subst /view/$(TARGET_NAME),,$(shell pwd))))
endif

TEST_DEST := $(UNIT_TEST_DEST)/$(TEST_TYPE)/$(TEST_DIR)

ALL_FILES := $(TEST_EXES) $(COPY_FILES) $(USER_CONFIG) $(UNISON_CONFIG) $(EXTRA_FILES)


CPPDEFS := $(CPPDEFS) \
	-DC_PLUSPLUS -DPHASE_EXEC_LIB

CPPINCS := $(CPPINCS) \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/{cosmlib,cap,stdf/lib/include} \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/src/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/sys \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \

# There has got to be less libraries than this??

LIBS := $(LIBS) \
	-lXpm \
	-lenv_debug \
	-lexec \
	-lexec_hw \
	-lDCVDatalog \
	-lDCVLoadboard \
	-ltpa \
	-ltpa_hw \
	-lxs_diags \
	-lxs_exec \
	-ldebug_vars -lvars \
	-lbifs \
	-lltxcmath \
	-lobjects \
	-lboost_unison_serialization \
	-lCosmLib \
	-lltxcstdf \
	-lboost_unison_iostreams \
	-lidrivers \
	-lutlResource \
	-lsys \
	-lev_com \
	-lltx_com \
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
	-ltc \
	-ltc_drivers \
	-lhss \
	-ledt \
	-lbussem \
	-lltx_mtp_exec \
	-lpwrup \
	-linventory \
	-lmsdETIC_hw \
	-lMsdClassUtils \
	-lMsdMemUtils \
	-lnsl \
	-ldl \
	-lcrypt \
	-lrt \
	-lexpat \
	-ll \
	-lm \
	-lyxx \
	-lz \
	-loem_g \
	-lrt \
	-lltxfftw \
	-lltxrfftw \
	-lltxgpib \
	-lCoreLib \
	-lCosmLib \
	-lTesterBus \
	-lbifs \
	-lUnitTest++ \
	-lObjProc \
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
	-L/vobs/sys/unit_test/version1.2/ltx/linux \
	-L/usr/X11R6/lib

LDFLAGS += -rdynamic

LOG_DEST := $(subst /vobs/,$(WORKING_DEST)/test_logs/,$(shell pwd))

# Rules to build a testcase.

prebuild::

buildtest::	$(addprefix $(TEST_DEST)/, $(ALL_FILES))

$(LOCAL_DEST)/%.o: %.cpp
	$(RM) -f $@
	$(PRECXX) $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) -c -o $@ $<
$(LOCAL_DEST)/%.ut: $(LOCAL_DEST)/%.o
	$(RM) -f $@
	$(PRELD) $(INSTR) $(LD) $(LDFLAGS) $< $(LIBPATHS) $(LIBS) $(MALLOC_LIBS) -o $@

$(LOCAL_DEST)/clean_patterns::
	$(RM) -f $(wildcard $(LOCAL_DEST)/*.upf $(LOCAL_DEST)/*/*.upf)

# If the .una or .uno input files are obsolete, the compiled .upf derived objects are also obsolete,
# However, the customer program detects that the inputs changed but does not recompile them;
# it issues a Warning: "Please recompile the pattern" and fails runtest.
# This rule deletes outdated .upf files at buildtest to prevent the runtest failure.
$(LOCAL_DEST)/%.una: %.una
	$(MAKE) $(CGNU) -k -f $(MAKEFILE) $(LOCAL_DEST)/clean_patterns
	$(copy-file)

$(LOCAL_DEST)/%.uno: %.uno
	$(MAKE) $(CGNU) -k -f $(MAKEFILE) $(LOCAL_DEST)/clean_patterns
	$(copy-file)

$(LOCAL_DEST)/unison_config:	unison_config
	$(copy-file)
	$(CHMOD) 444 $@

$(LOCAL_DEST)/%:	%
	$(copy-file)

$(TEST_DEST)/%:	$(LOCAL_DEST)/%
	$(copy-file)


#------------------------------------------------------------------------------
# Rules to build .un.so files
#------------------------------------------------------------------------------

UNSO_LIBS := $(UNSO_SOURCES:%.cpp=$(TEST_DEST)/lib%.un.so)
UNSO_CFLAGS := $(UNSO_CFLAGS) -isystem $(BOOST_DIR)/include -I/vobs/lc-comp/cosmos 

buildtest:: $(UNSO_LIBS)

$(LOCAL_DEST)/%: $(LOCAL_DEST)/derived/$(ARCH_NAME)/%
	$(copy-file)

# Each time the MethodCompiler is run, it creates its own makefile (etc.)
# However, they are all called "Makefile" and overwrite each other.
# So therefore we cannot run the MethodCompiler in parallel.

.NOTPARALLEL: %.un.so
$(LOCAL_DEST)/derived/$(ARCH_NAME)/lib%.un.so: %.cpp
	$(RM) -f $@
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -into $(LOCAL_DEST)/derived -mkAll -cflags "$(UNSO_CFLAGS)" -lflags "$(UNSO_LFLAGS)" $(notdir $@) $^


include /vobs/lc-comp/cosmos/environment/make/utso.mk

#------------------------------------------------------------------------------
# Rules to build .utso files
#------------------------------------------------------------------------------

buildtest:: $(addprefix $(TEST_DEST)/, $(UTSOS))

#------------------------------------------------------------------------------
# Rules to run a testcase.
#------------------------------------------------------------------------------

#ut_filter.mk should be included before the runtest
include /vobs/lc-comp/cosmos/environment/make/ut_filter.mk

# .NOTPARALLEL $(RESULTS) prevents multiple .ut's from locking each other out of shared memory

RESULTS := $(TEST_EXES:%.ut=$(LOG_DEST)/%.ut-out.txt)

.NOTPARALLEL: $(RESULTS)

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
RESULTS :=
endif
endif


ifndef NO_RUNTEST
ifndef SERIALTEST_PHASE
runtest:: $(RESULTS)
else
SEQUENCER_ARGS += -serial

serialtest:: $(RESULTS)
endif
endif

# FORCE forces the testcase to be run every time.

$(LOG_DEST)/%.ut-out.txt: $(LOCAL_DEST)/%.ut FORCE
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	# Remove junk files that were copied (or created manually) in LOCAL_DEST
	$(RM) -f $(wildcard $(LOCAL_DEST)/*.contrib*) $(wildcard $(LOCAL_DEST)/*.merge*) $(wildcard $(LOCAL_DEST)/*.keep*) $(wildcard $(LOCAL_DEST)/*.distrib*) $(wildcard $(LOCAL_DEST)/*~)
	# Conditionally remove any temporary unison_config* leftover from a previous run.
	# Temporaries are copies of unison_config.fx, or similar.
	$(RM) -f  $(filter-out $(addprefix $(LOCAL_DEST)/,$(wildcard *unison_config*)), $(wildcard $(LOCAL_DEST)/*unison_config*))
	#
	# Conditionally remove any temporary user_config* leftover from a previous run.
	# Temporaries are copies of user_config.fx, or similar.
	$(RM) -f  $(filter-out $(addprefix $(LOCAL_DEST)/,$(wildcard *user_config*)), $(wildcard $(LOCAL_DEST)/*user_config*))
	#
	# LTXHOME overrides the default /opt/ltx/ltx_os which is set by set_os
	CUSTOMER_DIR=$(ARCH_DEST) \
	LTXHOME=$(ARCH_DEST) \
	PATH=$(ARCH_DEST)/bin:$(PATH) \
	UNISON_ADDON_DEV=$(TARGET_DEST)/unison_addons \
	$(ARCH_DEST)/bin/ut_sequencer $(SEQUENCER_ARGS) $< >& $@
	! egrep -e 'Unit test Erro[Rr]|glibc detected|[nN]o such file|Exception mismatch|^EnvSetup|^FAILURE' $@

$(LOG_DEST)/%: %
	$(copy-file)

.PHONY: FORCE
FORCE:


#------------------------------------------------------------------------------
# Rule to clean up everything that we made.
#------------------------------------------------------------------------------

clean::
	$(RM) -rf $(LOCAL_DEST)
	$(RM) -rf $(TEST_DEST)
	$(RM) -rf $(RESULTS)

