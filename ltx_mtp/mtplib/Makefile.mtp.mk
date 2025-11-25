include  /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := \
	access.cxx \
	eal_client.cxx \
	envision_environment.cxx \
	evxLDLibPath.cxx \
	evx_msg.cxx \
	evx_utils.cxx \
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
	ProfilerTimer.cxx \
	stack_utils.cxx \
	tcid.cxx \

CPPDEFS := \
	-DENVISION \
	-DLINUX_TARGET \
	-DPHASE_EXEC_LIB \
	-DENVISION_TC \

CPPFLAGS += -pthread

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/objects/include/dev \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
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
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos/ \
	-I/vobs/lc-comp/cosmos/cap/area \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers/config/infrastructures/InfrastrucSupport/configuration \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

LOCAL_DEST := $(ARCH_NAME)/mtp

TARGET := ltx_mtp

LIBS := -lCosmLib -lclasslib -lsys -lInfrastrucSupport

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
