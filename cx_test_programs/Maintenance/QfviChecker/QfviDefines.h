//----------------------------------------------------------
// QfviCk.h
//
// Some basic Part Number and Rev definitions pertaining to QFVI.
// Please do NOT include any other header files, which could introduce
// unnecessary dependencies for SysInventory.cpp.
//----------------------------------------------------------
//
// Revision history:
//
// 2008-02-08 Bwhite   Created.
//----------------------------------------------------------

#ifndef    _QFVI_DEFINES_H_
#define    _QFVI_DEFINES_H_



//----------------------------------------------------------
// DEFINES
//----------------------------------------------------------


//----------------------------------------------------------
// Limits
//----------------------------------------------------------

//
// EEPROM test
//

#define QFVI_PART_NUMBER_STRING      "974-1073"
#define QFVI2_PART_NUMBER_STRING     "974-1603"
#define QFVIX_PART_NUMBER_STRING     "979-1562"

#define QFVI_BOARD_MIN_VERSION       0
#define QFVI_BOARD_MAX_VERSION       99

//
// FPGA ID test
//
#define QFVI_FPGA_TARGET             22
#define QFVI_FPGA_MIN_REVISION       6
#define QFVI_FPGA_MAX_REVISION       255

//
// CPLD ID test
//
#define QFVI_CPLD_TARGET             11
#define QFVI_CPLD_MIN_REVISION       6
#define QFVI_CPLD_MAX_REVISION       255


#endif /* !_QFVI_DEFINES_H_ */
