//-----------------------------------------------------------------------------
//
//  Workfile:       NoteS9ErrorWX.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           5/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    NoteS9ErrorWX class notifies wxWidgets application
//					about S9 error messages receiving by HSMS 
//                  active entity
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           5/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdwx.h"
#include "fademoApp.h"
#include "NoteS9ErrorWX.h"
#include "WxMsg.h"

NoteS9ErrorWX::NoteS9ErrorWX()
{

}

NoteS9ErrorWX::~NoteS9ErrorWX()
{

}

void NoteS9ErrorWX::notify(int iHandle, S9ErrType errType)
{
	//this will be deleted in msg handler
	NoteS9ErrorWX::prm* pPrm = new NoteS9ErrorWX::prm;
	pPrm->iHandle = iHandle;
    pPrm->errType = errType;
        
	fademoFrame* pFrame = wxGetApp().getMainWnd();
    if (pFrame)
    {
        WxMsg msg;
        msg.setID(wxMSG_S9ERRMSG);
        msg.setData(pPrm);

        pFrame->addPendingMsg(msg);
    }
    else
    {
        delete pPrm;
    }
}

