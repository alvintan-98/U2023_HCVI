include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := tmuGx1EUT.cpp    
UTSO_SOURCES := tmuGx1LIB.cpp 
 
COPY_FILES += tmuGx1EUT.err
COPY_FILES += digitalTms.uno
COPY_FILES += digitalTms2.uno
COPY_FILES += tmuGx1HUT.una

COPY_FILES += unison_config

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS


include /vobs/lc-comp/cosmos/environment/make/eut.mk

