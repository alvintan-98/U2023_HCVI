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
#ifndef __GNUC__
#pragma warning (disable : 4786)
#endif

#include "GpInterfaceImpl.h"

#ifdef _WINDOWS
#include "test.h"
AppFrame* pTest;
#endif

#include <wx/accel.h>

GpBridge::GpBridge(IdeFrame* ideFrame, IdeCallbackUpdateFunc ideCallbackUpdateFunc, wxStyledTextCtrl *parent)
{
    m_ideFrame = ideFrame;
    m_ideCallbackUpdateFunc = ideCallbackUpdateFunc;
	m_stc = parent;
	m_interface = new GpInterfaceImpl(this);
	m_lastCombination = "Ctrl+Space";
	assert(m_interface != NULL);
}

GpBridge::GpBridge(const GpBridge& gp)  //SPR160924 
{
	if (&gp == this) return;
    m_ideFrame = gp.m_ideFrame;
    m_ideCallbackUpdateFunc = gp.m_ideCallbackUpdateFunc;
	m_stc = gp.m_stc;
	m_interface = new GpInterfaceImpl(const_cast<GpBridge*>(&gp));
	m_lastCombination = "Ctrl+Space";
	assert(m_interface != NULL);
}

GpBridge& GpBridge::operator= (const GpBridge& gp) //SPR160924
{
	if (&gp == this) return *this;
	delete[] m_interface;
	m_interface = new GpInterfaceImpl(const_cast<GpBridge*>(&gp));
	m_ideFrame = gp.m_ideFrame;
    m_ideCallbackUpdateFunc = gp.m_ideCallbackUpdateFunc;
	m_stc = gp.m_stc;
	m_lastCombination = gp.m_lastCombination;
	assert(m_interface != NULL);
    return *this;
}

GpBridge::~GpBridge()
{
	if(m_interface != NULL)
		delete m_interface;
}


void GpBridge::IdeUpdateFileList(const wxString& filename)
{
    if( m_ideCallbackUpdateFunc && m_ideFrame )
        ( *m_ideCallbackUpdateFunc )( m_ideFrame, filename );
}

void GpBridge::UpdateGuiData(){
	m_interface->InterfaceUpdateGuiData();
}

void GpBridge::AddAppLibFileList(const std::string& fileName)
{
    m_interface->InterfaceAddAppLibFileList(fileName);
}

void GpBridge::AddAppLibIncludePathList(const std::string& path)
{
    m_interface->InterfaceAddAppLibIncludePathList(path);
}

void GpBridge::RemoveAppLibFileList(const std::string& fileName)
{
    m_interface->InterfaceRemoveAppLibFileList(fileName);
}

void GpBridge::RemoveAppLibIncludePathList(const std::string& path)
{
    m_interface->InterfaceRemoveAppLibIncludePathList(path);
}

void GpBridge::AddOpenedFileList(const std::string& fileName, wxStyledTextCtrl* fileEditor)
{
    m_interface->InterfaceAddOpenedFileList(fileName, fileEditor);
}

void GpBridge::RemoveOpenedFileList(const std::string& fileName)
{
    m_interface->InterfaceRemoveOpenedFileList(fileName);
}

bool GpBridge::SwitchParent(wxStyledTextCtrl *newParent, const std::string& currentFileName){
	bool retVal = true;

	//if(m_stc != newParent){
		m_stc = newParent;
		retVal = m_interface->InterfaceSwitchParent(currentFileName);
	//}

	return retVal;
}

bool GpBridge::HandleKeyDownEvents( wxKeyEvent &event )
{
	if(m_stc == NULL)
		return false;

    // SPR 162877
	bool ctrl = false;
    if ( event.GetModifiers() == wxMOD_CONTROL )
        ctrl = true;
    else if(event.GetKeyCode() == WXK_CONTROL) 
		ctrl = true; 

	bool shift = false;
    if ( event.GetModifiers() == wxMOD_SHIFT )
        shift = true;
    else if(event.GetKeyCode() == WXK_SHIFT) 
		shift = true; 

	bool alt = false;
    if ( event.GetModifiers() == wxMOD_ALT )
        alt = true;
    else if(event.GetKeyCode() == WXK_MENU) //event.AltDown()
		alt = true; 
	
	bool skipOthers = true;
	bool retVal = m_interface->InterfaceHandleKeyDownEvents(event.GetKeyCode(), event.GetRawKeyCode(),ctrl, alt, shift, skipOthers);
	//if(event.GetSkipped() && !skipOthers){
		//event.Skip(!skipOthers);
	//}
	return retVal;
}

