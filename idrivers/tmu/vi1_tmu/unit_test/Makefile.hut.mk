include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := tmuVi1HUT.cpp
UTSO_SOURCES := tmuVi1HUTLIB.cpp
COPY_FILES   := $(wildcard *HUT.qfc *HUT.una) README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk
