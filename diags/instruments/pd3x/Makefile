include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

ADDON:= pd3x

UTSO := $(ADDON)_DCV.so

REGTEST_HEADERS := check/PHX_PD3x_RegTest.h

CPPSOURCES := $(wildcard *.cpp */*.cpp)

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../plugins/support/pd3x/$(PD3X_REVISION) \

LIBS := \
	-lDiagCommonSupport \
	-lpthread \
	-lTesterBus \
	-lInstrGeneric \
	-lDCVDatalog \
	-lPD3xCalDumper \
	-lPD3xCalSupport \
	-lPD3xRuntimeManager \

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

WOPTIONS := -Wno-sign-compare

DIAGNOSTICS_REVISION := $(PD3X_REVISION)
include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/PD3x_RegisterTest.o: $(REGTEST_HEADERS)
