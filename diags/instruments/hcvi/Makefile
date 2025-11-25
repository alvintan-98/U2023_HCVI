include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

ADDON:= hcvi

UTSO := $(ADDON)_DCV.so

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl
HCVI_REGTEST := check/HCVI_RegTest.h

CPPSOURCES := $(wildcard *.cpp */*.cpp */*/*.cpp)

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION)/ \
	-Wl,-rpath='$$ORIGIN'/../../../../../plugins/support/vi/$(IDRIVERS_REVISION)/ \

LIBS := \
    -lDiagCommonSupport \
    -lpthread \
    -lTesterBus \
    -lInstrGeneric \
    -lDCVDatalog \
    -lsupportViHcviConfig \
	-lsupportViHcviIdriver \
    -lphxSystemSupport \
	-ldiags \
    -lCap \
    -lCapWorker \

CPPINCS := \
    -I/vobs/idrivers/ \
    -I/vobs/lc-comp/core/ \
    -I/vobs/lc-comp/cosmos/ \
	-isystem $(BOOST_DIR)/include \

UNAFILES:= \
    $(ADDON)_ck.una \
    $(ADDON)_cal.una \
    $(ADDON)_vrf.una \

# for Plugins there is no subdirectory structure. All DCV items are in PLUGIN_DEST
INSTDIR:= $(ADDON)

# WOPTIONS := -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/HCVI_RegisterTest.o: $(HCVI_REGTEST)

$(HCVI_REGTEST):
	$(RM) -f $@
	$(PERL) $(XML_REGTEST_GEN)  PHX_HCVI -o $@

clean::
	$(RM) -f $(HCVI_REGTEST)
