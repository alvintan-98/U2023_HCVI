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

#include "GpGuiImpl.h"
#include "GpInterfaceImpl.h"

#include <wx/valtext.h>

GpGuiImpl::GpGuiImpl(wxWindow *stc, GpInterface *interf){
	m_interface = interf;
	if(m_interface != NULL)	{
		m_lb = new GPPopupListWindow((wxWindow *)stc, this);
		m_args = new GPPopupArgWindow((wxWindow *)stc, this);
	}
	HideList();
	HideArgs();
	m_tipWnd = NULL;
	m_listTtip_enabled = true;
}

GpGuiImpl::~GpGuiImpl(){
	// Do nothing!
	// m_lb will be deleted automatically by it's parent(stc)

	if(m_tipWnd != NULL){
		m_tipWnd->Destroy();
		m_tipWnd = NULL;
	}
}

void GpGuiImpl::ShowList(bool show){
	if(show && m_interface->InterfaceHasValidSTC() && !IsArgsShown()){
		if(!m_lb->IsShown()){
			m_lb->Popup();
		}
	}else{
		m_lb->Dismiss();
	}
}

void GpGuiImpl::HideList(){
	ShowList(false);
}

bool GpGuiImpl::IsListShown(){
	bool retVal = false;
	if(m_interface->InterfaceHasValidSTC()){
		retVal = m_lb->IsShown();
	}

	return retVal;
}

void GpGuiImpl::MoveSelectionUp(){
	if(m_interface->InterfaceHasValidSTC()){
		if(m_lb->IsShown()){
			m_lb->SelectPreviousItem();
		}else if(m_args->IsEnumListShown()){
			m_args->SelectPrevEnumElement();
		}else if(m_args->IsShown()){
			m_args->ShowNextArgList();
		}

	}
}

void GpGuiImpl::MoveSelectionDown(){
	if(m_interface->InterfaceHasValidSTC()){
		if(m_lb->IsShown()){
			m_lb->SelectNextItem();
		}else if(m_args->IsEnumListShown()){
			m_args->SelectNextEnumElement();
		}else if(m_args->IsShown()){
			m_args->ShowPrevArgList();
		}
	}
}

void GpGuiImpl::MoveSelectionPUp(){
	if(m_interface->InterfaceHasValidSTC()){
		if(m_lb->IsShown()){
			m_lb->SelectPageUp();
		}else if(m_args->IsEnumListShown()){
			m_args->SelectPrevEnumElement();
		}else if(m_args->IsShown()){
			m_args->ShowNextArgList();
		}
	}
}

void GpGuiImpl::MoveSelectionPDown(){
	if(m_interface->InterfaceHasValidSTC()){
		if(m_lb->IsShown()){
			m_lb->SelectPageDown();
		}else if(m_args->IsEnumListShown()){
			m_args->SelectNextEnumElement();
		}else if(m_args->IsShown()){
			m_args->ShowPrevArgList();
		}
	}
}

void GpGuiImpl::MoveSelectionHome(){
	if(m_interface->InterfaceHasValidSTC()){
		if(m_lb->IsShown()){
			m_lb->SelectFirstItem();
		}else if(m_args->IsEnumListShown()){
			m_args->SelectLastEnumElement();
		}else if(m_args->IsShown()){
			m_args->ShowFirstArgList();
		}
	}
}

void GpGuiImpl::MoveSelectionEnd(){
	if(m_interface->InterfaceHasValidSTC()){
		if(m_lb->IsShown()){
			m_lb->SelectLastItem();
		}else if(m_args->IsEnumListShown()){
			m_args->SelectFirstEnumElement();
		}else if(m_args->IsShown()){
			m_args->ShowLastArgList();
		}
	}
}

void GpGuiImpl::ScrollList(int scrollDirection){
	if(m_interface->InterfaceHasValidSTC()){
		m_lb->Scroll(scrollDirection);
	}
}

void GpGuiImpl::SetArgList(const std::list<FuncDesc> &lst, const std::string &fname){
	if(m_interface->InterfaceHasValidSTC()){
		m_args->SetFuncList(lst);
		m_args->SetFuncName(fname);
	}
}

void GpGuiImpl::SetCurrentListIndex(const int &arg){
	if(m_interface->InterfaceHasValidSTC()){
		m_args->SetCurrentListIndex(arg);
	}
}

int  GpGuiImpl::GetCurrentListIndex(){
	int ret = -1;
	if(m_interface->InterfaceHasValidSTC()){
		ret = m_args->GetCurrentListIndex();
	}
	return ret;
}

void GpGuiImpl::ArgListChanged(const std::string& requestParam, std::set<std::string>& selLst){
    m_interface->RequestEnumSelectionList(requestParam, selLst);
}

void GpGuiImpl::SetEnumList(const std::set<std::string> &lst){
	m_args->SetEnumList(lst);
}

void GpGuiImpl::SetCurrentArgIndex(const int &arg){
	if(m_interface->InterfaceHasValidSTC()){
		m_args->SetCurrentArgIndex(arg);
	}
}

int  GpGuiImpl::GetCurrentArgIndex(){
	int ret = -1;
	if(m_interface->InterfaceHasValidSTC()){
		ret = m_args->GetCurrentArgIndex();
	}
	return ret;
}

