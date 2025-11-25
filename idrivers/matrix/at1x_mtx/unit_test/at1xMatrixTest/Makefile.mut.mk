include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := at1xMatrixTestMUT.cpp    
UTSO_SOURCES := at1xMatrixTestLIB.cpp 
 
COPY_FILES += at1xMatrixTestLIB.err
COPY_FILES += at1xMatrixTestEUT.una
COPY_FILES := $(wildcard *.err *.una *.uno)

COPY_FILES += README.txt

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS


include /vobs/lc-comp/cosmos/environment/make/mut.mk
