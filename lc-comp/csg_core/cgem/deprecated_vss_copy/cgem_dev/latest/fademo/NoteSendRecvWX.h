#ifndef NoteSendRecvWX_h_included
#define NoteSendRecvWX_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteSendRecvWX.h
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
//					about SML message send and receive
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

#include "NoteSendRecv.h"

/**
* Notifies wxWidgets application about SML message send and receive
*/
class NoteSendRecvWX : public NoteSendRecv  
{
public:
    
    /**
    * Constructor
    */
	NoteSendRecvWX();

    /**
    * Destructor
    */
	virtual ~NoteSendRecvWX();

    /**
    * See NoteSendRecv::notify for more information
    */
	virtual void notify(int iHandle, bool bIsSend, 
        const char* pszSMLMessage);
};

#endif // #ifndef NoteSendRecvWX_h_included