bool GpBridge::HandleKeyUpEvents( wxKeyEvent &event )
{
	if(m_stc == NULL)
		return false;

	bool skipOthers = true;
	bool retVal = m_interface->InterfaceHandleKeyUpEvents(event.GetKeyCode(), event.ControlDown(), event.AltDown(), event.ShiftDown(), skipOthers);
	//if(event.GetSkipped() && !skipOthers){
		//event.Skip(!skipOthers);
	//}
	return retVal;
}


bool GpBridge::HandleFocusEvents( wxFocusEvent &event ){
	if(m_stc == NULL)
		return false;
	
	bool focus = true;
	if(event.GetEventType() == wxEVT_KILL_FOCUS)
		focus = false;

	return m_interface->InterfaceHandleFocusEvents(focus);
}

void GpBridge::SetEnableCSpaceOnly(bool enabled){
	m_interface->InterfaceEnableCSpaceOnly(enabled);
}

void GpBridge::SetEnableListToolTip(bool enabled){
	m_interface->InterfaceEnableListToolTip(enabled);
}

void GpBridge::SetEnabled(bool enabled){
	m_interface->SetEnabled(enabled);
}

void GpBridge::SetEnableIncludeFilesParsing(bool isEnable) {
	m_interface->SetEnableIncludeFilesParsing(isEnable);
}

std::string GpBridge::SetKeyCombination(std::string combination)
{
	std::string retVal = "";// Return lastCombination on error and "" on ok
	// Skip if nothing changed!
	if(m_lastCombination.compare(combination) == 0)
	{
		return retVal;
	}

	std::string tmpCombination = combination;
	if(tmpCombination[0] != '\t')
	{
		tmpCombination.insert(tmpCombination.begin(),'\t');
	}

	wxAcceleratorEntry accel;
	bool isOK = accel.FromString(tmpCombination);
	int keyCode = accel.GetKeyCode();
	int flags = accel.GetFlags();
	bool alt   = (flags & wxACCEL_ALT) == wxACCEL_ALT;
	bool ctrl  = (flags & wxACCEL_CTRL) == wxACCEL_CTRL;
	bool shift = (flags & wxACCEL_SHIFT) == wxACCEL_SHIFT;

	// Now we can pass this information to GP
	if(isOK)
	{
		m_interface->InterfaceSetKeyCombination(alt, ctrl, shift, keyCode);
		m_lastCombination = combination;
	}
	else
	{
		retVal = m_lastCombination;
	}

	return retVal;
}


std::string GpBridge::GetKeyCombination()
{
	return m_lastCombination;
}

void GpBridge::SetOpenFileFactory(std::unique_ptr<GpOpenFileFactory> fileFactory)
{
    m_interface->SetOpenFileFactory(std::move(fileFactory));
}

bool GpBridge::HandleHotspotMove(int pos, int iHotspotType)
{
    return m_interface->InterfaceHandleHotspotMove(pos, iHotspotType);
}

bool GpBridge::HandleNavigation(NAVIGATION_TYPE navigType, int pos, std::string& fileNameGoTo, int& lineNumGoTo, int& posGoTo, std::string & objectName)
{
    return m_interface->InterfaceHandleNavigation(navigType, pos, fileNameGoTo, lineNumGoTo, posGoTo, objectName);
}

void GpBridge::HideToolTip(){
	m_interface->InterfaceHideToolTip();
}

void GpBridge::HideAllPopups(){
	m_interface->InterfaceHideAllPopups();
}

void GpBridge::ShowToolTip(int pos){
	m_interface->InterfaceShowToolTip(pos);
}

wxStyledTextCtrl *GpBridge::GetSTC(){
	return m_stc;
}
