//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmBoard.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// 2007-04-03 jvf   SPR 113322 - created
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef DctmBoard_H
#define DctmBoard_H


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <math.h>
#include <stdarg.h>

#include "TraceMessage.h"
#include "TestHeadBoard.h"
#include "GDctm.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// board
#define DCTM_RESOURCES_PER_CHANNEL                  4
#define DCTM_CHANNELS_PER_SLOT                      4
#define DCTM_SLOTS_PER_CRATE                        16
#define DCTM_MAX_RESOURCES                          (DCTM_RESOURCES_PER_CHANNEL * DCTM_CHANNELS_PER_SLOT * DCTM_SLOTS_PER_CRATE * 4)
#define DCTM_HS_KEY                                 0xF3597BD1                    
                                                                                  
// ac                                                                             
#define DCTM_ASRC_HARMONICS                         9                            
#define DCTM_ASRC_WAVES_NUM                         11
                                                                        
// calibration                                                          
// dc source                                                            
#define DCTM_CAL_DSRC_LINEARITY_STEPS               512                           
#define DCTM_CAL_DSRC_GAIN_NOM                      1.0                           
#define DCTM_CAL_DSRC_OFFSET_NOM                    0.0                           
#define DCTM_CAL_DSRC_MATCH_GAIN_NOM                1.0                           
#define DCTM_CAL_DSRC_LINEARITY_NOM                 0.0                           
#define DCTM_CAL_DSRC_OFFSET_GAIN_NOM               1.0                           
#define DCTM_CAL_DSRC_OFFSET_OFFSET_NOM             0.0                           
#define DCTM_CAL_DSRC_CMRR_CODE_NOM                 0x800                         // mid scale
#define DCTM_CAL_DSRC_COARSE_OVERHEAD               1.023984375                   // (2.75kOhm / 500Ohm) x (4.096V / 22.0V) x (2^16-1 / 2^16)
#define DCTM_CAL_DSRC_MATCH_FACTOR                  248                           // 124kOhm / 500Ohm
// dc measure                                                                     
#define DCTM_CAL_DMSR_GAIN_NOM                      1.0                           
#define DCTM_CAL_DMSR_OFFSET_NOM                    0.0                           
#define DCTM_CAL_DMSR_CM_GAIN_NOM                   0.0                           
// dc                                               
#define DCTM_CAL_DC_TEMP_SET_POINT_NOM              0.0                           // should never be used (always turn servo off)
// ac source                                        
#define DCTM_ASRC_FREQ_NOM                          1e3
#define DCTM_CAL_ASRC_GAIN_NOM                      1.0
#define DCTM_CAL_ASRC_OFFSET_NOM                    0.0
#define DCTM_CAL_ASRC_PHASE_NOM                     0.0
#define DCTM_CAL_ASRC_HARMONIC_GAIN_NOM             1.0
#define DCTM_CAL_ASRC_HARMONIC_PHASE_NOM            0.0
#define DCTM_CAL_ASRC_HARMONIC_CORRECTION_GAIN_NOM  1.0
#define DCTM_CAL_ASRC_HARMONIC_CORRECTION_PHASE_NOM 0.0
#define DCTM_CAL_ASRC_OFFSET_GAIN_NOM               1.0
#define DCTM_CAL_ASRC_OFFSET_OFFSET_NOM             0.0
#define DCTM_CAL_ASRC_CMRR_CODE_NOM                 0x0800
#define DCTM_CAL_ASRC_NOTCH_1KHZ_NOM                1000.0
#define DCTM_CAL_ASRC_NOTCH_10KHZ_NOM               10000.0
#define DCTM_CAL_ASRC_NOTCH_GAIN_NOM                1.0
#define DCTM_CAL_ASRC_NOTCH_PHASE_NOM               0.0
// ac measure                                       
#define DCTM_CAL_AMSR_DIRECT_GAIN_NOM               1.0
#define DCTM_CAL_AMSR_DIRECT_OFFSET_NOM             0.0
#define DCTM_CAL_AMSR_DIRECT_PHASE_NOM              0.0
#define DCTM_CAL_AMSR_NULL_GAIN_NOM                 1.0
#define DCTM_CAL_AMSR_NULL_OFFSET_NOM               0.0
#define DCTM_CAL_AMSR_NULL_PHASE_NOM                0.0

                                          
// constraints                                                          
// dc                                                                   
#define DCTM_DC_SELF_TEST_PERIOD_MIN                2.0e-6                        // 2us
#define DCTM_DC_SELF_TEST_PERIOD_MAX                16.0                          // 16s
#define DCTM_DC_SELF_TEST_TRIGGERS_MIN              1                             // 1
#define DCTM_DC_SELF_TEST_TRIGGERS_MAX              DCTM_DMSR_POINTS_MAX          // 2M
// dc source                                                                      
#define DCTM_DSRC_OFFSET_MIN                        -11.0                         // -11V
#define DCTM_DSRC_OFFSET_MAX                        +11.0                         // 11V
#define DCTM_DSRC_RANGE_MIN                         -11.0                         // -11V
#define DCTM_DSRC_RANGE_MAX                         +11.0                         // 11V
#define DCTM_DSRC_STEP_MIN                          -11.0                         // -11V
#define DCTM_DSRC_STEP_MAX                          +11.0                         // 11V
#define DCTM_DSRC_STEPS_MIN                         0                             // 0
#define DCTM_DSRC_STEPS_MAX                         16777216                      // 16M
// dc measure                                                                     
#define DCTM_DMSR_DELAY_MIN                         0.0                           // 0s
#define DCTM_DMSR_DELAY_MAX                         1.0                           // 1s
#define DCTM_DMSR_POINTS_MIN                        1                             // 1 16bit word
#define DCTM_DMSR_POINTS_MAX                        2097152                       // 2M x 16bit words
#define DCTM_DMSR_RANGE_MIN                         -11.0                         // -11V
#define DCTM_DMSR_RANGE_MAX                         +11.0                         // 11V
#define DCTM_DMSR_SAMPLES_MIN                       1                             // 1 16bit word
#define DCTM_DMSR_SAMPLES_MAX                       DCTM_DMSR_POINTS_MAX          // 2M x 16bit words
// ac source                                                                      
#define DCTM_ASRC_AMPLITUDE_MIN                     0.0                           // 0V
#define DCTM_ASRC_AMPLITUDE_MAX                     +11.0                         // 11V
#define DCTM_ASRC_DIFFERENTIAL_OFFSET_MIN           -11.0                         // -11V 
#define DCTM_ASRC_DIFFERENTIAL_OFFSET_MAX           +11.0                         // 11V 
#define DCTM_ASRC_FREQUENCY_MIN                     0.0                           // 0Hz
#define DCTM_ASRC_FREQUENCY_MAX                     50e3                          // 50kHz                     
#define DCTM_ASRC_OFFSET_MIN                        -10.0                         // -10V 
#define DCTM_ASRC_OFFSET_MAX                        +10.0                         // 10V 
#define DCTM_ASRC_PHASE_MIN                         -(4.0*atan(1.0))              // -PI           
#define DCTM_ASRC_PHASE_MAX                         +(4.0*atan(1.0))              // +PI
// ac measure                                                                   
#define DCTM_AMSR_DELAY_MIN                         0.0                           // 0s
#define DCTM_AMSR_DELAY_MAX                         10.0                          // 10s
#define DCTM_AMSR_RANGE_MIN                         -16.0                         // -16V 
#define DCTM_AMSR_RANGE_MAX                         +16.0                         // 16V 
#define DCTM_AMSR_SAMPLE_RATE_MIN                   500e3                         // 500kHz  
#define DCTM_AMSR_SAMPLE_RATE_MAX                   1e6                           // 1MHz                     
#define DCTM_AMSR_POINTS_MIN                        1                             // 1
#define DCTM_AMSR_POINTS_MAX                        16777216                      // 16M
#define DCTM_AMSR_UTP_AVERAGE_MIN                   1                             // 1 (default)
#define DCTM_AMSR_UTP_AVERAGE_MAX                   16384                         // 16K (2^14)


#ifdef __cplusplus // Required for compatibility with Solaris


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// STRUCTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
struct DctmHardwareStatusChannel
{
  // dc
  unsigned long long        dc_relays;                    // channel based relays status (will be combined with board based ones up to 64 total)
  unsigned long long        dc_relays_forced;             // channel based relays forced by command (some structure as above)
                                                          
  // dc source                                            
  DCTM_DSRC_COARSE_DAC      dsrc_coarse_dac;              // dac1 or dac2 (see enum)
  DCTM_DSRC_CONN            dsrc_connection;              // see enum
  DCTM_DSRC_DIFF_MODE       dsrc_diff_mode;               // pseudo or full (see enum)
  double                    dsrc_offset;                  // +/-11V
  DCTM_DSRC_OFFSET_MODE     dsrc_offset_mode;             // DAC or GND (see enum)
  DCTM_DSRC_FINE_BUCK       dsrc_fine_buck;               // on or off (see enum)
  DCTM_DSRC_RANGE           dsrc_range;                   // +/-11V, +/-5.5V, +/-2.75V or +/-1.375V (see enum)
  unsigned int             dsrc_self_test_triggers;      // # triggers of the self test trigger
  double                    dsrc_self_test_period;        // period in s of the self test trigger
  double                    dsrc_start;                   // +/-11V
  double                    dsrc_step;                    // +/-11V
  unsigned int             dsrc_steps;                   // 0 - 4M
  DCTM_DSRC_TRIGGER         dsrc_trigger;                 // cpu, sync or self (see enum)
  DCTM_DSRC_WAVEFORM        dsrc_waveform;                // dc, ramp or triangle (see enum)
                                                          
