//-----------------------------------------------------------------------------
//
//  Workfile:       NoteAlarmReportWX.cpp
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
//  Description:    NoteAlarmReportWX class notifies wxWidgets application
//					about alarm report (S5F1) messages receiving by HSMS active 
//                  entity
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
#include "NoteAlarmReportWX.h"
#include "WxMsg.h"

NoteAlarmReportWX::NoteAlarmReportWX()
{

}

NoteAlarmReportWX::~NoteAlarmReportWX()
{

}


void NoteAlarmReportWX::notify(int iHandle, bool bIsSet, SECS_ALCD ALCD, 
                               SECS_ALID ALID, std::string ALTX)
{
	//this will be deleted in event handler
	NoteAlarmReportWX::prm* pPrm = new NoteAlarmReportWX::prm;
	pPrm->iHandle = iHandle;
	pPrm->bIsSet = bIsSet;
    pPrm->ALCD = ALCD;
    pPrm->ALTX = ALTX;
	
    fademoFrame* pFrame = wxGetApp().getMainWnd();
    if (pFrame)
    {
        WxMsg msg;
        msg.setID(wxMSG_ALARMREPORT);
        msg.setData(pPrm);

        pFrame->addPendingMsg(msg);
    }
    else
    {
        delete pPrm;
    }
}

