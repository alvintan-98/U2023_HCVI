#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an HUT.
#
#------------------------------------------------------------------------------

# Variables.

UNSO_SOURCES := $(UNSO_SOURCES)

# Make sure HUT objects do not get mixed up with other things like EUTs
LOCAL_DEST := $(LOCAL_DEST)/HUT


ifeq ($(origin UTSO_SOURCES), undefined)
    UTSO_SOURCES := $(wildcard *Lib.cpp *LIB.cpp)
endif

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(filter-out $(UNSO_SOURCES) $(UTSO_SOURCES), $(wildcard *.cpp))
endif

ifndef CPPOBJECTS
    CPPOBJECTS := $(CPPSOURCES:%.cpp=$(LOCAL_DEST)/%.o)
endif

ifndef TEST_EXES
    TEST_EXES := $(CPPSOURCES:%.cpp=%.ut)
endif

ifndef UTSOS
    UTSOS := $(UTSO_SOURCES:%.cpp=%.utso)
endif

ifeq ($(origin COPY_FILES), undefined)
    COPY_FILES := $(wildcard *.qfc *.uno *.una README.txt)
endif

ifeq "$(TEST_DIR)" ""
    TEST_DIR := $(subst /unit_test,,$(subst /vobs/,,$(subst /view/$(TARGET_NAME),,$(shell pwd))))
endif

TEST_DEST := $(UNIT_TEST_DEST)/HUT/$(TEST_DIR)
RPATH     := $(shell echo $(TEST_DIR) | $(SED) -e "s/[^/]*/../g")
ALL_FILES := $(TEST_EXES) $(UTSOS) $(COPY_FILES) $(EXTRA_FILES)

CPPDEFS := $(CPPDEFS) \
	-DC_PLUSPLUS -DPHASE_EXEC_LIB

CPPINCS := \
	$(CPPINCS) \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/methods/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
    -I/vobs/objects \
    -I/vobs/src \
    -I/vobs/vars \
	-isystem $(BOOST_DIR)/include \

LIBPATHS := $(LIBPATHS) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-L$(BOOST_LIB_DIR) \
	-L/vobs/ltx_drivers/hss_driver/linux \
	-L/vobs/sys/unit_test/version1.2/ltx/linux \
	-Wl,-rpath='$$ORIGIN'/../../../../$(RPATH)/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../$(RPATH)/$(ARCH_NAME)/$(LIB)/vendor \


LIBS := $(LIBS) \
    -lLTXapplicationUT \
	-lXpm \
	-lenv_debug \
	-lexec \
	-lexec_hw \
	-lxs_diags \
	-lxs_exec \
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

TPRA_TARGET :=

ifneq "$(TPRA_FILE)" ""
TPRA_TARGET := $(addprefix $(TEST_DEST)/, $(TPRA_FILE))

$(TPRA_TARGET): $(TARGET_BASE)/tpra_files/LatestBuild.tpra
	$(copy-file)
endif

buildtest::	$(addprefix $(TEST_DEST)/, $(ALL_FILES)) $(TPRA_TARGET)

$(LOCAL_DEST)/%.o: %.cpp
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRECXX) $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) -c -o $@ $<
$(LOCAL_DEST)/%.ut: $(LOCAL_DEST)/%.o
	$(RM) -f $@
	$(PRELD) $(INSTR) $(LD) $(LDFLAGS) $< $(LIBPATHS) $(LIBS) $(MALLOC_LIBS) -o $@

$(LOCAL_DEST)/%.upf:	%.upf
	$(copy-file-or-directory-or-link)

$(LOCAL_DEST)/%.uno.gz:	%.uno.gz
	$(copy-file-or-directory-or-link)

$(LOCAL_DEST)/%:	%
	$(copy-file)

$(TEST_DEST)/%.upf:	$(LOCAL_DEST)/%.upf
	$(copy-file-or-directory-or-link)

$(TEST_DEST)/%.uno.gz:	$(LOCAL_DEST)/%.uno.gz
	$(copy-file-or-directory-or-link)

$(TEST_DEST)/%:	$(LOCAL_DEST)/%
	$(copy-file)

$(TEST_DEST)/lib%.un.so: lib%.un.so
	$(copy-file)

clean::
	$(RM) -rf $(LOCAL_DEST)
	$(RM) -rf $(TEST_DEST)


include /vobs/lc-comp/cosmos/environment/make/utso.mk

#------------------------------------------------------------------------------
# Rules to build .un.so files
#------------------------------------------------------------------------------

UNSO_LIBS := $(UNSO_SOURCES:%.cpp=$(TEST_DEST)/$(ARCH_NAME)/lib%.un.so)

buildtest:: $(UNSO_LIBS)

$(LOCAL_DEST)/$(ARCH_NAME)/%: $(LOCAL_DEST)/derived/$(ARCH_NAME)/%
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(LN) -s ../derived/$(ARCH_NAME)/$(notdir $^) $@

# Each time the MethodCompiler is run, it creates its own makefile (etc.)
# However, they are all called "Makefile" and overwrite each other.
# So therefore we cannot run the MethodCompiler in parallel.

.NOTPARALLEL: %.un.so
$(LOCAL_DEST)/derived/$(ARCH_NAME)/lib%.un.so: %.cpp
	$(RM) -f $@
	$(ARCH_DEST)/bin/MethodCompiler -into $(LOCAL_DEST)/derived -mkAll -cflags "$(UNSO_CFLAGS)" -lflags "$(UNSO_LFLAGS)" $(notdir $@) $^


#------------------------------------------------------------------------------
# Extra.
#------------------------------------------------------------------------------

MAKESIBLINGS_SKIP := $(wildcard *.contrib* *.merge* *.keep* *.distrib* *~)
MAKESIBLINGS := $(filter-out $(MAKESIBLINGS_SKIP),$(wildcard Makefile*))

HUT_ACCEPT_FILES := $(COPY_FILES) $(CPPSOURCES) $(UTSO_SOURCES) $(EXTRA_FILES) $(MAKESIBLINGS)
HUT_SUBMIT_FILES := $(HUT_ACCEPT_FILES:%=SUBMITTED/%)


unAccept:
	/vobs/sys/unit_test/scripts/MakeUnAccept.csh

submitHUT:
	/vobs/sys/unit_test/scripts/MakeSubmit.csh $(HUT_SUBMIT_FILES)

SQAsubmitHUT:
	/vobs/sys/unit_test/scripts/MakeSubmit.csh -SQAmode $(HUT_SUBMIT_FILES)

acceptHUT:
	/vobs/sys/unit_test/scripts/MakeAccept.csh $(HUT_ACCEPT_FILES)

