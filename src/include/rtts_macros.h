#ifndef RTTS_MACROS_H
#define RTTS_MACROS_H

/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    Copyright (C) LTX 1989.  All rights reserved.      

    --------------------------------
    | include file:  rtts_macros.h |
    --------------------------------

    Created:  Mark Deome,  Sept. 5, 1989   RTTS (run-time tester support) 

    Purpose:  To supply in-line macros for RTTS statements.

    History:
        3-22-94  vas  Added EVr_CHAN_CHECK
	3-25-94  vas  Revised EVr_CHAN_CHECK
	3-28-94  vas  Moved EVr_CHAN_CHECK to tester_config.h
       12-30-94  vas  Added EVr_MIN_MAX_CHK_MULTI and EVr_TEST_RANGE_MULTI

   +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
#define ADCU_CONVERT_DELAY 20e-6			/* ADCU conversion delay - 20uS */

#define MAX_AVERAGE_VALUE 2048                         /*  Max. of number of averages for measurments */    

#define FAIL_LOG_2(passing_test,got_value,fail_message,should_be,thePin)	/* log failure with 2 floats */\
  {\
    tested++;						/* increment test count */\
    if (!(passing_test))				/* if test fails */\
      {\
        fail_count++;					/* increment fail count*/\
        if (fail_count<MAX_FAILS)			/* if still logging fails */\
          fprintf(stderr,"Got %g on %s. %s %g [failure #%d in %s]\n", got_value,EV_NS(thePin),EV_NS(fail_message),should_be,fail_count,EV_NS(__FILE__));\
      }\
  }

#define FAIL_LOG_3(passing_test,lower_value,upper_value,fail_message,should_be,thePin)		/* log failure with 3 floats */\
  {\
    tested++;						/* increment test count */\
    if (!(passing_test))				/* if test fails */\
      {\
        fail_count++;					/* increment fail count*/\
        if (fail_count<MAX_FAILS)			/* if still logging fails */\
          fprintf(stderr,"S/B from %g to %g on %s. %s %g [failure #%d in %s]\n", lower_value,upper_value,EV_NS(thePin),EV_NS(fail_message),should_be,fail_count,EV_NS(__FILE__));\
      }\
  }

#define FAIL_LOG_X(passing_test,got_value,fail_message,should_be,thePin)	/* log failure with hexidecimals */\
  {\
    tested++;						/* increment test count */\
    if (!(passing_test))				/* if test fails */\
      {\
        fail_count++;					/* increment fail count*/\
        if (fail_count<MAX_FAILS)			/* if still logging fails */\
          fprintf(stderr,"Got %x on %s. %s %x [failure #%d in %s]\n", got_value,EV_NS(thePin),EV_NS(fail_message),should_be,fail_count,EV_NS(__FILE__));\
      }\
  }

#define EVr_RANGE_BIT_LOOP(rng_table,r_bits,indexr) while (((r_bits) != rng_table[indexr].bits) && (rng_table[indexr+1].max != BAD_FLOAT_NUMBER)) indexr++

#define EVr_ABS_RANGE_LOOP(rng_table,value,indexr) while (FLOAT_ABSOLUTE(value) > rng_table[indexr].max) indexr++

#define EVr_RANGE_BIT_VALUE(rng_table,r_bits,value)\
{\
  int32 EVr_RANGE_LOOKUP_index = 0;\
\
  EVr_RANGE_BIT_LOOP(rng_table,r_bits,EVr_RANGE_LOOKUP_index);\
  value = rng_table[EVr_RANGE_LOOKUP_index].max;\
}

#define EVr_ABS_RANGE_MEASURE(rng_table,value,measure)\
{\
  int32 EVr_RANGE_LOOKUP_index = 0;\
\
  EVr_ABS_RANGE_LOOP(rng_table,value,EVr_RANGE_LOOKUP_index);\
  measure = rng_table[EVr_RANGE_LOOKUP_index].measure_index;\
}

#define EVr_ABS_RANGE_FORCE(rng_table,value,force)\
{\
  int32 EVr_RANGE_LOOKUP_index = 0;\
\
  EVr_ABS_RANGE_LOOP(rng_table,value,EVr_RANGE_LOOKUP_index);\
  force = rng_table[EVr_RANGE_LOOKUP_index].force_index;\
}

#define EVr_ABS_RANGE_BITS(rng_table,value,r_bits)\
{\
  int32 EVr_RANGE_LOOKUP_index = 0;\
\
  EVr_ABS_RANGE_LOOP(rng_table,value,EVr_RANGE_LOOKUP_index);\
  r_bits = rng_table[EVr_RANGE_LOOKUP_index].bits;\
}

