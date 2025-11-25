include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES   += GXDSPMTDTestEUT.cpp 
UTSO_SOURCES += GXDSPMTDTestLIB.cpp
COPY_FILES += GXDSPMTDTestHUT.una

COPY_FILES += pat1.uno
COPY_FILES += pat2.uno
COPY_FILES += pat3.uno  

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DPHASE_EXEC_TOOLS

include /vobs/lc-comp/cosmos/environment/make/eut.mk
