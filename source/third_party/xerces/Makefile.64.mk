include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libxerces-c.so \
	libxerces-c.so.27 \
	libxerces-c.so.27.0 \
	libxerces-depdom.so \
	libxerces-depdom.so.27 \
	libxerces-depdom.so.27.0 \

COPY_SRC := /vobs/release/$(ARCH_NAME)/lib64/vendor
COPY_DEST := $(ARCH_DEST)/lib64/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/lib64/vendor/%: $(XERCES_DIR)/../x86_64/lib/%
	$(copy-file-or-directory-or-link)

# The following files are actually symbolic links, so tell clearcase to not
# use configuration records for them or else it will copy them every time
# the prebuild target is run.

.NO_CONFIG_REC: \
	libxerces-c.so \
	libxerces-c.so.27 \
	libxerces-depdom.so \
	libxerces-depdom.so.27 \
