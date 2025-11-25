//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2011 by LTX-Credence                                                //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module : Guided Programming module for TestTool
// Created: 07 28 2011
// Description:
//             
//
// History:
//            2011/07/28  vkurkchi Created.
//
//////////////////////////////////////////////////////////////////////////////////////
#ifndef GP_INTERFACE_IMPL
#define GP_INTERFACE_IMPL

#include "GpInterface.h"

#include <set>
#include <map>
#include <string>

#ifndef _WINDOWS
#include <wx/stc/stc.h>
#include <wx/fileconf.h>
#endif

#include <wx/timer.h>
#include <time.h>

class wxStyledTextCtrl;

class GpInterfaceImpl : public GpInterface {
public:
	GpInterfaceImpl(GpBridge *bridge);
	GpInterfaceImpl(const GpInterfaceImpl& gpInterface);  //SPR160924
	GpInterfaceImpl& operator=(const GpInterfaceImpl& gpInterface);
	~GpInterfaceImpl();

public:
// Interface functions
	virtual void InterfaceAddAppLibFileList(const std::string& fileName);
	virtual void InterfaceAddAppLibIncludePathList(const std::string& path);
	virtual void InterfaceRemoveAppLibFileList(const std::string& fileName = "");
	virtual void InterfaceRemoveAppLibIncludePathList(const std::string& path = "");
	virtual void InterfaceAddOpenedFileList(const std::string& fileName, wxStyledTextCtrl* fileEditor);
	virtual void InterfaceRemoveOpenedFileList(const std::string& fileName = "");
	virtual bool InterfaceHasValidSTC();
	virtual bool InterfaceSwitchParent(const std::string& cCurrentFileName);
	virtual bool InterfaceHandleKeyDownEvents( int keyCode, int keyRawCode, bool ctrl, bool alt, bool shift, bool& skipOthers );
	virtual bool InterfaceHandleKeyUpEvents( int keyCode, bool ctrl, bool alt, bool shift, bool& skipOthers );
	virtual bool InterfaceHandleMouseEvents( bool leftDown, bool rightDown, bool middleDown, int wheelRotation, bool& skipOthers );
	virtual bool InterfaceHandleFocusEvents( bool setFocus );
	virtual bool InterfaceHandleHotspotMove(int pos, int iHotspotType);
	virtual bool InterfaceHandleNavigation(GpBridge::NAVIGATION_TYPE navigType, int pos, std::string& fileNameGoTo, int& lineNumGoTo, int& posGoTo, std::string &objectName);
	virtual void InterfaceRefreshList(std::string word = std::string(""), bool selectWord = false);
	virtual void InterfaceAddSelectedText();
	virtual void InterfaceAddSelectedArg();
	virtual void InterfaceAddText(wxString selText);
	virtual void InterfaceAddStaticUserLibFile(const std::string& strFilePathName);

	virtual GPPoint InterfaceClientToScreen(const GPPoint point);
	virtual GPPoint InterfaceScreenToClient(const GPPoint point);
	virtual int InterfaceGetStcLineHeight();
	virtual void InterfaceHideAllPopups();
	virtual void InterfaceHideToolTip();
	virtual void InterfaceShowToolTip(int pos);
	virtual void InterfaceEnableCSpaceOnly(bool enable);
	virtual void InterfaceEnableListToolTip(bool enable);
	virtual bool InterfaceUpdateGuiData();
	virtual void InterfaceSetKeyCombination(bool alt, bool ctrl, bool shift, int key);
	virtual std::string InterfaceGetKeyCombination();
	virtual bool InterfaceISCmpModifier(bool alt, bool ctrl, bool shift);
	virtual bool InterfaceISCmpKey(int key);
	virtual void SetEnabled(bool enabled);
	virtual void SetEnableIncludeFilesParsing(bool isEnabled);
    virtual void SetOpenFileFactory(std::unique_ptr<GpOpenFileFactory> fileFactory);

// Gui functions
	virtual bool GuiUpdateSelectionList();
	virtual void GuiMoveSelection(const GPGuiListDirections &dir);// Move list selection
	virtual bool GuiIsShown();
	
	virtual bool GuiIsListShown();
	virtual void RequestShowList();
	virtual void FilterOutSet( const std::string& filter, const std::set<GPListElem> &input, std::set<GPListElem> &output );
	virtual void GuiShowList();
	virtual void GuiHideList();

