include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := viDPS1xLIB.cpp
COPY_FILES := $(wildcard *HUT.una *Mima.una) README.txt #viDPS1xLIB.err #viDPS1xHUT.qfc

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
