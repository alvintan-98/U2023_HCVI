#ifndef SECSSecHandlers_h_included
#define SECSSecHandlers_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SECSSecHandlers.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           7/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Secondary SECS message handler functions declaration.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           7/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipDrvMgr.h"
#include "secsapi.h"

void ProcessS1F14(EquipDrvMgr& mgr, ASMsg& recvMsg) throw (CGEMMsgErr, 
    SECSError::SECS_error);

void ProcessS5F2(EquipDrvMgr& mgr, ASMsg& recvMsg) throw (CGEMMsgErr, 
    SECSError::SECS_error);

void ProcessS6F2(EquipDrvMgr& mgr, ASMsg& recvMsg) throw (CGEMMsgErr, 
    SECSError::SECS_error);


#endif // #ifndef SECSSecHandlers_h_included
