#ifndef ControlStateChange_h_included
#define ControlStateChange_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       ControlStateChange.h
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
//  Description:    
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

/**
* Base class for user applications notification classes
* used for control state change notification.
*/
class ControlStateChange
{
public:   
    /**
    * Notifies user application about control state change.
    *
    * @param    PrevState previous control state.
    *
    * @param    CurState current control state.
    *
    * @return   true if equipment can switch from PrevState
    *           to CurState, false otherwise.
    */
    virtual bool notify(eCGControlState PrevState, 
        eCGControlState CurState) = 0;
};

#endif // #ifndef ControlStateChange_h_included
