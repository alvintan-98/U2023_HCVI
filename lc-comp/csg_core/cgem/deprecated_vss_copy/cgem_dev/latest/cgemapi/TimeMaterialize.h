#ifndef TimeMaterialize_h_included
#define TimeMaterialize_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       TimeMaterialize.h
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
//  Description:    GemDateTime SV materialization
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

#include "VarMaterialize.h"

class TimeMaterialize : public VarMaterialize  
{
public:
	TimeMaterialize();
	virtual ~TimeMaterialize();

    virtual void perform(EquipCfg* pEquipCfg) throw (CGEMErr);

};

#endif // #ifndef TimeMaterialize_h_included
