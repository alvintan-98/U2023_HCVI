////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1992 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// power_procs.cxx
//
// History:
// History:
//  10/06/92 -mpb- Changed all register names to match system registers.
//   1/13/93 -mpb- Added new registers.
//   2/01/93 -mpb- Changed COOLAC and SPAREAC to TH1COOL and TH2COOL respectively.
//   6/29/93 -mpb- Added margin member to chandat struct.
//   9/14/93 -mpb- Made crates start from 0 instead of 1.
//                 Moved some system register marcos to this file.
//  11/02/93 -mpb- Removed several unused #defines.
//   2/25/94 -mpb- Removed def for cratedat struct from this module.
//  06-28-94 -JNN- Added disable of all system interrupts while processing an interrupt or power seq. request.
//
////////////////////////////////////////////////////////////////////////////////////
#ifndef PS_REG_DEF_HXX
#define PS_REG_DEF_HXX

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

//***********************************************************************************************************
// Power Channel (FMT1) registers:
//***********************************************************************************************************
#define PWINTEN     0x0000      //Channel Interrupt Enable
#define PWFAILM     0x0008      //Channel Measurement Fail
#define PWATTEN     0x0010      //Channel Attenuation
#define PWMLIMH     0x0018      //Channel High Limit
#define PWMLIML     0x0020      //Channel Low Limit
#define PWSTMES     0x0038      //Start Channel Measurment

//***********************************************************************************************************
// Crate related (FMT4) registers:
//***********************************************************************************************************
#define PWMARG      0x0004      //Crate Margin
#define PWSWST      0x0044      //Crate On/Off Switch Status
#define PWCRINT     0x0084      //Crate Interrupt Status
#define PWIREF      0x00C4      //Crate Temperature Sensor Reference
#define PWDCEN      0x0104      //PW_DC_CTRL
#define PWDIGDC     0x0144      //PW Digital DC Enable (ANALOG Crate only)
#define PWANADC     0x0184      //PW Analog DC Enable (ANALOG Crate only
#define PWUTIL      0x01C4      //PW Utility Supply Enable
#define PWTINTM     0x0244      //PW_TEMP_MASK

// Crate definitions:  (These are combined with the above FMT4 regs)
#define ANA_0  0x0000
#define ANA_1  0x0400
#define BARN_0 0x0800
#define BARN_1 0x0C00
#define BARN_2 0x1000
#define BARN_3 0x1400
#define PAT_0  0x1800
#define MAN_1  0x1C00    //TH #1 Manipulator power
#define PAT_1  0x2000
#define MAN_2  0x2400    //TH #2 Manipulator power
#define CONT_0 0x2800
#define CONT_1 0x2C00
#define TH_1   0x3000
#define TH_2   0x3400


//***********************************************************************************************************
// AC control (FMT8) register:
//***********************************************************************************************************
#define PWACC    0x000C  //Cabinet AC Control
#define ANAAC    0
#define BARNAC   0x0800
#define PATAC    0x1000
#define CONTAC   0x1800
#define THAC     0x2000
#define AUXAC    0x2800
#define TH1COOL  0x3000
#define TH2COOL  0x3800

//***********************************************************************************************************
// FMT0 registers:
//***********************************************************************************************************
#define PWBDID      0x002C                   //Power Board ID Register
#define PWISTAT     0x006C                   //System Interrupt Status
#define PWMCLK      0x00AC                   //Power Board Measure Clock
#define PWMVAL      0x016C  //READ ONLY!!!   //Measured Power Supply Value
#define PWSIEN      0x01AC                   //System Interrupt Enables
#define PWEMGO      0x01EC                   //Emgergency OFF Status/Force

//***********************************************************************************************************
//***********************************************************************************************************
//***********************************************************************************************************
//***********************************************************************************************************

//***********************************************************************************************************
// Misc Macros:
//***********************************************************************************************************
#define MAXCRATE 14
#define MAXAC 8


//***********************************************************************************************************
// System (FMT0) Macros:
//***********************************************************************************************************
#define READ_PW_BOARD_ID read_reg(PWBDID);

