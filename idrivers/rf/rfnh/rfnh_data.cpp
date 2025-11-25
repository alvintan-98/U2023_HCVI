/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "rfnh_data.h"
#include "include/dev/UnisonDriverDiag.h"
#include <math.h>



/***************For now both tables contain same limits*/
//Contains low[0] hi[1] limits for each recv path in high linearity mode 
float RFNH_DATA::high_linearity_recv_path_limits[NUM_PATHS][2]={
  {-5.1,   +30}, //Thru_Thru
  {-18.1, -5.0}, //Gain_Thru
  {-200,   100},  //Thru_Gain....path not used
  {-120,  -18.0}  //Gain_Gain
};

//Contains low[0] hi[1] limits for each recv path in high snr mode 
float RFNH_DATA::high_snr_recv_path_limits[NUM_PATHS][2]={
  {-5.1,   +30}, //Thru_Thru
  {-18.1, -5.0}, //Gain_Thru
  {-200,   100},  //Thru_Gain....path not used
  {-120,  -18.0}  //Gain_Gain
};

//Contains low[0] hi[1] limits for each source path in high linearity mode 
float RFNH_DATA::high_linearity_src_path_limits[NUM_PATHS][2]={
  {-100,   -50},  //Thru_Thru
  {-200,    100}, //Gain_Thru....path not used
  {-49,    -20},  //Thru_Gain
  {-19,    +10}   //Gain_Gain
};

//Contains low[0] hi[1] limits for each source path in high snr mode 
float RFNH_DATA::high_snr_src_path_limits[NUM_PATHS][2]={
  {-100,   -50},  //Thru_Thru
  {-49,    -20},  //Gain_Thru....path not used
  {-200,    100}, //Thru_Gain
  {-19,    +10}   //Gain_Gain
};


/************************************************
 *  RFNH_DATA::GetMeasureData()
 *     returns measure data based on index
 *************************************************/
RFNH_MEASURE_DATA RFNH_DATA::GetMeasureData(const unsigned short index)
{
  // digitizer data per resolution bandwidth
  const RFNH_MEASURE_DATA data[RFNH_RESOLUTION_BANDWIDTHS] = {
    { 3.5232e6,    16,      0, 1.101e6  },   // 0Hz (uses down conversion)
    { 3.2768e6, 32768,  11011, 1.1011e6 },   // 100Hz
    { 2.4576e6,  8192,   3671, 1.1013e6 },   // 300Hz
    { 4.096e6,   4096,   1101, 1.101e6  },   // 1kHz
    { 3.072e6,   1024,    367, 1.101e6  },   // 3kHz
    { 2.56e6,     256,    111, 1.11e6   },   // 10kHz
    { 3.84e6,     128,     37, 1.11e6   },   // 30kHz
    { 3.2e6,       32,     11, 1.1e6    } }; // 100kHz

  // return measure data
  return data[index];
}
/**************************************************
 * RFNH_DATA::GetMeasureNomGain
 *************************************************/
double RFNH_DATA::GetMeasureNomGain (const RFNH_RECV_GAIN path, const double freq){

  unsigned freqIndex=(unsigned)round(freq/100e6) ? ((unsigned)round(freq/100e6)-1 > 59) ? 59 : (unsigned)round(freq/100e6)-1:0;
    

  switch(path)
    {
    case RECV_THRU_THRU:
      return nom_rx_gain[freqIndex][(unsigned) TT];
      break;
    case RECV_GAIN_THRU:
      return nom_rx_gain[freqIndex][(unsigned) GT];
      break;
    case RECV_THRU_GAIN:
      return nom_rx_gain[freqIndex][(unsigned) TG];
      break;
    case RECV_GAIN_GAIN:
      return nom_rx_gain[freqIndex][(unsigned) GG];
      break;
    default:
      return 0;
      break;
    };
}
/*********************************************************
 *  RF32_DATA::GetMeasureData()
 *   returns measure settings based on resolution bandwidth

 *******************************************************/
