include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := configPD3xHUT.cpp evsPdEventHUT.cpp
UTSO_SOURCES := configPD3xLIB.cpp evsPdEventLIB.cpp

COPY_FILES := \
    $(wildcard *.qfc *.uno *HUT.una README.txt)

include /vobs/lc-comp/cosmos/environment/make/hut.mk
