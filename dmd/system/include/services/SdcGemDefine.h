// 11/13/02 KS  Contains all SDC Gemini related definitions
#ifndef __CSCSDCGEMDEFINE_H__
#define __CSCSDCGEMDEFINE_H__

#include "CGemini_reg.h"

#define MIN_PERIOD_VALUE   1.0E-9    // Set min period time to 1 nano sec.
#define NUM_TIMESET_ON_SDC 16     // SDC: one period val for each timeset
#define NUM_BYTES          3       // number of bytes for Gem period value
#define DrHLEnHLFORMATAddrT0 0x03  // T0 addr of Dr, DrEn HL
#define GEM_ADDR_INCREMENT   0x20  // Gemini addr increment.

#define	GEMINI_0      0       
#define	GEMINI_1      1    
#define	GEMINI_2      2   
#define	GEMINI_3      3 

#define DRHL         10
#define	DRENHL       11
#define	COMPARE_1    12
#define COMPARE_2    13

#define TIMINGCHAN_0    0
#define TIMINGCHAN_1    1
#define TIMINGCHAN_2    2
#define TIMINGCHAN_3    3
#define TIMINGCHAN_4    4
#define TIMINGCHAN_5    5
#define TIMINGCHAN_6    6
#define TIMINGCHAN_7    7

// format define: PINMAP bit 13:12
#define SDC_NRZ					0
#define SDC_RZ					1
#define SDC_RTO					3

#endif // __CSCSDCGEMDEFINE_H__


