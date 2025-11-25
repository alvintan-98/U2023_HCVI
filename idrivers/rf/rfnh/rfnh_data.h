/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef RFNH_DATA_H
#define RFNH_DATA_H

#include <UnisonDiag.h>

struct RFNH_RECV_PATH
{
  RFNHRecvGainS gain;
  RFNHRecvDiscS disc;
  RFNHRecvFEPathS FEpath;
  RFNHRecvIFFilterS IFfilter;
  bool unknown;
};



namespace UTL
{
  // current measure info
  struct RFNH_MEASURE_DATA
  {
    double          sample_rate;
    unsigned int   samples;
    unsigned short  bin;
    double          if_frequency;
  };

  /******************************************
   *  SCALAR MEASURE
   *********************************************/
  // # of resolution bandwidths
  const unsigned short RFNH_RESOLUTION_BANDWIDTHS = 8;

  // # of frequencies for scalar measure
  const unsigned short RFNH_SCALAR_MEASURE_FREQUENCIES = 6;

  // # of levels for scalar measure
  const unsigned short RFNH_SCALAR_MEASURE_LEVELS = 7;
  /*************************************************************
   * DIGITIZER
   ***********************************************************/
  // digital filter size
  const unsigned short RFNH_FILTER_SAMPLES = 192;
  // max digitizer converter rate
  //BOB  const double RFNH_DIG_MAX_CONVERTER_RATE = 105e6;

  // digitizer sample rate for undersampling (factor 3)
  //BOBconst double RFNH_DIG_UNDERSAMPLING_RATE = 315e6;

  // frequency limit for using the thru path on the MSB
  const double RFNH_DIG_THRU_PATH_LIMIT = 50e6;

  /********************************************************
   * INLINES
   ***********************************************************/
  // undersampling factor (1, 3 or 5)
  //BOB inline unsigned short RFNH_UNDERSAMPLING_FACTOR(const double rate) { return (rate > RFNH_DIG_UNDERSAMPLING_RATE ? 5 : (rate > RFNH_DIG_MAX_CONVERTER_RATE ? 3 : 1)); }


  class RFNH_DATA
  {
  public:
    // returns measure data
    static RFNH_MEASURE_DATA GetMeasureData(const unsigned short index);

    // returns all digitizer data based on resolution bandwidth
    static RFNH_MEASURE_DATA GetMeasureData(const double band);
    
    // returns resolution bandwidth in Hz
    static double GetResolutionBandwidth(const unsigned short index);
    
    // returns min/max frequencies for filetr/diplexer combination
    static void GetFilterFrequencyLimits(const RF_PORT_FILTER filter, const RF_PORT_DIPLEXER diplexer, double& min_frequency, double& max_frequency);

    // returns the receive path based on level and performance
    static RFNH_RECV_GAIN GetMeasurePath (const double level,  const bool linearity = true);


    static double GetMeasureNomGain (const RFNH_RECV_GAIN path, const double frequency);

    static double GetDiamondCableLoss(const double &frequency);
    static double GetDiamondXCableLoss(const double &frequency);

  private:

#define RFNH_MAX_RECV_FREQ_INDEX  60
enum NOM_GAIN_INDEX
  {
    TT=0,
    GT,
    TG,
    GG,
    NUM_PATHS
  };
    
    static float nom_rx_gain[RFNH_MAX_RECV_FREQ_INDEX][NUM_PATHS];//Contains nominal gain for a given path at a given frequency
    static float high_linearity_recv_path_limits[NUM_PATHS][2];//Contains low[0] hi[1] recv limits for each path in high linearity mode 
    static float high_snr_recv_path_limits[NUM_PATHS][2];//Contains low[0] hi[1] recv limits for each path in high snr mode 
    static float high_linearity_src_path_limits[NUM_PATHS][2];//Contains low[0] hi[1] source limits for each path in high linearity mode 
    static float high_snr_src_path_limits[NUM_PATHS][2];//Contains low[0] hi[1] sourcelimits for each path in high snr mode 
    static float diamond10_cable_loss_start_freq;
    static float diamond10_cable_loss_step_freq;
    static float diamond10_cable_loss[1601];

    static float diamondX_cable_loss_start_freq;
    static float diamondX_cable_loss_step_freq;
    static float diamondX_cable_loss[1601];
  };
}
#endif

