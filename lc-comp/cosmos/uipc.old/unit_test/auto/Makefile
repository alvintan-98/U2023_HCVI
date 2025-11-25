include ../../../../../build/make/base.mk

ifeq "$(OSTYPE)" "linux"

TARGET     := server
CPPSOURCES := server.cpp auto.cpp

BIN_DEST := $(shell pwd)/$(LOCAL_DEST)
CPPINCS  := -I/vobs/lc-comp/cosmos -I/vobs/ui
LIBPATHS := -Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) -Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor
LIBS     := -luipc -pthread -luxi

runtest::
	LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(ARCH_DEST)/bin/ut_sequencer $(LOCAL_DEST)/server

else

buildtest::


runtest::


endif

include $(VOBS)/build/make/idl.mk
include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/executable.mk
