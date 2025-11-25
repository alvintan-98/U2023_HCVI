include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := at1xDigitalTestMUT.cpp    
UTSO_SOURCES := at1xDigitalTestLIB.cpp 
 
#COPY_FILES += at1xDigitalMUT.err
COPY_FILES += at1xFixtureSqa.uno
COPY_FILES += at1xDigitalTest.una
COPY_FILES += README.txt

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS


include /vobs/lc-comp/cosmos/environment/make/mut.mk
