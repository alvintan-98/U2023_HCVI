 
//--------------------------------------------------------------------------------------------------------------------
//	FXTmuBoard.h
//	Copyright 2006, LTX Corporation, Westwood, MA
//  All Rights Reserved
//
//  Revision history:
//  2006-03-16       cheil      Created.
//--------------------------------------------------------------------------------------------------------------------



#define TMU_MAX_EVENT_DELAY             ((1<<16)-1)     // 16-bit field
#define TMU_TIME_DELAY_TICK_LENGTH      (1.0/160.0E6)   // in seconds
#define TMU_MIN_TIME_DELAY              (25.0E-9) // in seconds
#define TMU_MAX_TIME_DELAY              (((1<<28)-1)*TMU_TIME_DELAY_TICK_LENGTH) // in seconds
#define TMU_MAX_FREQUENCY_EVENTS        ((1<<24)-2)
#define TMU_MAX_PERIOD_EVENTS           TMU_MAX_FREQUENCY_EVENTS
#define TMU_MAX_DUTY_CYCLE_EVENTS_OLD   1000 //((1<<23)-2) //without external memory
#define TMU_MAX_DUTY_CYCLE_EVENTS       2097152  //8388606  //with external memory  
#define TMU_MAX_TED_EVENTS              4194304  //8388606
#define TMU_MAX_TED_EVENTS_OLD          2000

#define TMU_MAX_SINGLE_SHOT_SAMPLES_OLD 1
#define TMU_MAX_SINGLE_SHOT_SAMPLES     8388606/2 //with external memory 
#define TMU_MAX_TED_SAMPLES             1

#define TMU_MAX_RISE_FALL_SAMPLES       TMU_MAX_SINGLE_SHOT_SAMPLES
#define TMU_MAX_PULSE_WIDTH_SAMPLES     TMU_MAX_SINGLE_SHOT_SAMPLES
#define TMU_MAX_DELAY_SAMPLES           TMU_MAX_SINGLE_SHOT_SAMPLES
#define TMU_MAX_FREQUENCY_SAMPLES       TMU_MAX_TED_SAMPLES
#define TMU_MAX_PERIOD_SAMPLES          TMU_MAX_TED_SAMPLES
#define TMU_MAX_DUTY_CYCLE_SAMPLES      TMU_MAX_TED_SAMPLES

#define TMU_MAX_RESTART_COUNT           0x7FFFFF
#define TMU_MAX_FPGA_COUNT              0x1FFFFFF

#define TMU_START_ECL_DELAY              0      // in nS
#define TMU_STOP_ECL_DELAY               0      // in nS
#define TMU_TRIGGER_ECL_DELAY           10      // in nS

#define TMU_TREF                        (25.0E-9)   // in seconds

#define TMU_REF_CLK_DIV                 7
#define TMU_HSDIV                       0xAA        // 170 decimal 
#define TMU_START_OFFSET                0x3E8       // 1016 decimal
#define TMU_START_TIMER                 0x9        // 199 decimal 0x9 250ns     c7 is 5uS (old)
#define TMU_START_TIMER_OLD             0xC7        // 199 decimal 0x9 250ns     c7 is 5uS (old)
#define TMU_BIN_IMODE                   ((TMU_TREF * (1<<TMU_REF_CLK_DIV)) / (216 * TMU_HSDIV))
#define TMU_BIN_GMODE                   ((TMU_BIN_IMODE)/2)
#define TMU_BIN_RMODE                   ((TMU_BIN_IMODE)/3)

#define TMU_ENABLE_TRIGGER_DELAY        10          // in uS

#define TMU_DEFAULT_VOH                 0.0         // in Volts
#define TMU_DEFAULT_VOH_HYST            0.0         // in Volts
#define TMU_DEFAULT_VOL                 0.0         // in Volts
#define TMU_DEFAULT_VOL_HYST            0.0         // in Volts
#define TMU_DEFAULT_VTRIG               0.0         // in Volts
#define TMU_DEFAULT_TRIG_HYST           0.0         // in Volts

#define TMU_CHANNELS_PER_RIDER_CARD     2
#define TMU_TDC_CHIPS_PER_CHANNEL       2

//  1011 is the QTMU / FXTMU rider card
#define TMU_PART_NUMBER                 1011
#define TMU_PART_NUMBER_STRING          "956-1011"
#define TMU_BOARD_ID                    TMU_PART_NUMBER
//  1108 is the QTMP / FXTMP rider card
#define TMP_PART_NUMBER                 1108
#define TMP_PART_NUMBER_STRING          "956-1108"
#define TMP_BOARD_ID                    TMP_PART_NUMBER

