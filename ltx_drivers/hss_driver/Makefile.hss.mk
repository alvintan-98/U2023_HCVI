include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := hss

CPPSOURCES := \
	eeio.cpp \
	hssInterface.cpp \
	hssdev.cpp \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/ltx_libs/include \
	-Ilinux/EDTpcd/pcd \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

LIBS := \
	-ledt \
	-lrt \
	-pthread \
	-lTesterBus \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