void GpGuiImpl::RefreshList(std::string word){
	if(m_interface->InterfaceHasValidSTC()){
		m_lb->RefreshList(word);
	}
}

void GpGuiImpl::SetSelectionList(const std::set<GPListElem> &lst){
	if(m_interface->InterfaceHasValidSTC()){
		m_lb->SetSelectionList(lst);
	}
}

std::string GpGuiImpl::GetSelectedText(){
	std::string retVal = "";
	if(m_interface->InterfaceHasValidSTC()){
		retVal = std::string(m_lb->GetSelectedText());
	}
	return retVal;
}

bool GpGuiImpl::Reparent(void *parent){
	//HideList();

	if(m_lb != NULL){
		if(m_lb->HasCapture()){
			m_lb->ReleaseMouse();
		}
		m_lb->Destroy();
		m_lb = NULL;
	}

	if(m_args != NULL){
		m_args->HideEnumList();    //SPR156340
		if(m_args->HasCapture()){
			m_args->ReleaseMouse();
		}
		m_args->Destroy();
		m_args = NULL;

	}

	if(parent != NULL){
		m_lb = new GPPopupListWindow((wxWindow *)parent, this);
		assert(m_lb != NULL);
		m_lb->SetToolTipEnabled(m_listTtip_enabled);

		m_args = new GPPopupArgWindow((wxWindow *)parent, this);
		assert(m_args != NULL);
	}

	return true;
}

void GpGuiImpl::ShowArgs(bool show){
	if(show && m_interface->InterfaceHasValidSTC() && !IsListShown()){
		m_args->Popup();
	}else{
		m_args->Dismiss();
	}
}

void GpGuiImpl::HideArgs(){
	ShowArgs(false);
}

bool GpGuiImpl::IsArgsShown(){
	bool retVal = false;
	if(m_interface->InterfaceHasValidSTC()){
		retVal = m_args->IsShown();
	}

	return retVal;
}

bool GpGuiImpl::ShowEnumList(bool show){
    if(!IsArgsShown()){
        m_args->ShowEnumList(false);
        return false;
    }

	return m_args->ShowEnumList(show);
}

void GpGuiImpl::HideEnumList(){
	m_args->ShowEnumList(false);
}

bool GpGuiImpl::IsEnumListShown(){
	return m_args->IsEnumListShown();
}

void GpGuiImpl::RefreshEnumList(std::string word){
	if(m_interface->InterfaceHasValidSTC()){
		m_args->RefreshEnumList(word);
	}
}

void GpGuiImpl::InitiateCompletion(const std::string &txt){
	m_interface->InterfaceAddText(txt);
}

GPPoint GpGuiImpl::GetListPopupPosition(){
	GPPoint pnt = m_interface->BridgeWordStartPoint();
	pnt.y += GetEditorLineHeight();
	return pnt = m_interface->InterfaceClientToScreen(pnt);
}

GPPoint GpGuiImpl::GetArgListPopupPosition(){
	GPPoint pnt = m_interface->BridgeArgsStartPoint();
	return pnt = m_interface->InterfaceClientToScreen(pnt);
}

GPPoint GpGuiImpl::GetArgListPopupEndPosition(){
	GPPoint pnt = m_interface->BridgeArgsEndPoint();
	return pnt = m_interface->InterfaceClientToScreen(pnt);
}

GPPoint GpGuiImpl::GetEnumPopupPosition(){
	GPPoint pnt = m_interface->BridgeEnumStartPoint();
	return pnt = m_interface->InterfaceClientToScreen(pnt);
}

int GpGuiImpl::GetEditorLineHeight(){
	return m_interface->InterfaceGetStcLineHeight();
}

std::string GpGuiImpl::GetHintKeyCombination()
{
	return m_interface->InterfaceGetKeyCombination();
}

std::string GpGuiImpl::GetSelectedEnum(){
	return std::string(m_args->GetSelectedEnum());
}

void GpGuiImpl::ShowToolTip(void *parent, const std::string &tip, const GPPoint &ttPos){
	if(m_tipWnd != NULL){
		m_tipWnd->Destroy();
		m_tipWnd = NULL;
	}

	if(tip.empty())
		return;

	wxPoint tipPos(ttPos.x + 5 /*need to shift a little from mouse pointer*/,
		ttPos.y + 2 * GetEditorLineHeight() );
	wxPoint alt_tipPos(ttPos.x - 5 /*need to shift a little from mouse pointer*/,
		ttPos.y + 2 * GetEditorLineHeight() );

	m_tipWnd = new GPToolTipWindow((wxStyledTextCtrl*)parent, this, tip, tipPos/*preffered pos*/,
		alt_tipPos/*alternative pos*/, wxColor(255,255,225));

	if(m_tipWnd->GetTip() != "")
		m_tipWnd->Show();

}

void GpGuiImpl::HideToolTip(){
	if(m_tipWnd != NULL){
		m_tipWnd->Destroy();
		m_tipWnd = NULL;
	}
}

void GpGuiImpl::SetEnabledListTips(bool enable){
	m_listTtip_enabled = enable;
	if(m_lb != NULL){
		m_lb->SetToolTipEnabled(enable);
	}
}
