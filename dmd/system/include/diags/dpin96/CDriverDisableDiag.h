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
// $Workfile: CDriverDisableDiag.h $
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
// CDriverDisableDiag

//##ModelId=4096C41603C2
#ifndef CDriverDisableDiag_h
#define CDriverDisableDiag_h



#include "CDiagBaseClass.h"

class CSCDriverDisableDiag  : public CSCDiagBaseClass
{
   public:

      CSCDriverDisableDiag(unsigned int slot, CTaskBase *DCInterface);

   //##ModelId=4096C4190159
      ~CSCDriverDisableDiag( void );


   //##ModelId=4096C4190163
      void registerTest(void);
   //##ModelId=4096C4190177
      int runTest(void);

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

#endif   //CDriverDisableDiag_h


