include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *EUTLIB.cpp)
COPY_FILES   := $(wildcard *EUT.err.sb? *EUT.uno)

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/ltx_drivers \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
