#pragma once
//*****************************************************************************
//
// Revision Information
//
//*****************************************************************************
//
// $Workfile: CPEdieTest.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2005
//
// Version:       1.0
//
// Date:          Oct 14, 2005
//
// Author:        B. White
//
// Description:   This header contains the declarations for the class 
//                CPEdieTest.
//                                        
//             
//_____________________________________________________________________________
//
// CDcRefDriverDiag

#ifndef CPEdieTest_h
#define CPEdieTest_h


#include "dcTaskBase.h"

#include "CSCBasicTypes.h"

class CSCDPIN96CardImp;
class CSCTHConfigMap;
class CSCMessageDriverInterface;
 

class CSCPEdieTest : public CTaskBase
{
   public:

      CSCPEdieTest( void );
      ~CSCPEdieTest( void );

      void init(unsigned int slot);
      void registerTask();
      int runTask();
      void cleanup(void);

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
       
};

#endif   //CPEdieTest_h


