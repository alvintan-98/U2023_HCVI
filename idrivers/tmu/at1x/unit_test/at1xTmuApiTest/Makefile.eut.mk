include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := at1xTmuApiTestEUT.cpp    
UTSO_SOURCES := at1xTmuApiTestLIB.cpp 
 
COPY_FILES += at1xTmuApiTestEUT.err
COPY_FILES += at1xTmuApiTest.una

COPY_FILES += unison_config

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS


include /vobs/lc-comp/cosmos/environment/make/eut.mk
