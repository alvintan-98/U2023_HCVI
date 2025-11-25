include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES   := GXMspgTestHUT.cpp
UTSO_SOURCES := GXMspgTestLIB.cpp 

COPY_FILES += GXMspgTestHUT.una
COPY_FILES += Device.uno

#COPY_FILES += pat1p1.uno
#COPY_FILES += pat2p1.uno
#COPY_FILES += pat2m1.uno
#COPY_FILES += pat3p1.uno
#COPY_FILES += pat3m1.uno
COPY_FILES += $(wildcard *.uno) 
COPY_FILES += README.txt
COPY_FILES += $(wildcard *.qfc)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

include /vobs/lc-comp/cosmos/environment/make/hut.mk
