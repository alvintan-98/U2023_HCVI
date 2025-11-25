include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := thctl.so

REGTEST_HEADERS := check/THCTL_RegTest.h

CPPSOURCES := $(wildcard calibration/*.cpp check/*.cpp *.cpp)

LIBS := \
	-lpthread \
	-ldiags -lcal_support -lTesterBus -lInstrGeneric \

UNAFILES := thctl_cal.una  thctl_ck.una  thctl_vrf.una

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/ThctlRegisterTest.o: $(REGTEST_HEADERS)

