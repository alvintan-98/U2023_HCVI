#pragma once
/*************************************************************************\
* (c) Copyright 2023 Cohu Inc.                                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rfmux_cal_object.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UnisonVars.h"                 // BoolS, FloatS, PinM
#include "UnisonRFCommon.h"             // idrivers/include/user/  
#include "dev/UTLRFCalObject.h"         // RFCalibrationScopeS, fffMap
#include "dev/UTLFocusFrequencySupport.h"
#include "dev/UTLCalFactorCoverage.h"   // CFCoverage::CalFactorCoverage
#include <memory>
#include <vector>

namespace RFMUX
{

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // CALFACTORS
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    enum RFMUX_CAL_FACTOR
    {
        RFMUX_SCALAR_SOURCE_PATH_GAIN,  
        RFMUX_SCALAR_SOURCE_PATH_DELTA_GAIN,
        RFMUX_SCALAR_SOURCE_PATH_TEMPERATURE,        
        RFMUX_SCALAR_SOURCE_DELTA_RF_DSA_GAIN,
        RFMUX_SCALAR_MEASURE_PATH_GAIN,
        RFMUX_SCALAR_MEASURE_PATH_DELTA_GAIN,
        RFMUX_SCALAR_MEASURE_PATH_TEMPERATURE,        
        RFMUX_SCALAR_MEASURE_RF_DSA_DELTA_GAIN,
        RFMUX_SCALAR_MEASURE_DUT_DSA,                // Measure RD DUT DSA delta w.r.t. nominal RFFreq
        RFMUX_NOISE_MEASURE,
        RFMUX_NOISE_SOURCE_AND_MEASURE,
        RFMUX_NOISE_SOURCE,        
        RFMUX_AWG_MODULATION,
        RFMUX_VECTOR_ONE_PORT_ERROR_TERM,
        RFMUX_VECTOR_TWO_PORT_ERROR_TERM,
        RFMUX_SWEPT_ONE_PORT_ERROR_TERM,
        RFMUX_SWEPT_TWO_PORT_ERROR_TERM,
        RFMUX_COEFFICIENT_NUM
    };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // CALFACTOR FFF modes
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    enum RFMUX_FFF_MODE 
    {
        RFMUX_FFF_RF_SETUP_SOURCE,       // 0
        RFMUX_FFF_RF_SETUP_MEASURE,      // 1
        RFMUX_FFF_RF_SETUP_NOISE,        // 2
        RFMUX_FFF_RF_SETUP_VECTOR,       // 3  port 1
        RFMUX_FFF_RF_SETUP_VECTOR_PORT2, // 4  port 2 (optional)
        RFMUX_FFF_RF_SETUP_SWEPT,        // 5  port 1
        RFMUX_FFF_RF_SETUP_SWEPT_PORT2,  // 6  port 2 (optional)
        RFMUX_FFF_RF_SOURCE_MOD,         // 7
        RFMUX_FFF_MODE_NUM
    };

    // Cal factor coverage support - record the cal factor Key as the driver executes
    // so when a measurement is made we can figure out which cal factors were used.
    class CoverageCache {
        const int numModules = 8;
        const int numKey7Values = 3; // 0 (default), 1 (1st generator), 2 (2nd generator)
      public:
        bool inUse(void) { return !_coverageKeyCache.empty(); }
        void instantiate(void); // actually create the cache and start using it
        void dispose(void);     // release the cache memory and stop using it
        // It is assumed that the key plus current HW state is sufficient to figure out which cal factor was used.
        // (Key by itself is not - may need to know DSA state.)
        UTL::CAL_KEY& coverageKeyCacheAccess(int factor, int module, int key7)
        {
            return _coverageKeyCache[factor*(numModules*numKey7Values) + module*numKey7Values + key7];
        }

        void cacheCalFactors(int factor, int key1, int key2, int key3, int key4, int key5, int key6, int key7, int key8, double frequency);

        std::vector<UTL::CAL_KEY> _coverageKeyCache; // [RFMUX_COEFFICIENT_NUM][8/*port modules max*/][3/*2nd tone*/];
    };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // CLASS RFMUX_CAL_OBJECT
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class RFMUX_CAL_OBJECT : public UTL::UTL_CAL_OBJECT, public UTL::CFCoverage::CalFactorCoverable<RFMUX_CAL_OBJECT>
    {
    public:
        RFMUX_CAL_OBJECT(bool isBaseRFDualBrick);
        ~RFMUX_CAL_OBJECT();
  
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
              
        UTL::FACTOR_TYPE* Get(const RFMUX_CAL_FACTOR factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, const double frequency, const bool interpolate=true, UTL::FACTOR_TYPE* offset=NULL, int* num_factors=NULL, const bool error=true); 

        // for class CalFactorCoverable
        typedef UTL::CFCoverage::CalFactorCoverage<RFMUX_CAL_OBJECT> RFMUXCoverage;
        virtual void startCacheingCoverageState(void);
        virtual void stopCacheingCoverageState(void);
        virtual void markCurrentState(UTL::PinML pins, UTL::RFSetupModeS1D instr, RFMUXCoverage* coverage);
        virtual void dumpStates(UTL::PinML pins, UTL::RFSetupModeS1D instr, const char* fileNamePrefix, RFMUXCoverage* coverage);
        // markCurrentState support
        void markSourceFactors(UTL::PinM pin, bool secondTone, RFMUXCoverage* coverage);
        void markMeasureFactors(UTL::PinM pin, RFMUXCoverage* coverage);
      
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

        // Return the paired split mode channel for the given channel
        int GetSplitModePairedPort(int sourcePort);

        void Debug(const char* format, ...);

        UTL::fffMap RFMUX_FFFMap[RFMUX_FFF_MODE_NUM]; // Local version of FFFMap (due to larger size as compared to FFFMap from base class UTL_CAL_OBJECT)
        UTL::fffSweptMap RFMUX_FFFSweptMap[2]; //map will only be used by 2 modes, swept 1 port and swept 2 port, so size is 2

        //map to track center freqs used for modulation for swept so the freq plan only gets called once per unique sweep
        std::map<std::tuple<double, double, double>, std::set<double, std::less<double> > > centerFreqs; 


        int _firstPort;
        bool _isBaseRFDualBrick; //is source RF system dual brick / do we have 4 modules installed and provide RF even pins as well?

        bool _debug = false;
        bool _debug_file = false;
        CoverageCache _coverageCache;
    };

}