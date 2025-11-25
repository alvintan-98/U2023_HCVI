include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := rfDiagUdcEUT.cpp
UTSO_SOURCES := rfDiagUdcLIB.cpp
COPY_FILES   := rfDiagUdcEUT.uno

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
