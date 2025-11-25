include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := tmuGx1HUT.cpp
UTSO_SOURCES := tmuGx1LIB.cpp 

COPY_FILES += tmuGx1LIB.err
COPY_FILES += tmuGx1HUT.una
COPY_FILES += digitalTms.uno
COPY_FILES += digitalTms2.uno
COPY_FILES += README.txt
COPY_FILES += $(wildcard *.qfc)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

UTSO_LIBS := -lgx_digital_support

TPRA_FILE := tmuGx1HUT.tpra

include /vobs/lc-comp/cosmos/environment/make/hut.mk
