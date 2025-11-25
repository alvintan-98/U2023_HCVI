include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := configPhxTuxedoHUT.cpp

CPPDEFS := \
	-DC_PLUSPLUS=1 \
	-DENVISION_TC \
	-DPHASE_EXEC_TOOLS=1 \

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/sys

LIBS := -lPhxInfrastruc

include /vobs/lc-comp/cosmos/environment/make/hut.mk
