include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := shmem

CPPDEFS := \
	-DLINUX  \
	-DENABLE_DEBUG \
	-DLINUX_TARGET \
	-DENVISION_TC \
	-DPHASE_EXEC_TOOLS \

CPPINCS := \
	-I. \
	-I/vobs/idrivers \
	-I/vobs/src/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/idrivers/include \
	-I/vobs/sys/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/release/include \

CPPFLAGS += \
	-pthread \

CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \

LDFLAGS += \
	-Bdynamic \

LIBPATHS := \
	-L/usr/X11R6/lib \

LIBS :=  \
	-lm \
	/vobs/release/$(ARCH_NAME)/$(LIB)/libltx_main.a \
	-lXm \
	-lXt \
	-lX11 \
	-lXext \
	-lenv_debug \
	-lexec \
	-lltx_main \
	-lCosmLib \
	-lCap \
	-lCoreLib \
	-lltxcstdf \
	-lboost_unison_iostreams \
	-lev_com \
	-lltx_com \
	-levxa \
	-lltx_mtp \
	-lbussem \
	-ltpa \
	-lltx_mtp_sun \
	-lxclasslib_env \
	-lclasslib \
	-lltx_util \
	-lvars \
	-lobjects \
	-lboost_unison_serialization \
	-lbifs \
	-lltxcmath \
	-lidrivers \
	-lutlResource \
	-lsys \
	-lltxfftw \
	-lltxrfftw \
	-ltc \
	-ltc_drivers \
	-lhss \
	-ledt \
	-lltx_mtp_exec \
	-lpwrup \
	-linventory \
	-lmsdETIC_hw \
	-lMsdPattern \
	-lMsdClassUtils \
	-lMsdMemUtils \
	-lltx_eal_client_rpc \
	-lltx_eim_proc_client_rpc \
	-lltx_faproc_client_rpc \
	-lltx_evxio_client_rpc \
	-lltx_nicif_client_rpc \
	-lltx_notify_client_rpc  \
	-lltx_led_client_rpc  \
	-lnsl \
	-ldl \
	-lcrypt \
	-ll \
	-lz \
	-lltxgpib \
	-lexec_hw \
	-ltpa_hw \
	-lxs_exec \
	-lxs_diags \
	-lyxx \
	-lgenutil \
	-lDCVDatalog \
	-loem_g \
	-lqtmu_g \
	-ldctm_g \
	-lXpm \
	-lexpat \
	$(LICENSING_LIBRARY_ARGS)

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

