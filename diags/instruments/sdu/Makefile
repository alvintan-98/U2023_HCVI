include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := sdu_ck.so

REGTEST_HEADERS := SDU_RegTest.h

UNAFILES := sdu_ck.una

$(LOCAL_DEST)/SDU_Register_Test.o: $(REGTEST_HEADERS)

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../idrivers/required/system/diag/$(IDRIVERS_REVISION) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \

LIBS := \
	-lsystem \
	-ldiags \
	-lvars \
	-lbifs \
	-lCosmLib \
	-lTesterBus \
	-lDCVDatalog \
	-lpthread \
	-lInstrGeneric \
	-lobjects \
	-lxs_diags \
	-lPhxInfrastruc \
	-lexec \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

