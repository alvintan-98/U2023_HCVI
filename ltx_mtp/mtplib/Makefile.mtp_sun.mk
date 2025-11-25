include  /vobs/lc-comp/cosmos/environment/make/base.mk

-include /vobs/build/packages/stgcore_uxi_idl.mk
AR_TARGET := ltx_mtp_sun
AR_LIB_DEST := $(ARCH_DEST)/$(LIB)

ifneq "$(PRODUCT)" "uxi2evxa"
TARGET    := ltx_mtp_sun
else
CPPFLAGS += -DUXI2EVXA=$(PRODUCT)
endif


CXXSOURCES := \
	eal_client.cxx \
	eim_proc_client.cxx \
	envif_client.cxx \
	envision_environment.cxx \
	evx_arch_name.cxx \
	evxio_client.cxx \
	evxLDLibPath.cxx \
	evx_msg.cxx \
	evx_utils.cxx \
	faproc_client.cxx \
	cgem_client.cxx \
	generate_notification.cxx \
	generate_command_notification.cxx \
	led_client.cxx \
	LockFd.cxx \
	mtbf_log.cxx \
	mtp_client.cxx \
	mtp_command_dispatch.cxx \
	mtp_common.cxx \
	mtp_dsp_msg_dispatch.cxx \
	mtp_dsp_server_dispatch.cxx \
	mtp_find_file.cxx \
	mtp_proc_info.cxx \
	mtp_server.cxx \
	mtp_sock_ipc_dispatch.cxx \
	mtp_sock_ipc_server.cxx \
	mtp_stream_dispatch.cxx \
	mtp_swap.cxx \
	nicif_client.cxx \
	ProfilerTimer.cxx \
	tcid.cxx \

CPPDEFS := -DLINUX_TARGET

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/release/include \
	-I/vobs/ui \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/diags/include/user \
	-I/vobs/source/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap/area \
	-I/vobs/idrivers/config/infrastructures/InfrastrucSupport/configuration \
	$(stgcore_uxi_idl_CXXFLAGS) \
	-isystem $(BOOST_DIR)/include \

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \

LIBS := \
	-lstgcore_uipc \
	-lstgcore_uxi \
	-lCosmLib \
	-lCap \
	-lsys \
	-lInfrastrucSupport \
	-lXseriesInfrastruc \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
