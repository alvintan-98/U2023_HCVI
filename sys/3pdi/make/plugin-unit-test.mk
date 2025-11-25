#------------------------------------------------------------------------------
#
# Common unit-test makefile for 3rd-party plugin developers.
#
#------------------------------------------------------------------------------

# Locations.

CP    := /bin/cp
CXX   := /usr/bin/g++
EGREP := /bin/egrep
MKDIR := /bin/mkdir
RM    := /bin/rm


ifndef BUILD_BITS
	export BUILD_BITS := 64
endif

ifneq "$(BUILD_BITS)" "32"
	MBITS := -m64
	LIB := lib64
	FLEXLM_LIBS :=
else
	MBITS := -m32
	LIB := lib
endif

ifndef GCC_VERSION
	export GCC_VERSION := $(shell $(CXX) -dumpversion)
endif

ifeq "$(GCC_VERSION)" "4.4.6"
	CXX += -std=c++0x
else
	CXX += -std=c++2a
endif

# Defaults.

CPPINCS += \
    -I$(CUSTOMER_DIR)/include \
    -I$(CUSTOMER_DIR)/unison/ltx/include \
    -I$(CUSTOMER_DIR)/../3pdi/include \
    -I.. \
    -I../include \

ifdef BOOST_DIR
CPPINCS += -isystem $(BOOST_DIR)/include
endif

CPPFLAGS += \
	$(MBITS) -fmessage-length=0 -fPIC \
	-Werror -Wwrite-strings -Wreturn-type -Wno-unused-value \
	-Werror=unused-local-typedefs \
	-g -DDEBUG -mno-sse2 -mno-sse3 -mno-mmx \

ifdef DO_GCOV
CPPFLAGS += -O0 -coverage -fprofile-arcs -ftest-coverage -fno-inline
LDFLAGS += -fprofile-arcs -lgcov
endif


define copy-file
	$(MKDIR) -p $(dir $@)
	$(CP) --force --remove-destination --preserve=mode $< $@
endef

ifneq ($(wildcard $(TARGET)HUT.*), )
FILES_HUT := \
	$(ARCH_NAME)/HUT/$(TARGET).una \
	$(ARCH_NAME)/HUT/$(TARGET)Lib.utso \
	$(ARCH_NAME)/HUT/$(TARGET)HUT.ut
endif

ifneq ($(wildcard $(TARGET).una), )
FILES_EUT += $(ARCH_NAME)/$(TARGET).una
endif
ifneq ($(wildcard $(TARGET)EUT.uno), )
FILES_EUT += $(ARCH_NAME)/$(TARGET)EUT.uno
endif
ifneq ($(wildcard $(TARGET)EUT.err), )
FILES_EUT += $(ARCH_NAME)/$(TARGET)EUT.err
endif
ifneq ($(wildcard $(TARGET)EUT.*), )
FILES_EUT += \
	$(ARCH_NAME)/unison_config \
	$(ARCH_NAME)/$(TARGET)Lib.utso \
	$(ARCH_NAME)/$(TARGET)EUT.ut-out.txt
endif




#------------------------------------------------------------------------------
# Build rules.
#------------------------------------------------------------------------------

build:: hut eut

doc::

all: build doc

hut: $(FILES_HUT)
eut: $(FILES_EUT)

#------------------------------------------------------------------------------
# Rules to build the HUT test-case.
#------------------------------------------------------------------------------

$(ARCH_NAME)/HUT/%.ut: $(ARCH_NAME)/HUT/%.o
	$(RM) -f $@
	LD_LIBRARY_PATH=$(CUSTOMER_DIR)/$(LIB):$(CUSTOMER_DIR)/$(LIB)/vendor \
	$(CXX) $(MBITS) $< \
	$(LDFLAGS) \
	-L$(CUSTOMER_DIR)/$(LIB) \
	-L$(CUSTOMER_DIR)/$(LIB)/vendor \
	-Wl,-rpath=$(CUSTOMER_DIR)/$(LIB) \
	-Wl,-rpath=$(CUSTOMER_DIR)/$(LIB)/vendor \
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
	-ldebug_vars \
	-lvars \
	-lbifs \
	-lltxcmath \
	-lobjects \
	-lCosmLib \
	-lltxcstdf \
	-lidrivers \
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
	-lplugins \
	-luiiRt \
	-lstgcore_uipc \
	-o $@

