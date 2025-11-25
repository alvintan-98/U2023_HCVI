include /vobs/lc-comp/cosmos/environment/make/base.mk
-include /vobs/build/packages/stgcore_tpra.mk
-include /vobs/build/packages/stgcore_uxi.mk
AR_TARGET := evxa
AR_LIB_DEST := $(ARCH_DEST)/$(LIB)
ifneq "$(PRODUCT)" "uxi2evxa"
TARGET    := evxa
endif

CXXSOURCES := \
	build_info.cxx \
	EVXA.cxx \
	EVXAInternalStatus.cxx \
	ConnectionImpl.cxx \
	ConnectionImplMisc.cxx \
	TesterConnection.cxx \
	TestheadConnection.cxx \
	ProgramControl.cxx \
	StateNotification.cxx \
	CommandNotification.cxx \
	EvxioStreamsClient.cxx \
    alarms_def.cxx \
	cached_state_info.cxx \
	sync_sem.cxx \
	EVX_StreamLookup.cxx \
	EVX_TypeString.cxx \
	EVXAHelper.cxx \
	EVXAClientHelper.cxx \
    MutexSupport.cxx \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_ui/evxaSingle \
	-I/vobs/ltx_ui/mtplib \
	-I/vobs/sys \
	-I/vobs/ui \
	$(stgcore_tpra_CXXFLAGS) \

LIBS := \
	-lltx_mtp_sun \
	-lclasslib \
	-lltx_util \
	-levxaSingle \
	-lCosmLib \
	$(stgcore_tpra_LDFLAGS) \
	-Wl,--no-undefined

WOPTIONS := -Wno-parentheses -Wno-unused-but-set-variable -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

COPY_DEST := $(TARGET_DEST)/common/cxx_examples
COPY_SOURCES := \
	evxa_basic_demo.cxx \
	evxa_io_demo.cxx \
	evxa_program_demo.cxx \
	evxa_program_entry_points.cxx \
	evxa_program_input.cxx \
	evxa_program_state_notification.cxx \
	evxa_makefile \
	evxa_program_demo.hxx

include /vobs/lc-comp/cosmos/environment/make/copy.mk

DIR_LINK := $(ARCH_DEST)/cxx_examples

postbuild:: $(DIR_LINK)

$(DIR_LINK): 
	$(LN) -s -f ../common/$(notdir $@) $@

build_info.cxx:
	/vobs/ltx_libs/bld_tools/buildInfo.ksh > $@

clean::
	$(RM) -f build_info.cxx
	$(RM) -f $(DIR_LINK)
	
