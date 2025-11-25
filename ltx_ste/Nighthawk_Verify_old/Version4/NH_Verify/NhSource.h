#include    "UnisonDiag.h"
#include    "Unison.h"
#include    <stdio.h>
#include    <string.h>
#include    <string>

#include    "ModDemod.h"
#include    <math.h>

#include    "AgilentPXA.h"
#include    "SpecAn_440X.h"
#include    "PowerMeter.h"
#include    "gpib_generator.h"
#include    "Agilent34401A.h"
#include    "TekMdo.h"

#include    "NightHawkControl.h"
#include    "PlotWrapper.h"
#include    "CalFactors.h"

#include    "profileTT.h"
#include    "TimerP.h"
#include    "other.h"

#include    <RF_math.h>
#include    <vector>
#include    <map>
#include    <algorithm>

#define     testerOs2                       ""
#define     testertemp                      "Temp_23Deg"
#define     text_file_location              "/u/wtelesfo/NightHawkVerify_Ver4/NightHawkVerify_Data/20140128/"

#define     reset_hardware                  true
#define     DEBUG_DATA                      false
#define     ShowDetails_Source              false
#define     ShowDetails_Measure             false
#define     ShowDetails_Awg                 false
#define     ShowDetails_Dig                 false
#define     ShowDetails_Ljc                 false
#define     show_test_details               false

#define     manual_check                    false

#define     DSP_TimeOut                     500ms
#define     RF_TimeOut                      500ms
#define     rf_wait_Time                    0ms
#define     dsp_wait_Time                   2ms
#define     AWG_Min_Voltage                 180mV      // 100mV
#define     DIG_Min_SampleFreq              40MHz
 
#define     Ver_0_NhBoxInfo                  1000000
#define     Ver_1_CalSigGen                 10000000
#define     Ver_2_CalSigGenAwg              20000000
#define     Ver_3_VerRfSrcPorts             30000000
#define     Ver_4_VerRfMsrPorts             40000000
#define     Ver_5_VerLjcPort                50000000
#define     Ver_6_VerAwgPortDcDmm           60000000
#define     Ver_7_VerAwgPortDc              70000000
#define     Ver_8_VerAwgPortAc              80000000
#define     Ver_9_VerModulation             90000000

#define     i_mul                           100000
#define     j_mul                           100
#define     z_mul                           10

#define     limit_value                     1.0

#define     baseband_mod_frequency          1.0MHz      // 1.024MHz*1.0

#define     AWG_CW_WAVEFORM_SIZE            4096*8      // 4096*8       // 16384    // 4096             
#define     AWG_CW_SAMPLE_RATE              102.40MHz   // 81.92MHz    
#define     AWG_CW_RES                      AWG_CW_SAMPLE_RATE/AWG_CW_WAVEFORM_SIZE
#define     NhMeasUtpAve                    256         // 256          /4
#define     FM_SrcPwrShift                  -10dB

#define     DSP_CW_WAVEFORM_SIZE            = 104.8576MHz;
#define     DSP_CW_SAMPLE_RATE              = 1048576;
#define     NhMeasDspUtpAve                 128         // 256          /4

#define     Cpl_Decimation_Ratio            256
#define     Cpl_Sample_Rate                 102.4MHz/1.
#define     Cpl_Sample_Size                 4096*2/Cpl_Decimation_Ratio
#define     Cpl_Sample_Size_Complex         Cpl_Sample_Size*2

#define     WAVEFORM_PATH                   SYS.GetProgramPath() + "WAVES/URF/"
#define     ZIGBEE_WAVEFORM                 "ZIGBEE_WAVEFORM"
#define     WLAN_A_WAVEFORM                 "WLAN_A_WAVEFORM"
#define     WLAN_AC80_WAVEFORM              "WLAN_AC80_WAVEFORM"
#define     WLAN_AC160_WAVEFORM             "WLAN_AC160_WAVEFORM"
#define     WLAN_B_WAVEFORM                 "WLAN_B_WAVEFORM"
#define     WLAN_G_WAVEFORM                 "WLAN_G_WAVEFORM"
#define     WLAN_N_WAVEFORM                 "WLAN_N_WAVEFORM"

