include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES   := GXDataSequencerSUT.cpp    
UTSO_SOURCES := GXDataSequencerSUTLIB.cpp 

COPY_FILES += GXDataSequencerSUT.una
COPY_FILES += GXDataSequencerSUT.err
COPY_FILES += unison_config

COPY_FILES += $(wildcard *.uno)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS=1

include /vobs/lc-comp/cosmos/environment/make/eut.mk
