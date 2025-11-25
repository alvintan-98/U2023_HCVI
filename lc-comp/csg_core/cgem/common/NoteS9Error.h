#ifndef NoteS9Error_h_included
#define NoteS9Error_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteS9Error.h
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
//  Description:    Base class for S9 errors notification classes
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

#include "SECSHelper.h"
#include "SECSHelper2.h"

/**
* Base class for S9 errors notification classes
*/
class NoteS9Error  
{
public:

    /**
    * Notifies user application about S9 stream messages receiving
    *
    * @param    iHandle integer that identifies uniquely
    *           the HostCntl object, which notifies the user application
    *
    * @param    errType error message type:
    *           Possible values are:
    *           
    *               eUDN    Unrecognized device type S9F1
    *               eUSN    Unrecognized stream type S9F3
    *               eUFN    Unrecognized function type S9F5
    *               eIDN    Illegal data S9F7
    *               eTTN    Transaction timer timeout S9F9
    *               eDLN    Data too long S9F11
    *               eCTN    Conversation timeout S9F13
    *
    */
	virtual void notify(int iHandle, S9ErrType errType) = 0;

    /**
    * Structure used to notify application
    */
	struct prm
	{
		int iHandle;
        S9ErrType errType;
	};
};

#endif // #ifndef NoteS9Error_h_included
