include ../../../../build/make/clang.mk

ifeq "$(OSTYPE)" "linux"
RVOBS := /vobs
BIN_DEST := $(ARCH_NAME)/bin
else
RVOBS := ..\..\..\..
endif

TARGET := v8idlc

WOPTIONS += -Wall -Wextra -Wconversion

CPPSOURCES := main.cpp WriteV8Bind.cpp
CPPINCS += -I../idl_lib
LIBS += -lidlc

prebuild:: executable

include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/executable.mk
