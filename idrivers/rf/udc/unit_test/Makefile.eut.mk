include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := UdcSimpleEUT.cpp
UTSO_SOURCES := UdcSimpleLibEUT.cpp
COPY_FILES   := UdcSimpleEUT.uno

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
