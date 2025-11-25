include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := LTXgui

CPPSOURCES := \
	    UnisonFramework.cpp \
	    EzGrid.cpp \
	    Filedata.cpp \
	    DebuggerSupport.cpp \
	    GridCellChoiceRenderer.cpp \
	    GridCellIconRenderer.cpp \
	    MultilineTextDialog.cpp \
	    Sheetworks.cpp \
	    XMLParser.cpp \
	    ewBarBase.cpp \
	    ewCommandProcessor.cpp \
	    ewDocHistory.cpp \
	    ewDocManager.cpp \
	    ewDocTemplate.cpp \
	    ewDocument.cpp \
	    ewMenubarManager.cpp \
	    ewObjectFinder.cpp \
	    ewPanel.cpp \
	    ewToolBar.cpp \
	    ewToolbarManager.cpp \
	    ewUtility.cpp \
	    ewView.cpp \
	    findHtmlWindow.cpp \
	    guibuilder.cpp \
	    mathplot.cpp \
	    enVisionSupport.cpp \
	    IconSupport.cpp \
	    utility.cpp \
            wxFlatNotebook.cpp \
	    svTransport.cpp \
	    ltxControls.cpp \
	    treelistctrl.cpp \
	    LtxcSiteControl.cpp \
	    ewWxSocketStream.cpp \
	    UnisonCheckListCtrl.cpp \
	    SerializeSupport.cpp \
	    FindHelper.cpp \
	    tt_fdrepdlg.cpp

CPPDEFS := \
	-DPHASE_EXEC_LIB \
		    -D_FILE_OFFSET_BITS=64 \
		    -D__WXGTK__ \

CPPINCS := \
	-I. \
	-I/vobs/idrivers \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-isystem $(WX_DIR)/include/wx-2.8 \
	-isystem $(WX_DIR)/lib/wx/include/gtk2-ansi-release-2.8 \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/idrivers/include \
	-I/vobs/sys/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/release/include \

CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \

LIBS += -lObjProc \
	-lstgcore_crash_handler \
	$(ENCRYPTION_LIBRARY_ARGS) \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

