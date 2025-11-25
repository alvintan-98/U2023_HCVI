include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := \
        $(wildcard *HUTLIB.cpp)

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DPHASE_EXEC_TOOLS

COPY_FILES := $(wildcard *.qfc *.uno) GXPatternEditTestHUT.una README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk


