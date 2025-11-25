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
// CHiSpeedCmpSwitchDiag

//##ModelId=40A8FA1100C8
#ifndef CHiSpeedCmpSwitchDiag_h
#define CHiSpeedCmpSwitchDiag_h

#include "CDiagBaseClass.h"

class CSCHiSpeedCmpSwitchDiag  : public CSCDiagBaseClass
{
   public:


      CSCHiSpeedCmpSwitchDiag(unsigned int slot, CTaskBase *DCInterface);
      
      
   //##ModelId=40A8FA1303D7
      ~CSCHiSpeedCmpSwitchDiag( void );
      
      
   //##ModelId=40C9C6950088
      static void mySignalHandler(int signum);

   //##ModelId=40A8FA140003
      void registerTest(void);
   //##ModelId=40A8FA140017
      int runTest();
   //##ModelId=40A8FA140021
      void loadResourceMap(void) {}
   //##ModelId=40A8FA140035
      void calibrate(csc::UINT32 slot) {}
   
      
   //##ModelId=40A8FA13028D
      CSCDPIN96CardImp *p_srv;
      
   
   private:
   
   //##ModelId=40A8FA1302AB
      CSCTHConfigMap *p_THConfig;
   //##ModelId=40A8FA1302C9
      CSCMessageDriverInterface * p_MsgIf ;

   //##ModelId=40A8FA13030F
      csc::UINT32 p_slot;
   //##ModelId=40A8FA13035F
      csc::UINT32 p_currentSlot;
   //##ModelId=40A8FA130387
      csc::UINT32 p_currentBoard;
   
      csc::UINT32 m_boardOffset;

      CTaskBase  *m_DCInterface;

      CSC::Diag::DiagDisplayUtil*    m_diagDisplayUtil;

};

#endif   //CHiSpeedCmpSwitchDiag_h


