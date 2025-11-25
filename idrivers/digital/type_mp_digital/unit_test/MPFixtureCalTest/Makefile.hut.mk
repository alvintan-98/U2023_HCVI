include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB
CPPINCS := \

COPY_FILES := $(wildcard *LIB.err *.qfc *.uno *.una *.xml) README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk
