#ifndef NoteS9ErrorWX_h_included
#define NoteS9ErrorWX_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteS9ErrorWX.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           5/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    NoteS9ErrorWX class notifies wxWidgets application
//					about S9 error messages receiving
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           5/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "NoteS9Error.h"
#include "SECSHelper2.h"

/**
* Notifies wxWidgets application about S9 error messages receiving
*/
class NoteS9ErrorWX : public NoteS9Error  
{
public:
    
    /**
    * Constructor
    */
	NoteS9ErrorWX();
    
    /**
    * Destructor
    */
	virtual ~NoteS9ErrorWX();

    /**
    * See NoteS9Error::notify for more information
    */
    virtual void notify(int iHandle, S9ErrType errType);

};

#endif // #ifndef NoteS9ErrorWX_h_included
