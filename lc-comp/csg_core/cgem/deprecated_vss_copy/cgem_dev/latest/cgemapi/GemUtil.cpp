//-----------------------------------------------------------------------------
//
//  Workfile:       GemUtil.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           4/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for all GEM utility classes
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           4/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "GemUtil.h"
#include "strMisc.h"

GemUtil::GemUtil()
{

}

GemUtil::~GemUtil()
{

}

void GemUtil::setDrvMgr(EquipDrvMgr* pDrvMgr) 
throw (CGEMErr)
{
    if (pDrvMgr == NULL)
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set EquipDrvMgr, NULL pointer");
        throw CGEMErr(sErrDesc);
    }
    else
    {
        m_pDrvMgr = pDrvMgr;
    }
}
