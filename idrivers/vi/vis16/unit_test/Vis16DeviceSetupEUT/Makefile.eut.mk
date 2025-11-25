include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *EUT.cpp)
COPY_FILES := $(wildcard *EUT.err *EUT.uno) README.txt

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/dmd/system/src/support_lib/vis16/services/include

include /vobs/lc-comp/cosmos/environment/make/eut.mk
