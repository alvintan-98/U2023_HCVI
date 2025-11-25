include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES   := GXMspgMultiPortHUT.cpp
UTSO_SOURCES := GXMspgMultiPortLIB.cpp 

COPY_FILES += GXMspgMultiPortHUT.una
COPY_FILES += Device.uno


COPY_FILES += $(wildcard ./Patterns/*.uno)
COPY_FILES += README.txt
COPY_FILES += $(wildcard *.qfc)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS=1

include /vobs/lc-comp/cosmos/environment/make/hut.mk
