include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := dps1_DCV.so

REGTEST_HEADERS := check/PHX_DPS1_RegTest.h

CPPSOURCES := $(wildcard *.cpp */*.cpp)

CPPINCS := \
	-I/vobs/lc-comp/core \

LIBS := \
	-lInstrGeneric \
	-lDiagCommonSupport \

UNAFILES := dps1_cal.una  dps1_ck.una   dps1_vrf.una

DIAGNOSTICS_REVISION := $(DPS1X_REVISION)
LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/DPS1_RegisterTest.o: $(REGTEST_HEADERS)

