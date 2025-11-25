include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := awgksTestHUT.cpp    
UTSO_SOURCES := awgksTestLIB.cpp 

COPY_FILES += awgksTestFixture.uno
COPY_FILES += awgksTestLIB.err
COPY_FILES += awgksTest.una
COPY_FILES += unison_config
COPY_FILES += README.txt

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

include /vobs/lc-comp/cosmos/environment/make/hut.mk
