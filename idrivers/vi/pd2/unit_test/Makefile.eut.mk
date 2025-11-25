include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := viPD2xEUT.cpp
UTSO_SOURCES := viPD2xLIB.cpp
COPY_FILES   := viPD2xEUT.uno viPD2xEUT.err

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
