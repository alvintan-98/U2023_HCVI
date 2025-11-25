//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDMMChecker.h $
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

//##ModelId=41FA8A220250
#ifndef __CSCDMMCHECKER_H__
#define __CSCDMMCHECKER_H__

#include "CDCVrefCal.h"
#include "dcTaskBase.h"
#include "DiagCommonValues.h"





//---------------------------------------------------------------------------
// class CSCDMMChecker
//---------------------------------------------------------------------------
class CSCDMMChecker
{
public:
   CSCDMMChecker(CSCDPIN96CardImp* _dpin, CTaskBase *DCInterface);
   //##ModelId=41FA8A2902CC
   ~CSCDMMChecker();

   void resetDMM();

   void OpenCalBusFromBP();
   
   //##ModelId=41FA8A2902D3
   CSC::Diag::teDiagResult CheckCalBus();

   //##ModelId=41FA8A2902D4
   int checkOneResistor();

   //##ModelId=41FA8A2902D5
   int checkOneVoltage(const TVerify verify);

private:
   //##ModelId=41FA8A2902DE
   void Create(CSCDPIN96CardImp* _dpin, CSCHP34401AMeter* _extDMM);
   //##ModelId=41FA8A290297
   CSCDPIN96CardImp        *dpin;
   //##ModelId=41FA8A2902A1
   CSCHP34401AMeter *extDMM;

   //##ModelId=41FA8A2902B4
   bool              f_delete_extDMM;
   //##ModelId=41FA8A2902B5
   bool              f_dmdInitOK;

   CTaskBase         *m_DCInterface;
   std::stringstream sout;

};


#endif //__CSCDMMCHECKER_H__

