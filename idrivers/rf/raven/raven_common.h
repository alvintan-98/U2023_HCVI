//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_common.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-06-22 jfulco  -> 2018-08-31 jsmendes
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RAVEN_COMMON_H
#define RAVEN_COMMON_H

#include "../diag/RFDiag.h"

namespace RAVEN
{

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // STRUCTURES
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // source factors
  struct RAVEN_SRC_FACTORS
  {
    double  mux_dsa_in;
    bool    mux_gain;
    double  port_dsa_in;
    double  port_dsa_out;
    bool    port_gain;
  };
  
  // measure factors
	struct RAVEN_MSR_FACTORS
	{
        UTL::RF_PORT_RCV_MODE mode;
		double dsa_in;
		double dsa_vector;
        UTL::RF_PORT_GAIN port_gain;
        UTL::RF_PORT_GAIN rcv_gain;
		double dsa_if;
		
	};

  // current measure info
  struct RAVEN_MEASURE_DATA
  {
    double          sample_rate;
    unsigned int   samples;
    unsigned short  bin;
    double          if_frequency;
  };

  // swept S-Parameter common measurement info
  struct RAVEN_SWEPT_MEASURE_COMMON_SETTING
  {
	double          ifFreq;
	double		    filterFrequency;
    unsigned long   freqStepSize;
    unsigned long   sample_rate;
    unsigned long   samples;
    unsigned        decimationRatio;
  };

  // swept S-Parameter measurement info for each freq step
  struct RAVEN_SWEPT_MEASURE_STEP_SETTING
  {
    unsigned long long     swgTuningWord;
    unsigned long long     ddcTuningWord;
  };
}

#endif