	virtual bool GuiIsArgsShown();
	virtual bool GuiIsEnumShown();
	virtual void GuiShowArgs();
	virtual void GuiHideArgs();
	virtual void GuiHideEnum();
	virtual bool RequestArgsList(bool showDlg, int pos = -1);
	virtual void RequestEnumSelectionList(const std::string& requestParam, std::set<std::string>& selLst);
	virtual void UpdateShownArgsList(bool force = false);

//Bridge function
	virtual GPPoint BridgeCursorPoint();
	virtual GPPoint BridgeWordStartPoint();
	virtual GPPoint BridgeWordEndPoint();
	virtual GPPoint BridgeArgsStartPoint();
	virtual GPPoint BridgeArgsEndPoint();
	virtual GPPoint BridgeEnumStartPoint();
	virtual void 	BridgeSetFocusOnParent();
	virtual std::string BridgeWordUnderCursor(int offset = 0, bool selectWord = false);
	virtual void 	BridgeAddCharacter(char ch);
	virtual void BridgeDelete(bool ctrl = false, bool shift = false);
	virtual void BridgeDeleteBack(bool ctrl = false, bool shift = false);
	virtual bool BridgeSingleRedo();
	virtual bool BridgeSingleUndo();
	virtual void BridgeCaretLeft(bool ctrl = false, bool shift = false);
	virtual void BridgeCaretRight(bool ctrl = false, bool shift = false);

	virtual bool GetFileTextRaw(std::string& fileName, wxCharBuffer& fileText, int& size, const std::string& includedFromFile, bool isRootFile);
    bool IsInUserStaticDB(std::string& fileName);
	virtual bool GetTextFromFile(std::string& fileName, wxCharBuffer& fileText, int& size, const std::string& includedFromFile = "");
	virtual bool GetTextFromEditor(std::string& fileName, wxCharBuffer& fileText, int& size);
	void MakeRealPath(std::string& path);

// Utility functions
	virtual bool GetFileModified(const std::string &filename);// This will return true if file itself is modified or if it is opened and modified flag is set in STC

// Help manager
	bool RunHelpViewer(const std::string& helpLink);
	bool isLinkValid(const std::string& helpLink);
	bool RunHelpViewerFirefox(const std::string& helpLink);

private:
	//Utilities
	bool SwitchGui();
	void OnToolTipTimer(wxTimerEvent &event);

private:
	wxStyledTextCtrl * BridgeSTC();// We don't want to make stc avaliable to anyone else!

	int m_iCurPosFrom;
	int m_showStartPos;
	int m_showEndPos;
	int m_posStartParams;
	int m_posStopParams;
	int m_posCurrParam;
	bool m_stopDelete;
	bool m_prevSelEmpty;
	bool m_reqestList;
	bool m_argsWasShown;
	bool m_listWasShown;
	bool m_needToUpdateList;
	bool m_needToUpdateArgs;
	bool m_needToUpdateGui;
	bool m_refreshArgList;
	bool m_buttonDown;

	std::set<GPListElem> m_selectionList;

	std::string m_currentFileName;
	std::set<std::string> m_appLibFileList;// list of files in the project
	std::set<std::string> m_appLibIncludePathList;// list of paths in the project
	std::set<std::string> m_appLibHelpPathList;// list of help paths from user gpdb files (spr 153721)
	std::set<std::string> m_appLibStaticFileList;// list of files from user gpdb files (spr 153721)
	std::set<std::string> m_appLibIncludePathProcessedList;// list of paths in the project that were processed already for *.gpdb
	std::set<std::string> m_appLibFileListPreparsed;// list of files in the project, which parsed once at start to have all projec info
	std::map<std::string, wxStyledTextCtrl*> m_openedFileList;// list of files opened in the tabs
	std::map<std::string, time_t>   m_processedFiles;
    
    std::map< std::string, std::set<std::string> > m_appLibHelpPaths;
//+     std::set<std::string>& list = m_appLibHelpPaths[path]; //add element
//+     m_appLibHelpPaths.erase(path);
//+     list.clear();
    

	bool m_enableCSpaceOnly;
	bool m_enableGP;
	bool m_enableIncludeFilesParsing;

	bool m_ctrlIsenseRefreshed;

	bool m_autocomplete;

#ifndef _WINDOWS
	wxFileConfig *m_fileConf;
#endif
};

#endif// GP_INTERFACE_IMPL

