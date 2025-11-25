include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

UTSO := vbp_DCV.so

REGTEST_HEADERS := check/PHX_VTAP_RegTest.h

CPPSOURCES := $(wildcard calibration/*.cpp check/*.cpp *.cpp)

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \

LIBS := \
	-lpthread \
	-ldiags -lcal_support -lTesterBus -lInstrGeneric 	-lLTXC_PHX_MAINSTREET \

UNAFILES := sdu3_ck.una  vbp_ck.una vtref_cal.una  vtref_ck.una  vtref_vrf.una

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/VThctlRegisterTest.o: $(REGTEST_HEADERS)

