#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_cal_object.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UnisonVars.h"                 // BoolS, FloatS, PinM
#include "UnisonRFCommon.h"             // idrivers/include/user/  
#include "dev/UTLRFCalObject.h"         // RFCalibrationScopeS, fffMap
#include "dev/UTLFocusFrequencySupport.h"
#include <memory>

namespace REDDRAGON
{
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CALFACTORS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  enum REDDRAGON_CAL_FACTOR
  {
    REDDRAGON_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN,
    REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN,
    REDDRAGON_SCALAR_SOURCE_DELTA_RF_PA_GAIN,
    REDDRAGON_SCALAR_SOURCE_DELTA_RF_GEN_GAIN,
    REDDRAGON_SCALAR_MEASURE_PATH_ABS_GAIN,                    // Measure RF path absolute gain with nominal RFFreq and IFFreq
    REDDRAGON_SCALAR_MEASURE_RF_DSA_DELTA_GAIN,                // Measure RF DSA delta w.r.t. nominal RFFreq
    REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN,                // Measure IF DSA delta w.r.t. nominal IFFreq
    REDDRAGON_SCALAR_MEASURE_IF_FREQ_DELTA_GAIN,               // Measure RF path gain delta w.r.t. nominal IFFreq
    REDDRAGON_NOISE_MEASURE,
    REDDRAGON_NOISE_SOURCE_AND_MEASURE,
    REDDRAGON_NOISE_SOURCE,
    REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM,
    REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM,
    REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM,
    REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM,
    REDDRAGON_AWG_MODULATION,
    REDDRAGON_NOISE_SOURCE_GAMMA,
    REDDRAGON_NOISE_MEASURE_GAMMA,
    REDDRAGON_MODULATION_CW_CORRECTION,
    REDDRAGON_MODULATION_CW_MSR_CORRECTION,
    REDDRAGON_EXTERNAL_SOURCE,
    // REDDRAGON_SCALAR_SOURCE_PA_INPUT_CIRCUIT_RELATIVE_GAIN,
    // REDDRAGON_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN,
    // REDDRAGON_SCALAR_SOURCE_INTERNAL_DSA_4LSB_RELATIVE_GAIN,
    // REDDRAGON_SCALAR_SOURCE_POWER_AMPLIFIER_RELATIVE_GAIN,
    // REDDRAGON_SCALAR_SOURCE_SECONDARY_REFERENCE_PATH_RELATIVE_GAIN,
    REDDRAGON_COEFFICIENT_NUM
  };

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CALFACTOR FFF modes
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  enum RD_FFF_MODE {
    RD_FFF_RF_SETUP_SOURCE,       // 0
    RD_FFF_RF_SETUP_MEASURE,      // 1
    RD_FFF_RF_SETUP_NOISE,        // 2
    RD_FFF_RF_SETUP_VECTOR,       // 3  port 1
    RD_FFF_RF_SETUP_VECTOR_PORT2, // 4  port 2 (optional)
    RD_FFF_RF_SETUP_SWEPT,        // 5  port 1
    RD_FFF_RF_SETUP_SWEPT_PORT2,  // 6  port 2 (optional)
    RD_FFF_RF_SOURCE_MOD,         // 7
    RD_FFF_MODE_NUM
  };

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS REDDRAGON_CAL_OBJECT
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class REDDRAGON_CAL_OBJECT : public UTL::UTL_CAL_OBJECT
  {
    public:
    REDDRAGON_CAL_OBJECT(int num_bricks, int firstPort = 1);
      ~REDDRAGON_CAL_OBJECT();
  
      UTL::BoolS SetupCalObject(
          UTL::RFCalibrationScopeS scope, UTL::PinML ports = UTL::UTL_VOID,
          UTL::BoolS use_service_fff = false, UTL::BoolS use_default_fff = false);
      
      UTL::BoolS SetupCalObject(
          UTL::RFCalibrationScopeS scope, UTL::PinML ports,
          UTL::BoolS use_service_fff, UTL::BoolS use_default_fff, UTL::BoolS use_incremental_fff);
      
      UTL::RFCalPortFreqList* GetPortList(
          UTL::RFSetupModeS Mode,
          UTL::RFAutoCalConnectModeS CalLoadboardMode = UTL::RF_AUTOCAL_DISCONNECTED,
          UTL::RFPortListRestrictionS FreqRestriction = UTL::RF_FREQUENCY_LIST_PER_PORT_GROUP, 
          UTL::fffMap(*myFuncPtr)(UTL::fffMap myFFFMaps) = NULL);
      UTL::RFCalPortFreqList* GetSweptPortList(
          UTL::RFSetupModeS Mode,
          UTL::fffSweptMap(*mySweptFuncPtr)(UTL::fffSweptMap myFFFSweptMaps),
          UTL::RFAutoCalConnectModeS CalLoadboardMode = UTL::RF_AUTOCAL_DISCONNECTED,
          UTL::RFPortListRestrictionS FreqRestriction = UTL::RF_FREQUENCY_LIST_PER_PORT_GROUP, 
          UTL::fffMap(*myFuncPtr)(UTL::fffMap myFFFMaps) = NULL);

    private:
      void createFFFMaps(UTL::BoolS use_service_fff, UTL::BoolS use_default_fff);
      void createFFFMaps(UTL::BoolS use_service_fff, UTL::BoolS use_default_fff, UTL::BoolS use_incremental_fff);
      
      void setup_TwoPort(const std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct>& data, 
                                 int port,
                                 double freqToStore, 
                                 bool needInterpolation, 
                                 double freqToStoreForInterpolation);
      
      void multiS_DerivationPath(const std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct>& data, 
                                 int port,
                                 int optionalPort,
                                 double freqToStore, 
                                 bool needInterpolation, 
                                 double freqToStoreForInterpolation);
      
      bool AddToMap(int port, double frequency, int mode, int port2 = 0);
      bool AddToMap(int port, const std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct>& data, int mode, int port2 = 0);
      void CopyFFF(std::string filename);
      // Copies the dcv automation files from the diags dir in the build if the files are not present on the current system
      void CopyDcvAutomation();
      // Copies the hut automation files from the diags dir in the build if the files are not present on the current system
      void CopyHutAutomation();
      
      // Function to convert port number into the Generic Adapter Board pin that is auto-generated for the diags.
      UTL::PinM GetGabPin(UTL::IntS port);

      // Return a complementary port that can be shorted on the adapterboard with the given one.
      int GetPortPair(int sourcePort);
      
      // Return adjacent port number (based on the Calibration teams input)
      int GetAdjPort(int sourcePort);

      void Debug(const char* format, ...);
  
      UTL::fffMap RD_FFFMap[RD_FFF_MODE_NUM]; // Local version of FFFMap (due to larger size as compared to FFFMap from base class UTL_CAL_OBJECT)
      UTL::fffSweptMap RD_FFFSweptMap[2]; //map will only be used by 2 modes, swept 1 port and swept 2 port, so size is 2
      
      //map to track center freqs used for modulation for swept so the freq plan only gets called once per unique sweep
      std::map<std::tuple<double, double, double>, std::set<double, std::less<double> > > centerFreqs; 
      
      //SweptSFFFManager* RD_SweptSFFF;
      int _num_bricks;
      int _firstPort;
      int _num_generators;
      int _num_dig_channels;
  
      bool _debug = false;
      bool _debug_file = false;
  };
}
