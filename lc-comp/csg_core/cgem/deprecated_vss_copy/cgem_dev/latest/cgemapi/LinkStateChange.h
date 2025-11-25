#ifndef LinkStateChange_h_included
#define LinkStateChange_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       LinkStateChange.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           3/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for user applications notification classes
//                  used for link state change notification.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           3/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemStatesDef.h"

/**
* Base class for user applications notification classes
* used for link state change notification.
*/
class LinkStateChange
{
public:   
    /**
    * Notifies user application about link state change.
    *
    * @param    PrevState previous link state.
    *
    * @param    CurState current link state.
    */
    virtual void notify(eCGLinkState PrevState, 
        eCGLinkState CurState) = 0;
};

#endif //#ifndef LinkStateChange_h_included

