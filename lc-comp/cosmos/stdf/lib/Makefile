include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES:= $(wildcard */*.cpp)

TARGET := ltxcstdf

#Temporary solution for 64 bit support.Discussed with Ruben Ghafadaryan.
ifeq "$(MBITS)" "-m64"
LIBPATHS += -L/vobs/release/$(ARCH_NAME)/lib64
endif

# For the totalview c++view debug support
LIBS := -lsys -lboost_unison_iostreams

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/sys/include

# Boost 1.81.0 issue - https://github.com/boostorg/phoenix/issues/111
CPPDEFS := -DBOOST_PHOENIX_STL_TUPLE_H_

PCH := include/PCH.h

CPPFLAGS += -fmessage-length=0 -Werror -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
.NOTPARALLEL:
