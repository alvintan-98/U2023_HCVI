include /vobs/lc-comp/cosmos/environment/make/base.mk



CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *EutLIB.cpp)
COPY_FILES := $(wildcard *EUT.uno *.gold unison_config)


CPPDEFS := -DC_PLUSPLUS=1 -DDEBUG_BUILD -DENVISION_TC -DPHASE_EXEC_TOOLS=1

include /vobs/lc-comp/cosmos/environment/make/eut.mk
