include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

UTSO := at1x_DCV.so

REGTEST_HEADERS := check/PHX_AT1x_RegTest.h

CPPSOURCES := $(wildcard *.cpp */*.cpp)

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/support/at1x/$(AT1X_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../plugins/support/at1x/$(AT1X_REVISION) \

LIBS := \
	-lDiagCommonSupport \
	-lpthread \
	-lTesterBus \
	-lInstrGeneric \
	-lDCVDatalog \
	-lAT1xConfigSupport \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

CPPINCS := \
	-I/user/tools/linux/Development/gsl/v1.9/2.6.32/i686/include \
	-I/vobs/diags/instruments/at1x \
	-I/vobs/idrivers/config \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos/cosmlib \

UNAFILES:= at1x_cal.uno at1x_vrf.uno at1x_ck.uno

# for Plugins there is no subdirectory structure. All DCV items are in PLUGIN_DEST
INSTDIR:= at1x

DIAGNOSTICS_REVISION := $(AT1X_REVISION)
WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/AT1x_RegisterTest.o: $(REGTEST_HEADERS)

