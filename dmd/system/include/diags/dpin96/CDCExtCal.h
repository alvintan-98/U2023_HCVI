#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCExtCal.h $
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
// Description: This file describe DC calibration for DPIN128 board
//             
//
// 03/12/04 EG: Created
//

#ifndef __CSCDCEXTCAL_H__
#define __CSCDCEXTCAL_H__

#include <sstream>
#include "system/include/diags/dpin96/CSPEUtil.h"
#include "CDCVrefCal.h"
#include "CDCAdcCal.h"
#include "CDCResCal.h"
#include "CDCDrvLevelCal.h"
#include "CDCDrvLevelCalParallel.h"
#include "dcInterfaceDef.h"
#include "sstream"
#include "stdarg.h"
#include "CSCInstrumentTypes.h"
#include "cstring"
#include "genericDlog.h"
#include "cstring"
#include "cstdio"
#include "cstdlib"

class CSCHP34401AMeter;
class CTaskBase;
class CSCDCCalUtil;




//---------------------------------------------------------------------------
// class CSCDCExtCal
//---------------------------------------------------------------------------
class CSCDCExtCal
{
public:
   //##ModelId=4064BCC2031D
   // obsolete
   CSCDCExtCal(SPEController * ctrl, TDpinCard* _dpin);
   //##ModelId=40C9108201FA
   // obsolete
   CSCDCExtCal(SPEController * ctrl, TDpinCard* _dpin, CSCHP34401AMeter* _extDMM);

   // xtor for use with SPE controller rev 2
   CSCDCExtCal(TDpinCard *_dpin, CTaskBase *taskWrapper, unsigned int slot);

   //##ModelId=4064BCC20332
   ~CSCDCExtCal();

   teTaskResult RunExternalDCCal();
   teTaskResult RunExternalDCVerify();

private:
   //##ModelId=40C910830039
   // Obsolete ::Create for use with Emil's SPEController.
    void Create(SPEController * ctrl, TDpinCard* _dpin, CSCHP34401AMeter* _extDMM);
    // New (primary) ::Create member func for use with SPE controller rev 2.
    void Create(TDpinCard* _dpin, CSCHP34401AMeter* _extDMM);

   //##ModelId=4064BCC2029C
   TDpinCard        *dpin;
   //##ModelId=4064BCC202BA
   CSCHP34401AMeter *extDMM;

   //##ModelId=40C91082009C
   bool              f_delete_extDMM;
   //##ModelId=40EB454600BB
   bool              f_dmdInitOK;

   //##ModelId=4064BCC202CE
   CSCDCVrefCal             *DCVrefCal;
   //##ModelId=4064BCC202EC
   CSCDCAdcCal              *DCAdcCal;
   //##ModelId=4064BCC20300
   CSCDCResCal              *DCResCal;

   CTaskBase         *m_DCInterface;
   CSCDCCalUtil      *m_calUtil;
   unsigned int       m_slot;
   std::stringstream  sout;

};


#endif //__CSCDCEXTCAL_H__
