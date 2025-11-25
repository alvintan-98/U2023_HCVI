include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := DMDSmcVis16Cal

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/vi1_vis16/$(VI1_VIS16_REVISION)

CPPSOURCES := \
	$(LOCAL_DEST)/initVis16Cal.o \
	$(LOCAL_DEST)/dcInterface.o \
	$(LOCAL_DEST)/taskVis16Cal.o \
	$(LOCAL_DEST)/CVIS16DiagTools.o

LIBS := \
	-lDMDDmm \
	-lDMDDevice \
	-lDMDServices \
	-lDMDDiagCommon \
	-lDMDcscCommon \
	-lDCVDatalog \
	-ldiags \
	-lidrivers \
	-lvars \
	-lInstrGeneric \
	-lTesterBus \
	-lCoreLib \
	-lCapWorker \
	-lCap \
	-lCosmLib \
	-lxs_diags \
	-lexec \
	$(ANTLR_DIR)/lib/libantlr.a \
	-lpthread \

LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../$(LIB)

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/library.mk
