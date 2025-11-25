//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDmdSlaveController.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//                                   
// Description: 
//             
//
// 02/28/05 EG: Created
//

#ifndef __CDMD_SLAVE_CONTROLLER_H__
#define __CDMD_SLAVE_CONTROLLER_H__

#include "DPIN96CalDefs.h"
#include "CParams.h"
#include "CSPEController.h"


typedef int ESTATUS;
typedef ESTATUS (*TOp)(const CSCTHConfigMap::SlotConfigMap& entry);


class CSCDmdSPEController;  // forward declaration

/*-----------------------------------------------------------------------*/
// The following lines define a (SPE) controller
// which 'construct/run/destruct' tests 
// on all recognized (online or offline) DPIN96 boards
/*-----------------------------------------------------------------------*/
class CSCDmdSlaveController : public SPEController
{
public:
    CSCDmdSlaveController(CSCDmdSPEController *parent, CParams * params, 
                          std::ostream& os = std::cout); 
    virtual ~CSCDmdSlaveController();
    virtual ESTATUS pre_op (const CSCTHConfigMap::SlotConfigMap& confiMap)=0;
    virtual ESTATUS op     (const CSCTHConfigMap::SlotConfigMap& confiMap)=0;
    virtual ESTATUS post_op(const CSCTHConfigMap::SlotConfigMap& confiMap)=0;
};

#endif // __CDMD_SLAVE_CONTROLLER_H__
