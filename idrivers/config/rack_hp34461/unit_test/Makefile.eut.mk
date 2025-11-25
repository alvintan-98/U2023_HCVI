include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *EUT.cpp)

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core/{instrument_generic,testerbus} \

LIBS := -lRackInfrastruc

include /vobs/lc-comp/cosmos/environment/make/eut.mk
