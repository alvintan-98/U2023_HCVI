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
#ifndef GP_INTERFACE
#define GP_INTERFACE

#ifndef _WINDOWS
#include <wx/stc/stc.h>
#endif

#include "GpSharedObjects.h"
#include <cctype>
#include <algorithm>
#include "GpBridge.h"
#include "4gl_tools/gp/lib/GpDefs.h"

#include <set>

class GpGui;
class GpBridge;
class GpDbManager;
class GpIntellisense;
class wxStyledTextCtrl;

class GpInterface{
public:
	virtual ~GpInterface() {}

// Interface functions
	virtual void InterfaceAddAppLibFileList(const std::string& fileName) = 0;
	virtual void InterfaceRemoveAppLibFileList(const std::string& fileName) = 0;	
	virtual void InterfaceAddAppLibIncludePathList(const std::string& path) = 0;
	virtual void InterfaceRemoveAppLibIncludePathList(const std::string& path) = 0;
	virtual void InterfaceAddOpenedFileList(const std::string& fileName, wxStyledTextCtrl* fileEditor) = 0;
	virtual void InterfaceRemoveOpenedFileList(const std::string& fileName) = 0;
	virtual bool InterfaceHasValidSTC() = 0;
	virtual bool InterfaceSwitchParent(const std::string& currentFileName) = 0;
	virtual bool InterfaceHandleKeyDownEvents( int keyCode, int keyRawCode, bool ctrl, bool alt, bool shift, bool& skipOthers ) = 0;
	virtual bool InterfaceHandleKeyUpEvents( int keyCode, bool ctrl, bool alt, bool shift, bool& skipOthers ) = 0;
	virtual bool InterfaceHandleMouseEvents( bool leftDown, bool rightDown, bool middleDown, int wheelRotation, bool& skipOthers ) = 0;
	virtual bool InterfaceHandleFocusEvents( bool setFocus ) = 0;
	virtual bool InterfaceHandleHotspotMove(int pos, int iHotspotType) = 0;
	virtual bool InterfaceHandleNavigation(GpBridge::NAVIGATION_TYPE navigType, int pos, std::string& fileNameGoTo, int& lineNumGoTo, int& posGoTo, std::string &objectName) = 0;
	virtual void InterfaceRefreshList(std::string word = std::string(""), bool selectWord = false) = 0;
	virtual void InterfaceAddSelectedText() = 0;// Replace word under cursor with selected word
	virtual void InterfaceAddSelectedArg() = 0;
	virtual void InterfaceAddText(wxString selText) = 0;
	virtual void InterfaceAddStaticUserLibFile(const std::string& strFilePathName) = 0;
	virtual GPPoint InterfaceClientToScreen(const GPPoint point) = 0;
	virtual GPPoint InterfaceScreenToClient(const GPPoint point) = 0;
	virtual int InterfaceGetStcLineHeight() = 0;
	virtual void InterfaceHideToolTip() = 0;
	virtual void InterfaceHideAllPopups() = 0;
	virtual void InterfaceShowToolTip(int pos) = 0;
	virtual void InterfaceEnableCSpaceOnly(bool enable) = 0;
	virtual void InterfaceEnableListToolTip(bool enable) = 0;
	virtual bool InterfaceUpdateGuiData() = 0;
	virtual void InterfaceSetKeyCombination(bool alt, bool ctrl, bool shift, int key) = 0;
	virtual std::string InterfaceGetKeyCombination() = 0;
	virtual bool InterfaceISCmpModifier(bool alt, bool ctrl, bool shift) = 0;
	virtual bool InterfaceISCmpKey(int key) = 0;
	virtual void SetEnabled(bool enabled) = 0;
	virtual void SetEnableIncludeFilesParsing(bool isEnabled) = 0;
    virtual void SetOpenFileFactory(std::unique_ptr<GpOpenFileFactory> fileFactory) = 0;

// Gui functions
	virtual bool GuiUpdateSelectionList() = 0;
	virtual void GuiMoveSelection(const GPGuiListDirections &dir) = 0;// Move list selection
	virtual bool GuiIsShown() = 0;
	
	virtual bool GuiIsListShown() = 0;
	virtual void GuiShowList() = 0;
	virtual void GuiHideList() = 0;

	virtual bool GuiIsArgsShown() = 0;
	virtual bool GuiIsEnumShown() = 0;
	virtual void GuiShowArgs() = 0;
	virtual void GuiHideArgs() = 0;
	virtual void GuiHideEnum() = 0;
	virtual void RequestEnumSelectionList(const std::string& requestParam, std::set<std::string>& selLst) = 0;

//Bridge function
	virtual GPPoint BridgeCursorPoint() = 0;// Get current cursor location in wxSTC widget
	virtual GPPoint BridgeWordStartPoint() = 0;// Get current cursor location in wxSTC widget
	virtual GPPoint BridgeWordEndPoint() = 0;// Get current cursor location in wxSTC widget
	virtual GPPoint BridgeArgsStartPoint() = 0;
	virtual GPPoint BridgeArgsEndPoint() = 0;
	virtual GPPoint BridgeEnumStartPoint() = 0;
	virtual void 	BridgeSetFocusOnParent() = 0;// Called from GpGui to return focus
	virtual std::string BridgeWordUnderCursor(int offset = 0, bool selectWord = false) = 0;// Return word under the cursor
	virtual void 	BridgeAddCharacter(char ch) = 0;// Add character to scintilla
	virtual void BridgeDelete(bool ctrl = false, bool shift = false) = 0;
	virtual void BridgeDeleteBack(bool ctrl = false, bool shift = false) = 0;
	virtual bool BridgeSingleRedo() = 0;
	virtual bool BridgeSingleUndo() = 0;
	virtual void BridgeCaretLeft(bool ctrl = false, bool shift = false) = 0;
	virtual void BridgeCaretRight(bool ctrl = false, bool shift = false) = 0;

	virtual bool GetFileTextRaw(std::string& fileName, wxCharBuffer& fileText, int& size, const std::string& includedFromFile, bool isRootFile) = 0;
	virtual bool GetFileModified(const std::string &filename) = 0;// This will return true if file itself is modified or if it is opened and modified flag is set in STC

protected:
	GpGui			*m_gui;// Provide's Interface for GUI control
	GpBridge		*m_bridge;// Provide's Comunication Interface with Scintilla
	GpDbManager		*m_dbMan;
	GpIntellisense	*m_sense;

	struct keyCombinationStruct
	{
		bool alt;
		bool ctrl;
		bool shift;
		int key;

		keyCombinationStruct() : alt(false), ctrl(true), shift(false), key(32) { } // default is CTRL+Space, 32 - WXK_SPACE
	} keyCombination;
};

#endif// GP_INTERFACE
