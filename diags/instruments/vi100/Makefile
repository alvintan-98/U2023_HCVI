include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

ADDON:= vi100

UTSO := $(ADDON)_DCV.so

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl
VI100_REGTEST := check/VI100_RegTest.h

CPPSOURCES := $(wildcard *.cpp */*.cpp */*/*.cpp)

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/support/$(ADDON)/$(VI100_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../plugins/support/$(ADDON)/$(VI100_REVISION) \

LIBS := \
    -lDiagCommonSupport \
    -lpthread \
    -lTesterBus \
    -lInstrGeneric \
    -lDCVDatalog \
    -lVi100ConfigSupport \
    -lVi100SharkfinSupport \
    -lRssgs \

CPPINCS := \
    -I/vobs/idrivers/ \
    -I/vobs/lc-comp/core/ \
    -I/vobs/lc-comp/cosmos/ \
    -I$(RSSGS_DIR)/InstrumentDriver \

UNAFILES:= \
    $(ADDON)_ck.una \
    $(ADDON)_cal.una \
    $(ADDON)_vrf.una \

# for Plugins there is no subdirectory structure. All DCV items are in PLUGIN_DEST
INSTDIR:= $(ADDON)

# WOPTIONS := -Wno-maybe-uninitialized

DIAGNOSTICS_REVISION := $(VI100_REVISION)
include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/VI100_RegisterTest.o: $(VI100_REGTEST)

$(VI100_REGTEST):
	$(RM) -f $@
	$(PERL) $(XML_REGTEST_GEN)  PHX_VI100 -o $@

clean::
	$(RM) -f $(VI100_REGTEST)
