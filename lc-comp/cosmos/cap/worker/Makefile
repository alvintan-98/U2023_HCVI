include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(call reverse_if_modern_ld,$(sort $(wildcard */*.cpp)))
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \

TARGET := CapWorker

LIBS   := -lCap -lCosmLib -lboost_unison_filesystem

WOPTIONS := -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

COPY_SOURCES := \
	driver/CallBack.h \
	driver/CallbackToken.h \
	driver/BaseCapability.h \
	driver/CapDriverCapability.h \
	driver/CapFactoryCapability.h \
	driver/CapDriver.h \
	driver/CapFactory.h \
	driver/DriverDesc.h \
	driver/TokenDesc.h \
	driver/TokenSpec.h \
	server/CapContext.h \
	server/CapContextMemory.h \
	server/RouteLocation.h \

COPY_DEST := $(TARGET_DEST)/3pdi/include/cap/worker

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk
