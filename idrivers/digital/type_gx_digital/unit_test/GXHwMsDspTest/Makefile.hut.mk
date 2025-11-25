include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES   := GXHwMsDspTestHUT.cpp    
UTSO_SOURCES := GXHwMsDspTestLIB.cpp 

COPY_FILES += GXHwMsDspTestHUT.una
COPY_FILES += pat1.uno
COPY_FILES += pat2.uno
COPY_FILES += pat3.uno
COPY_FILES += unison_config
COPY_FILES += README.txt
COPY_FILES += $(wildcard *.qfc)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

include /vobs/lc-comp/cosmos/environment/make/hut.mk
