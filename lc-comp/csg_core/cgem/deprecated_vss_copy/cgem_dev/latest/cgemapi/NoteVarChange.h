#ifndef NoteVarChange_h_included
#define NoteVarChange_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteVarChange.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           29/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for GEM variable value change notifications.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           29/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TypeDef.h"

/**
* Base class for GEM variable value change notifications.
*/
class NoteVarChange  
{
public:

    /**
    * Notifies appliaction about GEM variable value change.
    *
    * @param    uiVarID GEM variable ID.
    */   
    virtual void notify(VID uiVarID) = 0;
};

#endif // #ifndef NoteVarChange_h_included
