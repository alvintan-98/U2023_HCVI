include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB
CPPINCS := \

COPY_FILES := $(wildcard *EUT.err *.uno *unison_config *.xml)

include /vobs/lc-comp/cosmos/environment/make/eut.mk