// PWMCLK Macros:
#define STOP_CLOCK write_reg(PWMCLK, 0x0000)
#define START_CLOCK write_reg(PWMCLK, 0x0001)

// PW_SYS_INT_MASK Macros:
#define ENABLE_OPENSLOT_INT write_reg(PWSIEN, 0x0003)
#define DISABLE_OPENSLOT_INT write_reg(PWSIEN, 0x0002)
#define OPENSLOT_INT_ENABLED read_reg(PWSIEN) & 0x0001
#define OPENSLOT_INT_SET read_reg(PWISTAT) & 0x0001
#define CLEAR_OPENSLOT_INT write_reg(PWISTAT, 0x0002)

#define ENABLE_TEMP_INT write_reg(PWSIEN, 0x000C)
#define DISABLE_TEMP_INT write_reg(PWSIEN, 0x0008)
#define TEMP_INT_ENABLED read_reg(PWSIEN) & 0x0004
#define TEMP_INT_SET read_reg(PWISTAT) & 0x0004
#define CLEAR_TEMP_INT write_reg(PWISTAT, 0x0008)

#define ENABLE_IFAIL_INT write_reg(PWSIEN, 0x0030)
#define DISABLE_IFAIL_INT write_reg(PWSIEN, 0x0020)
#define IFAIL_INT_ENABLED read_reg(PWSIEN) & 0x0010
#define IFAIL_INT_SET read_reg(PWISTAT) & 0x0010
#define CLEAR_IFAIL_INT write_reg(PWISTAT, 0x0020)

#define ENABLE_VFAIL_INT write_reg(PWSIEN, 0x00C0)
#define DISABLE_VFAIL_INT write_reg(PWSIEN, 0x0080)
#define VFAIL_INT_ENABLED read_reg(PWSIEN) & 0x0040
#define VFAIL_INT_SET read_reg(PWISTAT) & 0x0040
#define CLEAR_VFAIL_INT write_reg(PWISTAT, 0x0080)

#define ENABLE_SWITCH_CHANGE_INT write_reg(PWSIEN, 0x0300)
#define DISABLE_SWITCH_CHANGE_INT write_reg(PWSIEN, 0x0200)
#define SWITCH_CHANGE_INT_ENABLED read_reg(PWSIEN) & 0x0100
#define SWITCH_CHANGE_INT_SET read_reg(PWISTAT) & 0x0100
#define CLEAR_SWCHNG_INT write_reg(PWISTAT, 0x0200)

#define ENABLE_SYS_SWITCH_INT write_reg(PWSIEN, 0x0C00)
#define DISABLE_SYS_SWITCH_INT write_reg(PWSIEN, 0x0800)
#define SYS_SWITCH_INT_ENABLED read_reg(PWSIEN) & 0x0400
#define SYS_SWITCH_INT_SET read_reg(PWISTAT) & 0x0400
#define CLEAR_SYSSW_INT write_reg(PWISTAT, 0x0800)

#define ENABLE_EMGOFF_INT write_reg(PWSIEN, 0xF000)
#define DISABLE_EMGOFF_INT write_reg(PWSIEN, 0xA000)
#define EMGOFF_INT_ENABLED read_reg(PWSIEN) & 0x1000

#define ENABLE_BOARD_INT write_reg(PWSIEN, 0xC000)
#define DISABLE_BOARD_INT write_reg(PWSIEN, 0x8000)
#define BOARD_INT_ENABLED read_reg(PWSIEN) & 0x4000

// PWEMGO Macros:
#define CLEAR_EMGO write_reg(PWEMGO, 0x0003)
#define ENABLE_EMGO write_reg(PWEMGO, 0x0008)
#define DISABLE_EMGO write_reg(PWEMGO, 0x000C)
#define EMGOFF_INT_SET read_reg(PWEMGO) &0x1

// ***********************************************************************************************************
// TYPEDEFS:
// ***********************************************************************************************************
typedef unsigned char  uchar;
typedef unsigned short ushort;
typedef unsigned int   uint;
typedef unsigned int  ulong;

typedef struct
  {
    int crate;
    char *psname;
    char* conn;
    int pinnum;
    float voltage;
    float atten;
    boolean margin;
    int chnum;
  } chandat;

#endif
