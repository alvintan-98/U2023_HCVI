#ifndef NoteAlarmReport_h_included
#define NoteAlarmReport_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteAlarmReport.h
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
//  Description:    Base class for alarm report (S5F1) notification classes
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
* Base class for alarm report (S5F1) notification classes
*/
class NoteAlarmReport  
{
public:
    
    /**
    * Notifies user application about S5F1 SECS message 
    * receiving
    *
    * @param    iHandle integer that identifies uniquely
    *           the HostCntl object, which notifies the user application
    *
    * @param    bIsSet true if an alarm is set, false if an 
    *           alarm is cleared
    *
    * @param    ALCD alarm code byte
    *        
    *           bit 8 = 1 means alarm set
    *           bit 8 = 0 means alarm cleared
    *           bit 7-1 is alarm category
    *           0 = Not used
    *           1 = Personal safety
    *           2 = Equipment safety
    *           3 = Parameter control warning
    *           4 = Parameter control error
    *           5 = Irrecoverable error
    *           6 = Equipment status warning
    *           7 = Attention flags
    *           8 = Data integrity
    *           >8 = Other categories
    *           9-63 Reserved
    *
    * @param    ALID Alarm id
    *
    * @param    ALTX Alarm text limited to 40 characters
    */
	virtual void notify(int iHandle, bool bIsSet, 
        SECS_ALCD ALCD, SECS_ALID ALID, std::string ALTX) = 0;
    
    /**
    * Structure used to notify application
    */
	struct prm
	{
		int iHandle;
		bool bIsSet;
        SECS_ALCD ALCD;
        SECS_ALID ALID;
        std::string ALTX;
	};
};

#endif // #ifndef NoteAlarmReport_h_included
