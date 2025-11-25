#ifndef NoteAlarmReportWX_h_included
#define NoteAlarmReportWX_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteAlarmReportWX.h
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
//					about alarm report (S5F1) receiving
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

#include "NoteAlarmReport.h"

/**
* Notifies wxWidgets application about alarm report (S5F1) receiving
*/
class NoteAlarmReportWX : public NoteAlarmReport  
{
public:
    
    /**
    * Constructor
    */
	NoteAlarmReportWX();

    /**
    * Destructor
    */
	virtual ~NoteAlarmReportWX();
     
    /**
    * See NoteAlarmReport::notify for more information
    */
    virtual void notify(int iHandle, bool bIsSet, 
        SECS_ALCD ALCD, SECS_ALID ALID, std::string ALTX);
};

#endif // #ifndef NoteAlarmReportWX_h_included