RFNH_MEASURE_DATA RFNH_DATA::GetMeasureData(const double band)
{
  // look for bandwidth index and save it
  unsigned short index;
  for (index = 0 ; index < RFNH_RESOLUTION_BANDWIDTHS ; index++)
    if (band <= RFNH_DATA::GetResolutionBandwidth(index))
      break;
  if (index == RFNH_RESOLUTION_BANDWIDTHS)
    index--;

  // get data for resolution bandwidth
  RFNH_MEASURE_DATA msr_data = RFNH_DATA::GetMeasureData(index);

  // return digitizer data
  return msr_data;
}
/*******************************************************
 * RFNH_DATA::GetMeasurePath()
 *     returns receive path based on measure mode, level and frequency
 **********************************************************/
RFNH_RECV_GAIN  RFNH_DATA::GetMeasurePath (const double level, const bool linearity)
{
  RFNH_RECV_GAIN path;
  if(linearity){
    if(level>=high_linearity_recv_path_limits[TT][0] &&level<=high_linearity_recv_path_limits[TT][1])
      return RECV_THRU_THRU;
    if(level>=high_linearity_recv_path_limits[GT][0] &&level<=high_linearity_recv_path_limits[GT][1])
      return RECV_GAIN_THRU;
    if(level>=high_linearity_recv_path_limits[GG][0] &&level<=high_linearity_recv_path_limits[GG][1])
      return RECV_GAIN_GAIN;
  }else{
    if(level>=high_snr_recv_path_limits[TT][0] &&level<=high_snr_recv_path_limits[TT][1])
      return RECV_THRU_THRU;
    if(level>=high_snr_recv_path_limits[GT][0] &&level<=high_snr_recv_path_limits[GT][1])
      return RECV_GAIN_THRU;
    if(level>=high_snr_recv_path_limits[GG][0] &&level<=high_snr_recv_path_limits[GG][1])
      return RECV_GAIN_GAIN;
  }
  return RECV_PATH_UNKNOWN;
#ifdef BOB //Need to implement RFNH version
  // if scalar
  if (mode == RF_SCALAR)
  {
    // find frequency index
    unsigned short frequency_index;
    for (frequency_index = 0 ; frequency_index < RF32_SCALAR_MEASURE_FREQUENCIES ; frequency_index++)
      if (frequency <= GetScalarMeasureFrequency(frequency_index))
        break;

    // find level index
    double max_level;
    unsigned short level_index;
    for (level_index = 0 ; level_index < RF32_SCALAR_MEASURE_LEVELS ; level_index++)
    {
      max_level = GetScalarMeasureLevel(frequency_index, level_index);
      if (level <= max_level)
        break;
    }

    // set path
    path = (RF_RCV_PATH)(RF_RCV_PATH_0DB_GAIN_GAIN_GAIN + level_index - (!linearity && level_index > 0 ? 1 : 0));
  }

  // harmonics
  else if (mode == RF_REFLECTED && harmonic > 1)
  {
    path = (level < 10.0 ? RF_RCV_PATH_REF_0DB_THRU_GAIN : RF_RCV_PATH_REF_0DB_THRU_THRU);
  }

  // vector
  else
  {
    // find level index
    unsigned short level_index;
    for (level_index = 0 ; level_index < RF32_VECTOR_MEASURE_LEVELS ; level_index++)
      if (level <= RF32_DATA::GetVectorMeasureLevel(level_index))
        break;

    // set path
    path = (RF_RCV_PATH)((mode == RF_INCIDENT ? RF_RCV_PATH_INC_6DB_GAIN_GAIN : RF_RCV_PATH_REF_6DB_GAIN_GAIN) + level_index);
  }

  // return path
#endif
  return path;
}
/******************************************************
 * RF32_DATA::GetResolutionBandwidth()
 *   returns resolution bandwidth based on resolution bandwidth index
 ************************************************************/
