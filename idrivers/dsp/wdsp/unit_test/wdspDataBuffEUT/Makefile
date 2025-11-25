include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPINCS := \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/objects \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/wdsp_dig/$(RF_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/wdsp_dig/$(RF_REVISION) \

LIBS := \
	-ldatabuffer \
	-ldatabuffSupport \
	-lWDSPDIGSupport \
	-lInstrGeneric \
	-lUTLSupport \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
