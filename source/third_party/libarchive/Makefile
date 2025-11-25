include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libarchive.so.13 \
	libarchive.so.13.4.3

COPY_SRC := /vobs/release/$(ARCH_NAME)/$(LIB)
COPY_DEST := $(ARCH_DEST)/$(LIB)

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/$(LIB)/%: $(LIBARCHIVE_DIR)/lib/%
	$(copy-file-or-directory-or-link)