#define     ZIGBEE_FREQ_LIST                "CalibrationFactors/FrequencyListMod_Zigbee.txt"
#define     WLAN_A_FREQ_LIST                "CalibrationFactors/FrequencyListMod_WLAN_A.txt"
#define     WLAN_AC80_FREQ_LIST             "CalibrationFactors/FrequencyListMod_WLAN_AC80.txt"
#define     WLAN_AC160_FREQ_LIST            "CalibrationFactors/FrequencyListMod_WLAN_AC160.txt"
#define     WLAN_B_FREQ_LIST                "CalibrationFactors/FrequencyListMod_WLAN_B.txt"
#define     WLAN_G_FREQ_LIST                "CalibrationFactors/FrequencyListMod_WLAN_G.txt"
#define     WLAN_N_FREQ_LIST                "CalibrationFactors/FrequencyListMod_WLAN_N.txt"

enum    NhSrcTypeSel                        {NhSrcCw, NhSrcCwMod, NhSrcCwModRamp };
typedef EnumS<NhSrcTypeSel>                 NhSrcTypeSel_ext;

enum    NhSrcModTypeSel                     {NhSrc_Zigbee, NhSrc_Wifi};
typedef EnumS<NhSrcModTypeSel>              NhSrcModTypeSel_ext;


enum    NhRfMode                            {UseURfDriver , UseURfDriver2, UseNhRfDriver , UseNhDiagDriver , UseSigGen , DebugDriver };
typedef EnumS<NhRfMode>                     NhRfMode_ext;

enum    NhSrcFunctionSel                    {NH_SRC_CW, NH_SRC_MOD_CW, NH_SRC_MOD};
typedef EnumS<NhSrcFunctionSel>             NhSrcFunctionSel_ext;

enum    NhFunctionSel                       {NH_MSR_CW, NH_MSR_MOD, NH_DRC};
typedef EnumS<NhFunctionSel>                NhFunctionSel_ext;

enum    NhSrcModeSel                        {NH_SRC_HI_LIN , NH_SRC_HI_SNR };
typedef EnumS<NhSrcModeSel>                 NhSrcModeSel_ext;

enum    NhAwgMarkerType                     {MARKER_1 , MARKER_2, BOTH_MARKERS, NONE};
typedef EnumS<NhAwgMarkerType>              NhAwgMarkerType_ext;

enum    NhModulationType                    {NH_ZIGBEE , NH_WFI , NH_WCDMA , NH_LTE , NH_WIFI_A ,NH_WIFI_B , NH_WIFI_AC80 , NH_WIFI_AC160 , NH_WIFI_G , NH_WIFI_N ,  NH_BLUETOOTH , NH_NONE};
typedef EnumS<NhModulationType>             NhModulationType_ext;

enum    NhSetupType                         {NH_SOURCE=0, NH_MEASURE, NH_SOURCE_GG, NH_SOURCE_TG, NH_SOURCE_TT, NH_MEASURE_GG, NH_MEASURE_TG, NH_MEASURE_TT };
typedef EnumS<NhSrcFunctionSel>             NhSetupType_ext;

enum    MeasureMethodType                   {DmmMeter, PowerMeter, SignalGenerator, MDO_Oscilloscope, SpectrumAnalyzer_1, SpectrumAnalyzer_2, NightHawkRF, NightHawkAWG, NightHawkRF_DDC, NightHawkDIG, NightHawkDIG_TRIG, NightHawkDIG_DDC, NightHawkDIG_DDC_TRIG, NightHawkRF_TRIG};
typedef EnumS<MeasureMethodType>            MeasureMethodType_ext;


class NhMiscRF
{
    public:
    NhMiscRF();
    ~NhMiscRF();

