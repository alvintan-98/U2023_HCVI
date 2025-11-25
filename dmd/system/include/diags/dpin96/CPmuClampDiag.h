#pragma once
//*****************************************************************************
//
// Revision Information
//
// $Revision:1 $
// $Date: 3/1/04 8:15a $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CPmuCPmuClampDiag.h $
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
//                CPmuForceMeasureVoltageDiag.
//
//
//_____________________________________________________________________________
//
// CDcRefDriverDiag

#ifndef CPmuClampDiag_h
#define CPmuClampDiag_h


#include "CDiagBaseClass.h"



 const csc::UINT16 CLAMPHI = 9;
 const csc::UINT16 CLAMPLO = 10;



//##ModelId=40BE658600E3
class CSCPmuClampDiag : public CSCDiagBaseClass
{
   public:


      CSCPmuClampDiag(unsigned int slot, CTaskBase *DCInterface);

   //##ModelId=40BE6588024F
      ~CSCPmuClampDiag( void );

   //##ModelId=40BE65880259
      void registerTest(void);

   //##ModelId=40BE6588025B
      int runTest(void);

   //##ModelId=40BE65880264
      void loadResourceMap(void) {}

   //##ModelId=40BE6588026E
      void calibrate(csc::UINT32 slot) {}


   private:


   //##ModelId=40BE658801B9
       CSCTHConfigMap *p_THConfig;
   //    CSCDP96Type *p_DP96Type;

       //##ModelId=40BE658801C4
   CSCMessageDriverInterface * p_MsgIf;

   //##ModelId=40BE658801EC
       csc::UINT32 p_slot;

      csc::UINT32 m_boardOffset;

   //##ModelId=40BE65880214
       csc::UINT32 p_currentSlot;

   //##ModelId=40BE65880228
       csc::UINT32 p_currentBoard;

       CTaskBase *m_DCInterface;

       CSC::Diag::DiagDisplayUtil*    m_diagDisplayUtil;

};

#endif   //CPmuClampDiag_h


