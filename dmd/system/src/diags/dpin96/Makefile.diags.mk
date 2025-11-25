include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDDiags

CPPINCS := \
	-I$(GPIB_DIR) \

CPPSOURCES := \
	$(LOCAL_DEST)/Regmem.o \
	$(LOCAL_DEST)/CDiagUtil.o \
	$(LOCAL_DEST)/CDiagUtil2.o \
	$(LOCAL_DEST)/RegDef.o \
	$(LOCAL_DEST)/DPRegDef.o \
	$(LOCAL_DEST)/CSCVersionDiags.o \
	$(LOCAL_DEST)/CDP96DiagUtil.o \
	$(LOCAL_DEST)/temp_datalog.o \
	$(LOCAL_DEST)/chk_pg_utility.o \
	$(LOCAL_DEST)/chk_regm_save_rstr.o \
	$(LOCAL_DEST)/CSCCaldiagInit.o \
	$(LOCAL_DEST)/cd_tg.o \
	$(LOCAL_DEST)/cd_rnd_trip.o \

LIBS := \
	-lDMDacCalManager \
	-lDMDDmm \
	-lDMDDevice \
	-lDMDEEPROM \
	-lDMDServices \
	-lDMDDiagCommon \
	-lDiagSystem \
	$(ANTLR_DIR)/lib/libantlr.a \
	-lpthread \
	-ldl \
	-lGpibWrapper \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \


include /vobs/lc-comp/cosmos/environment/make/library.mk
