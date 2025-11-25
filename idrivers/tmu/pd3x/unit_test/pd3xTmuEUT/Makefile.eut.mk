include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *EUTLIB.cpp)
COPY_FILES   := $(wildcard *EUT.err *EUT.uno) unison_config

CPPDEFS := -DC_PLUSPLUS

include /vobs/lc-comp/cosmos/environment/make/eut.mk
