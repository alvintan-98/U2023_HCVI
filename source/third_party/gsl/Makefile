include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
		libgsl.so \
		libgsl.so.0 \
		libgsl.so.0.10.0 \
		libgslcblas.so \
		libgslcblas.so.0 \
		libgslcblas.so.0.0.0 \

COPY_SRC := /vobs/release/$(ARCH_NAME)/$(LIB)/vendor
COPY_DEST := $(ARCH_DEST)/$(LIB)/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/$(LIB)/vendor/%: $(GSL_DIR)/lib/%
	$(copy-file-or-directory-or-link)

# The following files are actually symbolic links, so tell clearcase to not
# use configuration records for them or else it will copy them every time
# the prebuild target is run.

.NO_CONFIG_REC: libgsl.so libgsl.so.0 libgslcblas.so libgslcblas.so.0

