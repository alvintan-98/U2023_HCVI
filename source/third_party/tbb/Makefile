include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libtbb.so \
	libtbb.so.12 \
	libtbb.so.12.9 \


COPY_SRC := /vobs/release/$(ARCH_NAME)/$(LIB)/vendor
COPY_DEST := $(ARCH_DEST)/$(LIB)/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

ifeq "$(MBITS)" "-m64"
TBB_LIB := $(TBB_LIB64)
else
TBB_LIB := $(TBB_LIB32)
endif

/vobs/release/$(ARCH_NAME)/$(LIB)/vendor/%: $(TBB_LIB)/%
	$(copy-file-or-directory-or-link)

