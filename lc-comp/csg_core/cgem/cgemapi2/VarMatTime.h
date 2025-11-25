#ifndef VarMatTime_h_included
#define VarMatTime_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       VarMatTime.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    "GemDateTime" SV materialization.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//  Date:           Oct 23, 2012
//  Author:         Andranik Araratyan
//  Comment:        ST "standard" support, "GemTime" SV materialization.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemapi2.h"

namespace cgem
{

// For "GemDateTime" ("Clock") SV
class VarMatTime : public VarMaterialize
{
public:
    virtual void perform(CfgEquip* pCfgEquip);
};

// For "GemTime" ("Time") SV
class VarMatSTTime : public VarMaterialize
{
public:
    virtual void perform(CfgEquip* pCfgEquip);
};

};

#endif // #ifndef VarMatTime_h_included
