include /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := \
	evxa_basic_demo.cxx \
	evxa_io_demo.cxx \
	evxa_program_demo.cxx \
	evxa_program_state_notification.cxx \
	evxa_program_input.cxx \
	evxa_program_entry_points.cxx \

CPPDEFS := -DLINUX_TARGET
CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \
    -fnon-call-exceptions \

CPPINCS := \
	-I. \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \

EVXA_PROGRAM_DEMO_OBJS := \
	$(LOCAL_DEST)/evxa_program_demo.o \
	$(LOCAL_DEST)/evxa_program_state_notification.o \
	$(LOCAL_DEST)/evxa_program_input.o \
	$(LOCAL_DEST)/evxa_program_entry_points.o \

DEMOS := \
	evxa_basic_demo \
	evxa_io_demo \
	evxa_program_demo \
	
INSTALL_DIR := $(WORKING_DEST)/sqa/$(ARCH_NAME)/sqa_evx/scripted_test/evxa

INSTALLED_DEMOS := $(DEMOS:%=$(INSTALL_DIR)/%)

DEMOS_BIN := $(LOCAL_DEST)/bin

LOCAL_DEMOS := $(DEMOS:%=$(DEMOS_BIN)/%)

CXXOBJECTS := $(CXXSOURCES:%.cxx=$(LOCAL_DEST)/%.o)

CXXDIRS := $(sort $(dir $(CXXOBJECTS)))


prebuild:: $(DEMOS_BIN)/ $(CXXDIRS)
executable:: $(INSTALLED_DEMOS)

$(INSTALLED_DEMOS): $(LOCAL_DEMOS)

$(LOCAL_DEST)/%.o:  %.cxx $(GCH)
	$(PRECXX) $(CXX) $(CPPFLAGS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) $(PCHINC) -fPIC -c -o $@ $<

LIBPATHS += \
        -L/vobs/release/$(ARCH_NAME)/$(LIB) \
        -L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
        -Wl,-rpath='$$ORIGIN'/../$(LIB) \
        -Wl,-rpath='$$ORIGIN'/../$(LIB)/vendor \
        -Wl,-rpath='$$ORIGIN'/../../../../../../../$(ARCH_NAME)/$(LIB) \
        -Wl,-rpath='$$ORIGIN'/../../../../../../../$(ARCH_NAME)/$(LIB)/vendor \
        -Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB) \
        -Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \

LIBS := \
	-lboost_unison_filesystem \
	-levxa \

$(DEMOS_BIN)/evxa_basic_demo: $(LOCAL_DEST)/evxa_basic_demo.o
	$(CXX) $(LDFLAGS) $< $(LIBPATHS) $(LIBS) -o $@


$(DEMOS_BIN)/evxa_io_demo: $(LOCAL_DEST)/evxa_io_demo.o
	$(CXX) $(LDFLAGS) $< $(LIBPATHS) $(LIBS) -o $@


$(DEMOS_BIN)/evxa_program_demo: $(EVXA_PROGRAM_DEMO_OBJS)
	$(CXX) $(LDFLAGS) $(EVXA_PROGRAM_DEMO_OBJS) $(LIBPATHS) $(LIBS) -o $@




$(INSTALL_DIR)/%: $(DEMOS_BIN)/%
	$(copy-file)

%/:
	$(MKDIR) -p $@

clean::
	$(RM) -f $(CXXOBJECTS)
	$(RM) -f $(LOCAL_DEMOS)
	$(RM) -f $(INSTALLED_DEMOS)
	


