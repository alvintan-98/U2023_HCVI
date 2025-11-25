ifeq "$(OSTYPE)" "linux"

include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libtinycbor.so \
	libtinycbor.so.0.5 \

COPY_SRC := /vobs/release/$(ARCH_NAME)/$(LIB)/vendor
COPY_DEST := $(ARCH_DEST)/$(LIB)/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/$(LIB)/vendor/%: $(TINYCBOR_DIR)/$(LIB)/%
	$(copy-file-or-directory-or-link)

else

include ../../../build/make/base.mk

COPY_SOURCES := tinycbor.lib
COPY_SRC     := $(TINYCBOR_DIR)/$(ARCH_NAME)/lib
COPY_DEST    := $(VOBS)/release/bin

include $(VOBS)/build/make/copy.mk

endif
