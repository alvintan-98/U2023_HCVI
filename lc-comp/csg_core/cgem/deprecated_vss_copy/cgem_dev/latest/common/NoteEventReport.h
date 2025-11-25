#ifndef NoteEventReport_h_included
#define NoteEventReport_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteEventReport.h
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
//  Description:    Base class for event report (S6F11 or S6F13) notification 
//                  classes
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "secsapi.h"

/**
* Base class for event report (S6F11 or S6F13)) notification classes
*/
class NoteEventReport  
{
public:

    /**
    * Notifies user application about S6F11 or S6F13 SECS message 
    * receiving
    *
    * @param    iHandle integer that identifies uniquely
    *           the HostCntl object, which notifies the user application
    *
    * @param    bIsAnnotated true if the report is annotated (S6F13)
    *           false otherwise (S6F11)
    *
    * @param    CEID Collected event ID
    *
    * @param    DATAID Data ID
    *
    * @param    rpt reference to object of CDataItem class represents
    *           received report(s)
    */
	virtual void notify(int iHandle, bool bIsAnnotated, SECS_U4 CEID, 
        SECS_U4 DATAID, CDataItem& rpt) = 0;

    /**
    * Structure used to notify application
    */
	struct prm
	{
		int iHandle;
        bool bIsAnnotated;
        SECS_U4 CEID;
        SECS_U4 DATAID;
		CDataItem* pRpt;
	};
};

#endif // #ifndef NoteEventReport_h_included
