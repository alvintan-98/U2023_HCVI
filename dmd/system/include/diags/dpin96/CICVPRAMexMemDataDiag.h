#pragma once
//*****************************************************************************
//
// Revision Information
//
// $Revision: 
// $Date: 
// $Author: 
//
//*****************************************************************************
//
// $Workfile: CICVPRAMexMemDataDiag.cpp.h 
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2006
//
// Version:       1.0
//
// Date:          
//
// Author:        
//
// Description:   This header contains the declarations for the class 
//                CSCICVPRAMexMemDataDiag.
//                                        
//             
//_____________________________________________________________________________
//


#ifndef CSCICVPRAMexMemDataDiag_h
#define CSCICVPRAMexMemDataDiag_h

#include "CDiagBaseClass.h"


//##ModelId=
class CSCICVPRAMexMemDataDiag : public CSCDiagBaseClass
{
   public:
   

   //##ModelId=
      CSCICVPRAMexMemDataDiag(int slot, CTaskBase *ptrDCInterface);
   
   //##ModelId=
      ~CSCICVPRAMexMemDataDiag( void );
   
   //##ModelId=
      void registerTest(void);
   //##ModelId=
      int runTest(void);

      void loadResourceMap(void) {}
   
      void calibrate(csc::UINT32 slot) {}

   //##ModelId=
      CSCDPIN96CardImp *p_srv;
   
   private:      
     void write_ic_data( csc::UINT32 addr, csc::UINT32 size,  bool reverse);
     csc::UINT32 read_ic_data( csc::UINT32 addr, csc::UINT32 size, const char * regName, bool reverse);      
   

   
   //##ModelId=
       CSCTHConfigMap *p_THConfig;
   //    CSCDP96Type *p_DP96Type;
       //##ModelId=405B46350076
   CSCMessageDriverInterface * p_MsgIf ;
   
   //##ModelId=
       csc::UINT32 p_slot;
   
      CTaskBase *m_DCInterface;

};

#endif   //CSCICVPRAMexMemDataDiag_h


