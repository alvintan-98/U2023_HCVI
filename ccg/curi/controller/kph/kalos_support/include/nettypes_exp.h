/* Copyright (c) 1996, Credence Memory Systems -*- C -*-
 *
 * nettypes_exp.h -- data structures used in socket communications AND dlogserver/stdf engine
 *
 */

#ifndef NETTYPES_EXP_H
#define NETTYPES_EXP_H

/*
 * pin types
 */
typedef enum {
  PWR_PIN,
  GND_PIN,
  NC_PIN,
  INPUT_PIN,
  OUTPUT_PIN,
  IO_PIN,
  CLOCK_PIN,
  ADDR_PIN,
  UNDEFINED_PIN,
  CONTROL_PIN
} PINTYPE;

/*
 * pin assignment types
 */
typedef enum {
  _NA,
  _X0, _X1, _X2, _X3, _X4, _X5, _X6, _X7, _X8, _X9, _X10, _X11, _X12, _X13, _X14, _X15,
  _Y0, _Y1, _Y2, _Y3, _Y4, _Y5, _Y6, _Y7, _Y8, _Y9, _Y10, _Y11, _Y12, _Y13, _Y14, _Y15,
  _Z0, _Z1, _Z2, _Z3, _Z4, _Z5, _Z6, _Z7,
  _D0, _D1, _D2, _D3, _D4, _D5, _D6, _D7, _D8, _D9, _D10, _D11, _D12, _D13, _D14, _D15, _D16, _D17,
  _O0, _O1, _O2, _O3, _O4, _O5, _O6, _O7, _O8, _O9, _O10, _O11, _O12, _O13, _O14, _O15, _O16, _O17,
  _IO0, _IO1, _IO2, _IO3, _IO4, _IO5, _IO6, _IO7, _IO8, _IO9, _IO10, _IO11, _IO12, _IO13, _IO14, _IO15, _IO16, _IO17,
  _DPS, _GND,
  _CNTRL,
  _D18, _D19, _D20, _D21, _D22, _D23, _D24, _D25, _D26, _D27, _D28, _D29, _D30, _D31, _D32, _D33, _D34, _D35,
  _O18, _O19, _O20, _O21, _O22, _O23, _O24, _O25, _O26, _O27, _O28, _O29, _O30, _O31, _O32, _O33, _O34, _O35,
  _IO18, _IO19, _IO20, _IO21, _IO22, _IO23, _IO24, _IO25, _IO26, _IO27, _IO28, _IO29, _IO30, _IO31, _IO32, _IO33, _IO34, _IO35
} PIN_ASSIGN_TYPE;

typedef enum _scan_mode {
  SCAN_2D_NORMAL,
  SCAN_1D_LINEAR,
  SCAN_1D_LSEARCH,
  SCAN_VLOG_1D_LSEARCH,
  SCAN_1D_BINARY,
  SCAN_VLOG_1D_BINARY,
  SCAN_BITMAP_1D_LINEAR,
  SCAN_2D_PMU,
  SCAN_2D_DPS,
  SCAN_3D_FAIL_TO_PASS,SCAN_3D_PASS_TO_FAIL,
  SCAN_1D_COMPARATOR,SCAN_1D_COLUMN,SCAN_1D_ROW,SCAN_1D_CELL,
  SCAN_2D_COMPARATOR,SCAN_2D_COLUMN,SCAN_2D_ROW,SCAN_2D_CELL,
} SCAN_MODE;

/* 
 * REMARK on SCAN_MODE:
 *
 * SCAN_2D_NORMAL:
 *    1. Scan all points (use x-axis, and y-axis).
 *    2. Send to NT all test data (location and result).
 * SCAN_1D_LINEAR:
 *    1. Scan all points in x-axis.
 *    2. Send to NT all test data (location and result).
 * SCAN_1D_BINARY:
 *    1. Perform binary search in x-axis to find the PASS/FAIL transition.
 *    2. Send all test data to NT. Data contain valid ELEC bSvalue
 * SCAN_VLOD_1D_BINARY:
 *    1. Perform binary search in x-axis to find the PASS/FAIL transition.
 *    2. Send only the PASS/FAIL transition to NT. Data contains valid ELEC bsvalue.
 * SCAN_1D_LSEARCH:
 *    1. Perform linear search in x-axis for the PASS/FAIL transition. Quit when find.
 *    2. Send all test data to NT. Data contains valid ELEC bsvalue
 * SCAN_VLOG_1D_LSEARCH:
 *    1. Perform linear search in x-axis for the PASS/FAIL transition. Quit when find
 *    2. Send only the PASS/FAIL transition to NT (the PASS). Data contains valid ELEC bsvalue.
 * SCAN_BITMAP_1D_LINEAR:
 *    1. Perform linear search in x-axis for the 1st FAIL point.
 *    2. Send all test data to NT. Not set ELEC bSvalue.
 */

#endif /* NETTYPES_EXP_H */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
