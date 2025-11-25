include /vobs/lc-comp/cosmos/environment/make/base.mk
UTSO_LIBS := -lgx_digital_support

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := \
        $(wildcard *LIB.cpp)

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX

COPY_FILES := $(wildcard *.err *.make *.qfc *.uno *.una) README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk


