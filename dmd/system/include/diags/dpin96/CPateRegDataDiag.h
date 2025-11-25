#pragma once
//*****************************************************************************
//
// Revision Information
//
// $Revision: 2 $
// $Date: 2/28/03 8:15a $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CSCPateRegDataDiag $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:       1.0
//
// Date:          Feb, 19, 2003
//
// Author:        KLadwig
//
// Description:   This header contains the declarations for the class 
//                CSCPateRegDataDiag.
//                                        
//             
//_____________________________________________________________________________
//


#ifndef CSCPateRegDataDiag_h
#define CSCPateRegDataDiag_h

#include "CDiagBaseClass.h"

//##ModelId=405B462F0211
class CSCPateRegDataDiag : public CSCDiagBaseClass
{
   public:
   
   //##ModelId=405B46350151
      CSCPateRegDataDiag(int slot, CTaskBase *ptrDCInterface);
   
   //##ModelId=405B4635016F
      ~CSCPateRegDataDiag( void );
   
   //##ModelId=405B46350183
      void registerTest(void);
   //##ModelId=405B4635018D
      int runTest(void);
   //##ModelId=405B463501A1
      void loadResourceMap(void) {}
   //##ModelId=405B463501B5
      void calibrate(csc::UINT32 slot) {}
   //##ModelId=405B4635001B
      CSCDPIN96CardImp *p_srv;
   //##ModelId=405B4635003A
      CSCDPIN96VPM     *p_vpm;
   
   
   private:
   
   //##ModelId=405B46350058
       CSCTHConfigMap *p_THConfig;
   //    CSCDP96Type *p_DP96Type;
       //##ModelId=405B46350076
   CSCMessageDriverInterface * p_MsgIf ;
   
   //##ModelId=405B463500BC
       csc::UINT32 p_slot;
   
   //##ModelId=405B46350102
       csc::UINT32 p_currentSlot;
   //##ModelId=405B4635012A
       csc::UINT32 p_currentBoard;

      CTaskBase *m_DCInterface;

};

#endif   //CSCPateRegDataDiag


