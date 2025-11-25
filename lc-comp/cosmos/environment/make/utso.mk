#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an HUT.
#
#------------------------------------------------------------------------------

# Variables.

ifndef LOCAL_DEST
UTSO_DIR := $(ARCH_NAME)
else
UTSO_DIR := $(LOCAL_DEST)
endif


ifeq ($(origin UTSO_SOURCES), undefined)
    UTSO_SOURCES := $(wildcard *Lib.cpp *LIB.cpp)
endif

ifndef UTSOS
    UTSOS := $(UTSO_SOURCES:%.cpp=%.utso)
endif

UTSO_OBJECTS := $(UTSO_SOURCES:%.cpp=$(UTSO_DIR)/%.o)

CPPDEFS := $(CPPDEFS) \
	-DC_PLUSPLUS -DPHASE_EXEC_LIB

ifndef CPPINCS
CPPINCS := \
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
	-isystem $(BOOST_DIR)/include \

endif

ifndef LIBPATHS

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L$(BOOST_LIB_DIR) \
	-L/vobs/ltx_drivers/hss_driver/linux \
	-L/vobs/sys/unit_test/version1.2/ltx/linux \
	-L/usr/X11R6/lib

endif

ifndef LIBS

LIBS := \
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

endif

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-strict-aliasing -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-maybe-uninitialized

#------------------------------------------------------------------------------
# Rules.
#------------------------------------------------------------------------------
prebuild::

$(UTSO_DIR)/%.o: %.cpp
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	$(PRECXX) $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(OPTIMIZATION_OPTIONS) $(WOPTIONS) $(CPPDEFS) $(CPPINCS) -c -o $@ $<
.NOTPARALLEL: %.utso

$(UTSO_DIR)/%.utso: $(UTSO_DIR)/%.o
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	$(LD) $(LDFLAGS) -shared $< $(EXTRA_UTSO_OBJECTS) $(LIBPATHS) -lLTXutsoUT $(UTSO_LIBS) -lUnitTest++ -o $@

clean::
	$(RM) -f $(UTSOS)
	$(RM) -f $(UTSO_OBJECTS)



