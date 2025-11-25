#ifndef NoteUpdateUIWX_h_included
#define NoteUpdateUIWX_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteUpdateUIWX.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           2/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    NoteUpdateUIWX class notifies wxWidgets application
//					that it should update its UI
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           2/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "NoteUpdateUI.h"


/**
* Notifies wxWidgets application that it should update its UI
*/
class NoteUpdateUIWX : public NoteUpdateUI  
{
public:

    /**
    * Constructor
    */
	NoteUpdateUIWX();
    
    /**
    * Destructor
    */
	virtual ~NoteUpdateUIWX();

    /**
    * See NoteUpdateUI::notify for more information
    */
    virtual void notify(int iHandle);
};

#endif // #ifndef NoteUpdateUIWX_h_included
