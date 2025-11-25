#pragma once
//*****************************************************************************
//
// Revision Information
//
// $Revision:1 $
// $Date: 05/19/06 8:15a $
// $Author: Kanyi $
//
//*****************************************************************************
//
// $Workfile: CDCDriverLeakageTest.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2006
//
// Version:       1.0
//
// Date:          May, 19, 2006
//
// Author:        Kanyi
//
// Description:   This header contains the declarations for the class
//                CSCDCDriverLeakageTest.
//
//
//_____________________________________________________________________________
//
// CDCDriverLeakageTest

//##ModelId=4096C41603C2
#ifndef CDCDriverLeakageTest_h
#define CDCDriverLeakageTest_h

#include "CDiagBaseClass.h"


class CSCDCDriverLeakageTest  : public CSCDiagBaseClass
{
   public:

      CSCDCDriverLeakageTest(unsigned int slot, CTaskBase *DCInterface);

   //##ModelId=4096C4190159
      ~CSCDCDriverLeakageTest( void );

   //##ModelId=4096C4190163
      void registerTest(void);
      int runTest(void) { return(-1); };
      int runTest2(double limit = 80.0E-09, const bool runDifferential = false);

   //##ModelId=4096C419018B
      void loadResourceMap(void) {}

   //##ModelId=4096C419019F
      void calibrate(csc::UINT32 slot) {}



   //##ModelId=4096C41803B1
        CSCDPIN96CardImp *p_srv;


   private:


   //##ModelId=4096C4190005
       CSCTHConfigMap *p_THConfig;
   //    CSCDP96Type *p_DP96Type;

   //##ModelId=4096C4190037
   CSCMessageDriverInterface * p_MsgIf ;

   //##ModelId=4096C4190088
       csc::UINT32 p_slot;

      csc::UINT32 m_boardOffset;

   //##ModelId=4096C41900D8
       csc::UINT32 p_currentSlot;

   //##ModelId=4096C419010A
       csc::UINT32 p_currentBoard;

       CTaskBase  *m_DCInterface;

       CSC::Diag::DiagDisplayUtil*    m_diagDisplayUtil;

};

#endif   //CDCDriverLeakageTest_h


