include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *EUT.cpp)
COPY_FILES := $(wildcard *EUT.err *EUT.uno)

CPPDEFS := -DC_PLUSPLUS=1

include /vobs/lc-comp/cosmos/environment/make/eut.mk
