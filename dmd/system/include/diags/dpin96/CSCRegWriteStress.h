#pragma once
//*****************************************************************************
//
// Revision Information
//
// $Revision: 1 $
// $Date: 1/12/2012 $
// $Author: Cheng-Wei Lee $
//
//*****************************************************************************
//
// $Workfile: CSCRegWriteStress.h $
//
//_____________________________________________________________________________
//
// Copyright(c) LTX-Credence Systems Inc. , 2012
//
// Version:       1.0
//
// Date:          Jan, 12, 2012
//
// Author:        Cheng-Wei Lee
//
// Description:   
//                                        
//             
//_____________________________________________________________________________
//
#ifndef CSCRegWriteAccess_h
#define CSCRegWriteAccess_h

#include "CDiagBaseClass.h"



class CSCRegWriteStress  : public CSCDiagBaseClass
{
   public:
   
      CSCRegWriteStress(int slot, CTaskBase *ptrDCInterface);
   
      ~CSCRegWriteStress( void );
   
      void registerTest(void);
      int runTest(void);
      void loadResourceMap(void) {}
      void calibrate(csc::UINT32 slot) {}
      CSCDPIN96CardImp *p_srv;
   
   private:
   	   CSCMessageDriverInterface * p_MsgIf ;
       csc::UINT32 p_slot;
};

#endif


