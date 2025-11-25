//-----------------------------------------------------------------------------
//
//  Workfile:       NoteTerminalMsgWX.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           20/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Abstract class for terminal message receive notification
//					classes
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           20/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdwx.h"
#include "fademoApp.h"
#include "NoteTerminalMsgWX.h"
#include "WxMsg.h"

NoteTerminalMsgWX::NoteTerminalMsgWX()
{

}

NoteTerminalMsgWX::~NoteTerminalMsgWX()
{

}

void NoteTerminalMsgWX::notify(int iHandle, const char* pszMessage)
{
	//this will be deleted in event handler
	NoteTerminalMsgWX::prm* pPrm = new NoteTerminalMsgWX::prm;
	pPrm->iHandle = iHandle;
	//this will be deleted in event handler
	pPrm->pszMessage = new char[strlen(pszMessage)+1];
	strcpy(pPrm->pszMessage, pszMessage);

	fademoFrame* pFrame = wxGetApp().getMainWnd();
    if (pFrame)
    {
        WxMsg msg;
        msg.setID(wxMSG_TERMMSG);
        msg.setData(pPrm);

        pFrame->addPendingMsg(msg);
    }
    else
    {
        delete[] pPrm->pszMessage;
        delete pPrm;
    }
}

