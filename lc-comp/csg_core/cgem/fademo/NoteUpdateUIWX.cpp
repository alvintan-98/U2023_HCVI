//-----------------------------------------------------------------------------
//
//  Workfile:       NoteUpdateUIWX.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           2/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    NoteUpdateUIWX class notifies wxWidgets application
//					that it should update its UI
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           2/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdwx.h"
#include "fademoApp.h"
#include "NoteUpdateUIWX.h"
#include "WxMsg.h"

NoteUpdateUIWX::NoteUpdateUIWX()
{

}

NoteUpdateUIWX::~NoteUpdateUIWX()
{

}

void NoteUpdateUIWX::notify(int iHandle)
{
    //this will be deleted in event handler
	NoteUpdateUIWX::prm* pPrm = new NoteUpdateUIWX::prm;
	pPrm->iHandle = iHandle;
	
	fademoFrame* pFrame = wxGetApp().getMainWnd();
    if (pFrame)
    {
        WxMsg msg;
        msg.setID(wxMSG_UPDATE_UI);
        msg.setData(pPrm);

        pFrame->addPendingMsg(msg);
    }
    else
    {
        delete pPrm;
    }
}

