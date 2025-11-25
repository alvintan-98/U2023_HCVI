include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   += at1xTmuBenchmarkHUT.cpp
UTSO_SOURCES += at1xTmuBenchmarkLIB.cpp
COPY_FILES   += at1xTmuBenchmark.una 
COPY_FILES   += at1xTmuBenchmarkLIB.err
COPY_FILES   += README.txt 

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

#UTSO_LIBS := -l
LIBS:= -lTesterBus

include /vobs/lc-comp/cosmos/environment/make/hut.mk
