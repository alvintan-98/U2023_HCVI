include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := STDFCheckerGuard

BIN_DEST := $(TARGET_DEST)/inhouse/$(ARCH_NAME)/bin

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \

LIBS := \
	-lltxcstdf \
	-lboost_unison_system \
	-lboost_unison_filesystem \

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/$(LIB) \


include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

