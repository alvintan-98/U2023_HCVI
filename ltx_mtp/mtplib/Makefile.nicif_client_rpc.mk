include  /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := \
	nicif_client.cxx \
	LockFd.cxx \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \

LOCAL_DEST := $(ARCH_NAME)/nic

TARGET := ltx_nicif_client_rpc

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include  /vobs/lc-comp/cosmos/environment/make/library.mk