$(ARCH_NAME)/HUT/%.o: %.cpp
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	$(CXX) $(CPPFLAGS) $(CPPINCS) $(CPPDEFS) -c -o $@ $<

$(ARCH_NAME)/HUT/%.utso: $(ARCH_NAME)/%.utso
	$(copy-file)

$(ARCH_NAME)/HUT/%.una: %.una
	$(copy-file)


#------------------------------------------------------------------------------
# Rules to build and run the EUT test-case.
#------------------------------------------------------------------------------

$(ARCH_NAME)/%.ut-out.txt:  $(ARCH_NAME)/%.ut FORCE
	$(RM) -f $@
	LTXHOME=$(CUSTOMER_DIR) \
	PATH=$(CUSTOMER_DIR)/bin:$(CUSTOMER_DIR)/bin/FX1:/usr/bin:/bin \
	LD_LIBRARY_PATH=$(CUSTOMER_DIR)/$(LIB):$(CUSTOMER_DIR)/$(LIB)/vendor \
	$(CUSTOMER_DIR)/bin/FX1/ut_sequencer $< >& $@
	! $(EGREP) -e 'Unit test Erro[Rr]|glibc detected|[nN]o such file|Exception mismatch|^EnvSetup|^FAILURE' $@

.PHONY: FORCE
FORCE:

$(ARCH_NAME)/%.ut: $(ARCH_NAME)/%.o
	$(RM) -f $@
	LD_LIBRARY_PATH=$(CUSTOMER_DIR)/$(LIB):$(CUSTOMER_DIR)/$(LIB)/vendor \
	$(CXX) $(MBITS) $< \
	$(LDFLAGS) \
	-L$(CUSTOMER_DIR)/$(LIB) \
	-L$(CUSTOMER_DIR)/$(LIB)/vendor \
	-Wl,-rpath=$(CUSTOMER_DIR)/$(LIB) \
	-Wl,-rpath=$(CUSTOMER_DIR)/$(LIB)/vendor \
	-L$(CUSTOMER_DIR)/../3pdi/$(ARCH_NAME)/lib \
	-lLTXexternalUT \
	-lObjProc \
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
	-lvars \
	-lbifs \
	-lltxcmath \
	-lobjects \
	-lCosmLib \
	-lltxcstdf \
	-lidrivers \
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
	-lbifs \
	-lUnitTest++ \
	-lplugins \
	-luiiRt \
	-lstgcore_uipc \
	-o $@

$(ARCH_NAME)/%.o: %.cpp
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	$(CXX) $(MBITS) $(CPPFLAGS) $(CPPINCS) $(CPPDEFS) -c -o $@ $<

$(ARCH_NAME)/%.utso: $(ARCH_NAME)/%.o
	$(CXX) $(MBITS) -shared $< \
	-L$(CUSTOMER_DIR)/$(LIB) -L$(CUSTOMER_DIR)/../3pdi/$(ARCH_NAME)/lib \
	 $(LIBPATHS) $(RPATHS) $(LIBNAMES) $(LDFLAGS) \
	-lLTXutsoUT -lplugins -lUnitTest++ \
	-o $@

$(ARCH_NAME)/%.una: %.una
	$(copy-file)

$(ARCH_NAME)/%.uno: %.uno
	$(copy-file)

$(ARCH_NAME)/%.err: %.err
	$(copy-file)

$(ARCH_NAME)/unison_config: unison_config
	$(copy-file)


#------------------------------------------------------------------------------
# Rules to clean up.
#------------------------------------------------------------------------------

clean:
	$(RM) -rf $(ARCH_NAME)

