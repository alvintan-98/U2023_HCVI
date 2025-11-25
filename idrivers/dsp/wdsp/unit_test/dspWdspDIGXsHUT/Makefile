include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp) 
COPY_FILES   := $(wildcard *HUT.una *HUTLIB.err) README.txt

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \

LIBPATHS += \
	-L$(ARCH_DEST)/plugins/support/wdsp_dig/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../release/$(ARCH_NAME)/plugins/support/wdsp_dig/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../release/$(ARCH_NAME)/$(LIB64) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/plugins/support/wdsp_dig/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/$(LIB64) \

LIBS += \
	-lWDSPDIGSupport \
	-lInstrGeneric \
	-lUTLSupport \

UTSO_LIBS += -lWDSPDIGSupport 

include /vobs/lc-comp/cosmos/environment/make/hut.mk
WOPTIONS := \
	-Wno-strict-aliasing \
	-Wno-reorder \
	-Wno-char-subscripts \
	-Wno-parentheses \
	-Wno-sign-compare \
	-Wno-switch \
	-Wno-unknown-pragmas
