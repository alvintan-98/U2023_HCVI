//*****************************************************************************
//
// Revision Information
//
// $Revision: 3 $
// $Date: 2/28/03 4:25p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CDiagControl.h $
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
//                CSCDiagControl.
//
//
//_____________________________________________________________________________
//
//

#ifndef  CSCDiagControl_h
#define  CSCDiagControl_h


#include "DiagCommonValues.h"                    


//##ModelId=3E1CD3140044
class CSCDiagControl{
   public:
   //##ModelId=3E1CD31502A8
   CSCDiagControl(CSC::Diag::teTraceLevel TraceLevel = CSC::Diag::EXPANDED,
                   CSC::Diag::teDisplayLevel DisplayLevel = CSC::Diag::DISPLAY_FAILS,
                   CSC::Diag::tePause Pause = CSC::Diag::PAUSE_NONE,
                   CSC::Diag::teScopeLoop ScopeLoop = CSC::Diag::LOOP_OFF,
                   CSC::Diag::teTestDetail TestDetail = CSC::Diag::EXHAUSTIVE, 
      //                 teGuardBand GuardBand = ONEHUNDRED_FIFTY_PERCENT )
      CSC::Diag::teGuardBand GuardBand = CSC::Diag::ONEHUNDRED_PERCENT)
   {
        m_TraceLevel   = TraceLevel;
        m_DisplayLevel = DisplayLevel;
        m_Pause        = Pause;
        m_ScopeLoop    = ScopeLoop;
        m_TestDetail   = TestDetail;
        m_GuardBand    = GuardBand;
   };

   //##ModelId=3E1CD31502BD
   ~CSCDiagControl()
   {
   }

   //##ModelId=3F3A656703B6
   CSC::Diag::teTraceLevel m_TraceLevel;

    
   //##ModelId=3F3A656703C0
   CSC::Diag::teDisplayLevel m_DisplayLevel;

   
   //##ModelId=3F3A656703D4
   CSC::Diag::tePause m_Pause;

   
   //##ModelId=3F3A65680014
   CSC::Diag::teScopeLoop m_ScopeLoop;

   
   //##ModelId=3F3A6568001E
   CSC::Diag::teGuardBand m_GuardBand;

   
   //##ModelId=4072CEC3022C
   CSC::Diag::teTestDetail m_TestDetail;
/*
   CSCDiagControl( teTraceLevel TraceLevel        = EXPANDED,
                     teDisplayLevel DisplayLevel   = DISPLAY_FAILS,
                     tePause Pause                 = PAUSE_NONE,
                     teScopeLoop ScopeLoop         = LOOP_OFF,
                     Diagnostic Control Settings::teTestDetail TestDetail       = EXHAUSTIVE,
    //                 teGuardBand GuardBand = ONEHUNDRED_FIFTY_PERCENT )
                     teGuardBand GuardBand = ONEHUNDRED_PERCENT )
                        {
                        m_TraceLevel   =
                        m_DisplayLevel =
                        m_Pause        =
                        m_ScopeLoop    =
                        m_TestDetail   =
                        m_GuardBand    =
                        }
*/

};

#endif   //CSCDiagControl_h
