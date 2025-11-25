include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

UTSO := gx1_DCV.so

REGTEST_HEADERS := check/PHX_GX1_RegTest.h check/PHX_GX1_SPEARLET_RegTest.h

CPPSOURCES := $(wildcard *.cpp */*.cpp)

CPPINCS := \
    -I/vobs/diags/libdiags/DcvUtils \
	-I/user/tools/linux/Development/gsl/v1.9/2.6.32/i686/include \
	-I/vobs/diags/instruments/gx1 \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \

LIBS := \
	-lInstrGeneric \
	-lDiagCommonSupport \
	-lLTXC_PHX_MAINSTREET \
	-lgx_digital_support \
	-lglobal_phx_digital \
	-lGX1DiagPatternLoader 

UNAFILES := gx1_cal.una  gx1_ck.una   gx1_vrf.una

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/GX1_RegisterTest.o: $(REGTEST_HEADERS)
$(LOCAL_DEST)/check/Spearlet_RegisterTest.o: $(REGTEST_HEADERS)

