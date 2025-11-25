include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := oicu

CPPSOURCES := \
	CSCOICApp.cpp \
	CSCOICAboutDialog.cpp \
	CSCOICBinBarGraph.cpp \
	CSCOICBinFrame.cpp \
	CSCOICControl.cpp \
	CSCOICDlgIOSetup.cpp \
	CSCOICDlgOpVars.cpp \
	CSCOICDlgSummarySetup.cpp \
	CSCOICDlgDatalog.cpp \
	CSCOICDOMErrorHandler.cpp \
	CSCOICErrorPanel.cpp \
	CSCOICFrame.cpp \
	CSCOICHelper.cpp \
	CSCOICIO.cpp \
	CSCOICNewLotDialog.cpp \
	CSCOICNewLotEntry.cpp \
	CSCOICPercentBar.cpp \
	CSCOICProperties.cpp \
	CSCOICSetRobotDialog.cpp \
	CSCOICSetSitesDialog.cpp \
	CSCOICSitesDialog.cpp \
	CSCOICSiteInformation.cpp \
	CSCOICSiteStatus.cpp \
	CSCOICStateNotification.cpp \
	CSCOICStaticText.cpp \
	CSCOICSummaryDialog.cpp \
	CSCOICSupervisorDialog.cpp \
	CSCOICTesterObjects.cpp \
	CSCOICYieldAlarmDialog.cpp \
	CSCOICYieldFrame.cpp \
	SiteStatusCache.cpp \
	Sort.cpp \
	CSCOICSetRobotOptions.cpp \
	CSCOICSetupExtEquip.cpp \
	CSCOICUserInputDlg.cpp \
	CSCOICNonGuiUtils.cpp \
	ini.cpp \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-isystem $(WX_DIR)/include/wx-2.8 \
	-isystem $(WX_DIR)/lib/wx/include/gtk2-ansi-release-2.8 \
	-isystem $(WX_DIR)/include \
	-I/vobs/ima/system/include/2.1.0 \
	-I/vobs/ima/system/include \
	-I/vobs/ima/system/include/cscControls \
	-I/vobs/ima/system/include/imaServerApi \
	-I/vobs/ima/system/include/2.1.0/CmdDataModel \
	-I/vobs/ima/system/include/2.1.0/common \
	-isystem $(XERCES_DIR)/include \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_ui/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-isystem /usr/include/gtk-2.0 \
	-isystem /usr/include/atk-1.0 \
	-isystem /usr/lib64/gtk-2.0/include \
	-isystem /usr/include/glib-2.0 \
	-isystem /usr/lib64/glib-2.0/include \
	-isystem /usr/include/gdk-pixbuf-2.0 \
	-isystem /usr/include/pango-1.0 \
	-isystem /usr/include/harfbuzz \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-isystem /usr/include/cairo \
	-I/vobs/ui \
	-I/vobs/ltx_libs \
	-I/vobs/sys/include \
	-I/vobs/sys/tpra \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ima/system/src \
	-isystem $(BOOST_DIR)/include \

	
#ifeq "$(DO_GCOV)" "text"
 # On Centos 6 build with  GCOV enabled there is a failure
 # because of unresolved strtol (?). Linked does not resolve
 # it though the executable works normally when error is suppressed.
 # Hiding the error unless we fix the issue  
#	LD_COVERAGE_LIBS += -Wl,--unresolved-symbols=ignore-in-shared-libs
#endif
CPPDEFS := \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DPLX_LITTLE_ENDIAN \
	-DPLX_LINUX \
	-D__WXGTK__ \
	-pthread

CPPFLAGS += -Werror

LIBS := \
	-limaSysConfig \
	-lDMDcscControls_wx2_8 \
	-lwx_gtk2-2.8 \
	-levxa \
	-limaServerApi \
	-lclasslib \
	-lltx_util \
	-lcrypt \
	-lnsl \
	-lm \
	-pthread \
	-lui \
	-luipc \
	-lstdc++ \
	-lxerces-c \
	-lgtk-x11-2.0 \
	-lgobject-2.0 \
	-lglib-2.0 \
	-lstgcore_tpra \
	-lstgcore_subflowsyncclient \
	-lboost_unison_regex \
	-lboost_unison_filesystem \
	-lboost_unison_system \
	-lstgcore_optionscfg

LIBPATHS := \
	-L$(ARCH_DEST)/$(LIB) \
	-L$(WX_LIBS_DIR) \
	-L$(XERCES_DIR)/lib \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
