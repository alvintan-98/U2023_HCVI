#------------------------------------------------------------------------------
# Variables. These can be overridden or extended by the calling makefile.
# TEST_DEST and/or ALT_TEST_DEST may be set before including this makefile.
#------------------------------------------------------------------------------

ifeq ($(origin SRC_FILES), undefined)
    SRC_FILES := $(filter-out Makefile $(ARCH_NAME)%, $(patsubst ./%,%,$(shell $(FIND) . \! -name ".*" -print)))
endif

ifndef TEST_DEST
	TEST_DEST := $(subst /vobs/sys/unison_test,$(UNIT_TEST_DEST),$(shell "pwd"))
endif

ifeq "$(TEST_DIR)" ""
    TEST_DIR := $(subst /unit_test,,$(subst /vobs/,,$(subst /view/$(TARGET_NAME),,$(shell pwd))))
endif

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(wildcard Program/*.cpp)
endif

ifndef TEST_EXES
    TEST_EXES := $(CPPSOURCES:%.cpp=%.ut)
endif

ifeq "$(CUSTOMER_MAKE)" ""
    CUSTOMER_MAKE := $(wildcard Program/*.make)
endif

RPATH     := $(shell echo $(TEST_DIR) | $(SED) -e "s/[^/]*/../g")

CPPINCS := $(CPPINCS) \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/ltx_mtp \

LIBPATHS := $(LIBPATHS) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-L$(BOOST_LIB_DIR) \
	-L/vobs/ltx_drivers/hss_driver/linux \
	-L/vobs/sys/unit_test/version1.2/ltx/linux \
	-L/usr/X11R6/lib \
	-Wl,-rpath='$$ORIGIN'/../../$(RPATH)/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../$(RPATH)/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(ARCH_NAME)/$(LIB)/vendor \



LIBS := $(LIBS) \
    -lLTXapplicationUT \
	-lXpm \
	-lenv_debug \
	-lexec \
	-lexec_hw \
	-lxs_exec \
	-lxs_diags \
	-lDCVDatalog \
	-lDCVLoadboard \
	-ltpa \
	-ltpa_hw \
	-ldebug_vars -lvars \
	-lbifs \
	-lltxcmath \
	-lobjects \
	-lCosmLib \
	-lltxcstdf \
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
	-lm \
	-lyxx \
	-lz \
	-lrt \
	-lltxfftw \
	-lltxrfftw \
	-lltxgpib \
	-lCoreLib \
	-lCosmLib \
	-lbifs \
	-luiiRt \
	-lstgcore_uxi \

#------------------------------------------------------------------------------
# Rules.
#------------------------------------------------------------------------------

LOCAL_TARGETS := $(addprefix $(LOCAL_DEST)/, $(SRC_FILES) $(TEST_EXES))

$(LOCAL_DEST)/%.upf: %.upf
	$(copy-file-or-directory-or-link)

$(LOCAL_DEST)/%.uno.gz: %.uno.gz
	$(copy-file-or-directory-or-link)

$(LOCAL_DEST)/%: %
	$(copy-file-or-directory)

$(LOCAL_DEST)/Program/%.ut: Program/%.cpp
	$(RM) -f $@
	LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/$(LIB) \
	$(PRELD) $(INSTR) $(CXX) $(CPPFLAGS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) $(LIBPATHS) $(LIBS) $(LDFLAGS) $(MALLOC_LIBS) -o $@ $<

ifneq "$(TPRA_FILE)" ""

TPRA_TARGET := $(addprefix $(LOCAL_DEST)/Program/, $(TPRA_FILE))

LOCAL_TARGETS := $(LOCAL_TARGETS) $(TPRA_TARGET)

$(TPRA_TARGET): $(TARGET_BASE)/tpra_files/LatestBuild.tpra
	$(copy-file)
endif

# The filtering is to make sure that pattern binaries are copied after the pattern source.
# We also want the .un.so library to be copied after the .cpp files.

LOCAL_FILES := $(filter-out $(LOCAL_DEST) %/Makefile, $(shell $(MKDIR) -p $(LOCAL_DEST); $(FIND) $(LOCAL_DEST) \! -name ".*" -print))
UNSO_FILES := $(filter %.un.so, $(LOCAL_FILES))
PATTERN_BINARY := $(filter %.upf, $(LOCAL_FILES))
LOCAL_FILES := $(filter-out $(UNSO_FILES) $(PATTERN_BINARY), $(LOCAL_FILES)) $(PATTERN_BINARY) $(UNSO_FILES)

DEST_FILES := $(patsubst $(LOCAL_DEST)/%,$(TEST_DEST)/%,$(LOCAL_FILES))

$(TEST_DEST)/%: $(LOCAL_DEST)/%
	$(copy-file-or-directory-or-link)

ifdef ALT_TEST_DEST
ALT_DEST_FILES := $(patsubst $(LOCAL_DEST)/%,$(ALT_TEST_DEST)/%,$(LOCAL_FILES))

$(ALT_TEST_DEST)/%: $(LOCAL_DEST)/%
	$(copy-file-or-directory-or-link)

endif

#------------------------------------------------------------------------------
# Targets.
#------------------------------------------------------------------------------

buildtest:: copy_files

clean::
	$(RM) -rf $(LOCAL_DEST)

# This runs the makefile that we supply to the customer. We use the customer makefile rather
# than our own rules to make sure that it will run ok when we give it to the customer.

customer_make: $(LOCAL_TARGETS)
	$(MAKE) $(CGNU) -k CUSTOMER_DIR=$(ARCH_DEST) LIB=$(LIB) PATH=/vobs/release/$(ARCH_NAME)/bin:/vobs/release/$(ARCH_NAME)/bin/$(TESTER):/bin:/usr/bin --directory=$(dir $(LOCAL_DEST)/$(CUSTOMER_MAKE)) -f $(notdir $(CUSTOMER_MAKE)) $(JOPT) all

# Unfortunately make figures out files, dependencies, etc. when it is started up (whether variables are defined with '=' or ':=').
# However, we don't really know what to copy out into the build until the customer makefile is executed. So, the only way to get
# the full list of files to copy is to invoke another make which can run the "find" command to build up the entire list. This
# other make is actually just this file invoked recursively.

copy_files: customer_make
	$(MAKE) $(CGNU) -k -f Makefile $(JOPT) sub_copy_files

sub_copy_files: $(DEST_FILES) $(ALT_DEST_FILES)