double RFNH_DATA::GetResolutionBandwidth(const unsigned short index)
{
  // scalar measure resolution bandwidths (Hz)
  const double bands[RFNH_RESOLUTION_BANDWIDTHS] = { 0.0, 100.0, 300.0, 1000.0, 3000.0, 10000.0, 30000.0, 100000.0 };
                                                                                         
  // return bandwidth
  return bands[index];
}
/*****************************************************
 * RF32_DATA::GetFilterFrequencyLimits()
 *      returns min/max frequencies for filetr/diplexer combination
 *******************************************************/
void RFNH_DATA::GetFilterFrequencyLimits(const RF_PORT_FILTER filter, const RF_PORT_DIPLEXER diplexer, double& min_frequency, double& max_frequency)
{
	// calculate min frequency
	min_frequency = (filter == RF_PORT_FILTER_BP_1MHZ ? 850e3 : 95e3);

	// calculate max frequency
	double frequency[3][5] = 
	{
		// 1MHz BP  25MHz LP  50MHz LP  100MHz LP  200MHz LP
		{   1.25e6,   7.7e6,    7.7e6,     7.7e6,     7.7e6},	// 7MHz
		{   1.25e6,  27.5e6,   55.0e6,    55.0e6,    55.0e6},	// 50MHz
		{   1.25e6,  27.5e6,   55.0e6,   110.0e6,   220.0e6}	// 200MHz
	};
	max_frequency = frequency[diplexer-RF_PORT_DIPLEXER_7MHZ][filter-RF_PORT_FILTER_BP_1MHZ];
}
/******************************************************
 * RFNH_DATA::GetDiamondCableLoss
 ********************************************************/
double RFNH_DATA::GetDiamondCableLoss(const double &frequency)
{
    double step = diamond10_cable_loss_step_freq;
    double start = diamond10_cable_loss_start_freq;
    
    if(frequency<start)
        return(diamond10_cable_loss[0]);
    
    int idxBefore = (int) floor((frequency-start)/step);
    int idxAfter =  (int) ceil((frequency-start)/step);    
    int elements =  sizeof(diamond10_cable_loss)/sizeof(diamond10_cable_loss[0]);

    if(idxBefore>=elements || idxAfter >=elements)
        return(diamond10_cable_loss[elements-1]);
    
    if(idxBefore==idxAfter)
        return(diamond10_cable_loss[idxAfter]);

    double s = (diamond10_cable_loss[idxAfter]-diamond10_cable_loss[idxBefore])/(((double)idxAfter*step + start)-((double)idxBefore*step + start));
    return(((frequency-((double)idxBefore*step + start))*s)+diamond10_cable_loss[idxBefore]);
}

/******************************************************
 * RFNH_DATA::GetDiamondXCableLoss
 ********************************************************/
double RFNH_DATA::GetDiamondXCableLoss(const double &frequency)
{
    double step = diamondX_cable_loss_step_freq;
    double start = diamondX_cable_loss_start_freq;
    
    if(frequency<start)
        return(diamondX_cable_loss[0]);
    
    int idxBefore = (int) floor((frequency-start)/step);
    int idxAfter =  (int) ceil((frequency-start)/step);    
    int elements =  sizeof(diamondX_cable_loss)/sizeof(diamondX_cable_loss[0]);

    if(idxBefore>=elements || idxAfter >=elements)
        return(diamondX_cable_loss[elements-1]);
    
    if(idxBefore==idxAfter)
        return(diamondX_cable_loss[idxAfter]);

    double s = (diamondX_cable_loss[idxAfter]-diamondX_cable_loss[idxBefore])/(((double)idxAfter*step + start)-((double)idxBefore*step + start));
    return(((frequency-((double)idxBefore*step + start))*s)+diamondX_cable_loss[idxBefore]);
}
