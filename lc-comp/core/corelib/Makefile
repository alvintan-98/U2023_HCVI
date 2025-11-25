include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard */*.cpp)
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

TARGET     := CoreLib

LIBS       := -lCosmLib

WOPTIONS := -Wno-sign-compare -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

COPY_SOURCES := caldata/CalData.h
COPY_DEST    := $(TARGET_DEST)/3pdi/include/corelib

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk
