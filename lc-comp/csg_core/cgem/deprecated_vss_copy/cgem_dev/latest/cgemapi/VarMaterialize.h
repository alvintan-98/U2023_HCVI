#ifndef VarMaterialize_h_included
#define VarMaterialize_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       VarMaterialize.h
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
//  Description:    Base class for GEM variable value materialization.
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

#include "EquipCfg.h"
#include "CGEMErr.h"

/**
* Base class for GEM variable value materialization.
*/
class VarMaterialize  
{
public:

    /**
    * Materializes the GEM variable value.
    *
    * @param    equipCfg reference to EquipCfg object
    */   
    virtual void perform(EquipCfg* pEquipCfg) throw (CGEMErr) = 0 ;
};

#endif // #ifndef VarMaterialize_h_included
