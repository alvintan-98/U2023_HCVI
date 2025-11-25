include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *HUT.cpp)
COPY_FILES := $(wildcard *.qfc *.una) README.txt

CPPINCS := \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/dmd/system/src/support_lib/vis16/services/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/sys/include \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
