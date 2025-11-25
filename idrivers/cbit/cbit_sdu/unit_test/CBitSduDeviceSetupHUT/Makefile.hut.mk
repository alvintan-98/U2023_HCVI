include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *HUTLIB.cpp)
COPY_FILES := $(wildcard *.make *HUT.qfc *HUT.una) README.txt

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB

include /vobs/lc-comp/cosmos/environment/make/hut.mk