#define EVr_ABS_RANGE_SETUP(rng_table,value,r_bits,measure)\
{\
  int32 EVr_RANGE_LOOKUP_index = 0;\
\
  EVr_ABS_RANGE_LOOP(rng_table,value,EVr_RANGE_LOOKUP_index);\
  r_bits = rng_table[EVr_RANGE_LOOKUP_index].bits;\
  measure = rng_table[EVr_RANGE_LOOKUP_index].measure_index;\
}

#define EVr_ABS_RANGE_LOOKUP(rng_table,value,r_bits,force,measure)\
{\
  int32 EVr_RANGE_LOOKUP_index = 0;\
\
  EVr_ABS_RANGE_LOOP(rng_table,value,EVr_RANGE_LOOKUP_index);\
  r_bits = rng_table[EVr_RANGE_LOOKUP_index].bits;\
  force = rng_table[EVr_RANGE_LOOKUP_index].force_index;\
  measure = rng_table[EVr_RANGE_LOOKUP_index].measure_index;\
}

#define EVr_CALC_LOAD_RANGE(value) (((value) == TR_NO_FLOAT) ? TR_NO_INT : (FLOAT_ABSOLUTE(value) > EV_PR_I_LOW_H ? 1 : 0)

#define MAX_AVERAGE(a) if ((a) > MAX_AVERAGE_VALUE)  a = MAX_AVERAGE_VALUE 				    


#define FLOAT_ABSOLUTE(a) ((a) < 0.0 ? (-a) : (a))

#define F_WITHIN(x,l,u) (((x) >= (l) && (x) <= (u)) ? 1 : 0)

#define F_MARGIN(x,y) (((x) >= (y-(FLOAT_ABSOLUTE(y)*0.001)) && (x) <= (y+(FLOAT_ABSOLUTE(y)*0.001))) ? 1 : 0)

#define F_SPECIFIED(a) ((a) != TR_NO_FLOAT ? 1 : 0)

#define I_SPECIFIED(a) ((a) != TR_NO_INT ? 1 : 0)

#define F_NOT_SPECIFIED(a) ((a) == TR_NO_FLOAT ? 1 : 0)

#define I_NOT_SPECIFIED(a) ((a) == TR_NO_INT ? 1 : 0)

#define F_MAX_MIN(in,out)	/* get absolute and test for TR_NO_FLOAT */\
{\
  if ((in) == TR_NO_FLOAT)	/* unspecified value */\
    out = 0.0;			/* return zero */\
  else\
    out = FLOAT_ABSOLUTE(in);	/* get input value */\
}

#define EVr_MIN_MAX_CHECK(value) (((value) == TR_NO_FLOAT) ? 0.0 : FLOAT_ABSOLUTE(value))
#define EVr_TEST_RANGE(min,max) (EVr_MIN_MAX_CHECK(min) > EVr_MIN_MAX_CHECK(max)) ? FLOAT_ABSOLUTE(min) : FLOAT_ABSOLUTE(max)

#define EVr_DELAY_VALUE(delay,default_delay) (((delay) == TR_NO_FLOAT) ? default_delay : FLOAT_ABSOLUTE(delay))

#define EVr_PMU_LOOP(pin,indexr) for (indexr = 0; indexr < PMU_PER_TPA; indexr++) if (cxt->pin_flag[pin] & (EVd_PMU0 << indexr))

#define EVr_SIGN_MULTI(value) (((value) < 0.0) ? -1 : 1)

#define EVr_FLOAT_CONSISTANT(old_value,new_value) (((old_value) == TR_NO_FLOAT) ? (new_value) : (((old_value) == (new_value)) ? (new_value) : TR_MULTI_FLOAT))

#define EVr_INT_CONSISTANT(old_value,new_value) (((old_value) == TR_NO_INT) ? (new_value) : (((old_value) == (new_value)) ? (new_value) : TR_MULTI_INT))

#define EVr_MIN_MAX_CHK_MULTI(value,state) ((((value) == TR_NO_FLOAT) || ((state) == GT_NO_CHANGE)) ? 0.0 : FLOAT_ABSOLUTE(value))
#define EVr_TEST_RANGE_MULTI(min,min_state,max,max_state) (EVr_MIN_MAX_CHK_MULTI((min),(min_state)) > EVr_MIN_MAX_CHK_MULTI((max),(max_state)) ? FLOAT_ABSOLUTE(min) : FLOAT_ABSOLUTE(max))

#endif 					/* ifndef RTTS_MACROS_H */
