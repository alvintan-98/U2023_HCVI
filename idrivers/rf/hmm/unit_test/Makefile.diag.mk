include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := HmmDiagEUT.cpp
UTSO_SOURCES := HmmDiagLibEUT.cpp
COPY_FILES   := HmmDiagEUT.uno HmmDiagEUT.err

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
