include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := tmuVis16HUT.cpp
UTSO_SOURCES := tmuVis16HUTLIB.cpp
COPY_FILES   := $(wildcard *HUT.qfc *HUT.una) README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk
