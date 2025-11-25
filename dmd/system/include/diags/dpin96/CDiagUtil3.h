
//*****************************************************************************
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2005
//
// Version:       1.0
//
// Date:          July 25, 2005
//
// Author:        B. White
//
// Description:   This header contains the declarations for the class 
//                CSCDiagUtil3, used in association with diagnostics
//                in the SPE controller rev 2.
//                                        
//             
//_____________________________________________________________________________
//


#ifndef  CSCDiagUtil3_h
#define  CSCDiagUtil3_h

#include "dcTaskBase.h"
#include "DiagCommonValues.h"

class CSCDPIN96CardImp;

class CSCDiagUtil3 {
   public:

      CSCDiagUtil3()  {};

      ~CSCDiagUtil3() {};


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
      CSC::Diag::teUseCalValues checkCalValues(CSCDPIN96CardImp* p_srv, CTaskBase *task);

      ////////////////////////////////////////////////////////////////////////////////
      // 
      // CSCDiagUtil3::allotBPM( )
      //
      // This function is to setup appropiate BPM (back plan mezzane)
      // fail group, and global fail mask.
      // BPM communication is through DIBU board with I2C protocode.
      // This function should be called when the smc starts up 
      //                      
      //
      // Arguments:
      // N/A
      //          
      //
      //
      // OUTPUT:
      //
      //
      // Return Value:  void
      //
      // Comments: 
      //
      ////////////////////////////////////////////////////////////////////////////////
      static void allotBPM( );

      void diagInitHardware();



};



#endif   //  CSCDiagUtil3_h

