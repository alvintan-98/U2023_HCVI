include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := tailorCliponEUT.cpp
UTSO_SOURCES := tailorCliponLIB.cpp
COPY_FILES   := tailorCliponEUT.uno tailorCliponEUT.err

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
