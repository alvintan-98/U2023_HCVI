include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *HUT.cpp)
COPY_FILES := $(wildcard *.qfc *.una ) README.txt

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/lc-comp/core \
	-I/vobs/sys/include \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
