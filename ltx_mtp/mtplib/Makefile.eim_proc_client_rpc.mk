include  /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := \
	eim_proc_client.cxx \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_ui/evxa \
	-I/vobs/src/include \

LOCAL_DEST := $(ARCH_NAME)/eim

TARGET := ltx_eim_proc_client_rpc

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include  /vobs/lc-comp/cosmos/environment/make/library.mk
