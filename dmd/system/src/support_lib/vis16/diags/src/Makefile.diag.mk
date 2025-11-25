include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := DMDSmcVis16Diags

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/vi1_vis16/$(VI1_VIS16_REVISION)

CPPSOURCES := \
	$(LOCAL_DEST)/initVis16Diag.o \
	$(LOCAL_DEST)/dcInterface.o \
	$(LOCAL_DEST)/taskVis16Diag.o \
	$(LOCAL_DEST)/CVIS16DiagTools.o

LIBS := \
	-lDMDDmm \
	-lDMDDevice \
	-lDMDServices \
	-lDMDDiagCommon \
	-ldiags \
	-lInstrGeneric \
	-lTesterBus \
	-lCoreLib \
	-lCapWorker \
	-lCap \
	-lCosmLib \
	$(ANTLR_DIR)/lib/libantlr.a \
	-lpthread

LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../$(LIB)

include /vobs/lc-comp/cosmos/environment/make/library.mk
