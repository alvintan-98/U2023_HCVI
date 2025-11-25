include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := RFMuxSimpleEUT.cpp
UTSO_SOURCES := RFMuxSimpleLibEUT.cpp
COPY_FILES   := RFMuxSimpleEUT.uno \
                RFMuxSimpleEUT.err

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
    -I/vobs/source \
    -I/vobs/source/plugins/include \
	-I/vobs/source/plugins/unison_mod_demod/adriver/include \

LIBS := -lplugins

include /vobs/lc-comp/cosmos/environment/make/eut.mk
