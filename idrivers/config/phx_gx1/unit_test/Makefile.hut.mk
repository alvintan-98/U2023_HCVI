include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := configGX1HUT.cpp

COPY_FILES := \
    $(wildcard *.qfc *.uno *HUT.una README.txt)

LIBS := -lPhxInfrastruc -lgx_digital_support

include /vobs/lc-comp/cosmos/environment/make/hut.mk