  // dc measure                                           
  DCTM_DMSR_CAPTURE_MODE    dmsr_capture_mode;            // average or acquire (see enum)
  DCTM_DMSR_CONN            dmsr_connection;              // see enum
  double                    dmsr_delay;                   // 0 to 1.9ms
  DCTM_DMSR_FILTER          dmsr_filter;                  // None or 200kHz Lowpass
  DCTM_DMSR_MODE            dmsr_mode;                    // see enum
  unsigned int             dmsr_points;                  // 1 to 2M
  DCTM_DMSR_RANGE           dmsr_range;                   // +/-11V, +/-200mV, +/-100mV or +/-20mV
  unsigned int             dmsr_samples;                 // 1 to 2M
  unsigned int             dmsr_self_test_triggers;      // # triggers of the self test trigger
  double                    dmsr_self_test_period;        // period in s of the self test trigger
  DCTM_DMSR_TRIGGER         dmsr_trigger;                 // cpu, sync or self (see enum)
                                                          
  // ac                                                   
  unsigned long long        ac_relays;                    // channel based relays status (will be combined with board based ones up to 64 total)
  unsigned long long        ac_relays_forced;             // channel based relays forced by command (some structure as above)
                                                          
  // ac source                                            
  double                    asrc_amplitude[11];           // +/-11V
  DCTM_ASRC_CONFIG          asrc_config;                  // see enum
  DCTM_ASRC_CONN_OUT        asrc_connection;              // see enum
  double                    asrc_differential_offset;     // +/-11V
  DCTM_ASRC_DAC             asrc_differential_offset_dac; // sine or correction
  double                    asrc_frequency[11];           // 0Hz to 50kHz
  unsigned int             asrc_interval;                // 1+
  bool                      asrc_mute[DCTM_ASRC_DAC_NUM]; // dac mute
  double                    asrc_offset;                  // +/-5.5V
  double                    asrc_phase[11];               // -PI/+PI
  DCTM_ASRC_RANGE           asrc_range;                   // +/-11V, +/-5.5V, +/-2.75V or +/-1.375V (see enum)
  bool                      asrc_running;                 // true/false
  DCTM_ASRC_TRIGGER         asrc_trigger;                 // cpu or sync (see enum)
  DCTM_ASRC_WAVEFORM        asrc_waveform;                // sine or square (see enum)
  DCTM_ASRC_DAC             asrc_waveform_dac[11];        // dac selection
                                                          
  // ac measure                                           
  DCTM_AMSR_CONFIG          amsr_config;                  // see enum
  DCTM_AMSR_CONN            amsr_connection;              // see enum
  DCTM_AMSR_CLOCK           amsr_clock;                   // see enum
  bool                      amsr_wait_marker;             // true/false
  double                    amsr_delay;                   // 0.0 to 10s (30ns resolution)
  DCTM_AMSR_FILTER          amsr_filter;                  // None or 200kHz Lowpass
  DCTM_AMSR_RANGE           amsr_range;                   // +/-8.0V, +/-0.8V or +/-0.08V
  DCTM_AMSR_MODE            amsr_mode;                    // see enum
  unsigned int             amsr_points;                  // 1 to 16777216
  unsigned int             amsr_points_saved;            // # of samples from last capture
  double                    amsr_frequency;               // frequency frequency in Hz for direct mode
  DCTM_AMSR_TRIGGER         amsr_trigger;                 // cpu or sync (see enum)
  unsigned short            amsr_utp_average;             // 1 to 16384
  unsigned short            amsr_utp_average_saved;       // 1 to 16384
};

struct DctmHardwareStatus
{
  bool                      ac_present;                       // AC board is present
  unsigned long long        ac_relays;                        // AC board based relays status (will be combined with channel based ones up to 64 total)
  unsigned long long        ac_relays_forced;                 // AC board based relays forced by command (some structure as above)
  double                    amsr_sample_rate;                 // 500kHz - 1MHz
  unsigned short            baseline;                         // hardware baseline
  unsigned long long        dc_relays;                        // DC board based relays status (will be combined with channel based ones up to 64 total)
  unsigned long long        dc_relays_forced;                 // DC board based relays forced by command (some structure as above)
  StiFlashHeader            eeprom_header[DCTM_STAGE_NUM];    // FPGA revisions
  unsigned short            fpga_revision[DCTM_STAGE_NUM];    // FPGA revisions
  unsigned short            selected_channel;                 // selected channel
  DCTM_TEST_POINT_SELECTION test_point[DCTM_TEST_POINT_NUM];  // test point selection
  float                     cal_age;                          // time elapsed since last calibration
  bool                      cal_status[DCTM_CAL_MODE_NUM];    // calibration status per mode
  float                     cal_interval[DCTM_CAL_MODE_NUM];  // calibration interval per mode

  DctmHardwareStatusChannel channel[DCTM_CHANNELS_PER_SLOT];
  int                       m_key;
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASSES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmCalibration
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
class INVENTORY_API DctmCalibration : public CObject
{
  public: 

    // ##### constructor and destructor #####
    DctmCalibration ();


    virtual ~DctmCalibration ()
      {}


    // ##### copy method #####
    DctmCalibration& operator = (const DctmCalibration&);


    // ##### serialization methods #####
    void Serialize (CArchive& ar);

    void SerializeTextOut (CStdioFile& outFile);

    int SerializeTextIn (CStdioFile& inFile);


    // ##### dc source methods #####
    // gain
    void SetDCSrcGain (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range, double gain)
      { m_dsrc_gain[pin-1][diff][range] = gain; }
    double GetDCSrcGain (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range) const
      { return m_dsrc_gain[pin-1][diff][range]; }

    // user gain (not saved in file)
    void SetDCSrcGainUser (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range, double gain)
      { m_dsrc_gain_user[pin-1][diff][range] = gain; }
    double GetDCSrcGainUser (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range) const
      { return m_dsrc_gain_user[pin-1][diff][range]; }

    // offset
    void SetDCSrcOffset (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range, double offset)
      { m_dsrc_offset[pin-1][diff][range] = offset; }
    double GetDCSrcOffset (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range) const
      { return m_dsrc_offset[pin-1][diff][range]; }

    // user offset (not saved in file)
    void SetDCSrcOffsetUser (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range, double offset)
      { m_dsrc_offset_user[pin-1][diff][range] = offset; }
    double GetDCSrcOffsetUser (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range) const
      { return m_dsrc_offset_user[pin-1][diff][range]; }

    // match gain
    void SetDCSrcMatchGain (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range, double match_gain)
      { m_dsrc_match_gain[pin-1][diff][range] = match_gain; }
    double GetDCSrcMatchGain (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range) const
      { return m_dsrc_match_gain[pin-1][diff][range]; }

    // linearity
    void SetDCSrcLinearity (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range, unsigned short step, double linearity)
      { m_dsrc_linearity[pin-1][diff][range][step] = linearity; }
    double GetDCSrcLinearity (UINT pin, DCTM_DSRC_DIFF_MODE diff, DCTM_DSRC_RANGE range, unsigned short step) const
      { return m_dsrc_linearity[pin-1][diff][range][step]; }

    // offset gain
    void SetDCSrcOffsetGain (UINT pin, DCTM_DSRC_DIFF_MODE diff, double gain)
      { m_dsrc_offset_gain[pin-1][diff] = gain; }
    double GetDCSrcOffsetGain (UINT pin, DCTM_DSRC_DIFF_MODE diff) const
      { return m_dsrc_offset_gain[pin-1][diff]; }

    // offset offset
    void SetDCSrcOffsetOffset (UINT pin, DCTM_DSRC_DIFF_MODE diff, double offset)
      { m_dsrc_offset_offset[pin-1][diff] = offset; }
    double GetDCSrcOffsetOffset (UINT pin, DCTM_DSRC_DIFF_MODE diff) const
      { return m_dsrc_offset_offset[pin-1][diff]; }

    // CMRR code
    void SetDCSrcCMRRCode (UINT pin, DCTM_DSRC_DIFF_MODE diff, unsigned short code)
      { m_dsrc_cmrr_code[pin-1][diff] = code; }
    unsigned short GetDCSrcCMRRCode (UINT pin, DCTM_DSRC_DIFF_MODE diff) const
      { return m_dsrc_cmrr_code[pin-1][diff]; }

    // coarse overhead
    double GetDCSrcCoarseOverhead () const
      { return DCTM_CAL_DSRC_COARSE_OVERHEAD; }

    // match factor
    double GetDCSrcMatchFactor () const
      { return DCTM_CAL_DSRC_MATCH_FACTOR; }


    // ##### dc measure methods #####
    // gain
    void SetDCMsrGain (UINT pin, DCTM_DMSR_SIDE side, DCTM_DMSR_RANGE range, double gain)
      { m_dmsr_gain[pin-1][side][range] = gain; }
    double GetDCMsrGain (UINT pin, DCTM_DMSR_SIDE side, DCTM_DMSR_RANGE range) const
      { return m_dmsr_gain[pin-1][side][range]; }

    // offset
    void SetDCMsrOffset (UINT pin, DCTM_DMSR_SIDE side, DCTM_DMSR_RANGE range, double offset)
      { m_dmsr_offset[pin-1][side][range] = offset; }
    double GetDCMsrOffset (UINT pin, DCTM_DMSR_SIDE side, DCTM_DMSR_RANGE range) const
      { return m_dmsr_offset[pin-1][side][range]; }

    // common mode gain
    void SetDCMsrCommonModeGain (UINT pin, DCTM_DMSR_SIDE side, DCTM_DMSR_RANGE range, double cm_gain)
      { m_dmsr_cm_gain[pin-1][side][range] = cm_gain; }
    double GetDCMsrCommonModeGain (UINT pin, DCTM_DMSR_SIDE side, DCTM_DMSR_RANGE range) const
      { return m_dmsr_cm_gain[pin-1][side][range]; }



    // ##### dc methods #####
    // temperature set point
    void SetDCTemperatureSetPoint (double temp_set_point)
      { m_dc_temp_set_point = temp_set_point; }
    double GetDCTemperatureSetPoint () const
      { return m_dc_temp_set_point; }


