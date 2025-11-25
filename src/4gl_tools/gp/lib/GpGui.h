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
#ifndef GP_GUI
#define GP_GUI
#include "GpSharedObjects.h"
#include <cctype>
#include <algorithm>

#include <iostream>
#include <set>
#include <list>
#include <string>

class GpInterface;

class GpGui{
public:
	virtual ~GpGui(){}
protected:
	GpGui(){}

public:
	virtual void ShowList(bool stat = true) = 0;
	virtual void HideList() = 0;
	virtual bool IsListShown() = 0;

	virtual void ShowArgs(bool stat = true) = 0;
	virtual void HideArgs() = 0;
	virtual bool IsArgsShown() = 0;

	virtual bool ShowEnumList(bool show = true) = 0;
	virtual void HideEnumList() = 0;
	virtual bool IsEnumListShown() = 0;

	virtual void MoveSelectionUp() = 0;
	virtual void MoveSelectionDown() = 0;
	virtual void MoveSelectionPUp() = 0;
	virtual void MoveSelectionPDown() = 0;
	virtual void MoveSelectionHome() = 0;
	virtual void MoveSelectionEnd() = 0;
	virtual void ScrollList(int scrollDirection) = 0;

	virtual void SetArgList(const std::list<FuncDesc> &lst, const std::string &fname) = 0;
	virtual void SetCurrentArgIndex(const int &arg) = 0;
	virtual int  GetCurrentArgIndex() = 0;
	virtual void SetCurrentListIndex(const int &arg) = 0;
	virtual int  GetCurrentListIndex() = 0;
	virtual void ArgListChanged(const std::string& requestParam, std::set<std::string>& selLst) = 0;

	virtual void SetEnumList(const std::set<std::string> &lst) = 0;

	virtual void RefreshList(std::string word) = 0;

	virtual void SetSelectionList(const std::set<GPListElem> &lst) = 0;
	virtual std::string  GetSelectedText() = 0;

	virtual bool Reparent(void *parent) = 0;
	virtual void RefreshEnumList(std::string word) = 0;
	virtual void InitiateCompletion(const std::string &txt) = 0;

	virtual int GetEditorLineHeight() = 0;
	virtual std::string GetHintKeyCombination() = 0;

	virtual std::string GetSelectedEnum() = 0;
	virtual GPPoint GetEnumPopupPosition() = 0;
	virtual GPPoint GetListPopupPosition() = 0;
	virtual GPPoint GetArgListPopupPosition() = 0;
	virtual GPPoint GetArgListPopupEndPosition() = 0;

	virtual void ShowToolTip(void *parent, const std::string &tip, const GPPoint &ttPos) = 0;
	virtual void HideToolTip() = 0;
	virtual void SetEnabledListTips(bool enable) = 0;
protected:
	GpInterface *m_interface;
};

#endif// GP_GUI
