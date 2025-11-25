include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := doxygen
COPY_SRC := /vobs/release/$(ARCH_NAME)/bin
COPY_DEST := $(ARCH_DEST)/bin

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/bin/%: $(DOXYGEN_DIR)/bin/%
	$(copy-file-or-directory-or-link)
