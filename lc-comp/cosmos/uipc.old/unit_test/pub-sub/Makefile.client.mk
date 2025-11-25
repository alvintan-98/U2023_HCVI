include ../../../../../build/make/base.mk

TARGET     := client
CPPSOURCES := client.cpp pub-sub.cpp

ifeq "$(OSTYPE)" "linux"

BIN_DEST := $(shell pwd)/$(LOCAL_DEST)
CPPINCS  := -I/vobs/lc-comp/cosmos -isystem $(BOOST_DIR)/include
LIBPATHS := -Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) -Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor
LIBS     := -luipc -pthread

# CentOS 6 needs these for sleep_for
CPPFLAGS += -D_GLIBCXX_USE_NANOSLEEP -D_GLIBCXX_USE_SCHED_YIELD

else

RVOBS := ..\..\..\..\..
BIN_DEST := .
CPPINCS  := /I$(RVOBS)\lc-comp\cosmos
WIN_LIBS := uipc.lib

endif

include $(VOBS)/build/make/idl.mk
include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/executable.mk
