include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   += viAT1xTestMUT.cpp
UTSO_SOURCES += viAT1xTestLIB.cpp
COPY_FILES   += viAT1xTest.una
COPY_FILES   += README.txt
COPY_FILES   += at1xFixtureSqa.uno

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

LIBS:= -lTesterBus

include /vobs/lc-comp/cosmos/environment/make/mut.mk
