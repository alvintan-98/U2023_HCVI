//-----------------------------------------------------------------------------
//
//  Workfile:       EquipInfo.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           22/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           22/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "EquipInfo.h"

EquipInfo::EquipInfo()
{
    m_sProcessState = "N/A";
    m_sControlState = "N/A";
    m_bIsEnabled = false;
    m_arrPP.erase(m_arrPP.begin(), m_arrPP.end());
}

EquipInfo::~EquipInfo()
{

}
