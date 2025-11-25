#pragma once
//*****************************************************************************
//
// $Workfile: CPmuBusLeakageTest.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2007
//
// Version:       1.0
//
// Date:          June 13, 2007
//
// Author:        Cheng-Wei Lee
//
// Description:   This header contains the declarations for the class 
//                CPmuBusLeakageTest.
//                                        
//             
//_____________________________________________________________________________
//
// CDcRefDriverDiag

#ifndef CPmuBusLeakageTest_h
#define CPmuBusLeakageTest_h


#include "dcTaskBase.h"
#include "CSCBasicTypes.h"

class CSCDPIN96CardImp;
class CSCTHConfigMap;
class CSCMessageDriverInterface;
 

class CSCPmuBusLeakageTest : public CTaskBase
{
   public:

      static const unsigned int CAL_RES_1M_TO_SH   = 0x1;

      CSCPmuBusLeakageTest( void );
      ~CSCPmuBusLeakageTest( void );

      void init(unsigned int slot);
      void registerTask();
      int  runTask();
      void cleanup(void);
      bool setCalResRelays(const bool state,
                                csc::UINT32 whichResistors);

      int  runTest(void);

   private:
   
       CSCTHConfigMap *            p_THConfig;
       CSCMessageDriverInterface * p_MsgIf ;
   
       csc::UINT32                 p_slot;
   
       csc::UINT32                 m_boardOffset;
   
       csc::UINT32                 p_currentSlot;
       csc::UINT32                 p_currentBoard;

       CSCDPIN96CardImp *          p_srv;

       std::stringstream           sout;
       csc::UINT32                 m_swRESstate; 
       
};

#endif   //CPmuBusLeakageTest_h


