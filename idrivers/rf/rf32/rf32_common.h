//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_common.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-06-22 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_COMMON_H
#define RF32_COMMON_H

#include "../diag/RFDiag.h"

namespace UTL
{

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // STRUCTURES
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // source factors
  struct RF32_SRC_FACTORS
  {
    double  mux_dsa_in;
    bool    mux_gain;
    double  port_dsa_in;
    double  port_dsa_out;
    bool    port_gain;
  };
  
  // measure factors
  struct RF32_MSR_FACTORS
  {
    RF_PORT_RCV_MODE      mode;
    double                dsa_in;
    RF_PORT_GAIN          port_gain;
    RF_PORT_GAIN          gain1;
    RF_PORT_GAIN          gain2;
    double                dsa_if;
  };

  // current measure info
  struct RF32_MEASURE_DATA
  {
    double          sample_rate;
    unsigned int   samples;
    unsigned short  bin;
    double          if_frequency;
  };

  // swept S-Parameter common measurement info
  struct RF32_SWEPT_MEASURE_COMMON_SETTING
  {
	double          ifFreq;
	double		    filterFrequency;
    unsigned long   freqStepSize;
    unsigned long   sample_rate;
    unsigned long   samples;
    unsigned        decimationRatio;
  };

  // swept S-Parameter measurement info for each freq step
  struct RF32_SWEPT_MEASURE_STEP_SETTING
  {
    unsigned long long     swgTuningWord;
    unsigned long long     ddcTuningWord;
  };
}

#endif
