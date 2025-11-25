include /vobs/build/make/clang.mk

TARGET    :=
AR_TARGET := alltypes_clang

LIB_DEST := $(LOCAL_DEST)
RELEASE_LIB_DEST := $(LOCAL_DEST)/$(LIB)

CPPSOURCES := \
	alltypes.cpp \

CPPINCS := \
	-I/vobs/lc-comp/cosmos

include /vobs/lc-comp/cosmos/environment/make/idl.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk