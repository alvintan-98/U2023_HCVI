include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := XSTranslateNegTestEUT.cpp
UTSO_SOURCES := XSTranslateNegTestEUTLIB.cpp 
 

COPY_FILES += XSTranslateNegTestEUT.una
COPY_FILES += MSDFormats.uno
COPY_FILES += unison_config
COPY_FILES += XSTranslateNegTestCompileOutput.txt.gold

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

#LIBS += -lxs_digital_support 

include /vobs/lc-comp/cosmos/environment/make/eut.mk
