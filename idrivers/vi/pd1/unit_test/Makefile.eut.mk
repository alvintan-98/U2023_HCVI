include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := viPD1xEUT.cpp
UTSO_SOURCES := viPD1xLIB.cpp
COPY_FILES   := viPD1xEUT.uno viPD1xEUT.err

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
