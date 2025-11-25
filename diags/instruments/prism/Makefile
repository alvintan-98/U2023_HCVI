include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

ADDON:= prism

UTSO := $(ADDON)_DCV.so

REGTEST_HEADERS := check/PHX_PRISM_RegTest.h

CPPSOURCES := $(wildcard *.cpp */*.cpp)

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

UNAFILES:= \
  $(ADDON)_ck.una \
  $(ADDON)_cal.una \
  $(ADDON)_vrf.una \

# for Plugins there is no subdirectory structure. All DCV items are in PLUGIN_DEST
INSTDIR:= $(ADDON)

WOPTIONS := -Wno-maybe-uninitialized

DIAGNOSTICS_REVISION := $(PRISM_REVISION)
include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/PRISM_RegisterTest.o: $(REGTEST_HEADERS)