        static  void    NhRfCheckWaveforms  ( PinM nh_port, IntS &num_waveforms );
        static  void    NhRfCheckSetups     ( PinM nh_port,  NhSetupType setup_type, IntS &number_setups );
        static  void    CheckWaveform       ( FloatS1D iWaveform, FloatS1D qWaveform, FloatS &WaveFS, FloatS1D &iWaveform_N, FloatS1D &qWaveform_N, FloatS &WaveFS_N , FloatS n_interp );
        static  void    StopNhRfWaveform    ( PinM nh_port, StringS source_setup);
        static  void    DetailMeasure       ( BoolS ShowRfMeasure, PinM nh_port);
        static  void    SaveDataFile        ( StringS1D NhDetails, StringM1D MainFile , StringS IdealFile, StringS FileName); 
        static  void    SaveMeasDataFile    ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , StringS FileName );
        static  void    SaveMeasDataFile1   ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , FloatM1D MeasVData1, StringS FileName );
        static  void    SaveMeasDataFile2   ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , StringS FileName );
        static  void    SaveMeasDataFile3   ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , FloatM1D MeasDataAll_u, FloatM1D MeasDataAll_c, FloatM1D MeasDataAll_l, FloatM1D MeasDataAll_cs, FloatM1D MeasDataAll_cc, FloatM2D TempData1, StringS FileName );
        static  void    SaveMeasDataFile4   ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , FloatM1D IdealVData, FloatM1D MeasVData1,  FloatM1D MeasDataVErr1,  FloatM1D MeasDCVData ,  StringS FileName );
        static  void    SaveMeasDataFile4_2 ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , FloatM1D IdealVData, FloatM1D MeasVData1,  FloatM1D MeasDataVErr1,  FloatM1D MeasDCVData ,  StringS FileName );
        static  void    SaveMeasDataFile5   ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , FloatM2D ModDataAll, FloatM2D HarmDataAll, FloatM2D TempData1, StringS FileName );
        static  void    SaveMeasDataFile6   ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasData2, FloatM1D MeasData3,  FloatM1D MeasDataErr1,  FloatM1D MeasDataErr2,  FloatM1D MeasDataErr3 ,  FloatM1D MeasDataVrms1,  FloatM1D MeasDataVrms2,  FloatM1D MeasDataVrms3,  FloatM1D MeasDataFreq,  FloatM1D MeasDataFreqErr, FloatM2D TempData1, StringS FileName );
        static  void    SaveMeasDataFile7   ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , FloatM2D TempData1,  FloatM1D MeasVData1, StringS FileName );
        static  void    SaveMeasDataFile8   ( StringS1D NhDetails, StringS test_modulation , FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , FloatM1D MeasEVMData1, FloatM2D TempData1,  FloatM2D MeasVData1, StringS FileName );

};
extern NhMiscRF NHMISCRF;

class NhSrcCW
{
    public:
    NhSrcCW();
    ~NhSrcCW();

	    static  void    NhRfSrcCW        ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl , RFPerformanceS nh_src_mode                               , FloatS nh_wait_time , StringS source_cw_setup);
	    static  void    NhRfSrcModeCW    ( PinM nh_port, FloatS nh_frequency , NhSetupType nh_source_mode , FloatS DSA_VAL1, FloatS DSA_VAL2, FloatS DSA_VAL3 , FloatS nh_wait_time , StringS source_cw_setup);
	    static  void    NhRFSrcCW_2Tone  ( PinM nh_port, FloatS nh_frequency , FloatS nh_power_lvl , FloatS nh_wait_time );

};
extern NhSrcCW NHSRCCW;

class NhBbAwg
{
    public:
    NhBbAwg();
    ~NhBbAwg();

