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
// $Workfile: CBaseRegistersDataDiag $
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
//                CBaseRegistersDataDiag.
//                                        
//             
//_____________________________________________________________________________
//
// CBaseRegistersDAtaDiags

#ifndef CBaseRegistersDataDiag_h
#define CBaseRegistersDataDiag_h

#include "CDiagBaseClass.h"



//##ModelId=405B462E00BB
class CSCBaseRegistersDataDiag  : public CSCDiagBaseClass
{
   public:
   
      CSCBaseRegistersDataDiag(int slot, CTaskBase *ptrDCInterface);
   
   //##ModelId=405B46310001
      ~CSCBaseRegistersDataDiag( void );
   
   //##ModelId=405B4631000B
      void registerTest(void);
   //##ModelId=405B4631001F
      int runTest(void);
   //##ModelId=405B46310033
      void loadResourceMap(void) {}
   //##ModelId=405B4631003D
      void calibrate(csc::UINT32 slot) {}
      
   //##ModelId=405B463002B4
      CSCDPIN96CardImp *p_srv;
   
   
   private:
   
   //##ModelId=405B463002D2
       CSCTHConfigMap *p_THConfig;
   //    CSCDP96Type *p_DP96Type;
       //##ModelId=405B463002F0
   CSCMessageDriverInterface * p_MsgIf ;

   //##ModelId=405B46300336
       csc::UINT32 p_slot;
   //##ModelId=405B4630037C
       csc::UINT32 p_currentSlot;
   //##ModelId=405B4630039A
       csc::UINT32 p_currentBoard;

      CTaskBase *m_DCInterface;

};

#endif   //CBaseRegistersDataDiag


