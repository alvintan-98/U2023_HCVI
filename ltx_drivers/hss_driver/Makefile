include /vobs/lc-comp/cosmos/environment/make/base.mk

BIT_FILES := ssltx_v0.bit  ssltx_v1.bit
BIT_FILES_INSTALLED := $(BIT_FILES:%=$(ARCH_DEST)/lib/%)

prebuild::	$(BIT_FILES_INSTALLED)

$(ARCH_DEST)/lib/%: %
	$(copy-file)

$(ARCH_DEST)/extm/%: %
	$(copy-file)

clean::
	$(RM) -f $(BIT_FILES_INSTALLED)

include /vobs/lc-comp/cosmos/environment/make/siblings.mk

