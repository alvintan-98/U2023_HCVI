/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1997, LTX Corporation.
 */

/*  tmuplus_opcode.h - defines to be share between tools and tm
 *
 *  Revision History:
 *
 *  97-02-01  ctucker Created
 */


/* TMU PLUS OPS */
#define ECL_HIGH -.45
#define ECL_LOW  -.85
#define ECL_MID  -.65


#define SIZE_OF_TMU_PLUS_SET_CAL_PATH_APK 8

/*test list functions*/
#define TPDHH 1
#define TPDLL 2
#define TPDHL 3
#define TPDLH 4
#define TTH 5
#define TTL 6
#define PWH 7
#define PWL 8
#define PER 9
#define FREQ 10


#define STROBE_V 11
#define PULSE_V 12


#define PULSE_FIND_PEAK 1
#define PULSE_FIND_FLAT 2

/*arming modes*/
#define TMUPLUS_ARM_EXTERNAL 1
#define TMUPLUS_ARM_AUTO 2

/*arming seq*/
#define TMUPLUS_ARM_ON_STOP 1
#define TMUPLUS_ARM_ON_START 2
#define TMUPLUS_ARM_START_FIRST 3
#define TMUPLUS_ARM_STOP_FIRST 4


/*channel ids*/
#define TMUPLUS_CHAN1 1
#define TMUPLUS_CHAN2 2
#define TMUPLUS_ARM1 3
#define TMUPLUS_ARM2 4


#define TMUPLUS_WIDEBAND 1
#define TMUPLUS_MUXED1 2
#define TMUPLUS_MUXED2 3
#define TMUPLUS_MUXED3 4
#define TMUPLUS_GND 5
#define TMUPLUS_CAL 6
#define TMUPLUS_OPEN 0

/* slope  */
#define TMUPLUS_POS  1
#define TMUPLUS_NEG  2

/*gating */
#define TMUPLUS_ARM_GATING_LO   1
#define TMUPLUS_ARM_GATING_HI   2
#define TMUPLUS_ARM_GATING_OFF  3

/*connections*/
#define TMUPLUS_ARM1_2_MUXED1  1
#define TMUPLUS_ARM1_2_MUXED2  2
#define TMUPLUS_ARM1_2_MUXED3  3

#define TMUPLUS_ARM2_2_MUXED1  4
#define TMUPLUS_ARM2_2_MUXED2  5
#define TMUPLUS_ARM2_2_MUXED3  6
 
#define TMUPLUS_CH1_2_GND      7
#define TMUPLUS_CH1_2_MUXED1   8
#define TMUPLUS_CH1_2_DIRECT1  9

#define TMUPLUS_CH2_2_GND     10
#define TMUPLUS_CH2_2_MUXED2  11
#define TMUPLUS_CH2_2_DIRECT2 12

#define TMUPLUS_ARM1_2_GND    13
#define TMUPLUS_ARM2_2_GND    14
#define TMUPLUS_CH1_2_CAL     15
#define TMUPLUS_CH2_2_CAL     16
#define TMUPLUS_CH2_2_MUXED3  17


/* set muxed chan */
#define TMUPLUS_OSC_OFF  0
#define TMUPLUS_OSC_ON   1

