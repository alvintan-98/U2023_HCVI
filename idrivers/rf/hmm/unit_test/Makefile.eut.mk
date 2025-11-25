include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := HmmSimpleEUT.cpp
UTSO_SOURCES := HmmSimpleLibEUT.cpp
COPY_FILES   := HmmSimpleEUT.uno HmmSimpleEUT.err.xs_dighb RFCalSample.s2p HmmSimpleEUT.err.xs_wdsp

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
