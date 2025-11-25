include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lpd_digital_support

CPPSOURCES   := PDDataSequencerEUT.cpp    
UTSO_SOURCES := PDDataSequencerEUTLIB.cpp 

COPY_FILES += PDDataSequencerEUT.una
COPY_FILES += PDDataSequencerEUT.err
COPY_FILES += unison_config

COPY_FILES += $(wildcard *.uno)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS=1

include /vobs/lc-comp/cosmos/environment/make/eut.mk
