include ../../../../build/make/base.mk

ifeq "$(OSTYPE)" "linux"
RVOBS := /vobs
AR_TARGET := idlc
LIB_DEST := /vobs/release/$(ARCH_NAME)/$(LIB)
else
RVOBS := ..\..\..\..
TARGET := idlc
endif

# apparently U2023 changed the BIN_DEST from an inhouse directory in the build to /vobs/release but
# the code in /vobs/lc-comp/cosmos/environment/make/executable.mk does not handle this well, so
# instead, set RELEASE_BIN_DEST and RELEASE_BIN_OBJMAP_DEST immediately here, to avoid that.
# -brinaldo 2024-09-26
RELEASE_BIN_DEST := $(ARCH_NAME)
RELEASE_BIN_OBJMAP_DEST := $(OBJECT_MAPS_DEST)

WOPTIONS += -Wall -Wextra -Wconversion

CPPSOURCES := \
	Crc.cpp \
	Exception.cpp \
	ParseTree.cpp \
	Stringify.cpp \
	Tokenize.cpp \

prebuild:: library

include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/library.mk