	    static  void    NhBbAwgSrcDC            ( PinM nh_port, BoolS nh_awg_50ohm , FloatS nh_sample_rate, FloatS nh_samples, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup);
	    static  void    NhBbAwgSrcCW            ( PinM nh_port, BoolS nh_awg_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples,                      UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup);
	    static  void    NhBbAwgSrcCW_Pulse      ( PinM nh_port, BoolS nh_awg_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples,                      UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup);
	    static  void    NhBbAwgSrcCW_Marker     ( PinM nh_port, BoolS nh_awg_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples, IntS trigger_option, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, NhAwgMarkerType_ext nh_marker_type, UnsignedM2D marker1, UnsignedM2D marker2,  FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup);
	    static  void    NhBbAwgSrcCW_MarkerM    ( PinM nh_port1,  PinM nh_port2, BoolS nh_awg_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples, IntS trigger_option, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, NhAwgMarkerType_ext nh_marker_type, UnsignedM2D marker1, UnsignedM2D marker2,  FloatS1D &nh_bbi_waveform ,  FloatS1D &nh_bbq_waveform , FloatS nh_wait_time , StringS source_awg_setup);
	    static  void    NhBbAwgSrcCWTrig        ( PinM nh_port, BoolS nh_awg_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples, IntS trigger_option, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup);
      static  void    NhBbAwgCreateBBI         ( PinM nh_port, FloatS nh_bb_frequency, FloatS &Sample_Rate, UnsignedS Samples, FloatS Amplitude, FloatS Phase, StringS my_bb_waves, FloatS1D &my_bbi_waveform, BoolS load_wave, BoolS scale_waveform, BoolS source_dc, UnsignedM loop_count);
      static  void    NhBbAwgCreateBBI_Pulse   ( PinM nh_port, FloatS nh_bb_frequency, FloatS &Sample_Rate, UnsignedS Samples, FloatS Amplitude, FloatS Phase, StringS my_bb_waves, FloatS1D &my_bbi_waveform, BoolS load_wave, BoolS scale_waveform, BoolS source_dc, UnsignedM loop_count);
      static  void    NhBbAwgCreateBBIQ        ( PinM nh_port1, PinM nh_port2, FloatS nh_bb_frequency, FloatS &Sample_Rate, UnsignedS Samples, FloatS Amplitude, FloatS Phase, StringS my_bb_waves, FloatS1D &my_bbi_waveform, BoolS load_wave, BoolS scale_waveform, BoolS source_dc, UnsignedM loop_count);
};
extern NhBbAwg NHBBAWG;

class NhBbDig
{
    public:
    NhBbDig();
    ~NhBbDig();

        static  void    NhBbDigMsrCW       ( PinM nh_port, BoolS nh_Dig_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate , UnsignedM nh_samples,                                                                                      FloatS nh_dig_lvl, BoolS source_dc , IntS Num_Avg, RFAverageModeS  Average_Mode, FloatS nh_wait_time , FloatM &MeasVoltageRMS,  FloatM &MeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  source_dig_setup );
        static  void    NhBbDigMsrCW2      ( PinM nh_port, BoolS nh_Dig_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate , UnsignedM nh_samples,                                            IntS trigger_option, FloatS TriggerLevel, FloatS nh_dig_lvl, BoolS source_dc , IntS Num_Avg, RFAverageModeS  Average_Mode, FloatS nh_wait_time , FloatM &MeasVoltageRMS,  FloatM &MeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  source_dig_setup );
        static  void    NhBbDigMsrCWDdc    ( PinM nh_port, BoolS nh_Dig_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate , UnsignedM nh_samples,                                                                                      FloatS nh_dig_lvl,                   IntS Num_Avg, RFAverageModeS  Average_Mode, FloatS nh_wait_time , FloatM &MeasVoltageRMS,  FloatM &MeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  source_dig_setup );
        static  void    NhBbDigMsrCW2Ddc   ( PinM nh_port, BoolS nh_Dig_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate , UnsignedM nh_samples, UnsignedM deci_ratio, FloatS ddc_if_freq,  IntS trigger_option, FloatS TriggerLevel, FloatS nh_dig_lvl,                   IntS Num_Avg, RFAverageModeS  Average_Mode, FloatS nh_wait_time , FloatM &MeasVoltageRMS,  FloatM &MeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  source_dig_setup );

};
extern NhBbDig NHBBDIG;


class NhLjc
{
    public:
    NhLjc();
    ~NhLjc();

	    static  void    NhRfSrcLjc             ( PinM nh_port, FloatS nh_frequency, FloatS nh_power_lvl , FloatS nh_wait_time , StringS ljc_setup);
};
extern NhLjc NHLJC;


class NhSrcMod
{
    public:
    NhSrcMod();
    ~NhSrcMod();

       static  void    SourceWaveformJames ( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& FilterFreq, const BoolS& LoadWave);

