#ifndef NoteTerminalMsg_h_included
#define NoteTerminalMsg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteTerminalMsg.h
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
//  Description:    Base class for terminal text message S10F1 receiving 
//                  notification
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
* Base class for Terminal message S10F1 receiving notification
*/
class NoteTerminalMsg  
{
public:

    /**
    * Notifies user application that S10F1 message is received
    *
    * @param    iHandle integer that identifies uniquely
    *           the HostCntl object, which notifies the user application
    *
    * @param    pszMessage zero terminated string represents
    *           the terminal text message string
    */
	virtual void notify(int iHandle, const char* pszMessage) = 0;

    /**
    * Structure used to notify application
    */
	struct prm
	{
		int iHandle;
		char* pszMessage;
	};
};

#endif // #ifndef NoteTerminalMsg_h_included
