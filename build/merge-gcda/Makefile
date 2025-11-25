include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET   := merge-gcda
BIN_DEST := $(INHOUSE)/bin

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/lib \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/$(LIB)/vendor

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
