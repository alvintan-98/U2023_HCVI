include ../../../../build/make/base.mk

ifeq "$(OSTYPE)" "linux"
RVOBS := /vobs
BIN_DEST := $(ARCH_NAME)/bin
else
RVOBS := ..\..\..\..
endif

TARGET := idlc

WOPTIONS += -Wall -Wextra -Wconversion

# We could move this makefile into the cpp subdirectory, but there are too many places already depending on this directory to build the cpp idlc

CPPSOURCES := main.cpp WriteCpp.cpp
CPPINCS += -I../idl_lib

LIBS := -lidlc
WIN_LIBS := idlc.lib

prebuild:: executable

include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/executable.mk
