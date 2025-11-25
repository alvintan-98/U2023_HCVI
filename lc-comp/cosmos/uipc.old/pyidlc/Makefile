include ../../../../build/make/clang.mk

ifeq "$(OSTYPE)" "linux"
RVOBS := /vobs
BIN_DEST := $(ARCH_NAME)/bin
else
RVOBS := ..\..\..\..
endif

TARGET := pyidlc

WOPTIONS += -Wall -Wextra -Wconversion

CPPSOURCES := main.cpp WritePyBind.cpp
CPPINCS += -I../idl_lib
LIBS := -lidlc
WIN_LIBS := idlc.lib

prebuild:: executable

include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/executable.mk
