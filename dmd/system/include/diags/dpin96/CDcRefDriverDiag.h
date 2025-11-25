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

#ifndef CDcRefDriverDiag_h
#define CDcRefDriverDiag_h


#include "CDiagBaseClass.h"

//##ModelId=4072CEC00228
class CSCDcRefDriverDiag  : public CSCDiagBaseClass
{
   public:

   //##ModelId=405B4632021F
      CSCDcRefDriverDiag(std::string &slot, CTaskBase *ptrDCInterface = 0);

   //##ModelId=405B4632023D
      ~CSCDcRefDriverDiag( void );


   //##ModelId=405B46320251
      void registerTest(void);
   //##ModelId=405B4632025B
      int runTest(void);
   //##ModelId=405B4632026F
      void loadResourceMap(void) {}
   //##ModelId=405B46320283
      void calibrate(csc::UINT32 slot) {}


   //##ModelId=4072CEC3002D
        CSCDPIN96CardImp *p_srv;


   private:

   //##ModelId=4072CEC3004B
       CSCTHConfigMap *p_THConfig;
   //    CSCDP96Type *p_DP96Type;
       //##ModelId=4072CEC30069
   CSCMessageDriverInterface * p_MsgIf ;

   //##ModelId=4072CEC300A5
       csc::UINT32 p_slot;

       csc::UINT32 m_boardOffset;

   //##ModelId=4072CEC300EB
       csc::UINT32 p_currentSlot;

   //##ModelId=4072CEC30113
       csc::UINT32 p_currentBoard;

       CTaskBase *m_DCInterface;
};

#endif   //CDcRefDriverDiag_h


