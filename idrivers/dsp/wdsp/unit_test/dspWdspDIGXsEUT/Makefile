include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPINCS := \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/objects \
	-I/vobs/release/include \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/wdsp_dig/$(RF_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/wdsp_dig/$(RF_REVISION) \

LIBS := \
	-ldatabuffer \
	-ldatabuffSupport \
	-lWDSPDIGSupport \
	-lInstrGeneric \
	-lUTLSupport \

UTSO_LIBS += \
	$(LICENSING_LIBRARY_ARGS)

include /vobs/lc-comp/cosmos/environment/make/eut.mk
WOPTIONS := \
	-Wno-strict-aliasing \
	-Wno-reorder \
	-Wno-char-subscripts \
	-Wno-parentheses \
	-Wno-sign-compare \
	-Wno-switch \
	-Wno-unknown-pragmas
