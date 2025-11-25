#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an EUT.
#
#------------------------------------------------------------------------------

# Variables.

ifeq "$(UTSO_SOURCES)" ""
    UTSO_SOURCES := $(wildcard *Lib.cpp *LIB.cpp)
endif

LIBS := $(LIBS) -lLTXexternalUT -lLTXAGUT
TEST_TYPE := EUT

# Rules.

include /vobs/lc-comp/cosmos/environment/make/e_or_sut.mk
