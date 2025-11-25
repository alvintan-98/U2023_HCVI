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
// $Workfile: CDcRefDriverDiag.h $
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
//                CSCDcRefDriverDiag.
//
//
//_____________________________________________________________________________
//
// CDcRefDriverDiag

#ifndef CPmuForceMeasureCurrentDiag_h
#define CPmuForceMeasureCurrentDiag_h


#include "CDiagBaseClass.h"


//##ModelId=405B462F0257
class CSCPmuForceMeasureCurrentDiag : public CSCDiagBaseClass
{
   public:

      CSCPmuForceMeasureCurrentDiag(int slot, CTaskBase *ptrDCInterface);

   //##ModelId=405B4635033C
      ~CSCPmuForceMeasureCurrentDiag( void );


   //##ModelId=405B46350346
      void registerTest(void);

   //##ModelId=405B4635036E
      void loadResourceMap(void) {}
   //##ModelId=405B46350378
      void calibrate(csc::UINT32 slot) {}
   //##ModelId=405B4635035A
   int runTest(void);

   ;


   private:
   CSCPmuForceMeasureCurrentDiag ( );

   //##ModelId=405B4635022F
       CSCTHConfigMap *p_THConfig;
   //    CSCDP96Type *p_DP96Type;
       //##ModelId=405B4635024C
   CSCMessageDriverInterface * p_MsgIf ;

   //##ModelId=405B46350291
       csc::UINT32 p_slot;

      csc::UINT32 m_boardOffset;

   //##ModelId=405B463502D8
       csc::UINT32 p_currentSlot;
   //##ModelId=405B463502F6
       csc::UINT32 p_currentBoard;

      CTaskBase *m_DCInterface;

      CSC::Diag::DiagDisplayUtil*    m_diagDisplayUtil;
};

#endif   //CPmuForceMeasureCurrentDiag_h


