include  /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := \
	eal_client.cxx \
	envif_client.cxx \
	evxLDLibPath.cxx \
	sync_sem.cxx \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I.. \
	-I/vobs/src/include \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \

CPPFLAGS += -pthread

LOCAL_DEST := $(ARCH_NAME)/eal

TARGET := ltx_eal_client_rpc

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include  /vobs/lc-comp/cosmos/environment/make/library.mk
