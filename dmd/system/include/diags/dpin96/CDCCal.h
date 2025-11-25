//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCCal.h $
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
// 01/05/04 EG: Created
//

#ifndef __CSCDCCAL_H__
#define __CSCDCCAL_H__

#include "CPateRegDef.h"
#include "CDCCalCommon.h"
#include "CDCVrefCal.h"
#include "CDCAdcCal.h"
#include "CDCResCal.h"
#include "CDCDrvLevelCal.h"
#include "CDCCmpLevelCalParallel.h"
#include "CDCDrvLevelCalParallel.h"
#include <string>
class CSCHP34401AMeter;





//---------------------------------------------------------------------------
// class CSCDCCal
//---------------------------------------------------------------------------
//##ModelId=4011B7EB0025
class CSCDCCal : public SPETest
{
public:
   //##ModelId=4011B7ED01D6
   CSCDCCal(SPEController * ctrl, TDpinCard* _dpin, CSCHP34401AMeter *_extDMM);
   //##ModelId=4011B7ED01EA
   ~CSCDCCal();
   //##ModelId=4011B7ED01EB
   int RunExternalDCCal();
   //##ModelId=4011B7ED01F4
   int RunInternalDCCal();
private:
   //##ModelId=4064B9460033
   TDpinCard        *dpin;
   //##ModelId=401854CF006F
   CSCHP34401AMeter *extDMM;

   //##ModelId=4011B7ED0122
   CSCDCVrefCal             *DCVrefCal;
   //##ModelId=4011B7ED0136
   CSCDCAdcCal              *DCAdcCal;
   //##ModelId=4011B7ED0155
   CSCDCResCal              *DCResCal;
   //##ModelId=4029245B0362
   CSCDCDrvLevelCal         *DCDrvCal;
   //##ModelId=4011B7ED0191
   CSCDCCmpLevelCalParallel *DCCmpCalParallel;
   //##ModelId=4029245B038B
   CSCDCDrvLevelCalParallel *DCDrvCalParallel;
};


#endif //__CSCDCCAL_H__
