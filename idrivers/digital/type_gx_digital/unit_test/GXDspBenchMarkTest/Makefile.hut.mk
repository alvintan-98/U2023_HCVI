include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := GxDspBenchMarkTestHUT.cpp
UTSO_SOURCES := GxDspBenchMarkTestLIB.cpp 

COPY_FILES += $(wildcard *.una)
COPY_FILES += Pat1.uno
COPY_FILES += Pat2.uno
COPY_FILES += device.uno
COPY_FILES += README.txt
COPY_FILES += $(wildcard *.qfc)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS=1

include /vobs/lc-comp/cosmos/environment/make/hut.mk