	    static  void    NhRfSrcModCw  	      ( PinM nh_port, FloatS nh_frequency, FloatS nh_bb_frequency, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, UnsignedM loop_count, RFPerformanceS RF_Performance , FloatS nh_power_lvl , FloatS nh_wait_time , BoolS shiftLo , StringS source_mod_setup);
	    static  void    NhRfSrcModCw_Pulse   ( PinM nh_port, FloatS nh_frequency, FloatS nh_bb_frequency, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, UnsignedM loop_count, RFPerformanceS RF_Performance , FloatS nh_power_lvl , FloatS nh_wait_time , BoolS shiftLo , StringS source_mod_setup);
	    static  void    NhRfSrcModCwTrig     ( PinM nh_port, FloatS nh_frequency, FloatS nh_bb_frequency, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform,  IntS trigger_option,  UnsignedM loop_count, FloatS nh_power_lvl , FloatS nh_wait_time , BoolS shiftLo , StringS source_mod_setup);
	    static  void    NhRfSrcModCwMarker   ( PinM nh_port, FloatS nh_frequency, FloatS nh_bb_frequency, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, UnsignedM2D &nh_marker_waveform,  FloatS nh_power_lvl , FloatS nh_wait_time , BoolS shiftLo , StringS source_mod_setup);

       static  void    NhRfSrcModZigbee    ( PinM nh_port, FloatS nh_frequency, FloatS nh_if_frequency, IntS zigbee_waveform, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform,   FloatS nh_power_lvl , FloatS nh_wait_time , StringS source_mod_setup);
       static  void    NhRfSrcModWifi      ( PinM nh_port, FloatS nh_frequency, FloatS nh_if_frequency, IntS wifi_waveform,   FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform,   FloatS nh_power_lvl , FloatS nh_wait_time , StringS source_mod_setup);

       static  void    NhAwgCreateBBIQ_Marker ( StringS my_bb_waves, PinM nh_port, UnsignedM2D &my_marker_waveform );
       
       static  void    NhAwgCreateBBIQ     ( PinM nh_port, FloatS nh_bb_frequency, FloatS Sample_Rate, UnsignedS Samples, RFSamplingModeS SamplingMode, StringS my_bb_waves, FloatS1D &my_bbi_waveform, FloatS1D &my_bbq_waveform,  BoolS load_wave, BoolS scale_waveform, UnsignedM loop_count);
       static  void    NhAwgCreateBBIQ_Pulse    ( PinM nh_port, FloatS nh_bb_frequency, FloatS Sample_Rate, UnsignedS Samples, RFSamplingModeS SamplingMode, StringS my_bb_waves, FloatS1D &my_bbi_waveform, FloatS1D &my_bbq_waveform,  BoolS load_wave, BoolS scale_waveform, UnsignedM loop_count);
       static  void    NhAwgCreateZigbee   ( PinM nh_port, IntS zigbee_waveform,   FloatS &Sample_Rate, UnsignedS Samples, RFSamplingModeS SamplingMode, StringS my_bb_waves, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, BoolS load_wave, BoolS scale_waveform);
       static  void    NhAwgCreateWiFi     ( PinM nh_port, IntS wifi_waveform,     FloatS &IF_Frequency, FloatS &Sample_Rate, UnsignedS Samples, RFSamplingModeS SamplingMode, StringS my_bb_waves, FloatS1D &nh_bbi_waveform, FloatS1D &nh_bbq_waveform, BoolS load_wave, BoolS scale_waveform);

       static  void    SetMarker0          (std::vector<unsigned> markerLocs, bool singleShot, bool enable);
       static  void    SetMarker1          (std::vector<unsigned> markerLocs, bool singleShot, bool enable);
       
};
extern NhSrcMod NHSRCMOD;

class NhMsrCW
{
    public:
    NhMsrCW();
    ~NhMsrCW();

