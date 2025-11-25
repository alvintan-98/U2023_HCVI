#ifndef NoteEventReportWX_h_included
#define NoteEventReportWX_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteEventReportWX.h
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
//					about event reports (S6F11 or S6F13) receiving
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "NoteEventReport.h"

/**
* NoteEventReportWX class notifies wxWidgets application
* about event reports (S6F11 or S6F13) receiving
*/
class NoteEventReportWX : public NoteEventReport  
{
public:

    /**
    * Constructor
    */
	NoteEventReportWX();

    /**
    * Destructor
    */
	virtual ~NoteEventReportWX();

    /**
    * See NoteEventReport::notify for more information
    */
    virtual void notify(int iHandle, bool bIsAnnotated, SECS_U4 CEID, 
        SECS_U4 DATAID, CDataItem& rpt);

};

#endif // #ifndef NoteEventReportWX_h_included
