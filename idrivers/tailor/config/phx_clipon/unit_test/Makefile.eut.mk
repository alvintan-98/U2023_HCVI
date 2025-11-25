include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := configPhxCliponEUT.cpp

CPPDEFS := \
	-DC_PLUSPLUS=1 \

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/sys

LIBS:= -lPhxTailorInfra

include /vobs/lc-comp/cosmos/environment/make/eut.mk
