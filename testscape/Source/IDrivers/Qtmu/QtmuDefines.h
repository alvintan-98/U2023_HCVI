//-----------------------------------------------------------------------------
// QtmuDefines.h
//-----------------------------------------------------------------------------
//
// Some basic Part Number and Rev definitions pertaining to QTMU.
// Please do NOT include any other header files, which could introduce
// unnecessary dependencies for SysInventory.cpp.
//
// The "correct" value for minimum revision level is determined by looking at
// the ECO revision history for the given FPGA.  Only ECO's with
// implementation code "A" (mandatory field upgrade) should be considered, and
// this often means only the original product release ECO.  Anything less than
// a class A ECO is optional, as far as existing customers are concerned, and
// we don't want to see checker failures for optional firmware upgrades.
//
//
// Revision history:
//
// 2008-02-18 bwhite     Created.
//-----------------------------------------------------------------------------

#ifndef    _QTMU_DEFINES_H_
#define    _QTMU_DEFINES_H_


//-----------------------------------------------------------------------------
// DEFINES
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
// Limits
//-----------------------------------------------------------------------------

//
// EEPROM test
//

#define QTMU_BOARD_MIN_VERSION       1    // Qtmu Dash number
#define QTMU_BOARD_MAX_VERSION       255
#define QTMP_BOARD_MIN_VERSION       0    // Qtmp Dash number
#define QTMP_BOARD_MAX_VERSION       255
#define TMU_BOARD_MIN_VERSION        0    // Rider card dash number
#define TMU_BOARD_MAX_VERSION        255

#define QTMU_BOARD_MIN_REVISION_FOR_QTMU_DASH01 "GA"
#define QTMP_BOARD_MIN_REVISION_FOR_QTMP_DASH00 "AC"

//
// ID test
//
#define QTMU_FPGA_MIN_REVISION       17
#define QTMU_FPGA_MAX_REVISION       255
#define QTMP_FPGA_MIN_REVISION        22
#define QTMP_FPGA_MAX_REVISION       255
#define QTMPX_FPGA_MIN_REVISION       3
#define QTMPX_FPGA_MAX_REVISION       255
// Rider card FPGA
	// rev 97 is min legal fpga rev for qtmu 956-1011-01-CA, see ECO WW1110563
#define TMU_FPGA_MIN_REVISION        97
#define TMU_FPGA_MAX_REVISION        255
	// rev 18 is min legal fpga rev for qtmp 956-1111-00, see ECO WW1110678
#define TMP_FPGA_MIN_REVISION        18
#define TMP_FPGA_MAX_REVISION        255

// Define min of mins, and max of maxs, for SysInventory purposes.
// SysInventory does not distinuish between Qtmp / Qtmu.

#define QTMU_MIN(a,b)   ((a) <= (b) ? (a) : (b))
#define QTMU_MAX(a,b)   ((a) >= (b) ? (a) : (b))

#define QTMU_OR_QTMP_MIN_REVISION   QTMU_MIN(QTMU_FPGA_MIN_REVISION, QTMP_FPGA_MIN_REVISION)
#define QTMU_OR_QTMP_MAX_REVISION   QTMU_MAX(QTMU_FPGA_MAX_REVISION, QTMP_FPGA_MAX_REVISION)



#endif    // _QTMU_DEFINES_H_
