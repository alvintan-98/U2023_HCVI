include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   += at1xMatrixBenchmarkHUT.cpp
UTSO_SOURCES += at1xMatrixBenchmarkLIB.cpp
COPY_FILES   += at1xMatrixBenchmark.una 
COPY_FILES   += at1xMatrixBenchmarkLIB.err
COPY_FILES   += README.txt 

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

#UTSO_LIBS := -l
LIBS:= -lTesterBus

include /vobs/lc-comp/cosmos/environment/make/hut.mk
