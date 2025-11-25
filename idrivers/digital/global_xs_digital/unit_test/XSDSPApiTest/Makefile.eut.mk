include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := XSDSPApiEUT.cpp    
UTSO_SOURCES := XSDSPApiLIB.cpp 
 

COPY_FILES += XSDSPApiEUT.err
COPY_FILES += XSDSPApiEUT.una
COPY_FILES += Pat1.uno
COPY_FILES += Pat1_shared.uno
COPY_FILES += Pat2.uno
COPY_FILES += unison_config
 

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

#LIBS += -lxs_digital_support 

include /vobs/lc-comp/cosmos/environment/make/eut.mk
