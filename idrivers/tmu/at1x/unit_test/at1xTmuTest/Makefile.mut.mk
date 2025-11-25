include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := at1xTmuTestMUT.cpp    
UTSO_SOURCES := at1xTmuTestLIB.cpp 

COPY_FILES += at1xFixtureSqa.uno
COPY_FILES += at1xTmuTestLIB.err
COPY_FILES += at1xTmuTest.una
COPY_FILES += $(wildcard ./Patterns/*.uno)
COPY_FILES += README.txt

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

include /vobs/lc-comp/cosmos/environment/make/mut.mk
