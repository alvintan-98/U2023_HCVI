include /vobs/lc-comp/cosmos/environment/make/base.mk

TEST_EXES   := 	XSAdapterResolveEUT.ut 

UTSO_LIBS := -lxs_digital_support

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \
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
	-I/vobs/idrivers/config/phx_mp1 \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/xs \
	-I/vobs/bldtools/opensource/xerces-c/rhel4/2_7_0/include \
    -isystem $(BOOST_DIR)/include \

COPY_FILES := $(wildcard *.err *.una *.uno *.gold) unison_config

include /vobs/lc-comp/cosmos/environment/make/eut.mk








