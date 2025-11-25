include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := utlrtmain

CXXSOURCES := $(wildcard *.cxx EAL/*.cxx)
CPPSOURCES := $(wildcard *.cpp)

CPPDEFS := \
	-DENABLE_DEBUG \
	-DLINUX \
	-DLINUX_TARGET \
	-DPHASE_EXEC_TOOLS \
	-DENVISION_TC \

CPPINCS := \
	-I. \
	-I/vobs/idrivers \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs \
	-I/vobs/objects/include \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/diags/include \
	-I/vobs/vars/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/sys/include \
	-I/vobs/lc-comp \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/ui \
	-I/vobs/source/plugins/include \
	-I/vobs/src/exec/threads \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/release/include/subflowsync_client/idl/ \
	-I/vobs/ima/system/src/SubflowSync/rt \

LDFLAGS += -rdynamic

LIBS += \
	-Bsymbolic \
	-levtc_thread \
	-lexec \
	-lexec_hw \
	-lyxx \
	-lbifs \
	-lobjects \
	-lltxcstdf \
	-lmsdETIC_hw \
	-ltpa \
	-ltpa_hw \
	-lxs_exec \
	-lxs_diags \
	-lMP1DiagPatternParser \
	-lpwrup \
	-lidrivers \
	-ltc \
	-linventory \
	-lltx_mtp_exec \
	-ltc_drivers \
	-lltxcmath \
	-lev_com \
	-lltx_com \
	-lltx_mtp \
	-levxa \
	-lltx_eal_server_rpc \
	-lvars \
	-lXpm \
	-lboost_unison_filesystem \
	-lboost_unison_thread \
	-lcustomer_ev_exec \
	-lenv_debug \
	-lX11 \
	-lCosmLib \
	-lCapWorker \
	-lltx_mtp_sun \
	-lplugins \
	-lObjProc \
	-lsys \
	-lclasslib \
	-lltx_util \
	-lstgcore_uxi_servants \
	-lstgcore_uxi \
	-lstgcore_uii \
	-luiiRt \
	-lsv_uipc \
	-lstgcore_uipc \
	-ldl \
	-lstgcore_optionscfg \
	-lstgcore_ascii_io \
	-lstgcore_subflowsync_server \
	-lstgcore_subflowsyncRT \
	-lstgcore_comm_utils \
	-lstgcore_single_instance \
	-lstgcore_instancing_utilities \
	-lstgcore_crash_handler \
	$(LICENSING_LIBRARY_ARGS) \
	$(ENCRYPTION_LIBRARY_ARGS) \

LIBPATHS := \
	-L/usr/X11R6/lib \
	-L/vobs/vendor/Yacc++/Version2.4/linux/ltx/lib.lnx/gcc412 \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

