#ifndef NoteTerminalMsgWX_h_included
#define NoteTerminalMsgWX_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteTerminalMsgWX.h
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
//  Description:    NoteTerminalMsgWX class notifies wxWidgets application
//					about terminal text message S10F1 receive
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

#include "NoteTerminalMsg.h"

/**
* Notifies wxWidgets application about terminal text message S10F1 receive
*/
class NoteTerminalMsgWX : public NoteTerminalMsg  
{
public:

    /**
    * Constructor
    */
	NoteTerminalMsgWX();

    /**
    * Destructor
    */
	virtual ~NoteTerminalMsgWX();

    /**
    * See NoteTerminalMsg::notify for more information
    */
    virtual void notify(int iHandle, const char* pszMessage);

};

#endif // #ifndef NoteTerminalMsgWX_h_included
