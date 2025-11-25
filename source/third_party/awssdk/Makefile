include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libaws-cpp-sdk-cognito-idp.so \
	libaws-cpp-sdk-core.so \
	libaws-c-event-stream.so.0unstable \
	libaws-c-event-stream.so.1.0.0 \
	libaws-c-common.so.0unstable \
	libaws-c-common.so.1.0.0 \
	libaws-checksums.so \

COPY_SRC := /vobs/release/$(ARCH_NAME)/$(LIB)
COPY_DEST := $(ARCH_DEST)/$(LIB)

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/$(LIB)/%: $(AWS_SDK_DIR)/$(LIB)/%
	$(copy-file-or-directory-or-link)
