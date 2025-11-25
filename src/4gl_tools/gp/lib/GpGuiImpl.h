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
#include "GpGui.h"
#include "GpPopup.h"

//Including wxWindow for CustomToolTip
#include <wx/wx.h>

//Including wxListCtrl
#include <wx/listctrl.h>
#include <wx/imaglist.h>

#include <wx/spinbutt.h>

#ifndef GP_GUI_IMPL
#define GP_GUI_IMPL

// Arglist is a list of pairs : TYPE val_name
#define ArgList std::list< std::pair<std::string, std::string> >

class GpGuiImpl : public GpGui {
public:
	GpGuiImpl(wxWindow *stc, GpInterface *interf);
	~GpGuiImpl();
public:
	virtual void ShowList(bool show = true);
	virtual void HideList();
	virtual bool IsListShown();

	virtual void ShowArgs(bool show = true);
	virtual void HideArgs();
	virtual bool IsArgsShown();

	virtual bool ShowEnumList(bool show = true);
	virtual void HideEnumList();
	virtual bool IsEnumListShown();

	virtual void MoveSelectionUp();
	virtual void MoveSelectionDown();
	virtual void MoveSelectionPUp();
	virtual void MoveSelectionPDown();
	virtual void MoveSelectionHome();
	virtual void MoveSelectionEnd();
	virtual void ScrollList(int scrollDirection);

	virtual void SetArgList(const std::list<FuncDesc> &lst, const std::string &fname);
	virtual void SetCurrentArgIndex(const int &arg);
	virtual int  GetCurrentArgIndex();
	virtual void SetCurrentListIndex(const int &arg);
	virtual int  GetCurrentListIndex();
	virtual void ArgListChanged(const std::string& requestParam, std::set<std::string>& selLst);

	virtual void SetEnumList(const std::set<std::string> &lst);

	virtual void RefreshList(std::string word);

	virtual void SetSelectionList(const std::set<GPListElem> &lst);
	virtual std::string  GetSelectedText();

	virtual bool Reparent(void *parent);

	virtual void RefreshEnumList(std::string word);
	virtual void InitiateCompletion(const std::string &txt);

	virtual int GetEditorLineHeight();
	virtual std::string GetHintKeyCombination();

	virtual std::string GetSelectedEnum();
	virtual GPPoint GetEnumPopupPosition();
	virtual GPPoint GetArgListPopupPosition();
	virtual GPPoint GetArgListPopupEndPosition();
	virtual GPPoint GetListPopupPosition();

	virtual void ShowToolTip(void *parent, const std::string &tip, const GPPoint &ttPos);
	virtual void HideToolTip();
	virtual void SetEnabledListTips(bool enable);
protected:
	GPPopupListWindow *m_lb;
	GPPopupArgWindow  *m_args;
	GPToolTipWindow	  *m_tipWnd;

	bool m_listTtip_enabled;
	/*wxPopupWindow	*m_args;*/
};

#endif// GP_GUI_IMPL

