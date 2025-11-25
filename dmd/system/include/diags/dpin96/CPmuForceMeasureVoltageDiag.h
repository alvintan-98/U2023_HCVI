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
// $Workfile: CPmuForceMeasureVoltageDiag.h $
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

#ifndef CPmuForceMeasureVoltageDiag_h
#define CPmuForceMeasureVoltageDiag_h


#include "CDiagBaseClass.h"

 

//##ModelId=405B462F02A7
class CSCPmuForceMeasureVoltageDiag : public CSCDiagBaseClass
{
   public:

      CSCPmuForceMeasureVoltageDiag(unsigned int slot, CTaskBase *ptrDCInterface);
   
   //##ModelId=405B463600F8
      ~CSCPmuForceMeasureVoltageDiag( void );


   //##ModelId=405B46360102
      void registerTest(void);


   //##ModelId=405B46360116
      void loadResourceMap(void) {}
   //##ModelId=405B46360121
      void calibrate(csc::UINT32 slot) {}
   //##ModelId=405B4636010C
   int runTest(void);

   ;


   private:
   
   //##ModelId=405B46360013
       CSCTHConfigMap *p_THConfig;
   //    CSCDP96Type *p_DP96Type;
       //##ModelId=405B46360027
   CSCMessageDriverInterface * p_MsgIf ;
   
   //##ModelId=405B46360063
       csc::UINT32 p_slot;
   
      csc::UINT32 m_boardOffset;
   
   //##ModelId=405B4636009F
       csc::UINT32 p_currentSlot;
   //##ModelId=405B463600BD
       csc::UINT32 p_currentBoard;

       CTaskBase  *m_DCInterface;

      CSC::Diag::DiagDisplayUtil*    m_diagDisplayUtil;
};

#endif   //CPmuForceMeasureVoltageDiag_h


