include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libcurlpp.so.1 \
	libcurlpp.so.1.0.0 \

COPY_SRC := /vobs/release/$(ARCH_NAME)/$(LIB)/vendor
COPY_DEST := $(ARCH_DEST)/$(LIB)/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/$(LIB)/vendor/%: $(CURLPP_DIR)/$(LIB)/%
	$(copy-file-or-directory-or-link)

dumpy::
	echo $(CURLPP_DIR)/$(LIB)/libcurlpp.so
