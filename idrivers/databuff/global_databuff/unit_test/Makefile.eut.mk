include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *EUT.cpp)
COPY_FILES := $(wildcard *EUT.err *EUT.uno)

CPPINCS := \

include /vobs/lc-comp/cosmos/environment/make/eut.mk

