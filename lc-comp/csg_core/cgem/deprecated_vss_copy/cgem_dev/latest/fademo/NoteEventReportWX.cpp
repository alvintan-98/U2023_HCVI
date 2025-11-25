//-----------------------------------------------------------------------------
//
//  Workfile:       NoteEventReportWX.cpp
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
//  Description:    NoteEventReportWX class notifies wxWidgets application
//					about event reports (S6F11) messages receiving by HSMS 
//                  active entity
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
#include "NoteEventReportWX.h"
#include "WxMsg.h"

NoteEventReportWX::NoteEventReportWX()
{

}

NoteEventReportWX::~NoteEventReportWX()
{

}

void NoteEventReportWX::notify(int iHandle, bool bIsAnnotated, SECS_U4 CEID, 
                         SECS_U4 DATAID, CDataItem& rpt)
{
	//this will be deleted in event handler
	NoteEventReportWX::prm* pPrm = new NoteEventReportWX::prm;
	pPrm->iHandle = iHandle;
    pPrm->bIsAnnotated = bIsAnnotated;
	pPrm->CEID = CEID;
    pPrm->DATAID = DATAID;
    //this will be deleted in event handler
	pPrm->pRpt = new CDataItem;
    *pPrm->pRpt = rpt;
    
	fademoFrame* pFrame = wxGetApp().getMainWnd();
    if (pFrame)
    {
        WxMsg msg;
        msg.setID(wxMSG_EVENTREPORT);
        msg.setData(pPrm);

        pFrame->addPendingMsg(msg);
    }
    else
    {
        delete pPrm->pRpt;
        delete pPrm;
    }
}

