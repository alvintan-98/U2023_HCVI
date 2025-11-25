//-----------------------------------------------------------------------------
//
//  Workfile:       NoteSendRecvWX.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           16/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    NoteSendRecvWX class notifies wxWidgets application
//					about SML message send and receive by HSMS active or 
//					passive entity
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           16/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdwx.h"
#include "fademoApp.h"
#include "NoteSendRecvWX.h"
#include "WxMsg.h"

NoteSendRecvWX::NoteSendRecvWX()
{

}

NoteSendRecvWX::~NoteSendRecvWX()
{

}

void NoteSendRecvWX::notify(int iHandle, bool bIsSend, 
							const char* pszSMLMessage)
{
	//this will be deleted in event handler
	NoteSendRecvWX::prm* pPrm = new NoteSendRecvWX::prm;
	pPrm->iHandle = iHandle;
	pPrm->bIsSend = bIsSend;
	//this will be deleted in event handler
	pPrm->pszSMLMessage = new char[strlen(pszSMLMessage)+1];
	strcpy(pPrm->pszSMLMessage, pszSMLMessage);

    fademoFrame* pFrame = wxGetApp().getMainWnd();
    if (pFrame)
    {
        WxMsg msg;
        msg.setID(wxMSG_SENDRECV);
        msg.setData(pPrm);

        pFrame->addPendingMsg(msg);
    }
    else
    {
        delete[] pPrm->pszSMLMessage;
        delete pPrm;
    }
}
