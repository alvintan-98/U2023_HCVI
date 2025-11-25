include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libFlxCore64.so.$(FLEXNET_MAJOR_VERSION) \
	libFlxComm64.so.$(FLEXNET_MAJOR_VERSION) \

COPY_SRC := /vobs/release/$(ARCH_NAME)/$(LIB)/vendor
COPY_DEST := $(ARCH_DEST)/$(LIB)/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/$(LIB)/vendor/%: $(FLEXNET_CXT_DIR)/xt-c/lib/%
	$(copy-file-or-directory-or-link)
