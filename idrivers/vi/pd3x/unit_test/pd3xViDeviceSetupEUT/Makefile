include /vobs/lc-comp/cosmos/environment/make/base.mk


CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *EutLIB.cpp)
COPY_FILES := $(wildcard *EUT.err *EUT.uno) README.txt


CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DPHASE_EXEC_TOOLS

include /vobs/lc-comp/cosmos/environment/make/eut.mk