    // ##### ac source methods #####
    // cal frequency
    void SetACSrcFrequency (unsigned short index, double frequency)
      { m_asrc_frequency[index] = frequency; }
    double GetACSrcFrequency (unsigned short index) const
      { return m_asrc_frequency[index]; }
    unsigned short GetACSrcFrequencyIndex (double frequency) const
      { short n = 0; while(frequency > m_asrc_frequency[n+1] && n < (DCTM_ASRC_FREQ_NUM - 2)) n++; return n; }

    // sine generator DAC gain
    void SetACSrcGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, unsigned short frequency, double gain)
      { m_asrc_gain[pin-1][range][(DCTM_ASRC_CAL_CONN)connection][frequency] = gain; }
    void SetACSrcGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short frequency, double gain)
      { m_asrc_gain[pin-1][range][connection][frequency] = gain; }
    double GetACSrcGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, unsigned short frequency) const
      { return m_asrc_gain[pin-1][range][(DCTM_ASRC_CAL_CONN)connection][frequency]; }
    double GetACSrcGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short frequency) const
      { return m_asrc_gain[pin-1][range][connection][frequency]; }

    // sine generator DAC offset
    void SetACSrcOffset (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, unsigned short frequency, double offset)
      { m_asrc_offset[pin-1][range][(DCTM_ASRC_CAL_CONN)connection][frequency] = offset; }
    void SetACSrcOffset (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short frequency, double offset)
      { m_asrc_offset[pin-1][range][connection][frequency] = offset; }
    double GetACSrcOffset (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, unsigned short frequency) const
      { return m_asrc_offset[pin-1][range][(DCTM_ASRC_CAL_CONN)connection][frequency]; }
    double GetACSrcOffset (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short frequency) const
      { return m_asrc_offset[pin-1][range][connection][frequency]; }

    // sine generator DAC phase
    void SetACSrcPhase (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, unsigned short frequency, double phase)
      { m_asrc_phase[pin-1][range][(DCTM_ASRC_CAL_CONN)connection][frequency] = phase; }
    void SetACSrcPhase (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short frequency, double phase)
      { m_asrc_phase[pin-1][range][connection][frequency] = phase; }
    double GetACSrcPhase (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, unsigned short frequency) const
      { return m_asrc_phase[pin-1][range][(DCTM_ASRC_CAL_CONN)connection][frequency]; }
    double GetACSrcPhase (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short frequency) const
      { return m_asrc_phase[pin-1][range][connection][frequency]; }

    // correction DAC gain
    void SetACSrcHarmonicGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, unsigned short frequency, unsigned short harmonic, double gain)
      { m_asrc_harmonic_gain[pin-1][range][(DCTM_ASRC_CAL_CONN)connection][frequency][harmonic] = gain; }
    void SetACSrcHarmonicGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short frequency, unsigned short harmonic, double gain)
      { m_asrc_harmonic_gain[pin-1][range][connection][frequency][harmonic] = gain; }
    double GetACSrcHarmonicGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short frequency, unsigned short harmonic) const
      { return m_asrc_harmonic_gain[pin-1][range][connection][frequency][harmonic]; }

    // correction DAC phase
    void SetACSrcHarmonicPhase (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, unsigned short frequency, unsigned short harmonic, double phase)
      { m_asrc_harmonic_phase[pin-1][range][(DCTM_ASRC_CAL_CONN)connection][frequency][harmonic] = phase; }
    void SetACSrcHarmonicPhase (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short frequency, unsigned short harmonic, double phase)
      { m_asrc_harmonic_phase[pin-1][range][connection][frequency][harmonic] = phase; }
    double GetACSrcHarmonicPhase (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short frequency, unsigned short harmonic) const
      { return m_asrc_harmonic_phase[pin-1][range][connection][frequency][harmonic]; }

    // correction DAC correction gain
    void SetACSrcHarmonicCorrectionGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, DCTM_ASRC_NOTCH notch, DCTM_ASRC_AMPLITUDE amplitude, unsigned short harmonic, double gain)
      { m_asrc_harmonic_correction_gain[pin-1][range][(DCTM_ASRC_CAL_CONN)connection][notch][amplitude][harmonic] = gain; }
    void SetACSrcHarmonicCorrectionGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, DCTM_ASRC_NOTCH notch, DCTM_ASRC_AMPLITUDE amplitude, unsigned short harmonic, double gain)
      { m_asrc_harmonic_correction_gain[pin-1][range][connection][notch][amplitude][harmonic] = gain; }
    double GetACSrcHarmonicCorrectionGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, DCTM_ASRC_NOTCH notch, DCTM_ASRC_AMPLITUDE amplitude, unsigned short harmonic) const
      { return m_asrc_harmonic_correction_gain[pin-1][range][connection][notch][amplitude][harmonic]; }

    // correction DAC correction phase
    void SetACSrcHarmonicCorrectionPhase (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, DCTM_ASRC_NOTCH notch, DCTM_ASRC_AMPLITUDE amplitude, unsigned short harmonic, double phase)
      { m_asrc_harmonic_correction_phase[pin-1][range][(DCTM_ASRC_CAL_CONN)connection][notch][amplitude][harmonic] = phase; }
    void SetACSrcHarmonicCorrectionPhase (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, DCTM_ASRC_NOTCH notch, DCTM_ASRC_AMPLITUDE amplitude, unsigned short harmonic, double phase)
      { m_asrc_harmonic_correction_phase[pin-1][range][connection][notch][amplitude][harmonic] = phase; }
    double GetACSrcHarmonicCorrectionPhase (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, DCTM_ASRC_NOTCH notch, DCTM_ASRC_AMPLITUDE amplitude, unsigned short harmonic) const
      { return m_asrc_harmonic_correction_phase[pin-1][range][connection][notch][amplitude][harmonic]; }

    // common mode offset DAC gain
    void SetACSrcOffsetGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, double gain)
      { m_asrc_offset_gain[pin-1][range][(DCTM_ASRC_CAL_CONN)connection] = gain; }
    void SetACSrcOffsetGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, double gain)
      { m_asrc_offset_gain[pin-1][range][connection] = gain; }
    double GetACSrcOffsetGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection) const
      { return m_asrc_offset_gain[pin-1][range][(DCTM_ASRC_CAL_CONN)connection]; }
    double GetACSrcOffsetGain (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection) const
      { return m_asrc_offset_gain[pin-1][range][connection]; }

    // common mode offset DAC offset
    void SetACSrcOffsetOffset (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, double offset)
      { m_asrc_offset_offset[pin-1][range][(DCTM_ASRC_CAL_CONN)connection] = offset; }
    void SetACSrcOffsetOffset (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, double offset)
      { m_asrc_offset_offset[pin-1][range][connection] = offset; }
    double GetACSrcOffsetOffset (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection) const
      { return m_asrc_offset_offset[pin-1][range][(DCTM_ASRC_CAL_CONN)connection]; }
    double GetACSrcOffsetOffset (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection) const
      { return m_asrc_offset_offset[pin-1][range][connection]; }

    // common mode rejection ration DAC code
    void SetACSrcCMRRCode (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CONN connection, unsigned short code)
      { m_asrc_cmrr_code[pin-1][range][(DCTM_ASRC_CAL_CONN)connection] = code; }
    void SetACSrcCMRRCode (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection, unsigned short code)
      { m_asrc_cmrr_code[pin-1][range][connection] = code; }
    unsigned short GetACSrcCMRRCode (UINT pin, DCTM_ASRC_RANGE range, DCTM_ASRC_CAL_CONN connection) const
      { return m_asrc_cmrr_code[pin-1][range][connection]; }

    // notch filter frequency
    void SetACSrcNotchFrequency (DCTM_ASRC_NOTCH filter, DCTM_ASRC_DIRECTION direction, double frequency)
      { m_asrc_notch_frequency[filter][direction] = frequency; }
    double GetACSrcNotchFrequency (DCTM_ASRC_NOTCH filter, DCTM_ASRC_DIRECTION direction) const 
      { return m_asrc_notch_frequency[filter][direction]; }

    // notch filter gain
    void SetACSrcNotchGain (UINT pin, DCTM_ASRC_NOTCH filter, DCTM_ASRC_DIRECTION direction, unsigned short harmonic, double gain)
      { m_asrc_notch_gain[pin-1][filter][direction][harmonic] = gain; }
    double GetACSrcNotchGain (UINT pin, DCTM_ASRC_NOTCH filter, DCTM_ASRC_DIRECTION direction, unsigned short harmonic) const
      { return m_asrc_notch_gain[pin-1][filter][direction][harmonic]; }

    // notch filter phase
    void SetACSrcNotchPhase (UINT pin, DCTM_ASRC_NOTCH filter, DCTM_ASRC_DIRECTION direction, unsigned short harmonic, double phase)
      { m_asrc_notch_phase[pin-1][filter][direction][harmonic] = phase; }
    double GetACSrcNotchPhase (UINT pin, DCTM_ASRC_NOTCH filter, DCTM_ASRC_DIRECTION direction, unsigned short harmonic) const
      { return m_asrc_notch_phase[pin-1][filter][direction][harmonic]; }


    // ##### ac measure methods #####
    // cal frequency direct
    void SetACMsrFrequencyDirect (unsigned short index, double frequency)
      { m_amsr_frequency_direct[index] = frequency; }
    double GetACMsrFrequencyDirect (unsigned short index) const
      { return m_amsr_frequency_direct[index]; }
    unsigned short GetACMsrFrequencyDirectIndex (double frequency) const
      { short n = 0; while(frequency > m_amsr_frequency_direct[n+1] && n < (DCTM_AMSR_FREQ_DIRECT_NUM - 2)) n++; return n; }

    // cal frequency null
    void SetACMsrFrequencyNull (unsigned short index, double frequency)
      { m_amsr_frequency_null[index] = frequency; }
    double GetACMsrFrequencyNull (unsigned short index) const
      { return m_amsr_frequency_null[index]; }
    unsigned short GetACMsrFrequencyNullIndex (double frequency) const
      { short n = 0; while(frequency > m_amsr_frequency_null[n+1] && n < (DCTM_AMSR_FREQ_NULL_NUM - 2)) n++; return n; }

    // direct gain
    void SetACMsrDirectGain (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_DIRECT connection, unsigned short frequency, double gain)
      { m_amsr_direct_gain[pin-1][range][filter][connection][frequency] = gain; }
    double GetACMsrDirectGain (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_DIRECT connection, unsigned short frequency) const
      { return m_amsr_direct_gain[pin-1][range][filter][connection][frequency]; }

    // direct offset
    void SetACMsrDirectOffset (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_DIRECT connection, unsigned short frequency, double offset)
      { m_amsr_direct_offset[pin-1][range][filter][connection][frequency] = offset; }
    double GetACMsrDirectOffset (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_DIRECT connection, unsigned short frequency) const
      { return m_amsr_direct_offset[pin-1][range][filter][connection][frequency]; }

    // direct phase
    void SetACMsrDirectPhase (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_DIRECT connection, unsigned short frequency, double phase)
      { m_amsr_direct_phase[pin-1][range][filter][connection][frequency] = phase; }
    double GetACMsrDirectPhase (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_DIRECT connection, unsigned short frequency) const
      { return m_amsr_direct_phase[pin-1][range][filter][connection][frequency]; }

    // null gain
    void SetACMsrNullGain (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_NULL connection, unsigned short frequency, double gain)
      { m_amsr_null_gain[pin-1][range][filter][connection][frequency] = gain;  }
    double GetACMsrNullGain (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_NULL connection, unsigned short frequency) const
      { return m_amsr_null_gain[pin-1][range][filter][connection][frequency]; }

    // null offset
    void SetACMsrNullOffset (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_NULL connection, unsigned short frequency, double offset)
      { m_amsr_null_offset[pin-1][range][filter][connection][frequency] = offset;  }
    double GetACMsrNullOffset (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_NULL connection, unsigned short frequency) const
      { return m_amsr_null_offset[pin-1][range][filter][connection][frequency]; }

    // null phase
    void SetACMsrNullPhase (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_NULL connection, unsigned short frequency, double phase)
      { m_amsr_null_phase[pin-1][range][filter][connection][frequency] = phase;  }
    double GetACMsrNullPhase (UINT pin, DCTM_AMSR_RANGE range, DCTM_AMSR_FILTER filter, DCTM_AMSR_CONN_NULL connection, unsigned short frequency) const
      { return m_amsr_null_phase[pin-1][range][filter][connection][frequency]; }


  private:

    // dc source cal factors
    double m_dsrc_gain[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_DIFF_MODE_NUM][DCTM_DSRC_RANGE_NUM];
    double m_dsrc_gain_user[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_DIFF_MODE_NUM][DCTM_DSRC_RANGE_NUM];
    double m_dsrc_offset[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_DIFF_MODE_NUM][DCTM_DSRC_RANGE_NUM];
    double m_dsrc_offset_user[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_DIFF_MODE_NUM][DCTM_DSRC_RANGE_NUM];
    double m_dsrc_match_gain[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_DIFF_MODE_NUM][DCTM_DSRC_RANGE_NUM];
    double m_dsrc_linearity[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_DIFF_MODE_NUM][DCTM_DSRC_RANGE_NUM][DCTM_CAL_DSRC_LINEARITY_STEPS];
    double m_dsrc_offset_gain[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_DIFF_MODE_NUM];
    double m_dsrc_offset_offset[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_DIFF_MODE_NUM];
    unsigned short m_dsrc_cmrr_code[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_DIFF_MODE_NUM];

    // dc measure cal factors
    double m_dmsr_gain[DCTM_CHANNELS_PER_SLOT][DCTM_DMSR_SIDE_NUM][DCTM_DMSR_RANGE_NUM];
    double m_dmsr_offset[DCTM_CHANNELS_PER_SLOT][DCTM_DMSR_SIDE_NUM][DCTM_DMSR_RANGE_NUM];
    double m_dmsr_cm_gain[DCTM_CHANNELS_PER_SLOT][DCTM_DMSR_SIDE_NUM][DCTM_DMSR_RANGE_NUM];

    // dc temp cal factor
    double m_dc_temp_set_point;

    // ##### ac source cal factors (22272 factors) #####
    // cal frequency (24 frequencies = 24 factors)
    double m_asrc_frequency[DCTM_ASRC_FREQ_NUM];
    // amplitude gain for sine generator DAC (4 channels x 4 ranges x 2 connections x 24 frequencies = 768 factors)
    double m_asrc_gain[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_RANGE_NUM][DCTM_ASRC_CAL_CONN_NUM][DCTM_ASRC_FREQ_NUM];
    // offset in V for sine generator DAC (4 channels x 4 ranges x 2 connections x 24 frequencies = 768 factors)
    double m_asrc_offset[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_RANGE_NUM][DCTM_ASRC_CAL_CONN_NUM][DCTM_ASRC_FREQ_NUM];
    // phase in radians for sine generator DAC  (4 channels x 4 ranges x 2 connections x 24 frequencies = 768 factors)
    double m_asrc_phase[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_RANGE_NUM][DCTM_ASRC_CAL_CONN_NUM][DCTM_ASRC_FREQ_NUM];
    // amplitude gain for correction DAC (4 channels x 4 ranges x 2 connections x 24 frequencies x 9 harmonics = 6912 factors)
    double m_asrc_harmonic_gain[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_RANGE_NUM][DCTM_ASRC_CAL_CONN_NUM][DCTM_ASRC_FREQ_NUM][DCTM_ASRC_HARMONICS];
    // phase in radians for correction DAC (4 channels x 4 ranges x 2 connections x 24 frequencies x 9 harmonics = 6912 factors)
    double m_asrc_harmonic_phase[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_RANGE_NUM][DCTM_ASRC_CAL_CONN_NUM][DCTM_ASRC_FREQ_NUM][DCTM_ASRC_HARMONICS];
    // amplitude gain for correction DAC (4 channels x 4 ranges x 2 connections x 2 notch filters x 5 amplitudes x 9 harmonics = 2880 factors)
    double m_asrc_harmonic_correction_gain[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_RANGE_NUM][DCTM_ASRC_CAL_CONN_NUM][DCTM_ASRC_NOTCH_CAL_NUM][DCTM_ASRC_AMPLITUDE_NUM][DCTM_ASRC_HARMONICS];
    // phase in radians for correction DAC (4 channels x 4 ranges x 2 connections x 2 notch filters x 5 amplitudes x 9 harmonics = 2880 factors)
    double m_asrc_harmonic_correction_phase[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_RANGE_NUM][DCTM_ASRC_CAL_CONN_NUM][DCTM_ASRC_NOTCH_CAL_NUM][DCTM_ASRC_AMPLITUDE_NUM][DCTM_ASRC_HARMONICS];
    // amplitude gain for common mode offset DAC (4 channels x 4 ranges x 2 connections = 32 factors)
    double m_asrc_offset_gain[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_RANGE_NUM][DCTM_ASRC_CAL_CONN_NUM];
    // offset in V for common mode offset DAC (4 channels x 4 ranges x 2 connections = 32 factors)
    double m_asrc_offset_offset[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_RANGE_NUM][DCTM_ASRC_CAL_CONN_NUM];
    // code for common mode rejection ratio DAC (4 channels x 4 ranges x 2 connections = 32 factors)
    unsigned short m_asrc_cmrr_code[DCTM_CHANNELS_PER_SLOT][DCTM_DSRC_RANGE_NUM][DCTM_ASRC_CAL_CONN_NUM];
    // frequency in Hz for notch filter (4 channels x 2 directions = 8 factors)
    double m_asrc_notch_frequency[DCTM_ASRC_NOTCH_CAL_NUM][DCTM_ASRC_DIRECTION_NUM];
    // amplitude gain for notch filter (4 channels x 2 filters x 2 directions x 9 harmonics = 144 factors)
    double m_asrc_notch_gain[DCTM_CHANNELS_PER_SLOT][DCTM_ASRC_NOTCH_CAL_NUM][DCTM_ASRC_DIRECTION_NUM][DCTM_ASRC_HARMONICS];
    // phase in radians for notch filter (4 channels x 2 filters x 2 directions x 9 harmonics = 144 factors)
    double m_asrc_notch_phase[DCTM_CHANNELS_PER_SLOT][DCTM_ASRC_NOTCH_CAL_NUM][DCTM_ASRC_DIRECTION_NUM][DCTM_ASRC_HARMONICS];

    // ##### ac measure cal factors (12096 factors) #####
    // cal frequency direct (24 frequencies = 24 factors)
    double m_amsr_frequency_direct[DCTM_AMSR_FREQ_DIRECT_NUM];
    // cal frequency null (24 frequencies = 24 factors)
    double m_amsr_frequency_null[DCTM_AMSR_FREQ_NULL_NUM];
    // amplitude gain in direct mode (4 channels x 3 ranges x 2 filters x 4 connections x 24 frequencies= 2304 factors)
    double m_amsr_direct_gain[DCTM_CHANNELS_PER_SLOT][DCTM_AMSR_RANGE_NUM][DCTM_AMSR_FILTER_NUM][DCTM_AMSR_CONN_DIRECT_NUM][DCTM_AMSR_FREQ_NUM];
    // offset in V in direct mode (4 channels x 3 ranges x 2 filters x 4 connections x 24 frequencies = 2304 factors)
    double m_amsr_direct_offset[DCTM_CHANNELS_PER_SLOT][DCTM_AMSR_RANGE_NUM][DCTM_AMSR_FILTER_NUM][DCTM_AMSR_CONN_DIRECT_NUM][DCTM_AMSR_FREQ_NUM];
    // phase in radians in direct mode (4 channels x 3 ranges x 2 filters x 4 connections x 24 frequencies = 2304 factors)
    double m_amsr_direct_phase[DCTM_CHANNELS_PER_SLOT][DCTM_AMSR_RANGE_NUM][DCTM_AMSR_FILTER_NUM][DCTM_AMSR_CONN_DIRECT_NUM][DCTM_AMSR_FREQ_NUM];
    // amplitude gain in null mode (4 channels x 3 ranges x 2 filters x 3 connections x 24 frequencies = 1728 factors)
    double m_amsr_null_gain[DCTM_CHANNELS_PER_SLOT][DCTM_AMSR_RANGE_NUM][DCTM_AMSR_FILTER_NUM][DCTM_AMSR_CONN_NULL_NUM][DCTM_AMSR_FREQ_NUM];
    // offset in V in null mode (4 channels x 3 ranges x 2 filters x 3 connections x 24 frequencies = 1728 factors)
    double m_amsr_null_offset[DCTM_CHANNELS_PER_SLOT][DCTM_AMSR_RANGE_NUM][DCTM_AMSR_FILTER_NUM][DCTM_AMSR_CONN_NULL_NUM][DCTM_AMSR_FREQ_NUM];
    // phase in radians in null mode (4 channels x 3 ranges x 2 filters x 3 connections x 24 frequencies = 1728 factors)
    double m_amsr_null_phase[DCTM_CHANNELS_PER_SLOT][DCTM_AMSR_RANGE_NUM][DCTM_AMSR_FILTER_NUM][DCTM_AMSR_CONN_NULL_NUM][DCTM_AMSR_FREQ_NUM];

    void debug_cal(char *format, ...)
    {
      // format message
      va_list args;
      va_start(args, format);
      char str[200];
      vsprintf(str, format, args);
      va_end(args);
    
      // show message
      StiTraceForEnvision(str);
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmShadow
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
class INVENTORY_API DctmShadow : public CObject
{
  public:                   

    // ##### constructor and destructor #####
    DctmShadow ();


    virtual ~DctmShadow ()
      {}


    // ##### copy method #####
    DctmShadow& operator = (const DctmShadow&);

    DctmHardwareStatus* GetHs (void)
      { return m_hs ? m_hs : &m_altHs; }

    void ResetHs(void);

    // ##### global set methods #####
    void SetBaseline (unsigned short baseline)
      { GetHs()->baseline = baseline; }

    void SetFPGARevision (DCTM_STAGE stage, unsigned short fpga_revision)
      { GetHs()->fpga_revision[stage] = fpga_revision; }

    void SetEEPromHeader (DCTM_STAGE stage, StiFlashHeader eeprom_header)
      { GetHs()->eeprom_header[stage] = eeprom_header; }

    void SetSelectedChannel (unsigned short selected_channel)
      { GetHs()->selected_channel = selected_channel; }

    void SetTestPoint (DCTM_TEST_POINT test_point, DCTM_TEST_POINT_SELECTION selection)
      { GetHs()->test_point[test_point] = selection; }
    
    void SetCalStatus (DCTM_CAL_MODE cal_mode, bool cal_status)
      { GetHs()->cal_status[cal_mode] = cal_status; }

    void SetCalInterval (DCTM_CAL_MODE cal_mode, float cal_interval)
      { GetHs()->cal_interval[cal_mode] = cal_interval; }

    void SetCalAge (float cal_age)
      { GetHs()->cal_age = cal_age; }


    // ##### dc set methods #####
    void SetDCConnect (UINT pin, unsigned long long dc_relays)
      { GetHs()->channel[pin-1].dc_relays_forced |= (dc_relays & ((1LL << DCTM_DC_RELAY_NUM_CHANNEL) - 1LL)); 
        GetHs()->dc_relays_forced |= ((dc_relays >> DCTM_DC_RELAY_NUM_CHANNEL) & ((1LL << DCTM_DC_RELAY_NUM_BOARD) - 1LL)); }

    void SetDCDisconnect (UINT pin, unsigned long long dc_relays)
      { GetHs()->channel[pin-1].dc_relays_forced &= ((~dc_relays) & ((1LL << DCTM_DC_RELAY_NUM_CHANNEL) - 1)); 
        GetHs()->dc_relays_forced &= ((~(dc_relays >> DCTM_DC_RELAY_NUM_CHANNEL)) & ((1LL << DCTM_DC_RELAY_NUM_BOARD) - 1LL)); }

    void SetDCRelays (UINT pin, unsigned long long logic)
      { GetHs()->channel[pin-1].dc_relays = (GetHs()->channel[pin-1].dc_relays_forced | logic) & ((1LL << DCTM_DC_RELAY_NUM_CHANNEL) - 1LL); 
        GetHs()->dc_relays = (GetHs()->dc_relays_forced | (logic >> DCTM_DC_RELAY_NUM_CHANNEL)) & ((1LL << DCTM_DC_RELAY_NUM_BOARD) - 1LL); }


    // ##### dc source set methods #####
    void SetDCSrcCoarseDAC (UINT pin, DCTM_DSRC_COARSE_DAC coarse_dac)
      { GetHs()->channel[pin-1].dsrc_coarse_dac = coarse_dac; }

    void SetDCSrcConnection (UINT pin, DCTM_DSRC_CONN conn)
      { GetHs()->channel[pin-1].dsrc_connection = conn; }

    void SetDCSrcDiffMode (UINT pin, DCTM_DSRC_DIFF_MODE diff_mode)
      { GetHs()->channel[pin-1].dsrc_diff_mode = diff_mode; }

    void SetDCSrcFineBuck (UINT pin, DCTM_DSRC_FINE_BUCK fine_buck)
      { GetHs()->channel[pin-1].dsrc_fine_buck = fine_buck; }

    void SetDCSrcOffset (UINT pin, double offset)
      { GetHs()->channel[pin-1].dsrc_offset = offset; }

    void SetDCSrcOffsetMode (UINT pin, DCTM_DSRC_OFFSET_MODE offset_mode)
      { GetHs()->channel[pin-1].dsrc_offset_mode = offset_mode; }

    void SetDCSrcRange (UINT pin, DCTM_DSRC_RANGE range)
      { GetHs()->channel[pin-1].dsrc_range = range; }

    void SetDCSrcSelfTestPeriod (UINT pin, double self_test_period)
      { GetHs()->channel[pin-1].dsrc_self_test_period = self_test_period; }

    void SetDCSrcSelfTestTriggers (UINT pin, unsigned int self_test_triggers)
      { GetHs()->channel[pin-1].dsrc_self_test_triggers = self_test_triggers; }

    void SetDCSrcStart (UINT pin, double start)
      { GetHs()->channel[pin-1].dsrc_start = start; }

    void SetDCSrcStep (UINT pin, double step)
      { GetHs()->channel[pin-1].dsrc_step = step; }

    void SetDCSrcSteps (UINT pin, unsigned int steps)
      { GetHs()->channel[pin-1].dsrc_steps = steps; }

    void SetDCSrcTrigger (UINT pin, DCTM_DSRC_TRIGGER trigger)
      { GetHs()->channel[pin-1].dsrc_trigger = trigger; }

    void SetDCSrcWaveform (UINT pin, DCTM_DSRC_WAVEFORM waveform)
      { GetHs()->channel[pin-1].dsrc_waveform = waveform; }


    // ##### dc measure set methods #####
    void SetDCMsrCaptureMode (UINT pin, DCTM_DMSR_CAPTURE_MODE mode)
      { GetHs()->channel[pin-1].dmsr_capture_mode = mode; }

    void SetDCMsrConnection (UINT pin, DCTM_DMSR_CONN conn)
      { GetHs()->channel[pin-1].dmsr_connection = conn; }

    void SetDCMsrDelay (UINT pin, double delay)
      { GetHs()->channel[pin-1].dmsr_delay = delay; }

    void SetDCMsrFilter (UINT pin, DCTM_DMSR_FILTER filter)
      { GetHs()->channel[pin-1].dmsr_filter = filter; }

    void SetDCMsrPoints (UINT pin, unsigned int points)
      { GetHs()->channel[pin-1].dmsr_points = points; }

    void SetDCMsrMode (UINT pin, DCTM_DMSR_MODE mode)
      { GetHs()->channel[pin-1].dmsr_mode = mode; }

    void SetDCMsrRange (UINT pin, DCTM_DMSR_RANGE range)
      { GetHs()->channel[pin-1].dmsr_range = range; }

    void SetDCMsrSamples (UINT pin, unsigned int samples)
      { GetHs()->channel[pin-1].dmsr_samples = samples; }

    void SetDCMsrSelfTestPeriod (UINT pin, double self_test_period)
      { GetHs()->channel[pin-1].dmsr_self_test_period = self_test_period; }

    void SetDCMsrSelfTestTriggers (UINT pin, unsigned int self_test_triggers)
      { GetHs()->channel[pin-1].dmsr_self_test_triggers = self_test_triggers; }

    void SetDCMsrTrigger (UINT pin, DCTM_DMSR_TRIGGER trigger)
      { GetHs()->channel[pin-1].dmsr_trigger = trigger; }


    // ##### ac set methods #####
    void SetACConnect (UINT pin, unsigned long long ac_relays)
      { GetHs()->channel[pin-1].ac_relays_forced |= (ac_relays & ((1LL << DCTM_AC_RELAY_NUM_CHANNEL) - 1LL)); 
        GetHs()->ac_relays_forced |= ((ac_relays >> DCTM_AC_RELAY_NUM_CHANNEL) & ((1LL << DCTM_AC_RELAY_NUM_BOARD) - 1)); }

    void SetACDisconnect (UINT pin, unsigned long long ac_relays)
      { GetHs()->channel[pin-1].ac_relays_forced &= ((~ac_relays) & ((1LL << DCTM_AC_RELAY_NUM_CHANNEL) - 1LL)); 
        GetHs()->ac_relays_forced &= ((~(ac_relays >> DCTM_AC_RELAY_NUM_CHANNEL)) & ((1LL << DCTM_AC_RELAY_NUM_BOARD) - 1LL)); }

    void SetACPresent (bool ac_present)
      { GetHs()->ac_present = ac_present; }

    void SetACRelays (UINT pin, unsigned long long logic)
      { GetHs()->channel[pin-1].ac_relays = (GetHs()->channel[pin-1].ac_relays_forced | logic) & ((1LL << DCTM_AC_RELAY_NUM_CHANNEL) - 1LL); 
        GetHs()->ac_relays = (GetHs()->ac_relays_forced | (logic >> DCTM_AC_RELAY_NUM_CHANNEL)) & ((1LL << DCTM_AC_RELAY_NUM_BOARD) - 1LL); }

    // ##### ac source set methods #####
    void SetACSrcAmplitude (UINT pin, unsigned short wave, double amplitude)
      { GetHs()->channel[pin-1].asrc_amplitude[wave] = amplitude; }

    void SetACSrcConfig (UINT pin, DCTM_ASRC_CONFIG config)
      { GetHs()->channel[pin-1].asrc_config = config; }

    void SetACSrcConnection (UINT pin, DCTM_ASRC_CONN_OUT conn)
      { GetHs()->channel[pin-1].asrc_connection = conn; }

    void SetACSrcDACMute (UINT pin, DCTM_ASRC_DAC dac, bool mute)
      { GetHs()->channel[pin-1].asrc_mute[dac] = mute; }

    void SetACSrcDifferentialOffset (UINT pin, double offset)
      { GetHs()->channel[pin-1].asrc_differential_offset = offset; }

    void SetACSrcDifferentialOffsetDAC (UINT pin, DCTM_ASRC_DAC dac)
      { GetHs()->channel[pin-1].asrc_differential_offset_dac = dac; }

    void SetACSrcFrequency (UINT pin, unsigned short wave, double frequency)
      { GetHs()->channel[pin-1].asrc_frequency[wave] = frequency; }

    void SetACSrcInterval (UINT pin, unsigned int interval)
      { GetHs()->channel[pin-1].asrc_interval = interval; }

    void SetACSrcOffset (UINT pin, double offset)
      { GetHs()->channel[pin-1].asrc_offset = offset; }

    void SetACSrcPhase (UINT pin, unsigned short wave, double phase)
      { GetHs()->channel[pin-1].asrc_phase[wave] = phase; }

    void SetACSrcRange (UINT pin, DCTM_ASRC_RANGE range)
      { GetHs()->channel[pin-1].asrc_range = range; }

    void SetACSrcRunning (UINT pin, bool running)
      { GetHs()->channel[pin-1].asrc_running = running; }

    void SetACSrcTrigger (UINT pin, DCTM_ASRC_TRIGGER trigger)
      { GetHs()->channel[pin-1].asrc_trigger = trigger; }

    void SetACSrcWaveform (UINT pin, DCTM_ASRC_WAVEFORM waveform)
      { GetHs()->channel[pin-1].asrc_waveform = waveform; }

    void SetACSrcWaveformDAC (UINT pin, unsigned short wave, DCTM_ASRC_DAC dac)
      { GetHs()->channel[pin-1].asrc_waveform_dac[wave] = dac; }



    // ##### ac measure set methods #####
    void SetACMsrClock (UINT pin, DCTM_AMSR_CLOCK clock)
      { GetHs()->channel[pin-1].amsr_clock = clock; }

    void SetACMsrConfig (UINT pin, DCTM_AMSR_CONFIG config)
      { GetHs()->channel[pin-1].amsr_config = config; }

    void SetACMsrConnection (UINT pin, DCTM_AMSR_CONN conn)
      { GetHs()->channel[pin-1].amsr_connection = conn; }

    void SetACMsrDelay (UINT pin, double delay)
      { GetHs()->channel[pin-1].amsr_delay = delay; }

    void SetACMsrFilter (UINT pin, DCTM_AMSR_FILTER filter)
      { GetHs()->channel[pin-1].amsr_filter = filter; }

    void SetACMsrFrequency (UINT pin, double frequency)
      { GetHs()->channel[pin-1].amsr_frequency = frequency; }

    void SetACMsrMarker (UINT pin, bool wait_marker)
      { GetHs()->channel[pin-1].amsr_wait_marker = wait_marker; }

    void SetACMsrMode (UINT pin, DCTM_AMSR_MODE mode)
      { GetHs()->channel[pin-1].amsr_mode = mode; }

    void SetACMsrPoints (UINT pin, unsigned int points)
      { GetHs()->channel[pin-1].amsr_points = points; }

    void SetACMsrPointsSaved (UINT pin, unsigned int points)
      { GetHs()->channel[pin-1].amsr_points_saved = points; }

    void SetACMsrRange (UINT pin, DCTM_AMSR_RANGE range)
      { GetHs()->channel[pin-1].amsr_range = range; }

    void SetACMsrSampleRate (double sample_rate)
      { GetHs()->amsr_sample_rate = sample_rate; }

    void SetACMsrTrigger (UINT pin, DCTM_AMSR_TRIGGER trigger)
      { GetHs()->channel[pin-1].amsr_trigger = trigger; }

    void SetACMsrUTPAverage (UINT pin, unsigned short utp_average)
      { GetHs()->channel[pin-1].amsr_utp_average = utp_average; }

    void SetACMsrUTPAverageSaved (UINT pin, unsigned short utp_average)
      { GetHs()->channel[pin-1].amsr_utp_average_saved = utp_average; }


  private:

    // hardware status objects
    DctmHardwareStatus* m_hs;
    DctmHardwareStatus  m_altHs;
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmBoard
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
class INVENTORY_API DctmBoard : public StiTestHeadBoard
{
  public:                   

    // ##### constructor and destructor #####
    DctmBoard ()
      {}


    virtual ~DctmBoard ()
      {}


    // ##### copy method #####
    DctmBoard& operator = (const DctmBoard&);


    // ##### hardware status methods #####
    DctmHardwareStatus* GetHs (void)
      { return m_shadow.GetHs(); }

    void ResetHs(void)
      {  m_shadow.ResetHs(); }


    // ##### calibration methods #####
    DctmCalibration* GetCalibration (void) 
      { return &m_calibration; }

    void Serialize (CArchive& ar);

    void SerializeCal (CArchive& ar)
      { m_calibration.Serialize(ar); }

    void SerializeCalTextOut (CStdioFile& outFile);

    int SerializeCalTextIn (CStdioFile& inFile);

    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    

    // ##### global shadow methods #####
    void ShadowBaseline (unsigned short baseline)
      { m_shadow.SetBaseline(baseline); }

    void ShadowEEPromHeader (DCTM_STAGE stage, StiFlashHeader eeprom_header)
      { m_shadow.SetEEPromHeader(stage, eeprom_header); }

    void ShadowFPGARevision (DCTM_STAGE stage, unsigned short fpga_revision)
      { m_shadow.SetFPGARevision(stage, fpga_revision); }

    void ShadowSelectedChannel (unsigned short selected_channel)
      { m_shadow.SetSelectedChannel(selected_channel); }

    void ShadowTestPoint (DCTM_TEST_POINT test_point, DCTM_TEST_POINT_SELECTION selection)
      { m_shadow.SetTestPoint(test_point, selection); }
    
    void ShadowCalStatus (DCTM_CAL_MODE cal_mode, bool cal_status)
      { m_shadow.SetCalStatus(cal_mode, cal_status); }

    void ShadowCalInterval (DCTM_CAL_MODE cal_mode, float cal_interval)
      { m_shadow.SetCalInterval(cal_mode, cal_interval); }

    void ShadowCalAge (float cal_age)
      { m_shadow.SetCalAge(cal_age); }


    // ##### dc shadow methods #####
    void ShadowDCConnect (UINT pin, unsigned long long dc_relays)
      { m_shadow.SetDCConnect(pin, dc_relays); }

    void ShadowDCDisconnect (UINT pin, unsigned long long dc_relays)
      { m_shadow.SetDCDisconnect(pin, dc_relays); }

    void ShadowDCRelays (UINT pin, unsigned long long logic)
      { m_shadow.SetDCRelays(pin, logic); }


    // ##### dc source shadow methods #####
    void ShadowDCSrcCoarseDAC (UINT pin, DCTM_DSRC_COARSE_DAC coarse_dac)
      { m_shadow.SetDCSrcCoarseDAC(pin, coarse_dac); }

    void ShadowDCSrcConnection (UINT pin, DCTM_DSRC_CONN conn)
      { m_shadow.SetDCSrcConnection(pin, conn); }

    void ShadowDCSrcDiffMode (UINT pin, DCTM_DSRC_DIFF_MODE diff_mode)
      { m_shadow.SetDCSrcDiffMode(pin, diff_mode); }

    void ShadowDCSrcFineBuck (UINT pin, DCTM_DSRC_FINE_BUCK fine_buck)
      { m_shadow.SetDCSrcFineBuck(pin, fine_buck); }

    void ShadowDCSrcOffset (UINT pin, double offset)
      { m_shadow.SetDCSrcOffset(pin, offset); }

    void ShadowDCSrcOffsetMode (UINT pin, DCTM_DSRC_OFFSET_MODE offset_mode)
      { m_shadow.SetDCSrcOffsetMode(pin, offset_mode); }

    void ShadowDCSrcRange (UINT pin, DCTM_DSRC_RANGE range)
      { m_shadow.SetDCSrcRange(pin, range); }

    void ShadowDCSrcSelfTestPeriod (UINT pin, double self_test_period)
      { m_shadow.SetDCSrcSelfTestPeriod(pin, self_test_period); }

    void ShadowDCSrcSelfTestTriggers (UINT pin, unsigned int self_test_triggers)
      { m_shadow.SetDCSrcSelfTestTriggers(pin, self_test_triggers); }

    void ShadowDCSrcStart (UINT pin, double start)
      { m_shadow.SetDCSrcStart(pin, start); }

    void ShadowDCSrcStep (UINT pin, double step)
      { m_shadow.SetDCSrcStep(pin, step); }

    void ShadowDCSrcSteps (UINT pin, unsigned int steps)
      { m_shadow.SetDCSrcSteps(pin, steps); }

    void ShadowDCSrcTrigger (UINT pin, DCTM_DSRC_TRIGGER trigger)
      { m_shadow.SetDCSrcTrigger(pin, trigger); }

    void ShadowDCSrcWaveform (UINT pin, DCTM_DSRC_WAVEFORM waveform)
      { m_shadow.SetDCSrcWaveform(pin, waveform); }


    // ##### dc measure shadow methods #####
    void ShadowDCMsrCaptureMode (UINT pin, DCTM_DMSR_CAPTURE_MODE mode)
      { m_shadow.SetDCMsrCaptureMode(pin, mode); }

    void ShadowDCMsrConnection (UINT pin, DCTM_DMSR_CONN conn)
      { m_shadow.SetDCMsrConnection(pin, conn); }

    void ShadowDCMsrDelay (UINT pin, double delay)
      { m_shadow.SetDCMsrDelay(pin, delay); }

    void ShadowDCMsrFilter (UINT pin, DCTM_DMSR_FILTER filter)
      { m_shadow.SetDCMsrFilter(pin, filter); }

    void ShadowDCMsrMode (UINT pin, DCTM_DMSR_MODE mode)
      { m_shadow.SetDCMsrMode(pin, mode); }

    void ShadowDCMsrPoints (UINT pin, unsigned int points)
      { m_shadow.SetDCMsrPoints(pin, points); }

    void ShadowDCMsrRange (UINT pin, DCTM_DMSR_RANGE range)
      { m_shadow.SetDCMsrRange(pin, range); }

    void ShadowDCMsrSamples (UINT pin, unsigned int samples)
      { m_shadow.SetDCMsrSamples(pin, samples); }

    void ShadowDCMsrSelfTestPeriod (UINT pin, double self_test_period)
      { m_shadow.SetDCMsrSelfTestPeriod(pin, self_test_period); }

    void ShadowDCMsrSelfTestTriggers (UINT pin, unsigned int self_test_triggers)
      { m_shadow.SetDCMsrSelfTestTriggers(pin, self_test_triggers); }

    void ShadowDCMsrTrigger (UINT pin, DCTM_DMSR_TRIGGER trigger)
      { m_shadow.SetDCMsrTrigger(pin, trigger); }


    // ##### ac shadow methods #####
    void ShadowACConnect (UINT pin, unsigned long long ac_relays)
      { m_shadow.SetACConnect(pin, ac_relays); }

    void ShadowACDisconnect (UINT pin, unsigned long long ac_relays)
      { m_shadow.SetACDisconnect(pin, ac_relays); }

    void ShadowACPresent (bool ac_present)
      { m_shadow.SetACPresent(ac_present); }

    void ShadowACRelays (UINT pin, unsigned long long logic)
      { m_shadow.SetACRelays(pin, logic); }


    // ##### ac source shadow methods #####
    void ShadowACSrcAmplitude (UINT pin, unsigned short wave, double amplitude)
      { m_shadow.SetACSrcAmplitude(pin, wave, amplitude); }

    void ShadowACSrcConfig (UINT pin, DCTM_ASRC_CONFIG config)
      { m_shadow.SetACSrcConfig(pin, config); }

    void ShadowACSrcConnection (UINT pin, DCTM_ASRC_CONN_OUT conn)
      { m_shadow.SetACSrcConnection(pin, conn); }

    void ShadowACSrcDACMute (UINT pin, DCTM_ASRC_DAC dac, bool mute)
      { m_shadow.SetACSrcDACMute(pin, dac, mute); }

    void ShadowACSrcDifferentialOffset (UINT pin, double offset)
      { m_shadow.SetACSrcDifferentialOffset(pin, offset); }

    void ShadowACSrcDifferentialOffsetDAC (UINT pin, DCTM_ASRC_DAC dac)
      { m_shadow.SetACSrcDifferentialOffsetDAC(pin, dac); }

    void ShadowACSrcFrequency (UINT pin, unsigned short wave, double frequency)
      { m_shadow.SetACSrcFrequency(pin, wave, frequency); }

    void ShadowACSrcInterval (UINT pin, unsigned int interval)
      { m_shadow.SetACSrcInterval(pin, interval); }

    void ShadowACSrcOffset (UINT pin, double offset)
      { m_shadow.SetACSrcOffset(pin, offset); }

    void ShadowACSrcPhase (UINT pin, unsigned short wave, double phase)
      { m_shadow.SetACSrcPhase(pin, wave, phase); }

    void ShadowACSrcRange (UINT pin, DCTM_ASRC_RANGE range)
      { m_shadow.SetACSrcRange(pin, range); }

    void ShadowACSrcRunning (UINT pin, bool running)
      { m_shadow.SetACSrcRunning(pin, running); }

    void ShadowACSrcTrigger (UINT pin, DCTM_ASRC_TRIGGER trigger)
      { m_shadow.SetACSrcTrigger(pin, trigger); }

    void ShadowACSrcWaveform (UINT pin, DCTM_ASRC_WAVEFORM waveform)
      { m_shadow.SetACSrcWaveform(pin, waveform); }

    void ShadowACSrcWaveformDAC (UINT pin, unsigned short wave, DCTM_ASRC_DAC dac)
      { m_shadow.SetACSrcWaveformDAC(pin, wave, dac); }


    // ##### ac measure shadow methods #####
    void ShadowACMsrClock (UINT pin, DCTM_AMSR_CLOCK clock)
      { m_shadow.SetACMsrClock(pin, clock); }

    void ShadowACMsrConfig (UINT pin, DCTM_AMSR_CONFIG config)
      { m_shadow.SetACMsrConfig(pin, config); }

    void ShadowACMsrConnection (UINT pin, DCTM_AMSR_CONN conn)
      { m_shadow.SetACMsrConnection(pin, conn); }

    void ShadowACMsrDelay (UINT pin, double delay)
      { m_shadow.SetACMsrDelay(pin, delay); }

    void ShadowACMsrFilter (UINT pin, DCTM_AMSR_FILTER filter)
      { m_shadow.SetACMsrFilter(pin, filter); }

    void ShadowACMsrFrequency (UINT pin, double frequency)
      { m_shadow.SetACMsrFrequency(pin, frequency); }

    void ShadowACMsrMarker (UINT pin, bool wait_marker)
      { m_shadow.SetACMsrMarker(pin, wait_marker); }

    void ShadowACMsrMode (UINT pin, DCTM_AMSR_MODE mode)
      { m_shadow.SetACMsrMode(pin, mode); }

    void ShadowACMsrPoints (UINT pin, unsigned int points)
      { m_shadow.SetACMsrPoints(pin, points); }

    void ShadowACMsrPointsSaved (UINT pin, unsigned int points)
      { m_shadow.SetACMsrPointsSaved(pin, points); }

    void ShadowACMsrRange (UINT pin, DCTM_AMSR_RANGE range)
      { m_shadow.SetACMsrRange(pin, range); }

    void ShadowACMsrSampleRate (double sample_rate)
      { m_shadow.SetACMsrSampleRate(sample_rate); }

    void ShadowACMsrTrigger (UINT pin, DCTM_AMSR_TRIGGER trigger)
      { m_shadow.SetACMsrTrigger(pin, trigger); }

    void ShadowACMsrUTPAverage (UINT pin, unsigned int utp_average)
      { m_shadow.SetACMsrUTPAverage(pin, utp_average); }

    void ShadowACMsrUTPAverageSaved (UINT pin, unsigned int utp_average)
      { m_shadow.SetACMsrUTPAverageSaved(pin, utp_average); }


    // ##### global get methods #####
    unsigned short GetBaseline ()
      { return m_shadow.GetHs()->baseline; }

    const StiFlashHeader& GetEEPromHeader(DCTM_STAGE stage)
      { return m_shadow.GetHs()->eeprom_header[stage]; }

    unsigned short GetFPGARevision (DCTM_STAGE stage)
      { return m_shadow.GetHs()->fpga_revision[stage]; }

    const StiFlashHeader& GetRiderEEProm(UINT rider = 0)
      { return GetEEPromHeader(DCTM_STAGE_AC); }

    UINT GetRiderFPGARev(UINT rider = 0)
      { return (UINT)GetFPGARevision(DCTM_STAGE_AC); }

    unsigned short GetSelectedChannel ()
      { return m_shadow.GetHs()->selected_channel; }

    DCTM_TEST_POINT_SELECTION GetTestPoint (DCTM_TEST_POINT test_point)
      { return m_shadow.GetHs()->test_point[test_point]; }

    bool GetCalStatus(DCTM_CAL_MODE cal_mode)
      { return m_shadow.GetHs()->cal_status[cal_mode]; }

    float GetCalInterval(DCTM_CAL_MODE cal_mode)
      { return m_shadow.GetHs()->cal_interval[cal_mode]; }

    float GetCalAge()
      { return m_shadow.GetHs()->cal_age; }

    // ##### dc get methods #####
    unsigned long long GetDCConnect (UINT pin)
      { return (m_shadow.GetHs()->dc_relays_forced << DCTM_DC_RELAY_NUM_CHANNEL) | m_shadow.GetHs()->channel[pin-1].dc_relays_forced; }

    bool GetDCRelay (UINT pin, short relay)
      { return GetDCRelays(pin) & (1LL << relay); }

    unsigned long long GetDCRelays (UINT pin)
      { return (m_shadow.GetHs()->dc_relays << DCTM_DC_RELAY_NUM_CHANNEL) | m_shadow.GetHs()->channel[pin-1].dc_relays; }


    // ##### dc source get methods #####
    DCTM_DSRC_COARSE_DAC GetDCSrcCoarseDAC (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_coarse_dac; }

    DCTM_DSRC_CONN GetDCSrcConnection (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_connection; }

    DCTM_DSRC_DIFF_MODE GetDCSrcDiffMode (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_diff_mode; }

    DCTM_DSRC_FINE_BUCK GetDCSrcFineBuck (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_fine_buck; }

    double GetDCSrcOffset (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_offset; }

    DCTM_DSRC_OFFSET_MODE GetDCSrcOffsetMode (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_offset_mode; }

    DCTM_DSRC_RANGE GetDCSrcRange (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_range; }

    double GetDCSrcSelfTestPeriod (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_self_test_period; }

    unsigned int GetDCSrcSelfTestTriggers (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_self_test_triggers; }

    double GetDCSrcStart (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_start; }

    double GetDCSrcStep (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_step; }

    unsigned int GetDCSrcSteps (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_steps; }

    double GetDCSrcStop (UINT pin)
      { return GetDCSrcStart(pin) + GetDCSrcSteps(pin) * GetDCSrcStep(pin); }

    DCTM_DSRC_TRIGGER GetDCSrcTrigger (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_trigger; }

    DCTM_DSRC_WAVEFORM GetDCSrcWaveform (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dsrc_waveform; }


    // ##### dc measure get methods #####
    DCTM_DMSR_CAPTURE_MODE GetDCMsrCaptureMode (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_capture_mode; }

    DCTM_DMSR_CONN GetDCMsrConnection (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_connection; }

    double GetDCMsrDelay (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_delay; }

    DCTM_DMSR_FILTER GetDCMsrFilter (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_filter; }

    DCTM_DMSR_MODE GetDCMsrMode (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_mode; }

    unsigned int GetDCMsrPoints (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_points; }

    DCTM_DMSR_RANGE GetDCMsrRange (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_range; }

    double GetDCMsrSelfTestPeriod (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_self_test_period; }

    unsigned int GetDCMsrSelfTestTriggers (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_self_test_triggers; }

    unsigned int GetDCMsrSamples (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_samples; }

    DCTM_DMSR_TRIGGER GetDCMsrTrigger (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].dmsr_trigger; }


    // ##### ac get methods #####
    unsigned long long GetACConnect (UINT pin)
      { return (m_shadow.GetHs()->ac_relays_forced << DCTM_AC_RELAY_NUM_CHANNEL) | m_shadow.GetHs()->channel[pin-1].ac_relays_forced; }

    bool GetACPresent ()
      { return m_shadow.GetHs()->ac_present; }

    bool GetACRelay (UINT pin, short ac_relay)
      { return GetACRelays(pin) & (1LL << ac_relay); }

    unsigned long long GetACRelays (UINT pin)
      { return (m_shadow.GetHs()->ac_relays << DCTM_AC_RELAY_NUM_CHANNEL) | m_shadow.GetHs()->channel[pin-1].ac_relays; }


    // ##### ac source get methods #####
    double GetACSrcAmplitude (UINT pin, unsigned short wave = 1)
      { return m_shadow.GetHs()->channel[pin-1].asrc_amplitude[wave]; }

    DCTM_ASRC_CONFIG GetACSrcConfig (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].asrc_config; }

    DCTM_ASRC_CONN_OUT GetACSrcConnection (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].asrc_connection; }

    bool GetACSrcDACMute (UINT pin, DCTM_ASRC_DAC dac)
      { return m_shadow.GetHs()->channel[pin-1].asrc_mute[dac]; }

    double GetACSrcDifferentialOffset (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].asrc_differential_offset; }

    DCTM_ASRC_DAC GetACSrcDifferentialOffsetDAC (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].asrc_differential_offset_dac; }

    double GetACSrcFrequency (UINT pin, unsigned short wave = 1)
      { return m_shadow.GetHs()->channel[pin-1].asrc_frequency[wave]; }

    double GetACSrcInterval (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].asrc_interval; }

    double GetACSrcOffset (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].asrc_offset; }

    double GetACSrcPhase (UINT pin, unsigned short wave = 1)
      { return m_shadow.GetHs()->channel[pin-1].asrc_phase[wave]; }

    DCTM_ASRC_RANGE GetACSrcRange (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].asrc_range; }

    bool GetACSrcRunning (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].asrc_running; }

    DCTM_ASRC_TRIGGER GetACSrcTrigger (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].asrc_trigger; }

    DCTM_ASRC_WAVEFORM GetACSrcWaveform (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].asrc_waveform; }

    DCTM_ASRC_DAC GetACSrcWaveformDAC (UINT pin, unsigned short wave)
      { return m_shadow.GetHs()->channel[pin-1].asrc_waveform_dac[wave]; }


    // ##### ac measure get methods #####
    DCTM_AMSR_CLOCK GetACMsrClock (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_clock; }

    DCTM_AMSR_CONFIG GetACMsrConfig (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_config; }

    DCTM_AMSR_CONN GetACMsrConnection (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_connection; }

    double GetACMsrDelay (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_delay; }

    DCTM_AMSR_FILTER GetACMsrFilter (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_filter; }

    double GetACMsrFrequency (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_frequency; }

    bool GetACMsrMarker (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_wait_marker; }

    DCTM_AMSR_MODE GetACMsrMode (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_mode; }

    unsigned int GetACMsrPoints (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_points; }

    unsigned int GetACMsrPointsSaved (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_points_saved; }

    DCTM_AMSR_RANGE GetACMsrRange (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_range; }

    double GetACMsrSampleRate ()
      { return m_shadow.GetHs()->amsr_sample_rate; }

    DCTM_AMSR_TRIGGER GetACMsrTrigger (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_trigger; }

    unsigned short GetACMsrUTPAverage (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_utp_average; }

    unsigned short GetACMsrUTPAverageSaved (UINT pin)
      { return m_shadow.GetHs()->channel[pin-1].amsr_utp_average_saved; }


    // ##### dc constraints get methods #####
    // dc
    double GetDCSelfTestPeriodMin() const
      { return DCTM_DC_SELF_TEST_PERIOD_MIN; }
    double GetDCSelfTestPeriodMax() const
      { return DCTM_DC_SELF_TEST_PERIOD_MAX; }

    unsigned int GetDCSelfTestTriggersMin() const
      { return DCTM_DC_SELF_TEST_TRIGGERS_MIN; }
    unsigned int GetDCSelfTestTriggersMax() const
      { return DCTM_DC_SELF_TEST_TRIGGERS_MAX; }


    // dc source
    double GetDCSrcOffsetMin() const
      { return  DCTM_DSRC_OFFSET_MIN; }
    double GetDCSrcOffsetMax() const
      { return DCTM_DSRC_OFFSET_MAX; }

    double GetDCSrcRangeMin() const
      { return DCTM_DSRC_RANGE_MIN; }
    double GetDCSrcRangeMax() const
      { return DCTM_DSRC_RANGE_MAX; }

    double GetDCSrcStepMin() const
      { return  DCTM_DSRC_STEP_MIN; }
    double GetDCSrcStepMax() const
      { return DCTM_DSRC_STEP_MAX; }

    unsigned int GetDCSrcStepsMin() const
      { return  DCTM_DSRC_STEPS_MIN; }
    unsigned int GetDCSrcStepsMax() const
      { return DCTM_DSRC_STEPS_MAX; }


    // dc measure
    double GetDCMsrDelayMin() const
      { return DCTM_DMSR_DELAY_MIN; }
    double GetDCMsrDelayMax() const
      { return DCTM_DMSR_DELAY_MAX; }

    unsigned int GetDCMsrPointsMin() const
      { return DCTM_DMSR_POINTS_MIN; }
    unsigned int GetDCMsrPointsMax() const
      { return DCTM_DMSR_POINTS_MAX; }

    double GetDCMsrRangeMin() const
      { return DCTM_DMSR_RANGE_MIN; }
    double GetDCMsrRangeMax() const
      { return DCTM_DMSR_RANGE_MAX; }

    unsigned int GetDCMsrSamplesMin() const
      { return DCTM_DMSR_SAMPLES_MIN; }
    unsigned int GetDCMsrSamplesMax() const
      { return DCTM_DMSR_SAMPLES_MAX; }


    // ##### ac constraints get methods #####
    // ac source
    double GetACSrcOffsetMin() const
      { return  DCTM_ASRC_OFFSET_MIN; }
    double GetACSrcOffsetMax() const
      { return DCTM_ASRC_OFFSET_MAX; }

    double GetACSrcAmplitudeMin() const
      { return DCTM_ASRC_AMPLITUDE_MIN; }
    double GetACSrcAmplitudeMax() const
      { return DCTM_ASRC_AMPLITUDE_MAX; }

    double GetACSrcDifferentialOffsetMin() const
      { return DCTM_ASRC_DIFFERENTIAL_OFFSET_MIN; }
    double GetACSrcDifferentialOffsetMax() const
      { return DCTM_ASRC_DIFFERENTIAL_OFFSET_MAX; }

    double GetACSrcPhaseMin() const
      { return  DCTM_ASRC_PHASE_MIN; }
    double GetACSrcPhaseMax() const
      { return DCTM_ASRC_PHASE_MAX; }

    double GetACSrcFrequencyMin() const
      { return  DCTM_ASRC_FREQUENCY_MIN; }
    double GetACSrcFrequencyMax() const
      { return DCTM_ASRC_FREQUENCY_MAX; }


    // ac measure
    double GetACMsrDelayMin() const
      { return DCTM_AMSR_DELAY_MIN; }
    double GetACMsrDelayMax() const
      { return DCTM_AMSR_DELAY_MAX; }

    double GetACMsrRangeMin() const
      { return DCTM_AMSR_RANGE_MIN; }
    double GetACMsrRangeMax() const
      { return DCTM_AMSR_RANGE_MAX; }

    double GetACMsrSampleRateMin() const
      { return  DCTM_AMSR_SAMPLE_RATE_MIN; }
    double GetACMsrSampleRateMax() const
      { return DCTM_AMSR_SAMPLE_RATE_MAX; }

    unsigned int GetACMsrPointsMin() const
      { return DCTM_AMSR_POINTS_MIN; }
    unsigned int GetACMsrPointsMax() const
      { return DCTM_AMSR_POINTS_MAX; }

    unsigned short GetACMsrUTPAverageMin() const
      { return DCTM_AMSR_UTP_AVERAGE_MIN; }
    unsigned short GetACMsrUTPAverageMax() const
      { return DCTM_AMSR_UTP_AVERAGE_MAX; }


    // ##### special methods #####
    BOOL IsRiderPresent(UINT rider = 0)
      { return GetACPresent() ? TRUE : FALSE; }

  private:

    // calibration object
    DctmCalibration m_calibration;

    // shadow object
    DctmShadow m_shadow;
};


#endif // __cplusplus

#endif

