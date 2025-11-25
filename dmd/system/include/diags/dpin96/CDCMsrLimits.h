#ifndef  __MAX__DIFF__DEFINITIONS__
#define __MAX__DIFF__DEFINITIONS__

//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCMsrLimits.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:   
//                                   
// Description: This file defines maximal accepted difference between
//              expected and measured values to be count as PASSED.
//             
//
// 03/17/06 : Created 
//


// For measurements in CSCDCAdcCal::verify() function (CDCAdcCal.cpp)
#define   MAX_DIFF_ADC_VERIF        0.003

// For measurements in CSCDCAdcCal::calibrate() function (CDCAdcCal.cpp)
#define   MAX_DIFF_ADC_CAL          0.1

// For measurements in CSCDCAdcCal::measureGND() function (CDCAdcCal.cpp)
#define   MAX_DIFF_ADC_GND          0.1

// For measurements in CSCDCVrefCal::verify() function (CDCVrefCal.cpp)
#define   MAX_DIFF_VREF_VERIF       0.0015

// For measurements in CSCDCVrefCal::calibrate() function (CDCVrefCal.cpp)
#define   MAX_DIFF_VREF_CAL         0.1



#endif  // __MAX__DIFF__DEFINITIONS__

