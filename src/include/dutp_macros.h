/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    Copyright (C) LTX 1989.  All rights reserved.      

    --------------------------------
    | include file:  dutp_macros.h |
    --------------------------------

    Created:  Mark Deome,  Sept. 5, 1989   RTTS (run-time tester support) 

    Purpose:  To supply in-line macros for RTTS statements of DUTP assembly

    History:

   +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

		/* define common constants */
#define DUTP_RELAY_DELAY 0.008			/* relay switching time - 8mS */
#define DUTP_IRANGE_DELAY 0.0001		/* current range change delay - 100uS */
#define DUTP_HI_Z_DELAY 0.0005			/* High Z state delay - 500uS */

#define MASTER_PS(the_DPS) ((the_DPS) = ((the_DPS) / 2) * 2)

#define PS_I_CONVERSION(meas_bit,range_off,delay,total)\
{\
  int32 indexz;\
\
  total = 0.0;\
  for (indexz = ps_name; indexz < (DPS_amount+ps_name); indexz++)	/* for each DPS */\
    {\
      tr_write_b (PS_MEAS,indexz,(meas_bit));		/* connect DPS to LVMeas BUS */\
      delay_immediate (delay);				/* user specified delay */\
      tr_write_b (AD_STATUS,0,0x1);			/* execute conversion */\
      delay_immediate (ADCU_CONVERT_DELAY);		/* give converter time to finish */\
      total += tr_read_f (AD_MEAS+(range_off),0);	/* get value and sum to other DPSs */\
      tr_write_b (PS_MEAS,indexz,0x0);			/* remove DPS from LVMeas BUS */\
    }\
}

#define CALC_PS_RANGE_OFFSET(range_off,range_bits)\
{\
  int32 index;\
\
  index = 0;						/* zero indexer */\
  while ((range_bits) != ps_current_ranges[index].bit_select &&\
         ps_current_ranges[index+1].value != BAD_FLOAT_NUMBER)\
    index++;						/* lookup measure range */\
  (range_off) = ps_current_ranges[index].measure_index;	/* get offset */\
}

#define CHANGE_PS_I_RANGE(old_bits,new_bits,mode)\
{							/* make before break */\
  if ((new_bits) != (old_bits))				/* range needs changing */\
    {\
      tr_dutp_write_b (PS_RANGE,ps_name,(old_bits | new_bits),mode);\
      delay_immediate (DUTP_IRANGE_DELAY);		/* settling time */\
      tr_dutp_write_b (PS_RANGE,ps_name,new_bits,mode);\
      delay_immediate (DUTP_IRANGE_DELAY);		/* settling time */\
    }\
}

#define CALC_PS_RANGE(theRange,range_bits)\
{\
  int32 index;\
\
  index = 0;						/* init indexer */\
  while ((theRange) > ps_current_ranges[index].value &&\
         ps_current_ranges[index+1].value != BAD_FLOAT_NUMBER)\
    index++;						/* lookup measure range */\
  theRange = ps_current_ranges[index].value;		/* return adjusted range */\
  range_bits = ps_current_ranges[index].bit_select;	/* and bits to program */\
}

#define BACK_CALC_PS_RANGE(range_bits,theRange)\
{\
  int32 index;\
\
  index = 0;						/* init indexer */\
  while (range_bits != ps_current_ranges[index].bit_select &&\
         ps_current_ranges[index+1].value != BAD_FLOAT_NUMBER)\
    index++;						/* match range bits */\
  theRange = ps_current_ranges[index].value;    		/* return range value */\
}

#define CALC_PS_MODE(stat_word,ps_amount,mode)\
{\
  int32 dummy;\
\
  mode = ((stat_word) & 0x60) >> 5;  	                /* get present mode */\
  if ((mode == DUAL_10AMP) && ((ps_name == 0) || (ps_name == 1)))  /* possible mode 2 */\
    {\
      dummy = tr_read_b (PARA_MODE,2);		      	/* read PS3 mode */\
      if (dummy == QUAD_20AMP)\
        mode = QUAD_20AMP;                              /* is mode 2 */\
    }\
  switch (mode)\
  {                                                     /* calculate node amounts */\
    case SINGLE_5AMP : ps_amount = 1; break;\
    case DUAL_10AMP  : ps_amount = 2; break;\
    case QUAD_20AMP  : ps_amount = 4; break;\
    default          : tr_assert (0);			/* illeagal condition */\
  }\
}
