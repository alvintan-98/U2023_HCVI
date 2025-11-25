#pragma once
//*****************************************************************************
//
// Revision Information
//
// $Revision:1 $
// $Date: 1/1/04 8:15a $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CAdcMeasureDiag.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2004
//
// Version:       1.0
//
// Date:          Mar, 1, 2004
//
// Author:        KLadwig
//
// Description:   This header contains the declarations for the class
//                CAdcMeasureDiag.
//
//
//_____________________________________________________________________________
//
// CAdcMeasureDiag

#ifndef CAdcMeasureDiag_h
#define CAdcMeasureDiag_h


#include "CDiagBaseClass.h"


//##ModelId=405B462E004E
class CSCAdcMeasureDiag  : public CSCDiagBaseClass
{
   public:

      CSCAdcMeasureDiag(int slot, CTaskBase *ptrDCInterface);

   //##ModelId=405B46300230
      ~CSCAdcMeasureDiag( void );

   //##ModelId=405B4630023A
      void registerTest(void);
   //##ModelId=405B4630024E
      int runTest(void);
      int runAbridgedTest(void);
   //##ModelId=405B46300262
      void loadResourceMap(void) {}
   //##ModelId=405B4630026C
      void calibrate(csc::UINT32 slot) {}


   //##ModelId=405B46300105
      CSCDPIN96CardImp *p_srv;

   private:

   // The private member functions are used for tests specific to a given
   // board revision.  They are not to be invoked from SMC directly.
   int runTest_rev2(void);
   int runTest_rev3(void);
   int runAbridgedTest_rev2(void);
#if 0
   int runAbridgedTest_rev3(void);
#endif
   //##ModelId=405B46300123
      CSCTHConfigMap *p_THConfig;
      //    CSCDP96Type *p_DP96Type;
      //##ModelId=405B46300141
   CSCMessageDriverInterface * p_MsgIf ;

   //##ModelId=405B46300186
      csc::UINT32 p_slot;

      csc::UINT32 m_boardOffset;

   //##ModelId=405B463001C3
      csc::UINT32 p_currentSlot;
   //##ModelId=405B463001EB
      csc::UINT32 p_currentBoard;

      CTaskBase *m_DCInterface;

};
#endif   //CAdcMeasureDiag_h


