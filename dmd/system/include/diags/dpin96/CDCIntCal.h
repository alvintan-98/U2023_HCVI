//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCIntCal.h $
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
// Description: This file describe DC calibration for 
//             
//
// 03/12/04 EG: Created
//

#ifndef __CSCDCINTCAL_H__
#define __CSCDCINTCAL_H__

#include "CPateRegDef.h"
#include "CDCCalCommon.h"
#include "CDCVrefCal.h"
#include "CDCAdcCal.h"
#include "CDCResCal.h"
#include "CDCDrvLevelCal.h"
#include "CDCCmpLevelCalParallel.h"
#include "CDCDrvLevelCalParallel.h"
#include <string>





//---------------------------------------------------------------------------
// class CSCDCIntCal
//---------------------------------------------------------------------------
//##ModelId=4064BCC0025C
class CSCDCIntCal : public SPETest
{
public:
   //##ModelId=4064BCC203B3
   CSCDCIntCal(SPEController * ctrl, TDpinCard* _dpin);
   //##ModelId=4064BCC203BD
   ~CSCDCIntCal();
   //##ModelId=4064BCC203BE
   int RunInternalDCCal();
private:
   //##ModelId=4064BCC20350
   TDpinCard        *dpin;
   //##ModelId=4064BCC2035A
   CSCDCDrvLevelCal         *DCDrvCal;
   //##ModelId=4064BCC20382
   CSCDCCmpLevelCalParallel *DCCmpCalParallel;
   //##ModelId=4064BCC20396
   CSCDCDrvLevelCalParallel *DCDrvCalParallel;
};


#endif //__CSCDCINTCAL_H__

