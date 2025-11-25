include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := cbitDPS1xEUT.cpp
UTSO_SOURCES := cbitDPS1xLIB.cpp
COPY_FILES   := cbitDPS1xEUT.uno cbitDPS1xEUT.err

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
