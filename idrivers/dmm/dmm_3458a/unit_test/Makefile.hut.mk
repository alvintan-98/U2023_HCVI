include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *HUT.cpp)

COPY_FILES := $(wildcard *HUT.una *LIB.err *HUT.qfc) README.txt

CPPDEFS :=

CPPINCS := \
	-I/vobs/diags \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \

LIBPATHS := \

LIBS :=

include /vobs/lc-comp/cosmos/environment/make/hut.mk
