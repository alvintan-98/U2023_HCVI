
//*****************************************************************************
//
// $Workfile: CDiagUtil.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2005
//
// Version:       1.0
//
// Date:          Apr 14, 2005
//
// Author:        B. White
//
// Description:   This header contains the declarations for the class 
//                CSCDiagUtil2.
//                                        
//             
//_____________________________________________________________________________
//


#ifndef  CSCDiagUtil2_h
#define  CSCDiagUtil2_h

#include "dcTaskBase.h"
#include "DiagCommonValues.h"

class CSCDPIN96CardImp;

class CSCDiagUtil2 {
   public:

      CSCDiagUtil2()  {};

      ~CSCDiagUtil2() {};


      ////////////////////////////////////////////////////////////////////////////////
      // 
      // CSCDiagUtil::checkCalValues( )
      //
      // Description: Check to see if a diagnostic program should use
      // calibrated or default cal constants, and corresponding tight or
      // loose test limits.
      //                      
      //
      // Arguments:
      //        padr -  pointer to Instrument services board object
      //          
      //
      ///
      //    OUTPUT:
      //
      //
      // Return Value:  void
      //
      // Comments: 
      //
      ////////////////////////////////////////////////////////////////////////////////
   CSC::Diag::teUseCalValues checkCalValues(CTaskBase *ptrDCInterface, CSCDPIN96CardImp* p_srv);



};



#endif   //  CSCDiagUtil2_h
