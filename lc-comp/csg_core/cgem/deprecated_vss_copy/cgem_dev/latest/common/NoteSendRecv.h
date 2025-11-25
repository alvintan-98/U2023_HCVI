#ifndef NoteSendRecv_h_included
#define NoteSendRecv_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteSendRecv.h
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
//  Description:    Base class for SML messages send and receive notification
//					classes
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

/**
* Base class for SML messages send and receive notification classes
*/
class NoteSendRecv  
{
public:
    
    /**
    * Notifies user application about SML messages send and receive
    *
    * @param    iHandle integer that identifies uniquely
    *           the HostCntl object, which notifies the user application
    *
    * @param    bIsSend true SML message is sent, false if SML message 
    *           is received
    *
    * @param    pszSMLMessage zero terminated string represents
    *           the SML message
    */
    virtual void notify(int iHandle, bool bIsSend, 
        const char* pszSMLMessage) = 0;

    /**
    * Structure used to notify application
    */
	struct prm
	{
		int iHandle;
		bool bIsSend;
		char* pszSMLMessage;
	};
};

#endif // #ifndef NoteSendRecv_h_included
