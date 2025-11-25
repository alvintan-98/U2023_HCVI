#ifndef GemUtil_h_included
#define GemUtil_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       GemUtil.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
	#pragma warning (disable : 4290)
#endif

#include "CGEMErr.h"

class EquipDrvMgr;

class GemUtil  
{
public:

    /**
    * Constructor.
    */
	GemUtil();

    /**
    * Destructor.
    */
    virtual ~GemUtil();
    
    /**
    * Sets the pointer to EquipDrvMgr class.
    *
    * @param    pDrvMgr pointer to EquipDrvMgr class.
    *
    * @throws   CGEMErr exception.
    */
    void setDrvMgr(EquipDrvMgr* pDrvMgr) throw (CGEMErr);
    
protected:
    EquipDrvMgr* m_pDrvMgr;
};

#endif // #ifndef GemUtil_h_included
