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
// $Workfile: CPmuRelayLeakageTest.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2005
//
// Version:       1.0
//
// Date:          Sep 22, 2005
//
// Author:        B. White
//
// Description:   This header contains the declarations for the class 
//                CPmuRelayLeakageTest.
//                                        
//             
//_____________________________________________________________________________
//
// CDcRefDriverDiag

#ifndef CPmuRelayLeakageTest_h
#define CPmuRelayLeakageTest_h


#include "dcTaskBase.h"
#include "CSCBasicTypes.h"

class CSCDPIN96CardImp;
class CSCTHConfigMap;
class CSCMessageDriverInterface;
 

//class CSCPmuRelayLeakageTest : public CSCDiagBaseClass
class CSCPmuRelayLeakageTest : public CTaskBase
{
   public:

      static const unsigned int CAL_RES_1M_TO_SH   = 0x1;
      static const unsigned int CAL_RES_1M_TO_FH   = 0x2;
      static const unsigned int CAL_RES_249K_TO_SH = 0x4;
      static const unsigned int CAL_RES_249K_TO_FH = 0x8;
      // etc. for other resistors

      CSCPmuRelayLeakageTest( void );
      ~CSCPmuRelayLeakageTest( void );

      void init(unsigned int slot);
      void registerTask();
      int runTask();
      void cleanup(void);
      bool setCalResRelays(const bool state,
         csc::UINT32 whichResistors);

      int runTest(void);


   private:
   
       CSCTHConfigMap *p_THConfig;
       CSCMessageDriverInterface * p_MsgIf ;
   
       csc::UINT32 p_slot;
   
       csc::UINT32 m_boardOffset;
   
       csc::UINT32 p_currentSlot;
       csc::UINT32 p_currentBoard;

       CSCDPIN96CardImp    *p_srv;

       std::stringstream   sout;
       csc::UINT32 m_swRESstate; // remember which Cal Resistors are connected to CalBus
       
};

#endif   //CPmuRelayLeakageTest_h


