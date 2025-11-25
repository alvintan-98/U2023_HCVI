//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDPIN96NvmStructs.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//
// Description: This file describes calibration data structures for DPIN96 board
//             
//
// 01/12/06 B. White: Change 'double' to 'float', to save space in EEPROM.
//

//##ModelId=41F825FD000D
#ifndef __DPIN96NVM_STRUCTS_H__
#define __DPIN96NVM_STRUCTS_H__


#include "CSCBasicTypes.h"

//-------------------------------------------------------------------
// increment (change) VERSION in order to force a replacement of the old cal files
//-------------------------------------------------------------------
#define  VERSION                5





//##ModelId=4148DCCE01AF
typedef struct {
    float          min;
    float          max;
} TLimits;

//##ModelId=41DDCAA20006
typedef struct {
   // Some cal parameters, such as VIH, have a single error quantity, while
   // others have two:  offset and % of reading.  The unions used here allow
   // the code to refer to both, where needed, without having to rewrite any
   // existing code.  There is some wasted space:  reading_min / max takes up
   // space in EEPROM for all cal parameters, even if not used.
    union {
       signed char     min;   // doubles as "offset_min", where applicable
       signed char     offset_min;
    };
    union {
       signed char     max;   // doubles as "offset_max", where applicable
       signed char     offset_max;
    };
    signed char     gain_min;
    signed char     gain_max;
} TErrorsPerCh;

//##ModelId=4148DCCE0123
typedef struct {
    csc::UINT08     diag_run:1;
    csc::UINT08     diag_pass:1;
    csc::UINT08     cal_run:1;
    csc::UINT08     cal_pass:1;
    csc::UINT08     ver_run:1;
    csc::UINT08     ver_pass:1;
} TDiagCalVerStatus_;

//##ModelId=4148DCCE00F4
typedef struct {
    TDiagCalVerStatus_    DC;
    TDiagCalVerStatus_    AC;
} TDiagCalVerStatus;

//##ModelId=4148DCCE00D5
typedef struct {
    csc::UINT16     cor_val;
    csc::UINT16     diag_run:1;
    csc::UINT16     diag_pass:1;
    csc::UINT16     cal_run:1;
    csc::UINT16     cal_pass:1;
    csc::UINT16     ver_run:1;
    csc::UINT16     ver_pass:1;
} TCorValUint16;

//##ModelId=4148DCCE00A6
typedef struct {
    float           cor_val;   // Try 'float' instead of double to save space
    csc::UINT16     diag_run:1;
    csc::UINT16     diag_pass:1;
    csc::UINT16     cal_run:1;
    csc::UINT16     cal_pass:1;
    csc::UINT16     ver_run:1;
    csc::UINT16     ver_pass:1;
} TCorValDouble;

const unsigned int NUM_DAC_SEGMENTS = 4;
typedef struct {
    // Correction values for Venus 4-segment DAC calibration.
    float           cor_val[4];
    csc::UINT16     diag_run:1;
    csc::UINT16     diag_pass:1;
    csc::UINT16     cal_run:1;
    csc::UINT16     cal_pass:1;
    csc::UINT16     ver_run:1;
    csc::UINT16     ver_pass:1;
} TCorVal4Segment;

//##ModelId=4148DCCE01FD
typedef struct {
    csc::UINT16     run_cnt;
    csc::UINT16     pass_cnt;
} TRunPassCnt_;

//##ModelId=4148DCCE01CF
typedef struct {
    TRunPassCnt_     diag;
    TRunPassCnt_     cal;
    TRunPassCnt_     ver;
} TRunPassCnt;

//##ModelId=4148DCCE0077
typedef struct {
    TRunPassCnt     run_pass;
    csc::UINT16     cor_val_min;
    csc::UINT16     cor_val_avg;
    csc::UINT16     cor_val_max;
} TCalSummaryUINT16_;

//##ModelId=4148DCCE0048
typedef struct {
    TCalSummaryUINT16_  gain;
    TCalSummaryUINT16_  offset;
    float              errors_min;
    float              errors_avg;
    float              errors_max;
    float              limit_min;
    float              limit_max;
} TCalSummaryUINT16;

// For use with FI cal (Force Current)
typedef struct {
    TCalSummaryUINT16_  gain;
    TCalSummaryUINT16_  offset;
    // Zero-offset error measured during DC verify.
    float              offset_min;
    float              offset_avg;
    float              offset_max;
    // Error as % of reading, measured during DC verify.
    float              gain_min;
    float              gain_avg;
    float              gain_max;
    // Pass/fail limits for both types of errors.
    float              offset_limit_min;
    float              offset_limit_max;
    float              gain_limit_min;
    float              gain_limit_max;
} TNewCalSummaryUINT16;

//##ModelId=4148DCCE0019
typedef struct {
    TRunPassCnt     run_pass;
    float          cor_val_min;
    float          cor_val_avg;
    float          cor_val_max;
} TCalSummaryDouble_;

//##ModelId=4148DCCD03E2
typedef struct {
    TCalSummaryDouble_  gain;
    TCalSummaryDouble_  offset;
    float              errors_min;
    float              errors_avg;
    float              errors_max;
    float              limit_min;
    float              limit_max;
} TCalSummaryDouble;


// For use with MI (Meas current) cal.
typedef struct {
    TCalSummaryDouble_  gain;
    TCalSummaryDouble_  offset;
    // Zero-offset error measured during DC verify.
    float              offset_min;
    float              offset_avg;
    float              offset_max;
    // Error as % of reading, measured during DC verify.
    float              gain_min;
    float              gain_avg;
    float              gain_max;
    // Pass/fail limits for both types of errors.
    float              offset_limit_min;
    float              offset_limit_max;
    float              gain_limit_min;
    float              gain_limit_max;
} TNewCalSummaryFloat;

// For use with FI, MI, MI_Comp Verify.
typedef struct {
    float              FI_limit_min;
    float              FI_limit_max;
    float              MI_limit_min;
    float              MI_limit_max;
    float              CMI_limit_min;
    float              CMI_limit_max;
} TNewVerSummaryFloat;

//##ModelId=41F828140040
typedef struct {
    csc::UINT32     cal_value:20;
    csc::UINT32     num_gates_2p5ns:6;
    csc::UINT32     num_gates_posPW:5;
    csc::UINT32     valid:1;
} T_CLK10_CLK2P5;

#endif  // __DPIN96NVM_STRUCTS_H__

