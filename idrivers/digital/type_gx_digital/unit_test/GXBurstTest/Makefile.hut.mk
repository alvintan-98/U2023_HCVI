include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *HUTLIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/gx_digital/burst_support \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \


COPY_FILES := $(wildcard *HUTLIB.err *HUT.qfc *HUT.una *.uno ) README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk


