include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := tailorTuxedoEUT.cpp
UTSO_SOURCES := tailorTuxedoLIB.cpp
COPY_FILES   := tailorTuxedoEUT.uno tailorTuxedoEUT.err

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
