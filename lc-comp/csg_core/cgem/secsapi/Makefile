include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := secsapi
LIB_DEST := $(TARGET_DEST)/sqa_tests/$(ARCH_NAME)/lib

CPPSOURCES := \
        secsapi.cpp \
        SMLMsg.cpp \
        strMisc.cpp

CPPDEFS := \
        -DTRIL \
        -DENVISION  \
        -Di686 \
        -DFORCE \
        -DUNIFIED_BUILD  \
        -DNARROWPROTO \
        -DC_PLUSPLUS \
        -DXTFUNCPROTO \
        -DXTHREADS \
        -D_REENTRANT \
        -DXUSE_MTSAFE_API \
        -D__WXGTK__ \
        -DGTK_NO_CHECK_CASTS  \
        -D_FILE_OFFSET_BITS=64 \
        -D_LARGE_FILES \
        -D_LARGEFILE_SOURCE \

CPPINCS = \
        -I. \
        -I../common \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

