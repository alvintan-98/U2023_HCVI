include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES   := GXDSPTestHUT.cpp
UTSO_SOURCES := GXDSPTestLIB.cpp 
COPY_FILES   += GXDSPTestLIB.err

COPY_FILES += $(wildcard *HUT.una)
COPY_FILES += s1pat00.uno
COPY_FILES += s1pat10.uno
#COPY_FILES += s1pat20.uno
#COPY_FILES += s1pat30.uno
COPY_FILES += s2pat00.uno
#COPY_FILES += s2pat10.uno
COPY_FILES += s2pat20.uno
#COPY_FILES += s2pat30.uno
COPY_FILES += s2pat40.uno
COPY_FILES += s2pat50.uno
COPY_FILES += s2pat51.uno
COPY_FILES += s2pat60.uno
COPY_FILES += s2pat70.uno
COPY_FILES += s2pat71.uno
COPY_FILES += s2pat72.uno
COPY_FILES += s2pat80.uno
COPY_FILES += README.txt
COPY_FILES += $(wildcard *.qfc)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

include /vobs/lc-comp/cosmos/environment/make/hut.mk
