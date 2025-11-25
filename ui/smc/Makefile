include /vobs/lc-comp/cosmos/environment/make/base.mk

DCV_LOADBOARDS_DEST := $(ARCH_DEST)/unison/dcv/loadboards
DCV_LOADBOARDS_XML := \
	Loadboard_database.xml \

LOADBOARD_XML := $(DCV_LOADBOARDS_XML:%=$(DCV_LOADBOARDS_DEST)/%)


INSTRUMENT_SRC := \
	hwInstResources.xml \

INSTRUMENT_DIR := $(ARCH_DEST)/unison/dcv
INSTRUMENT_XML := $(INSTRUMENT_SRC:%=$(INSTRUMENT_DIR)/%)

TARGET := smcplus

CPPSOURCES := \
	SmcApplication.cpp \
	SmcMainFrame.cpp \
	SmcTesterConfig.cpp \
	SmcImages.cpp \
	SmcSumViewDetailed.cpp \
	SmcTaskSelectionWnd.cpp \
	SmcUtilitySelectWnd.cpp \
	treelistctrl.cpp \
	chkTreeListCtrl.cpp \
	reportDialog.cpp \
	SmcPinFinder.cpp \
	SmcGuiDataMan.cpp \
	SmcGuiSignalMan.cpp \
	SmcHwCfgTreeCtrl.cpp \
	SmcAttributeDlg.cpp \
	SmcOptionsDlg.cpp \
	SmcRoleManager.cpp \
	SmcTaskSequencer.cpp \
	SmcExecNotifier.cpp \
	SmcPreferencesDlg.cpp \
    SmcPreferencesClient.cpp\
	SmcPdbClient.cpp \
	SmcInstSpec.cpp \
	SmcInstSpecClient.cpp \
	Grid.cpp \
	GridHeader.cpp \
	Gridsel.cpp \
	GridTables.cpp \
	SmcLoadboard.cpp \
	SmcHwNameDictionary.cpp \
	SmcDutPowerClient.cpp \

CPPDEFS := \
	-DTRIL \
	-DENVISION  \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD  \
	-DNARROWPROTO \
	-DC_PLUSPLUS \
	-DXTFUNCPROTO \
	-DXTHREADS \
	-D_REENTRANT \
	-DXUSE_MTSAFE_API \
	-D__WXGTK__ \
	-DGTK_NO_CHECK_CASTS  \
	-D_FILE_OFFSET_BITS=64 \
	-D_LARGE_FILES \
	-D_LARGEFILE_SOURCE \

CPPINCS := \
	-I. \
	-I/vobs/release/include \
	-isystem $(WX_DIR)/include/wx-2.8 \
	-isystem $(WX_DIR)/lib/wx/include/gtk2-ansi-release-2.8 \
	-isystem /usr/include/glib-2.0 \
	-isystem /usr/lib64/glib-2.0/include \
	-isystem /usr/include/gtk-2.0 \
	-isystem /usr/lib64/gtk-2.0/include \
	-isystem /usr/include/gdk-pixbuf-2.0 \
	-isystem /usr/include/atk-1.0 \
	-isystem /usr/include/cairo \
	-isystem /usr/include/pango-1.0 \
	-isystem /usr/include/harfbuzz \
	-isystem /usr/include/pixman-1 \
	-isystem /usr/include/libpng12 \
	-I/vobs/ui/common/idelib_wx \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/vendor/XmHTML/include \

CPPFLAGS += \
	-pthread \

LDFLAGS += \
	-pthread \
	-Bdynamic \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \

LIBPATHS := \
	-L/vobs/compilers/gcc-4.1.2-test/$(LIB) \
	-L/vobs/compilers/gcc-4.1.2-test/lib/gcc-lib/i386-redhat-linux/4.1.2 \
	-L/vobs/src/LicenseMgr/i686 \
	-L$(WX_LIBS_DIR) \
	-L$(BOOST_LIB_DIR) \

LIBS := \
	-lltx_com \
	-lgobject-2.0 \
	-lgdk-x11-2.0 \
	-lgtk-x11-2.0 \
	-lglib-2.0 \
	-lwx_gtk2_sheet-2.8 \
	-lwx_gtk2_propgrid-2.8 \
	-lwx_gtk2-2.8 \
	-lwx_gtk2_stc-2.8 \
	-lLTXgui \
	-lXt \
	-lX11 \
	-lXext \
	-lenv_debug \
	-lTesterBus \
	-lCap \
	-lCosmLib \
	-lboost_unison_serialization \
	-lnsl \
	-ldl \
	-lrt  \
	-lyxx \
	-lm \
	-ldcv_optionscfg \

prebuild:: $(LOADBOARD_XML) $(INSTRUMENT_XML)

$(DCV_LOADBOARDS_DEST)/%: %
	$(copy-file)

$(INSTRUMENT_DIR)/%: %
	$(copy-file)

clean::
	$(RM) -f $(LOADBOARD_XML) $(INSTRUMENT_XML)

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/motif_tool.mk
