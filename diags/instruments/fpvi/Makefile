include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

ADDON := fpvi

UTSO := $(ADDON)_DCV.so

UNAFILES := $(ADDON)_cal.una  $(ADDON)_ck.una  $(ADDON)_vrf.una

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl
FPVI_REGTEST := check/FPVI_RegTest.h

CPPSOURCES := $(wildcard *.cpp */*.cpp */*/*.cpp)

LIBS := \
    -lDiagCommonSupport \
    -lpthread \
    -lTesterBus \
    -lInstrGeneric \
    -lDCVDatalog \

CPPINCS := \
    -I/vobs/idrivers/ \
    -I/vobs/lc-comp/core/ \
    -I/vobs/lc-comp/cosmos/ \


# for Plugins there is no subdirectory structure. All DCV items are in PLUGIN_DEST
INSTDIR:= $(ADDON)

# WOPTIONS := -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/FPVI_RegisterTest.o: $(FPVI_REGTEST)

$(FPVI_REGTEST):
	$(RM) -f $@
	$(PERL) $(XML_REGTEST_GEN)  PHX_FPVI -o $@

clean::
	$(RM) -f $(FPVI_REGTEST)
