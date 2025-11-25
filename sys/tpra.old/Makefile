include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := tpra
AR_TARGET := tpra
AR_LIB_DEST := $(ARCH_NAME)/$(LIB)

CPPINCS := \
        -isystem $(BOOST_DIR)/include \
        -I/usr/include/libxml2 \
        -I/vobs/src \
        -I/vobs/src/include

LIBPATHS += -L$(BOOST_LIB_DIR)

# NOTE! Avoid adding internal libraries to libtpra.
# It should be a small standalone library that can be linked by anything.

LIBS := \
        -lboost_unison_filesystem \
        -lxml2 \
        -lgenutil \
        -Wl,--no-undefined \

WOPTIONS := -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
