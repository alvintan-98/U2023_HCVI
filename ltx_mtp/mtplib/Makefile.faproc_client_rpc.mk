include  /vobs/lc-comp/cosmos/environment/make/base.mk

-include /vobs/build/packages/stgcore_uxi_idl.mk
CXXSOURCES := \
	faproc_client.cxx \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/ui \
	$(stgcore_uxi_idl_CXXFLAGS) \

LIBS := \
	$(stgcore_uxi_idl_LDFLAGS) \

LOCAL_DEST := $(ARCH_NAME)/fap

TARGET := ltx_faproc_client_rpc

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include  /vobs/lc-comp/cosmos/environment/make/library.mk
