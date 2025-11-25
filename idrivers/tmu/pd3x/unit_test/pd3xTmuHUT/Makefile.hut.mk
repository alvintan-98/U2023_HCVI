include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *HUT.cpp)    
UTSO_SOURCES := $(wildcard *HUTLIB.cpp)
COPY_FILES   := $(wildcard *HUTLIB.err *.uno *HUT.una) README.txt

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

include /vobs/lc-comp/cosmos/environment/make/hut.mk
