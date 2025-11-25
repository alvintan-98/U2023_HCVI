include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := vis72_viEUT.cpp vis72_viFiEUT.cpp
UTSO_SOURCES := vis72_viEUTLIB.cpp vis72_viFiEUTLIB.cpp
COPY_FILES   := vis72_viEUT.err vis72_viEUT.uno vis72_viFiEUT.uno unison_config

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers \
	-I/vobs/src/include \
    -isystem $(BOOST_DIR)/include \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
