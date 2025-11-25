include ../../../../../build/make/base.mk

TARGET     := server
CPPSOURCES := runtime-main.cpp common.cpp runtime.cpp tool.cpp

ifeq "$(OSTYPE)" "linux"

BIN_DEST := $(shell pwd)/$(LOCAL_DEST)
CPPINCS  := -I/vobs/lc-comp/cosmos
LIBPATHS := -Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) -Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor
LIBS     := -luipc -pthread

else

RVOBS := ..\..\..\..\..
BIN_DEST := .
CPPINCS  := /I$(RVOBS)\lc-comp\cosmos
WIN_LIBS := uipc.lib

endif

include $(VOBS)/build/make/idl.mk
include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/executable.mk
