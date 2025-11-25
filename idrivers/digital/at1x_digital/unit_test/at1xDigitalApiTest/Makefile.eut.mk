include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := at1xDigitalApiTestEUT.cpp    
UTSO_SOURCES := at1xDigitalApiTestLIB.cpp 
 
COPY_FILES += at1xDigitalApiTestEUT.err
COPY_FILES += at1xDigitalApiTest.una

COPY_FILES += unison_config

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS


include /vobs/lc-comp/cosmos/environment/make/eut.mk
