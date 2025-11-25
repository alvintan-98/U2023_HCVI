include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := dmd_bringup

BIN_DEST := $(TARGET_DEST)/inhouse/$(ARCH_NAME)/bin

CPPDEFS := \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DLINUX \
	-DDSIM \
	-D__WXGTK20__ \
	-D__WXGTK__ \
	-DwxUSE_GUI=1 \
	-DDPIN96_REV_C \
	-D"_FILE_OFFSET_BITS=64" \
	-D_LARGE_FILES \
	-DREDIRECT_STDOUT \
	-DBU_WXWIN_2_8

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/diags \
	-I/vobs/dmd/system/include/diags/common \
	-I/vobs/dmd/system/include/diags/dibu \
	-I/vobs/dmd/system/include/diags/dps16 \
	-I/vobs/dmd/system/include/dc \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services/EEPROM \
	-isystem $(XERCES_DIR)/include \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/rtlib \
	-isystem $(WX_DIR)/include/wx-2.8 \
	-isystem $(WX_DIR)/lib/wx/include/gtk2-ansi-release-2.8 \
	-isystem /usr/include/gtk-2.0 \
	-isystem /usr/include/gdk-pixbuf-2.0 \
	-isystem /usr/include/glib-2.0 \
	-isystem /usr/lib64/gtk-2.0/include \
	-isystem /usr/include/atk-1.0 \
	-isystem /usr/include/pango-1.0 \
	-isystem /usr/include/harfbuzz \
	-isystem /usr/include/cairo \
	-isystem /usr/lib64/glib-2.0/include \
	-I. \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/diags/include \
	-I/vobs/src/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/sys/include \
	-I/vobs/dmd/system/src/support_lib/vis16/services/include \

CPPFLAGS += -Werror

ifeq "$(BUILD_TYPE)" "dbg"
	CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DRELEASE_MODE -DNDEBUG
endif

LIBS := \
	-ldmm \
	-lDMDServices \
	-lVIS16services \
	-lDMDEEPROM \
	-lDMDacCalManager \
	-lDMDDevice \
	-lDMDcscCommon \
	-lDMDDiagCommon \
	-lDMDDibuDiags \
	-lDMDDps16Diags \
	-lDMDcscRT \
	-lInstrGeneric \
	-lxerces-c \
	-ldiags \
	-lsystem \
	-lLTXgui \
	-lcommon_motif \
	-lX11 \
	-lXi \
	-lXext \
	-lXrender \
	-lXpm \
	-lpthread \
	-ldl \
	-lm \
	-lXm \
	-lXt \
	-lX11 \
	-lXext \
	-lenv_debug \
	-lexec \
	-lxs_diags \
	-lxs_exec \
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
	-lltx_notify_client_rpc \
	-lltx_led_client_rpc \
	-lnsl \
	-ldl \
	-lcrypt \
	-lm \
	-lz \
	-lltxgpib \
	-lgenutil \
	-lltx_mtp \
	-lexec_hw \
	-ltpa_hw \
	-lyxx \
	-lgenutil \
	-lDCVDatalog \
	-lDCVLoadboard \
	-loem_g \
	-lXpm \
	-lexpat \
	-lwx_gtk2_sheet-2.8 \
	-lwx_gtk2_propgrid-2.8 \
	-lwx_gtk2-2.8 \
	-lwx_gtk2_stc-2.8 \
	-lTesterBus \
	-lpthread \
	-lgtk-x11-2.0 \
	-lgdk-x11-2.0 \
	-lgobject-2.0 \
	-lglib-2.0 \

LIBS += -lpango-1.0

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

# Override the default

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-L$(ARCH_DEST)/plugins/support/vi1_vis16/$(VI1_VIS16_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/dmm/diag/$(IDRIVERS_REVISION) \
	-L$(WX_LIBS_DIR) \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/lib64 \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/plugins/support/vi1_vis16/$(VI1_VIS16_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/plugins/idrivers/required/dmm/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/$(LIB)/vendor \
