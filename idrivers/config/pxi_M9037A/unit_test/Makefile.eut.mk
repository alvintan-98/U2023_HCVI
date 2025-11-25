include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *EUT.cpp)

LIBS := -lPxiInfrastruc

include /vobs/lc-comp/cosmos/environment/make/eut.mk
