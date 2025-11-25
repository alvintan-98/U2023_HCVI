include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := tmuGx1ApiEUT.cpp    
UTSO_SOURCES := tmuGx1ApiLIB.cpp 
 
COPY_FILES += tmuGx1ApiEUT.err
COPY_FILES += tmuGx1ApiEUT.una

COPY_FILES += unison_config

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS


include /vobs/lc-comp/cosmos/environment/make/eut.mk
