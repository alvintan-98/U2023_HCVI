//-----------------------------------------------------------------------------
//
//  Workfile:       NoteEstabCommWX.cpp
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
//  Description:    NoteEstabCommWX class notifies wxWidgets application
//					about connect and disconnect of HSMS passive or active 
//					entity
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
#include "NoteEstabCommWX.h"
#include "WxMsg.h"

NoteEstabCommWX::NoteEstabCommWX()
{

}

NoteEstabCommWX::~NoteEstabCommWX()
{

}

void NoteEstabCommWX::notify(int iHandle, bool bIsConnected, 
                             const char* pszMDLN, const char* pszSoftRev)
{
	//this will be deleted in event handler
	NoteEstabComm::prm* pPrm = new NoteEstabComm::prm;
	pPrm->iHandle = iHandle;
	pPrm->bIsConnected = bIsConnected;
    pPrm->pszMDLN = pszMDLN;
    pPrm->pszSoftRev = pszSoftRev;
    
    fademoFrame* pFrame = wxGetApp().getMainWnd();
    if (pFrame)
    {
        WxMsg msg;
        msg.setID(wxMSG_ESTABCOMM);
        msg.setData(pPrm);

        pFrame->addPendingMsg(msg);
    }
    else
    {
        delete pPrm;
    }
}

