//*****************************************************************************
//
// Revision Information
//
// $Revision: 3 $
// $Date: 2/28/03 4:28p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: GeminiDiag.h $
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
// Description:   This header contains const unsigned ints for support of the Gemini.
//                                        
//             
//_____________________________________________________________________________
//

#ifndef  gemini_h
#define  gemini_h

const unsigned int  GEMINI_ADR_SHIFT                    = 4;
const unsigned int  GEMINI_SELECT_SHIFT                 = 7;

const unsigned int  GEMINI_FDATA_CONTROL_OFFSET         = 0x1B;
const unsigned int  GEMINI_TIME_SET_CONTROL_OFFSET      = 0x3B;
const unsigned int  GEMINI_COMPARE_CONTROL_OFFSET       = 0x5B;

const unsigned int GEMINI_REG_DATA_MASK                 = 0xFF;

const unsigned int TG0                                  = 0x0;
const unsigned int TG1                                  = 0x1;
const unsigned int TG2                                  = 0x2;
const unsigned int TG3                                  = 0x3;
const unsigned int TG4                                  = 0x4;
const unsigned int TG5                                  = 0x5;
const unsigned int TG6                                  = 0x6;
const unsigned int TG7                                  = 0x7;

#endif   //gemini_h
