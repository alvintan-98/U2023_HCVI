include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := stubGpib

CPPINCS := \
    -isystem $(BOOST_DIR)/include \
    -I/vobs/lc-comp/cosmos \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp \

WOPTIONS := -Wno-unused-variable

LIB_DEST := /vobs/lc-comp/core/externalbus/unit_test/stubDrivers/libs

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
