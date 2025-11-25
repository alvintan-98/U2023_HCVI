include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *HUT.cpp)
UTSO_SOURCES := matrixVi1LIB.cpp matrixVi1Gang2HUTLIB.cpp
COPY_FILES := $(wildcard *HUT.qfc *HUT.una) README.txt

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
