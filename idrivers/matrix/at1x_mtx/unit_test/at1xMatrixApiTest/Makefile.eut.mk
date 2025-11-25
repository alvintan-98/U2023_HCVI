include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := at1xMatrixApiEUT.cpp    
UTSO_SOURCES := at1xMatrixApiLIB.cpp 
 
COPY_FILES := $(wildcard *.err *.una *.xml *unison_config)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS


include /vobs/lc-comp/cosmos/environment/make/eut.mk
