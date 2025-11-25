include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   += viAT1xApiTestEUT.cpp
UTSO_SOURCES += viAT1xApiTestLIB.cpp
COPY_FILES   += viAT1xApiTest.una 
COPY_FILES   += viAT1xApiTestEUT.err
COPY_FILES   += unison_config 

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS


include /vobs/lc-comp/cosmos/environment/make/eut.mk
