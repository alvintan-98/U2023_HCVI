include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   += viAT1xBenchmarkHUT.cpp
UTSO_SOURCES += viAT1xBenchmarkLIB.cpp
COPY_FILES   += viAT1xBenchmark.una 
COPY_FILES   += README.txt

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

#UTSO_LIBS := -l
LIBS:= -lTesterBus

include /vobs/lc-comp/cosmos/environment/make/hut.mk
