include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    :=
AR_TARGET := encrypt_client_motif
# Overwrite LIB_DEST here so we don't copy it into the build
# Further, use ARCH_NAME instead of LOCAL_DEST as we need to copy the library into the right place
# in /vobs/release and the rules are set up to have it be based off LIB_DEST
LIB_DEST := $(ARCH_NAME)/$(LIB)

CPPSOURCES := \
	StartEncryptionClient.cpp

CPPINCS := \
	-I/vobs/src \
	-I/vobs/sys/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/release/include \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