      static  void    NhRFMsrCW_ResBW               ( PinM  nh_port, FloatS nh_frequency ,                                           FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg ,                                 RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM   &MeasPower, FloatM   &CalcMeasPower, FloatM1D &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup);
      static  void    NhRFMsrCWDdc_ResBW            ( PinM  nh_port, FloatS nh_frequency ,                                           FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFAverageModeS  Average_Mode ,  RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM   &MeasPower, FloatM   &CalcMeasPower, FloatM1D &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup);
      static  void    NhRFMsrCWDdc_IfResBW          ( PinM  nh_port, FloatS nh_frequency , FloatS nh_if_frequency , FloatS nh_if_bw, FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFAverageModeS  Average_Mode ,  RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM   &MeasPower, FloatM   &CalcMeasPower, FloatM1D &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup);
      static  void    NhRFMsrCWDdc_IfResBW_Trig     ( PinM  nh_port, FloatS nh_frequency , FloatS nh_if_frequency , FloatS nh_if_bw, FloatS nh_power_lvl ,  IntS trigger_type, FloatS trigger_level,  FloatS nh_resbw_meas, IntS Num_Avg , RFAverageModeS  Average_Mode ,  RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM   &MeasPower, FloatM   &CalcMeasPower, FloatM1D &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup);
      static  void    NhRFMsrModeCW_ResBW           ( PinM  nh_port, FloatS nh_frequency ,                                           NhSetupType nh_measure_mode , FloatS DSA_VAL1, FloatS DSA_VAL2,  FloatS nh_resbw_meas, IntS Num_Avg ,                                 RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM   &MeasPower, FloatM   &CalcMeasPower, FloatM1D &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup);
      static  void    NhRFMsrModeCWDdc_ResBW        ( PinM  nh_port, FloatS nh_frequency ,                                           NhSetupType nh_measure_mode , FloatS DSA_VAL1, FloatS DSA_VAL2,  FloatS nh_resbw_meas, IntS Num_Avg , RFAverageModeS  Average_Mode ,  RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM   &MeasPower, FloatM   &CalcMeasPower, FloatM1D &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup);
      static  void    NhRFMsrCW_IfResBW             ( PinM  nh_port, FloatS nh_frequency , FloatS nh_if_frequency , FloatS nh_if_bw, FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg ,                                 RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM   &MeasPower, FloatM   &CalcMeasPower, FloatM1D &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup);
      static  void    NhRFMsrCW_ResBWTrig           ( PinM  nh_port, FloatS nh_frequency ,                                           FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , IntS trigger_option, FloatS TriggerLevel , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM   &MeasPower, StringS  measure_cw_setup);
      static  void    NhRFMsrCaptureCW_ResBWTrig    ( PinM  nh_port, FloatS nh_frequency ,                                           FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , FloatM   &MeasPower, FloatM   &CalcMeasPower, FloatM1D &time_domain, FloatM1D  &freq_domain, StringS  measure_cw_setup);

      static  void    NhRFMsrCW_ResBW_M             ( PinML nh_port, FloatS nh_frequency , FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM1D &MeasPower, FloatM1D &CalcMeasPower, FloatM2D &time_domain, FloatM2D  &freq_domain);
      static  void    NhRFMsrCW_UserResBW           ( PinM  nh_port, FloatS nh_frequency , FloatS nh_power_lvl ,  FloatS LO_Offset, FloatS OccupiedBandwidth,  FloatS Sample_Rate, UnsignedS Sample_Size, IntS Num_Avg, RFPerformanceS RF_Performance , FloatS nh_wait_time );

};
extern NhMsrCW NHMSRCW;

class NhMsrMod
{
    public:
    NhMsrMod();
    ~NhMsrMod();
     
     static  void    NhRFMsrMOD_Capture    ( PinM  nh_port, FloatS nh_frequency , FloatS nh_if_frequency , FloatS nh_if_bw , FloatS nh_sample_rate , IntS nh_sample_size, IntS Num_Avg, FloatS nh_power_lvl , IntS trigger_option, FloatS TriggerLevel , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM1D &time_domain, FloatM1D  &freq_domain, FloatM &meas_power, FloatM &meas_evm, FloatM &capture_skew, StringS  measure_setup);  	    
	  static  void    NhRFMsrMOD_Zigbee     ( PinM  nh_port, FloatS nh_frequency ,                     FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM &MeasPower, FloatM &CalcMeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, FloatM &meas_evm_result, StringS  measure_cw_setup);
	  static  void    NhRFMsrMOD_WiFi       ( PinM  nh_port, FloatS nh_frequency , IntS wifi_waveform, FloatS nh_power_lvl ,  FloatS nh_resbw_meas, IntS Num_Avg , RFPerformanceS RF_Performance , FloatS nh_wait_time , FloatM &MeasPower, FloatM &CalcMeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, FloatM &meas_evm_result, StringS  measure_cw_setup);

};
extern NhMsrMod NHMSRMOD;
