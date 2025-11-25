include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := utlmon
BIN_DEST := $(ARCH_DEST)/com

CPPSOURCES := ErrorPublisherImpl.cpp StatePublisherImpl.cpp StreamPublisherImpl.cpp TesterSessionImpl.cpp IOStreamManagerImpl.cpp UxiUtils.cpp CmiServerMonitor.cpp

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/ui \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos/ \
	-I/vobs/lc-comp/cosmos/cap/area \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/sys/include \
	-I/vobs/ui \
	-I/vobs/src \
	-I/vobs/ltx_ui/evxa \
	-I/vobs/release/include \

CPPDEFS := -DLINUX_TARGET

LIBS := \
	-lltx_mtp_sun \
	-levxa \
	-lclasslib \
	-lltx_util \
	-lcrypt \
	-lXm \
	-lXmu \
	-lXt \
	-lXext \
	-lX11	\
	-lpthread \
	-lexec \
	-levtc_thread \
	-lltxcstdf \
	-lev_com \
	-lltx_com \
	-lltx_mtp \
	-ltpa \
	-ldebug_vars -lvars \
	-lobjects \
	-lbifs \
	-lltxcmath \
	-lidrivers \
	-ltc \
	-ltc_drivers \
	-lltx_mtp_exec \
	-lpwrup \
	-linventory \
	-lmsdETIC_hw \
	-lexec_hw \
	-lxs_diags \
	-lxs_exec \
	-ltpa_hw \
	-lyxx \
	-lXpm \
	-lstgcore_uii \
	-lstgcore_uxi \
	-lstgcore_uipc \
	-lCosmLib \
	-lCapWorker \
	-lboost_unison_filesystem \
	-lboost_unison_regex \
	-lrt \
	-lstgcore_comm_utils \
	-lstgcore_optionscfg \
	-lstgcore_single_instance \
	-lnsl

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
