include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES   += GXDSPMTDTestHUT.cpp 
UTSO_SOURCES += GXDSPMTDTestLIB.cpp
COPY_FILES += GXDSPMTDTestHUT.una

COPY_FILES += pat1.uno
COPY_FILES += pat2.uno
COPY_FILES += pat3.uno  


COPY_FILES += README.txt
COPY_FILES += $(wildcard *.qfc)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DPHASE_EXEC_TOOLS

include /vobs/lc-comp/cosmos/environment/make/hut.mk
