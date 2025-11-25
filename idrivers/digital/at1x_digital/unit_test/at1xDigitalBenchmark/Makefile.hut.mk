include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   += at1xDigitalBenchmarkHUT.cpp
UTSO_SOURCES += at1xDigitalBenchmarkLIB.cpp
COPY_FILES   += at1xDigitalBenchmark.una 
COPY_FILES   += README.txt 

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

#UTSO_LIBS := -l
LIBS:= -lTesterBus

include /vobs/lc-comp/cosmos/environment/make/hut.mk
