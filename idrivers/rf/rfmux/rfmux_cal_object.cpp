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
// rfmux_cal_object.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers

#include "rfmux_cal_object.h"
// Force template function instantiation for CalFactorCoverage<RFMUX_CAL_OBJECT> class
#define CALFACTORCOVERAGE_INSTANTIATE_TEMPLATES RFMUX::RFMUX_CAL_OBJECT
#include "dev/UTLCalFactorCoverageInstantiate.h"

#include "rfmux_driver.h"
#include "rfmux_config.h"
#include "rfmux_hardware.h"
#include "rfmux_global_init.h" // setupMgr                

// fff support
#include "dev/UTLFocusFrequencySupport.h"

// plugin support
#include "UnisonPlugin.h"
#include "UTLErrorHandler.hxx"

// /vobs/lc-comp
#include "testerbus/manager/TesterBusIf.h"

#include "../support_lib/reddragon_support/idriver/RedDragonSupport.h"



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RFMUX;
using namespace UTL;

// c++
#include <iterator>
#include <fstream>
#include <sstream>
#include <iomanip> // std::setw
#include <memory>
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace
{
    double const RFMUX_FREQUENCY_MIN(10e6); 
    double const RFMUX_FREQUENCY_MAX(8.5e9);
 
    // Warning: index is enum RFMUX_FFF_MODE thus array must be in sync with enum
    static std::string const RFMUX_FFF_MODE_STR[RFMUX::RFMUX_FFF_MODE_NUM] = {
        "RF_SETUP_SOURCE      ",
        "RF_SETUP_MEASURE     ",
        "RF_SETUP_NOISE       ",
        "RF_SETUP_VECTOR      ",
        "RF_SETUP_VECTOR_PORT2",
        "RF_SETUP_SWEPT       ",
        "RF_SETUP_SWEPT_PORT2 ",
        "RF_SOURCE_MOD        "
    };

    struct CAL_FACTORS
    {
        std::string name;
        int         num_keys;
        int         num_values;
    };

    //RFMUX muxMode=1 when in MUX mode; muxMode=2 when in SPLIT mode
    CAL_FACTORS CalFactors[] = {
        // CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3      : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
        //----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
       
        {"SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN",                           8,  1}, // PORT      : muxMode  : RDsrcPath : Tone=1   : level=1  : adj      : genOpt   : 0hiLNR/1hiSNR: RF FREQUENCY
        {"SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_DELTA_GAIN",                     8,  1}, // PORT      : muxMode  : RDsrcPath : Tone=1   : level=1  : adj=0    : genOpt=1 : 0hiLNR/1hiSNR: RF FREQUENCY
        {"SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_TEMPERATURE",                    7,  2}, // PORT      : muxMode  : RDsrcPath : Tone=1   : level=1  : adj=0    : genOpt=1 : 0        : RF FREQUENCY   //temperature[2]=[RD_temp, PME_temp]                            
        {"SCALAR_SOURCE_DELTA_RF_DSA_GAIN",                                     3, 128},// PORT      : muxMode=1: dsa(1-5)  : 0        : 0        : 0        : 0        : 0        : RF FREQUENCY
        {"SCALAR_MEASURE_PATH_ABS_GAIN",                                        8,  1}, // PORT      : RDmsrPath: RFDiscri  : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : RF FREQUENCY
        {"SCALAR_MEASURE_PATH_DELTA_GAIN",                                      8,  1}, // PORT      : RDmsrPath: RFDiscri  : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : RF FREQUENCY
        {"SCALAR_MEASURE_PATH_TEMPERATURE",                                     8,  2}, // PORT      : RDmsrPath: RFDiscri  : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : RF FREQUENCY   //temperature[2]=[RD_temp, PME_temp]
        {"SCALAR_MEASURE_RF_DSA_DELTA_GAIN",                                    2, 64}, // PORT      : muxMode=1:  0        : 0        : 0        : 0        : 0        : 0        : RF FREQUENCY
        {"SCALAR_MEASURE_DUT_DSA",                                              4, 128}, // PORT     : rd msr path: RFDiscr : RFDSA    : 0        : 0        : 0        : 0        : RF FREQUENCY
        {"NOISE_MEASURE",                                                       2,   4}, // PORT     : LO Side  : 0        : 0        : 0        : 0        : 0        : 0        : RF FREQUENCY
        {"NOISE_SOURCE_AND_MEASURE",                                            2,   2}, // ??       : ??       : ??       : 0        : 0        : 0        : 0        : 0        : ??
        {"NOISE_SOURCE",                                                        1,   2}, // PORT     :          :          :          :          :          :          :          : RF FREQUENCY        
        {"AWG_MODULATION",                                                      4,  5}, // PORT      : GEN ID   : AWGFILTER : AWGType  :          :          :          :          : RF FREQUENCY
        {"VECTOR_ONE_PORT_ERROR_TERM",                                          2,  6}, // PORT      : RDmsrPath:           :          :          :          :          :          : RF FREQUENCY
        {"VECTOR_TWO_PORT_ERROR_TERM",                                          4,  12}, // PORT1    : PORT 2   : PATH     : PATH 2   :          :          :          :          : RF FREQUENCY
        {"SWEPT_ONE_PORT_ERROR_TERM",                                           4,   6}, // PORT     : PATH     : STEPIDX1 : STEPIDX2 :          :          :          :          : RF CENTER FREQUENCY
        {"SWEPT_TWO_PORT_ERROR_TERM",                                           6,  12}, // PORT1    : PORT 2   : PATH     : PATH 2   : STEPIDX1 : STEPIDX2 :          :          : RF CENTER FREQUENCY

    };
    
    const int MULTIS_MAX_DERIVS = 5;  //Multiport S-Parameters on RedDragon, possible Derivation Path "Length"; i.e. 1-3, 3-5 = 2 paths; max of 5 per ALB config

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::RFMUX_CAL_OBJECT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_CAL_OBJECT::RFMUX_CAL_OBJECT(bool isBaseRFDualBrick) : UTL_CAL_OBJECT("PORTEXP", RFMUX_COEFFICIENT_NUM, 0), _firstPort(RFMUX_FIRST_PORT), _isBaseRFDualBrick(isBaseRFDualBrick)
{
    _debug = getenv("RFMUX_DEBUG_CAL_OBJECT");

    if (_debug) 
        Debug("RFMUX_CAL_OBJECT::RFMUX_CAL_OBJECT(%d)\n", RFMUX_COEFFICIENT_NUM);
    for (int i = 0 ; i < RFMUX_COEFFICIENT_NUM ; i++)
    {
        myCalFactorDescriptors[i].name = CalFactors[i].name;
        myCalFactorDescriptors[i].numOfKeys = CalFactors[i].num_keys;
        myCalFactorDescriptors[i].numValues = CalFactors[i].num_values;
    }
    myCalDataObject = new UTL_CAL_DATA(RFMUX_COEFFICIENT_NUM, this);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::~RFMUX_CAL_OBJECT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_CAL_OBJECT::~RFMUX_CAL_OBJECT()
{
	if (_debug) 
	  Debug("RFMUX_CAL_OBJECT::~RFMUX_CAL_OBJECT()\n");
	for (int i = 0; i < myNumCalFactors; i++)
		myCalFactorDescriptors[i].name.clear();
	myCalFactorDescriptors.clear();
	delete myCalDataObject;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::SetupCalObject()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS RFMUX_CAL_OBJECT::SetupCalObject(RFCalibrationScopeS scope, PinML ports, BoolS use_service_fff, BoolS use_default_fff)
{
    return SetupCalObject(scope, ports, use_service_fff, use_default_fff, false);
}

BoolS RFMUX_CAL_OBJECT::SetupCalObject(RFCalibrationScopeS scope, PinML ports, BoolS use_service_fff, BoolS use_default_fff, BoolS use_incremental_fff)
{
    if (_debug) 
        Debug("RFMUX_CAL_OBJECT::SetupCalObject(scope=%d, use_service_fff=%d, use_default_fff=%d)\n", (int)scope, (bool)use_service_fff ? 'T' : 'F', (bool)use_default_fff ? 'T' : 'F');

    BoolS flag = false; 
    switch (scope) {
    case RF_CALIBRATION_FULL_CAL: {
        myCalDataObject->ClearCalData();
        break;
    }
    case RF_CALIBRATION_SMART_CAL: {
        flag = fileExist(myCalDataObject->calfilename);
        break;
    }
    case RF_CALIBRATION_RESUME_CAL: // Not supported on RFMUX
    default:
        flag = false;
        break;
    }

    this->_firstPort = 33;

    // Now read the frequency files either user specified or default file
    createFFFMaps(use_service_fff, use_default_fff, use_incremental_fff);

    return flag;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::createFFFMaps()
// NOTE: Use local version of FFFMap called RFMUX_FFFMap (due to larger size as compared to FFFMap from base class UTL_CAL_OBJECT)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_CAL_OBJECT::createFFFMaps(BoolS use_service_fff, BoolS use_default_fff)
{
    createFFFMaps(use_service_fff, use_default_fff, false);
}

void RFMUX_CAL_OBJECT::createFFFMaps(BoolS use_service_fff, BoolS use_default_fff, BoolS use_incremental_fff)
{
    if (_debug)
        Debug("RFMUX_CAL_OBJECT::createFFFMaps(use_service_fff=%d, use_default_fff=%d, use_incremental_fff=%d)\n", (bool)use_service_fff ? 'T' : 'F', (bool)use_default_fff ? 'T' : 'F', (bool)use_incremental_fff ? 'T' : 'F');

    // number of records
    int num_records = 0;

    // user file
    std::string const default_fff("DEFAULT_REDDRAGONCALCFG.csv");
    std::string path("/ltx/testers/");
    path += getenv("LTX_TESTER");
    path += "/calfiles/";
    if (!use_service_fff && !use_default_fff && !use_incremental_fff) // normal user mode
        num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true);

    // default file
    if (num_records == 0 || use_default_fff)
    {
        CopyFFF(default_fff);
        std::string fff = path + default_fff;
        num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str(), true); // num_records is reset
    }

    // diag file
    if (!use_service_fff && !use_incremental_fff)
    {
        std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("rfmux");
        std::string fff = diagTaskPaths[0];
        fff += "/REDDRAGONCalibration_RFCALCFG.csv";
        num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str()); // num_records is incremented
    }
    
    // service file
    if (use_service_fff)
    {
        std::string service_fff("SERVICE_REDDRAGONCALCFG.csv");
        CopyFFF(service_fff);
        std::string fff = path + service_fff;
        num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str(), true); // num_records is reset
    }
  
    if (use_incremental_fff)
    {
        std::string incremental_fff("INCREMENTAL_REDDRAGONCALCFG.csv");
        CopyFFF(incremental_fff);
        std::string fff = path + incremental_fff;
        num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str(), true); // num_records is reset
    }

    // Put files for DCV automation onto tester if they don't exist
    CopyDcvAutomation();
    CopyHutAutomation();
  
    // debug
    bool DEBUG_FFFMAPS(!!getenv("RFMUX_DEBUG_FFFMAPS"));
    if (DEBUG_FFFMAPS) {
        std::string thefile(getenv("HOME"));
        thefile += "/FocusFreqFileDumpRFMUX.log";
        FILE *log(fopen(thefile.c_str(), "w"));
        UTLFocusFrequencySupport::DebugDump(log, 0);
        fclose(log);
    }

    // clear maps
    for (int mdx(0) ; mdx < RFMUX_FFF_MODE_NUM ; ++mdx)
    if (!RFMUX_FFFMap[mdx].empty())
        RFMUX_FFFMap[mdx].clear();
    
    for (int mdx(0) ; mdx < 2 ; ++mdx)
        if(!RFMUX_FFFSweptMap[mdx].empty())
            RFMUX_FFFSweptMap[mdx].clear();
        
    if(!centerFreqs.empty())
        centerFreqs.clear();
    
    // populate the focus frequency maps with data read from the files
    for (int fdx(0); fdx < num_records; ++fdx) 
    {        
        std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct> data(UTLFocusFrequencySupport::GetFocusFreqData(fdx));

        double const freq(data->frequency);
        if (freq < RFMUX_FREQUENCY_MIN || freq > RFMUX_FREQUENCY_MAX) 
        {
            std::ostringstream stm;
            stm << "RFMUX: Focus Frequency " << freq << " Hz should be between " << RFMUX_FREQUENCY_MIN << " Hz and " << RFMUX_FREQUENCY_MAX << " Hz. Skipping Focus Frequency entry \"" << data->mode << ", ";
            if (data->port)
                stm << data->port << ", ";
            else
                stm << "ALL, ";
            if (data->optPort != invalid_port) 
            {
                if (data->optPort)
                    stm << data->optPort;
                else
                    stm << "ALL";
            }
            stm << ", " << freq;
            if (data->mode == "RF_SETUP_SWEPT")
                stm << ", " << data->optStopFrequency;
            stm << "\".";
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, stm.str().c_str());
            continue; // TODO may need to enhance to limits per mode (source, measure, noise...)
        }
        // special user mode SourceOnly (RF32) not applicable to RD

        // 'all' in FFF is translated to 0, we will loop first_port to last_port, 33..64 if all, or just the single pin passed in if not 'all'
        int const first_port((data->port ? data->port : _firstPort));

        //If any even pins found and system is single Base RF Brick, silently skip entry
        if (!_isBaseRFDualBrick && first_port % 2 != _firstPort % 2) 
        {
            if (DEBUG_FFFMAPS) 
            {
                std::ostringstream stm;
                stm << "RFMUX: First Port id " << first_port << " is not supported on a system configuration with only one RF base system brick. Silently skipping Focus Frequency entry for \"" << data->mode << ", ";
                if (data->port)
                    stm << data->port << ", ";
                else
                    stm << "ALL, ";

                if (data->optPort != invalid_port) 
                {
                    if (data->optPort)
                        stm << data->optPort;
                    else
                        stm << "ALL";
                }

                stm << ", " << freq;
                if (data->mode == "RF_SETUP_SWEPT")
                    stm << ", " << data->optStopFrequency;
                stm << "\".";
                std::string thefile(getenv("HOME"));
                thefile += "/FocusFreqFileDumpRFMUX.log";
                std::ofstream ofs;
                ofs.open(thefile.c_str(), std::ofstream::out | std::ofstream::app);
                ofs << stm.str();
                ofs.close();
            }
            continue;
        }

        //if cross brick pair (odd pin and even optPort), skip
        if (data->optPort != invalid_port && data->optPort && /*cross-brick*/data->optPort % 2 != first_port % 2) 
        { // 2 port version
            // silently skip for odd port on even RD brick and even port on odd RD brick because this condition would occur from system wide user fff.
            if (DEBUG_FFFMAPS) 
            {
                std::ostringstream stm;
                stm << "RFMUX: Attempting cross brick pair. Silently skipping Focus Frequency entry for \"" << data->mode << ", ";
                if (data->port)
                    stm << data->port << ", ";
                else
                    stm << "ALL, ";

                if (data->optPort != invalid_port) 
                {
                    if (data->optPort)
                        stm << data->optPort;
                    else
                        stm << "ALL";
                }
                stm << ", " << freq;
                if (data->mode == "RF_SETUP_SWEPT")
                    stm << ", " << data->optStopFrequency;
                stm << "\".";
                std::string thefile(getenv("HOME"));
                thefile += "/FocusFreqFileDumpRFMUX.log";
                std::ofstream ofs;
                ofs.open(thefile.c_str(), std::ofstream::out | std::ofstream::app);
                ofs << stm.str();
                ofs.close();
            }
            continue;
        }
        
        //silently skip base pin entries in FFF (RF1-RF32), as base system DCV will take care of them
        if (first_port < RFMUX_FIRST_PORT || (data->optPort != invalid_port && data->optPort < RFMUX_FIRST_PORT && data->optPort > 0))
        {
            if (DEBUG_FFFMAPS) {
                std::ostringstream stm;
                stm << "RFMUX: Silently skipping Focus Frequency entry with PORTEXP (RF33+) pins \"" << data->mode << ", ";
                if (data->port)
                    stm << data->port << ", ";
                else
                    stm << "ALL, ";
                if (data->optPort != invalid_port) 
                {
                    if (data->optPort)
                        stm << data->optPort;
                    else
                        stm << "ALL";
                }
                stm << ", " << freq;
                if (data->mode == "RF_SETUP_SWEPT")
                  stm << ", " << data->optStopFrequency;
                stm << "\".";
                std::string thefile(getenv("HOME"));
                thefile += "/FocusFreqFileDumpRFMUX.log";
                std::ofstream ofs;
                ofs.open(thefile.c_str(), std::ofstream::out | std::ofstream::app);
                ofs << stm.str();
                ofs.close();
            }
            if (DEBUG_FFFMAPS && data->mode=="RF_SETUP_VECTOR") 
                std::cout << " skipping RF_SETUP_VECTOR: first_port="<< first_port << ". data->optPort="<< data->optPort << ". invalidPort="<< invalid_port <<std::endl;
            continue;
        }

        static double const freqLsb(1e6);
        int const removeDecimals(freq / freqLsb);
        double const freqToStore(removeDecimals * freqLsb);
        double const freqToStoreForInterpolation(freqToStore + freqLsb);
        bool const needInterpolation((freq - freqToStore) != 0.0);

        //if dual source RF system, we support even pins (34,36,38..) as well
        int stepSize = _isBaseRFDualBrick? 1 : 2;

        int const last_port((data->port ? data->port : RFMUX_MAX_PORTS));

        for (int port = first_port; port <= last_port; port += stepSize) 
        {
            // add port/frequency to corresponding map
            if (data->mode == "RF_SETUP_SOURCE")
            {      
                AddToMap(port, freqToStore, RFMUX_FFF_RF_SETUP_SOURCE);

                if (needInterpolation)
                {
                    AddToMap(port, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_SOURCE);
                }
            }
            else if (data->mode == "RF_SETUP_MEASURE") 
            {
                AddToMap(port, freqToStore, RFMUX_FFF_RF_SETUP_MEASURE);
                // RF_SETUP_MEASURE calfactors require the source to be calibrated so also add source option
                AddToMap(port, freqToStore, RFMUX_FFF_RF_SETUP_SOURCE);

                if (needInterpolation) 
                {
                    AddToMap(port, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_MEASURE);
                    AddToMap(port, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_SOURCE);
                }
            }
            else if (data->mode == "RF_SETUP_NOISE") 
            {
                AddToMap(port, freqToStore, RFMUX_FFF_RF_SETUP_NOISE);
                if (needInterpolation)
                AddToMap(port, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_NOISE);
            }
            else if (data->mode == "RF_SETUP_VECTOR") 
                setup_TwoPort(data, port, freqToStore, needInterpolation, freqToStoreForInterpolation);
            else if (data->mode == "RF_SETUP_SWEPT") 
                setup_TwoPort(data, port, freqToStore, needInterpolation, freqToStoreForInterpolation);   

            else if (data->mode == "RF_SOURCE_MOD") 
            {
                AddToMap(port, freqToStore, RFMUX_FFF_RF_SOURCE_MOD);
                if (needInterpolation)
                    AddToMap(port, freqToStoreForInterpolation, RFMUX_FFF_RF_SOURCE_MOD);
            }
        } //end for (int port..)
    } // end for (int fdx..)

    if (DEBUG_FFFMAPS) 
    {
        std::string thefile(getenv("HOME"));
        thefile += "/FocusFreqFileDumpRFMux.log";
        std::ofstream ofs;
        ofs.open(thefile.c_str(), std::ofstream::out | std::ofstream::app);
        ofs<<"\nFFFMap"<<std::endl;
        for (int mdx(0) ; mdx < RFMUX_FFF_MODE_NUM ; ++mdx) 
        {
            ofs<<" ["<<RFMUX_FFF_MODE_STR[mdx]<<"]"<<std::endl;
            for (fffMapIter ftr(RFMUX_FFFMap[mdx].begin()), fEnd(RFMUX_FFFMap[mdx].end()) ; ftr != fEnd; ++ftr)
                //if (RD_FFF_RF_SETUP_SWEPT == mdx || RD_FFF_RF_SETUP_SWEPT_PORT2 == mdx)
                //    RD_SweptSFFF->DumpStartStopRes(ofs);        
            {
                ofs<<std::fixed<<"  ["<<std::setw(2)<<ftr->first.first<<","<<std::setw(2)<<ftr->first.second<<"] = "<<std::scientific;
                std::copy(ftr->second.begin(), ftr->second.end(), std::ostream_iterator<double>(ofs, " "));
                ofs<<std::endl;
            }
        }
        ofs.close();
    }

    if (_debug)
        Debug("  FFF RECORDS=%ld\n", num_records);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::AddToMap()
// NOTE: Use local version of FFFMap called RD_FFFMap (due to larger size as compared to FFFMap from base class UTL_CAL_OBJECT)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RFMUX_CAL_OBJECT::AddToMap(int port, double frequency, int mode, int port2)
{
    if (_debug)
        Debug("RFMUX_CAL_OBJECT::AddToMap(port=%d, frequency=%f, mode=%d, port2=%d)\n", port, frequency, mode, port2);

    // look for port (or pair) in map
    fffMapIter i_map = RFMUX_FFFMap[mode].find(std::pair<int,int>(port,port2));

    // select correct frequency or frequencies (1MHz resolution)
    double frequency_1 = ((int)(frequency / 1e6))*1e6;
    double frequency_2 = (frequency == frequency_1 ? frequency : frequency_1 + 1e6);

    // if map found, just insert frequency
    if (i_map != RFMUX_FFFMap[mode].end())
    {
        i_map->second.insert(frequency_1);
        if (frequency_1 != frequency_2)
            i_map->second.insert(frequency_2);
    }
    // if map not found, create new frequency list
    else
    {
        doubleSet frequency_list;
        frequency_list.insert(frequency_1);
        if (frequency_1 != frequency_2)
            frequency_list.insert(frequency_2);
        RFMUX_FFFMap[mode][std::pair<int,int>(port,port2)] = frequency_list;
    }

    // always good?
    return true;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::AddToMap()
// Overload of the addToMap function, intended specifically for sweptS calobject entries. CURRENTLY DOES NOT CALL BuildSweptMeasureFrequencyPlan!!
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RFMUX_CAL_OBJECT::AddToMap(int port, const std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct>& data, int mode, int port2)
{   
    if (_debug)
        Debug("RFMUX_CAL_OBJECT::AddToMap(port=%d, startFreq=%f, stopFreq=%f, freqStep=%f, port2=%d)\n", 
            port, data->frequency, data->optStopFrequency, data->optFrequencyStep, port2);
    
    //tuples containing sweep args are used for each entry; first value is start freq, 2nd is stop, 3rd is freq step size.
    std::tuple<double, double, double> sweep(data->frequency, data->optStopFrequency, data->optFrequencyStep);
        
    std::map<std::tuple<double, double, double>, std::set<double, std::less<double> > >::iterator iter = centerFreqs.find(sweep);    
    std::set<double, std::less<double> > modFreqs;
    
    //if this sweep has already been used, just get it from the map
    if(iter != centerFreqs.end())
    {
        modFreqs = centerFreqs[sweep];
    }
    //otherwise call the freq plan to determine the list of center freqs for mod freqs and populate it in the map
    else
    {    
        //std::set<double, std::less<double> > m_measureFreqSet;
        //use arbitrary values for the path arguments so the freq plan knows this is for dcv; the value itself otherwise has no effect when passed in non-zero
        //REDDRAGON_DATA::BuildSweptMeasureFrequencyPlan(UTL_VOID, UTL_VOID, RF_RCV_PATH_6, RF_RCV_PATH_6, UTL_VOID, UTL_VOID, data->frequency, data->optStopFrequency, data->optFrequencyStep, m_measureFreqSet, RF_SWEPT_USER_FREQ_GRID);
        //for(int bandIndex = 0; bandIndex < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++bandIndex) 
        //{
        //    modFreqs.insert(REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex]);
        //}
        //centerFreqs[sweep] = modFreqs;
        //TODO: Bring RD BuildSweptMeasureFrequencyPlan? Or gotta figure out and let REDDRAGON handle everything?
    }            
    
    for(std::set<double, std::less<double> >::iterator modFreq = modFreqs.begin(); modFreq != modFreqs.end(); ++modFreq)
        AddToMap(port, *modFreq, RFMUX_FFF_RF_SOURCE_MOD);
    
    
    int task;
    if(mode == RFMUX_FFF_RF_SETUP_SWEPT)
        task = 0;
    else
        task = 1;
        
    // look for port (or pair) in map
    fffSweptMapIter i_map = RFMUX_FFFSweptMap[task].find(std::pair<int,int>(port,port2));
    
    // if map found, just insert frequency
    if (i_map != RFMUX_FFFSweptMap[task].end())
    {
        i_map->second.insert(sweep);
    }
    // if map not found, create new frequency list
    else
    {
        sweepSet sweep_list;
        sweep_list.insert(sweep);
        RFMUX_FFFSweptMap[task][std::pair<int,int>(port,port2)] = sweep_list;
    }

    // always good?
    return true;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetMaxGroupSize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short GetMaxPortGroupSize (RFSetupModeS Mode, unsigned short numBricks, unsigned short numGenerators, unsigned short numDIGChans, RFAutoCalConnectModeS CalLoadboardMode, RFResourceModeS GenMode)
   {
    unsigned short groupSize = 1;

	 //
	 // Assumed for now RF_GEN_PER_PORT 
	 //
	 if ( RF_GEN_PER_PORT == GenMode )
     {
	     if ( 1 == numBricks )
	     {
             switch (numGenerators)
             {
                 case 1: groupSize = 1; break;
                 case 2: groupSize = 2; break;
                 case 3: groupSize = 1; break;   // this configurations should not exists
                 case 4: groupSize = 1; break;   // this configurations should not exists
             }
	     }
	  else // ( 2 == numBricks )
	   {
	   switch (numGenerators)
        {
		   case 1: groupSize = 1; break;
		   case 2: groupSize = 2; break;
		   case 3: groupSize = 2; break; 
		   case 4: groupSize = 4; break; 
		}
	    }
	 }
	 
         // for 2 tones, the goupSize is halved for RF_GEN_PER_PORT
        if (groupSize > 1)
        {
            groupSize = ( RF_SOURCE_2TONE == Mode ) ? (groupSize/2) : (groupSize); 
        }
    
        // determine AutoCalLoadboard connection limitation
        unsigned short configLimit = 1;
        switch (CalLoadboardMode)
        {
            case RF_AUTOCAL_NOISE_SOURCE:                                            
            case RF_AUTOCAL_EXTERNAL_SOURCE: 
            configLimit = 1;                     
            break;
            case RF_AUTOCAL_POWER_SENSOR:    
            configLimit = 2;                     
            break;
            case RF_AUTOCAL_OPEN:
            case RF_AUTOCAL_SHORT:
            case RF_AUTOCAL_50OHM:
            case RF_AUTOCAL_75OHM:
            configLimit = (numBricks*2);         
            // we are using digitizer under these connection
            // make sure we don't exceed the digitizer number.
            configLimit = (configLimit > numDIGChans) ? numDIGChans : configLimit;
            break;
            case RF_AUTOCAL_THRU:                                                    
            case RF_AUTOCAL_THRU_10DB:       
            configLimit = numBricks;             
            break;
            default:
            break;      
        }
    
        // compare groupSize to configLimit; if groupSize is larger, clip to configLimit
        groupSize =  (groupSize > configLimit) ? configLimit : groupSize;
    
        return groupSize;
}

struct Cal2PortGroup
    {
	int A;
	int B;
    };
    
struct Cal4PortGroup
    {
	int A;
	int B;
	int C;
	int D;
    };

struct Cal2PortGroup  PortGroupSized2[16] =       { {  33,  39 }, {  35,  37 }, {  41, 47 }, { 43, 45 }, { 49, 55 }, { 51, 53 }, { 57, 63 }, { 59, 61 }, 
							{  34,  40 }, {  36,  38 }, { 42, 48 }, { 44, 46 }, { 50, 56 }, { 52, 54 }, { 58, 64 }, { 60, 62 }   };

//FIXME: Need this for PME?
struct Cal2PortGroup  PortGroupSized2_2Tone[16] = { {  1,  8 }, {  2,  7 }, {  3,  6 }, {  4,  5 }, {  9, 16 }, { 10, 15 }, { 11, 14 }, { 12, 13 }, 
							{ 17, 24 }, { 18, 23 }, { 19, 22 }, { 20, 21 }, { 25, 32 }, { 26, 31 }, { 27, 30 }, { 28, 29 }   };
struct Cal4PortGroup  PortGroupSized4[8] =        { {  1,  2,  7,  8 }, {  3,  4,  5,  6 }, {  9, 10, 15, 16 }, { 11, 12, 13, 14 }, 
							{ 17, 18, 23, 24 }, { 19, 20, 21, 22 }, { 25, 26, 31, 32 }, { 27, 28, 29, 30 } };
							
struct Cal2PortGroup GetCal2PortGroup(int index, RFSetupModeS Mode)  
    {
	if ( RF_SOURCE_2TONE == Mode ) 
	    return PortGroupSized2_2Tone[index];
	else
	    return PortGroupSized2[index];
    }
    
struct Cal4PortGroup GetCal4PortGroup(int index)  
{
    return PortGroupSized4[index];
}
  
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::GetGabPin()
// Function to convert RFMUX port number into the Generic Adapter Board pin that is auto-generated
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------  
PinM RFMUX_CAL_OBJECT::GetGabPin(IntS port)
{
     StringS newPinName("Slot230_");
     StringS pinNameSuffix = "RF_" + port.GetText();
     newPinName += pinNameSuffix;
     PinM gabPin(newPinName);
     return (gabPin);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::GetPortPair()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------  
int RFMUX_CAL_OBJECT::GetPortPair(int sourcePort)
{
    //                              33 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64
    static int pair_port[32] =     {34,33,36,35,38,37,40,39,42,41,44,43,46,45,48,47,50,49,52,51,54,53,56,55,58,57,60,59,62,61,64,63};
    static int pair_port_odd[32] = {35,36,33,34,39,40,37,38,43,44,41,42,47,48,45,46,51,52,49,50,55,56,53,54,59,60,57,58,63,64,61,62};

    if (sourcePort >= 33 && sourcePort <= 64)
    {
        if(myCalDataObject->GetCalMode() == RF_ENG_CAL_SERIAL)
            return pair_port_odd[sourcePort - 33];
        else
            return (_isBaseRFDualBrick ? pair_port[sourcePort - 33] : pair_port_odd[sourcePort - 33]);
    }
    else
        return -1;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::GetAdjPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------  
int RFMUX_CAL_OBJECT::GetAdjPort(int sourcePort)	//based on the Calibration teams input
{
    //                          33 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64
    static int adj_port[32] = { 43,44,41,42,47,48,45,46,35,36,33,34,39,40,37,38,59,60,57,58,63,64,61,62,51,52,49,50,55,56,53,54};

    if (sourcePort >= 33 && sourcePort <= 64)
        return adj_port[sourcePort - 33];
    else
        return -1;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::GetSplitModePairedPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------  
int RFMUX_CAL_OBJECT::GetSplitModePairedPort(int sourcePort)
{   
//                                33 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64         
    static int split_port[32] = { 47,48,45,46,43,44,41,42,39,40,37,38,35,36,33,34,63,64,61,62,59,60,57,58,55,56,53,54,51,52,49,50};

    if (sourcePort >= 33 && sourcePort <= 64)
        return split_port[sourcePort - 33];
    else
        return -1;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::GetPortList()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------  
// 	This function parses the FFFMaps and creates the parallel port / frequecy lists for DCV.  DCV can manually modify the
//  RFMUX_FFFMap using the optional function pointer.  This modification will be done before the parallel algorithm is called
// NOTE: Use local version of FFFMap called RFMUX_FFFMap (due to larger size as compared to FFFMap from base class UTL_CAL_OBJECT)
// ----------------------------------------------------------------------------------------------------------------------------------
RFCalPortFreqList*  RFMUX_CAL_OBJECT::GetPortList(RFSetupModeS Mode, RFAutoCalConnectModeS CalLoadboardMode, RFPortListRestrictionS  FreqRestriction,   fffMap (*myFuncPtr)(fffMap myFFFMap))
{   
    PinML pins, adjPins, buddyPins;
    FloatM1D FreqM1D;
    doubleSet myFreqList;

    fffMap workingFFFMap;
    fffMap::iterator  myMapIter;
    
    // TODO: this is a bit of a hack for now - do we need to do this for source, measure, and noise modes?
    bool const isPort2(CalLoadboardMode == RF_AUTOCAL_THRU || CalLoadboardMode == RF_AUTOCAL_THRU_10DB);
    if (Mode == RF_MEASURE)
        workingFFFMap = RFMUX_FFFMap[RFMUX_FFF_RF_SETUP_MEASURE];
    else if (Mode == RF_MEASURE_VECTOR)
			workingFFFMap = RFMUX_FFFMap[(isPort2) ? RFMUX_FFF_RF_SETUP_VECTOR_PORT2 : RFMUX_FFF_RF_SETUP_VECTOR];    
    else if (Mode == RF_SOURCE_MOD)
        workingFFFMap = RFMUX_FFFMap[RFMUX_FFF_RF_SOURCE_MOD];
    else if (Mode == RF_SOURCE_NOISE)
        workingFFFMap = RFMUX_FFFMap[RFMUX_FFF_RF_SETUP_NOISE];
    else
        workingFFFMap = RFMUX_FFFMap[RFMUX_FFF_RF_SETUP_SOURCE];
    if(Mode != RF_SETUP_NONE)
    {
        //createFFFMaps was called in the constructor.  If the user passes a function pointer otherwise we use the Default maps
        switch ( Mode )
        {
//      case RF_SETUP_NONE:
//          break;
        default :
            {
                myCalPortFreqList.clear(); 
                if ( !workingFFFMap.empty() )
                {
                    if ( myFuncPtr !=NULL )
                    {
                        if  (Mode == RF_MEASURE_VECTOR)
                            workingFFFMap = myFuncPtr(RFMUX_FFFMap[(isPort2) ? RFMUX_FFF_RF_SETUP_VECTOR_PORT2 : RFMUX_FFF_RF_SETUP_VECTOR]);                  
                        else if (Mode == RF_MEASURE)
                            workingFFFMap = myFuncPtr(RFMUX_FFFMap[RFMUX_FFF_RF_SETUP_MEASURE]);
                        else if (Mode == RF_SOURCE_NOISE)
                            workingFFFMap = myFuncPtr(RFMUX_FFFMap[RFMUX_FFF_RF_SETUP_NOISE]);
                        else if (Mode == RF_SOURCE_MOD)
                            workingFFFMap = myFuncPtr(RFMUX_FFFMap[RFMUX_FFF_RF_SOURCE_MOD]);
                        else
                            workingFFFMap = myFuncPtr(RFMUX_FFFMap[RFMUX_FFF_RF_SETUP_SOURCE]);
                    }

                    unsigned short maxPortGroupSize = 1;
                    if ( myCalDataObject->GetCalMode() == RF_ENG_CAL_SERIAL )
                    {
                        // serial, so, always one port at a time
                        maxPortGroupSize = 1;
                    }
                    else
                    {
                        if (_isBaseRFDualBrick) maxPortGroupSize = 2;
                    }

                    if ( maxPortGroupSize > 1 )
                    {
                        int i = 0;

                        // groups of 2
                        if ( maxPortGroupSize == 2 )
                        {
                            unsigned short numPortPairs = _isBaseRFDualBrick? 16 : 8;
                            for ( unsigned short idx = 0;  idx < numPortPairs; idx++ )
                            {
                                struct Cal2PortGroup cal2Ports = GetCal2PortGroup(idx, Mode);
                                //sprintf(portString, "RF32_%d+RF32_%d", cal2Ports.A, cal2Ports.B) ;
                                //if (  getenv("RF32_DEBUG_GETPORTLIST" )) cout << "Port: " << portString ;
                                //pins = portString;
                                pins =  GetGabPin(cal2Ports.A) + GetGabPin(cal2Ports.B);
                                //sprintf(portString, "RF32_%d+RF32_%d", GetPortPair(cal2Ports.A, NumBricks), GetPortPair(cal2Ports.B, NumBricks));
                                //if (  getenv("RF32_DEBUG_GETPORTLIST" )) cout << "     Buddy Port: " << portString << endl;
                                //buddyPins = portString;
                                buddyPins =  GetGabPin(GetPortPair(cal2Ports.A)) + GetGabPin(GetPortPair(cal2Ports.B));
                                //sprintf(portString, "RF32_%d+RF32_%d", GetAdjPort(cal2Ports.A), GetAdjPort(cal2Ports.B));                 
                                //adjPins = portString;
                                adjPins = GetGabPin(GetAdjPort(cal2Ports.A)) + GetGabPin(GetAdjPort(cal2Ports.B));

                                doubleSet            freqSuperSet;
                                doubleSet            freqList;
                                doubleSet::iterator  myFreqIter;

                                freqSuperSet.clear(); 

                                for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end();myMapIter++)
                                {
                                    // create superset of freq for ports A & B
                                    if (   ((*myMapIter).first.first == cal2Ports.A) 
                                        || ((*myMapIter).first.first == cal2Ports.B) )
                                    {
                                        freqList = (*myMapIter).second;
                                        for (myFreqIter = freqList.begin(); myFreqIter != freqList.end(); myFreqIter++)
                                        {
                                            freqSuperSet.insert(*myFreqIter);

                                        }
                                    }
                                }

                                if (freqSuperSet.size())
                                {
                                    FreqM1D.Resize(freqSuperSet.size());
                                    for ( i = 0, myFreqIter = freqSuperSet.begin(); myFreqIter != freqSuperSet.end(); myFreqIter++ )
                                    {
                                        FreqM1D[SITE_1][i] = *myFreqIter;
                                        if (  getenv("RF32_DEBUG_GETPORTLIST" ))  std::cout << "FreqM1D[SITE_1]["<< i <<"] = " << *myFreqIter << std::endl;
                                        i++;
                                    }

                                    TestFreqPortStructure myStruct(pins, FreqM1D, buddyPins, adjPins);
                                    myCalPortFreqList.push_back(myStruct);
                                }
                            }
                        }
                        else if ( maxPortGroupSize == 4 )
                        {
                            for ( unsigned short idx = 0;  idx < 8; idx++ )
                            {
                                struct Cal4PortGroup cal4Ports = GetCal4PortGroup(idx);
                                //sprintf(portString, "RF32_%d+RF32_%d+RF32_%d+RF32_%d", cal4Ports.A, cal4Ports.B, cal4Ports.C, cal4Ports.D) ;
                                //pins = portString;
                                pins =  GetGabPin(cal4Ports.A) + GetGabPin(cal4Ports.B) + GetGabPin(cal4Ports.C) + GetGabPin(cal4Ports.D);
                                //if (  getenv("RF32_DEBUG_GETPORTLIST" )) cout << "Port: "<< portString ;
                                //sprintf(portString, "RF32_%d+RF32_%d+RF32_%d+RF32_%d", GetPortPair(cal4Ports.A, NumBricks), GetPortPair(cal4Ports.B, NumBricks), GetPortPair(cal4Ports.C, NumBricks), GetPortPair(cal4Ports.D, NumBricks));
                                //if (  getenv("RF32_DEBUG_GETPORTLIST" )) cout << "     Buddy Port: " << portString << endl;
                                //buddyPins = portString;
                                buddyPins =  GetGabPin(GetPortPair(cal4Ports.A)) + GetGabPin(GetPortPair(cal4Ports.B)) + GetGabPin(GetPortPair(cal4Ports.C)) + GetGabPin(GetPortPair(cal4Ports.D));
                                //sprintf(portString, "RF32_%d+RF32_%d+RF32_%d+RF32_%d", GetAdjPort(cal4Ports.A), GetAdjPort(cal4Ports.B), GetAdjPort(cal4Ports.C), GetAdjPort(cal4Ports.D));
                                //adjPins = portString;
                                adjPins = GetGabPin(GetAdjPort(cal4Ports.A)) + GetGabPin(GetAdjPort(cal4Ports.B)) + GetGabPin(GetAdjPort(cal4Ports.C)) + GetGabPin(GetAdjPort(cal4Ports.D));

                                doubleSet            freqSuperSet;
                                doubleSet            freqList;
                                doubleSet::iterator  myFreqIter;

                                for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end();myMapIter++)
                                {
                                    // create superset of freq for ports A, B, C & D
                                    if ( ((*myMapIter).first.first == cal4Ports.A) 
                                         || ((*myMapIter).first.first == cal4Ports.B)
                                         || ((*myMapIter).first.first == cal4Ports.C) 
                                         || ((*myMapIter).first.first == cal4Ports.D) )
                                    {
                                        freqList = (*myMapIter).second;
                                        for (myFreqIter = freqList.begin(); myFreqIter != freqList.end(); myFreqIter++)
                                        {
                                            freqSuperSet.insert(*myFreqIter);
                                        }
                                    }
                                }

                                if ( freqSuperSet.size() )
                                {
                                    FreqM1D.Resize(freqSuperSet.size());

                                    for ( i=0, myFreqIter = freqSuperSet.begin(); myFreqIter != freqSuperSet.end(); myFreqIter++ )
                                    {
                                        FreqM1D[SITE_1][i] = *myFreqIter;
                                        if (  getenv("RF32_DEBUG_GETPORTLIST" )) std::cout << "FreqM1D[SITE_1]["<< i <<"] = " << *myFreqIter << std::endl;
                                        i++;
                                    }

                                    TestFreqPortStructure myStruct(pins, FreqM1D, buddyPins, adjPins);
                                    myCalPortFreqList.push_back(myStruct);
                                }
                            }
                        }

                    }
                    else // maxPortGroupSize == 1
                    {
                        // iterate thru RFMUX_FFFMap
                        for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end(); myMapIter++)
                        {
                            pins =  GetGabPin(myMapIter->first.first);
                            if (getenv("RF32_DEBUG_GETPORTLIST")) std::cout << "Port: " << pins << std::endl;
                            if (myMapIter->first.second == 0) 
                                buddyPins =  GetGabPin(GetPortPair(myMapIter->first.first));
                            else 
                                buddyPins =  GetGabPin(myMapIter->first.second);
                            if (  getenv("RF32_DEBUG_GETPORTLIST" )) std::cout << "     Buddy Port: " << buddyPins << std::endl;
                            adjPins =  GetGabPin(GetAdjPort(myMapIter->first.first));

                            // now we can convert from a set to a vector to be stored in the TestFreqPortStructure
                            
                            //myFreqList = (*myMapIter).second; 
                            myFreqList = myMapIter->second; 
                            //doubleList::iterator myFreqIter;
                            doubleSet::iterator myFreqIter;
                            int i = 0;

                            if (myFreqList.size())
                            {
                                FreqM1D.Resize(myFreqList.size());
                                //FreqM2D.Resize(myFreqList.size(), 1);
                                for (myFreqIter = myFreqList.begin(); myFreqIter != myFreqList.end(); myFreqIter++)
                                {
                                    FreqM1D[SITE_1][i] = *myFreqIter;
                                    //FreqM2D[SITE_1][i][0] = *doubleCalListIter;
                                    if (getenv("RF32_DEBUG_GETPORTLIST"))  std::cout << "FreqM1D[SITE_1][" << i << "] = " << *myFreqIter << std::endl;
                                    i++;
                                }

                                TestFreqPortStructure myStruct(pins, FreqM1D, buddyPins, adjPins);


                                myCalPortFreqList.push_back(myStruct);
                            }
                            
                            
                        } //mapiter loop
                    }
                }//if SourceFFFMap != empty
                break;
            }//default case
        }//switch
    }

    return &myCalPortFreqList;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::GetSweptPortList()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------  
RFCalPortFreqList*  RFMUX_CAL_OBJECT::GetSweptPortList(RFSetupModeS Mode, fffSweptMap (*mySweptFuncPtr)(fffSweptMap myFFFSweptMap), RFAutoCalConnectModeS CalLoadboardMode, RFPortListRestrictionS  FreqRestriction,   fffMap (*myFuncPtr)(fffMap myFFFMap))
{

    PinML pins, adjPins, buddyPins;
    FloatM1D startFreqM1D;
    FloatM1D stopFreqM1D;
    FloatM1D freqStepM1D;
    sweepSet myFreqList;

    fffSweptMap workingFFFMap;
    fffSweptMapIter  myMapIter;
    
    if (Mode != RF_MEASURE_SWEPT)
        return &myCalPortFreqList;
    
    bool const isPort2(CalLoadboardMode == RF_AUTOCAL_THRU || CalLoadboardMode == RF_AUTOCAL_THRU_10DB);
    workingFFFMap = RFMUX_FFFSweptMap[(isPort2) ? 1 : 0];
    myCalPortFreqList.clear(); 

    if ( !workingFFFMap.empty() )
    {
        
        if ( mySweptFuncPtr !=NULL )
            workingFFFMap = mySweptFuncPtr(RFMUX_FFFSweptMap[(isPort2) ? 1 : 0]);   
        
        unsigned short maxPortGroupSize = 1;
        if ( myCalDataObject->GetCalMode() == RF_ENG_CAL_SERIAL )
        {
            // serial, so, always one port at a time
            maxPortGroupSize = 1;
        }
      //  else
     //   {
       //     maxPortGroupSize = GetMaxPortGroupSize(Mode, _num_bricks, _num_generators, _num_dig_channels, CalLoadboardMode, RF_GEN_PER_PORT);  
    //    }
        
        if(maxPortGroupSize > 1)
        {
            Cal4PortGroup cal4Ports {};
            Cal2PortGroup cal2Ports {};
            // groups of 2
            if ( maxPortGroupSize == 2 )
            {
                unsigned short numPortPairs = (_isBaseRFDualBrick) ? 16 : 8;
                for ( unsigned short idx = 0;  idx < numPortPairs; idx++ )
                {
                    Cal2PortGroup cal2Ports = GetCal2PortGroup(idx, Mode);
                    pins =  GetGabPin(cal2Ports.A) + GetGabPin(cal2Ports.B);
                    buddyPins =  GetGabPin(GetPortPair(cal2Ports.A)) + GetGabPin(GetPortPair(cal2Ports.B));
                    adjPins = GetGabPin(GetAdjPort(cal2Ports.A)) + GetGabPin(GetAdjPort(cal2Ports.B));
                    
                }
            }
            else if ( maxPortGroupSize == 4 )
            {
                for ( unsigned short idx = 0;  idx < 8; idx++ )
                {
                    Cal4PortGroup cal4Ports = GetCal4PortGroup(idx);
                    pins =  GetGabPin(cal4Ports.A) + GetGabPin(cal4Ports.B) + GetGabPin(cal4Ports.C) + GetGabPin(cal4Ports.D);
                    buddyPins =  GetGabPin(GetPortPair(cal4Ports.A)) + GetGabPin(GetPortPair(cal4Ports.B)) + GetGabPin(GetPortPair(cal4Ports.C)) + GetGabPin(GetPortPair(cal4Ports.D));
                    adjPins = GetGabPin(GetAdjPort(cal4Ports.A)) + GetGabPin(GetAdjPort(cal4Ports.B)) + GetGabPin(GetAdjPort(cal4Ports.C)) + GetGabPin(GetAdjPort(cal4Ports.D));   
                    
                }
            }
            
            sweepSet            freqSuperSet;
            sweepSet            freqList;
            sweepSet::iterator  myFreqIter;
    
            freqSuperSet.clear(); 
    
            for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end();myMapIter++)
            {
                bool calPorts = false;
                
                if(maxPortGroupSize == 2)
                    calPorts = ((*myMapIter).first.first == cal2Ports.A) 
                    || ((*myMapIter).first.first == cal2Ports.B) ;
                else if(maxPortGroupSize == 4)
                    calPorts = ((*myMapIter).first.first == cal4Ports.A) 
                     || ((*myMapIter).first.first == cal4Ports.B)
                     || ((*myMapIter).first.first == cal4Ports.C) 
                     || ((*myMapIter).first.first == cal4Ports.D);
                
                // create superset of freq for ports A & B
                if (calPorts)
                {
                    freqList = (*myMapIter).second;
                    for (myFreqIter = freqList.begin(); myFreqIter != freqList.end(); myFreqIter++)
                    {
                        freqSuperSet.insert(*myFreqIter);
                    }
                }
            }
    
            if (freqSuperSet.size())
            {
                startFreqM1D.Resize(freqSuperSet.size());
                stopFreqM1D.Resize(freqSuperSet.size());
                freqStepM1D.Resize(freqSuperSet.size());
                
                int i;
                for (i = 0, myFreqIter = freqSuperSet.begin(); myFreqIter != freqSuperSet.end(); myFreqIter++ )
                {
                    startFreqM1D[SITE_1][i] = std::get<0>(*myFreqIter);
                    stopFreqM1D[SITE_1][i] = std::get<1>(*myFreqIter);
                    freqStepM1D[SITE_1][i] = std::get<2>(*myFreqIter);
                    if (  getenv("REDDRAGON_DEBUG_INFO" ))  std::cout << "startFreqM1D[SITE_1]["<< i <<"] = " << std::get<0>(*myFreqIter) << std::endl;
                    i++;
                }
    
                TestFreqPortStructure myStruct(pins, buddyPins, startFreqM1D, stopFreqM1D, freqStepM1D, adjPins);
                myCalPortFreqList.push_back(myStruct);
            }
        }
        else
        {
            // iterate thru RD_FFFMap
            for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end(); myMapIter++)
            {
                pins =  GetGabPin(myMapIter->first.first);
                if (getenv("REDDRAGON_DEBUG_INFO")) std::cout << "Port: " << pins << std::endl;
                if (myMapIter->first.second == 0) 
                    buddyPins =  GetGabPin(GetPortPair(myMapIter->first.first));
                else 
                    buddyPins =  GetGabPin(myMapIter->first.second);
                if (  getenv("REDDRAGON_DEBUG_INFO" )) std::cout << "     Buddy Port: " << buddyPins << std::endl;
                adjPins =  GetGabPin(GetAdjPort(myMapIter->first.first));

                // now we can convert from a set to a vector to be stored in the TestFreqPortStructure 
                myFreqList = myMapIter->second; 
                sweepSet::iterator myFreqIter;
                int i = 0;
                
                if (myFreqList.size())
                {
                    startFreqM1D.Resize(myFreqList.size());
                    stopFreqM1D.Resize(myFreqList.size());
                    freqStepM1D.Resize(myFreqList.size());
                    for (myFreqIter = myFreqList.begin(); myFreqIter != myFreqList.end(); myFreqIter++)
                    {
                        startFreqM1D[SITE_1][i] = std::get<0>(*myFreqIter);
                        stopFreqM1D[SITE_1][i] = std::get<1>(*myFreqIter);
                        freqStepM1D[SITE_1][i] = std::get<2>(*myFreqIter);
                        
                        if (getenv("REDDRAGON_DEBUG_INFO"))  std::cout << "FreqM1D[SITE_1][" << i << "] = " << std::get<0>(*myFreqIter) << std::endl;
                        i++;
                    }

                    TestFreqPortStructure myStruct(pins, buddyPins, startFreqM1D, stopFreqM1D, freqStepM1D, adjPins);
                    myCalPortFreqList.push_back(myStruct);
                }
                
                
            } //mapiter loop
        
        }        
           
       
        
    }
    
    
    return &myCalPortFreqList;
}    
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::CopyFFF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_CAL_OBJECT::CopyFFF(std::string filename)
{
    const char *tester = getenv("LTX_TESTER");
    if (tester && *tester != '\0')
    {
        std::string copy_to = std::string("/ltx/testers/")+tester+std::string("/calfiles/")+filename;
        if (!fileExist(copy_to))
        {
            std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("rfmux");
            std::string copy_from = diagTaskPaths[0];
            copy_from += "/" + filename;    
            std::ifstream infile(copy_from.c_str(), std::ios_base::binary);
            std::ofstream outfile(copy_to.c_str(), std::ios_base::binary);
            outfile << infile.rdbuf();
        }
    }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::multiS_DerivationPath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_CAL_OBJECT::multiS_DerivationPath(
    const std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct>& data,  
    int port,
    int optionalPort,
    double freqToStore, 
    bool needInterpolation, 
    double freqToStoreForInterpolation)
{
    //convert to base pin to use REDDRAGON_SUPPORT table
    
    int rdEquivPort = port - 32;
    int rdEquivOptPort = optionalPort - 32;
    
    bool isSwept = data->mode == "RF_SETUP_SWEPT";
    
    if (_debug) Debug("\tV2P: Derivation Required!\n");
                            
    std::vector<int> pathMarkers[MULTIS_MAX_DERIVS][32];  //Map that tracks the possible derivations paths  
    for (int i = 0; i<MULTIS_MAX_DERIVS; ++i)  //Initialize the map
    {
        for (int p = 0; p<32; ++p)
            pathMarkers[i][p].push_back(-1);
    }
          
    using namespace REDDRAGON; // for PortList in RedDragonSupport              
    PortList derivList[MULTIS_MAX_DERIVS];
  
    bool foundDeriv = false;
    int derivLoop = 0;
    while (!foundDeriv && derivLoop < MULTIS_MAX_DERIVS)
    {
        if (_debug) Debug("\tV2P: Deriv Path search derivLoop ** %d\n", derivLoop);
        
        PortList pList;
        if (derivLoop)
            pList= derivList[derivLoop-1];  //Next derivation level in we scan the prior port's Direct Cal list
        else
            pList= portPairsBase[rdEquivPort];     //Start with the first port's Direct Cal list

        //Scan the Derived Pairs, populate the list, check for desired port before breaking
        // The outerPort list is derivation layer[derivLoop]
        // The innerPort list is derivation layer[derivLoop+1], which is a flattened list of the outerPort's Direct Cal list
        for (PortList::const_iterator portOuterIter(pList.begin()), pEnd(pList.end()); portOuterIter != pEnd; ++portOuterIter) 
        {
            int const outerPort(*portOuterIter);
            PortList innerPortList = portPairsBase[outerPort];

            for (PortList::const_iterator portIter(innerPortList.begin()), pEnd(innerPortList.end()); portIter != pEnd; ++portIter)
            {
                int const pPair(*portIter);
                //add to the running list, align with derivation order
                derivList[derivLoop].push_front(pPair);
                pathMarkers[derivLoop][pPair-1].push_back(outerPort-1) ; //Breadcrumb trail to map how deriv port got added

                if (pPair == rdEquivOptPort)
                {
                    foundDeriv = true;
                    break;
                }
            }//For... inner port list
                                        
            derivList[derivLoop].sort();
            derivList[derivLoop].unique(); //If we already mapped that port once, don't include it again
            
            if (foundDeriv)
                break;
            
        }///For... outer port list
        
        if (!foundDeriv)
            ++derivLoop;
    }
                    
    //Now figure out the path to get there
    if (foundDeriv)
    {
        if (_debug) Debug("\tV2P: Found Deriv List, mapping path for ports %d & %d\n", port, optionalPort);
    
        PortList derivPath;
        derivPath.push_front(rdEquivOptPort); //The last port is the optPort
        int matchPort = rdEquivOptPort;
        for(int derivPathIter = derivLoop; derivPathIter >=0; --derivPathIter)
        {
            //For each level of derivation, find the matching port from the direct cal path and walk it backwards
            PortList pList2;
            if (derivPathIter)
                pList2= derivList[derivPathIter-1];
            else
                pList2= portPairsBase[matchPort];
                
            //Remove any previously used ports as possible derivation ports, this avoids circling back to a previous port
            for (PortList::const_iterator portIter(derivPath.begin()), pEnd(derivPath.end()); portIter != pEnd; ++portIter) 
            {
                int const pRem(*portIter);
                pList2.remove( pRem ); 
            }
            
            //Scan the Derived Pairs, populate the list, check for desired port before breaking
            bool matchFound = false;  //By logic we should never NOT find the match, but let's be sure
            for (PortList::const_iterator portIter(pList2.begin()), pEnd(pList2.end()); portIter != pEnd; ++portIter) 
            {
                int const pDerived(*portIter);
                //Always look back to the direct cal path to find the match
                for (PortList::const_iterator portIter2(portPairsBase[pDerived].begin()), pEnd(portPairsBase[pDerived].end()); portIter2 != pEnd; ++portIter2) 
                {
                    int const pDirect(*portIter2);
                    std::vector<int>::iterator markerIter = find (pathMarkers[derivPathIter][matchPort-1].begin(), pathMarkers[derivPathIter][matchPort-1].end(), pDerived-1);
                    if (pDirect == matchPort && markerIter != pathMarkers[derivPathIter][matchPort-1].end())
                    {
                        matchFound = true;
                        derivPath.push_front(pDerived);
                        
                        break;
                    }       
                }
            
                if (_debug) Debug("\t\tV2P: Deriv Path mapping, derivLoop ** %d ; Port %d maps to Port %d ?? %s\n", derivPathIter, matchPort, pDerived, matchFound ? "T" : "F" );
                
                if (matchFound)
                {
                    matchPort = pDerived;
                    break;    
                }                     
            }//look for matchPort
        
            if (!matchFound)
            {
                std::ostringstream stm;
                stm << "PORTEXP: VECTOR 2-PORT, invalid pairs " << port << " & " << optionalPort;
                UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, stm.str().c_str());
            }
            
        } //end for... derivPathIter
    
        std::vector<int> derivPathVector;
        derivPath.push_front(rdEquivPort); //port The first port is the starting port
        //Bang through the path, contiguous entries are port pairs required for derivation.  Get rid of forward_list and use regular vector
        for (PortList::const_iterator portIter(derivPath.begin()), pEnd(derivPath.end()); portIter != pEnd; ++portIter) 
        {
            derivPathVector.push_back(*portIter);
        }
        
        int szOf = derivPathVector.size();
        for (int d=0; d<szOf-1; ++d)
        {                            
            int portA = derivPathVector[d];
            int portB = derivPathVector[d+1];
            
            if (_debug) Debug("\t\tV2P: Port %d to Port %d requires derivation Direct Cal Port %d to Port %d\n", port, optionalPort, portA, portB);
            
            //1-->2
            REDDRAGON::REDDRAGON_SUPPORT::PopulateDerivationPath(isSwept, rdEquivPort, rdEquivOptPort, portA);
            REDDRAGON::REDDRAGON_SUPPORT::PopulateDerivationPath(isSwept, rdEquivPort, rdEquivOptPort, portB);        
            
            //translate results to RFMUX pins
            portA += 32;
            portB += 32;
            
            if (isSwept)
            {
                AddToMap(portA, data, RFMUX_FFF_RF_SETUP_SWEPT_PORT2, portB);
                AddToMap(portB, data, RFMUX_FFF_RF_SETUP_SWEPT_PORT2, portA);
                AddToMap(portB , data, RFMUX_FFF_RF_SETUP_SWEPT);
            }//Swept
            else
            {
                AddToMap(portA, freqToStore, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, portB);
                AddToMap(portB, freqToStore, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, portA);
                
                AddToMap(portB, freqToStore, RFMUX_FFF_RF_SETUP_VECTOR); // requires 1 port swept to be calibrated for optional_port of the 2-port swept
            }//Vector
            
            if (needInterpolation && !isSwept) 
            {
                AddToMap(portA, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, portB);
                AddToMap(portB, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, portA);
                AddToMap(portB, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_VECTOR);
            }//needInterpolation
            
        }//Port Iterative derivPath
        
        //Also add the path that requires the derivation
        if(isSwept)
        {
            AddToMap(port,         data, RFMUX_FFF_RF_SETUP_SWEPT_PORT2, optionalPort);
            AddToMap(optionalPort, data, RFMUX_FFF_RF_SETUP_SWEPT_PORT2, port);
            AddToMap(optionalPort, data, RFMUX_FFF_RF_SETUP_SWEPT);
        }//swept 
        else
        {
            AddToMap(port,         freqToStore, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, optionalPort);
            AddToMap(optionalPort, freqToStore, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, port);
            
            AddToMap(optionalPort, freqToStore, RFMUX_FFF_RF_SETUP_VECTOR);
        }//vector 

        if (needInterpolation && !isSwept) 
        {
            AddToMap(port,         freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, optionalPort);
            AddToMap(optionalPort, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, port);
            AddToMap(optionalPort, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_VECTOR);
        }//needInterpolation
        
        
        //Now flip the orientation of derivation and stuff optPort->port
        std::vector<int> innerList = REDDRAGON::REDDRAGON_SUPPORT::RetrieveDerivationPath(isSwept, rdEquivPort, rdEquivOptPort);
        szOf = innerList.size();    
        if (szOf>=3 && szOf <=6)
        {                                
            //2-->1
            for (int d=szOf-1; d>=1; --d)
            {                            
                int portA = innerList[d]  +1;
                int portB = innerList[d-1]+1;
                if (_debug) Debug("\t\tV2P: Port %d to Port %d requires derivation Direct Cal Port %d to Port %d\n", optionalPort, port, portA, portB);

                REDDRAGON::REDDRAGON_SUPPORT::PopulateDerivationPath(isSwept, rdEquivOptPort, rdEquivPort, portA);
                REDDRAGON::REDDRAGON_SUPPORT::PopulateDerivationPath(isSwept, rdEquivOptPort, rdEquivPort, portB);
            }
        }
    }
    else //!foundDeriv... invalid pairing, report to user
    {
        //Only report in the event that port is specified as opposed to 'ALL'
        if (data->port && data->optPort)  //ALL=0 
        {
            std::ostringstream stm;
            stm << "PORTEXP: VECTOR 2-PORT, invalid pairs " << port << " & " << optionalPort;
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, stm.str().c_str());
        }
    }
}//multiS_DerivationPath()

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::setup_TwoPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_CAL_OBJECT::setup_TwoPort(
    const std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct>& data, 
    int port,
    double freqToStore, 
    bool needInterpolation, 
    double freqToStoreForInterpolation)
{
    bool isSwept;
    if(data->mode == "RF_SETUP_SWEPT")
        isSwept = true;
    else 
        isSwept = false; //isVector 
        
    int optionalPort = data->optPort;
    
    //rd equivalents to be able to use RD support functions and tables
    int rdEquivPort = port - 32;
    int rdEquivOptPort = optionalPort - 32;
    
    if (_debug)
    {
        Debug("RF_SETUP_VECTOR\t Port: %d Port: %d\n", port, optionalPort);




        //std::cout << "RF_SETUP_VECTOR: Port " << data->port << " optionalPort " << optionalPort << "\n";            
    }

    // 1 port is required to be calibrated for optional 2 port
    if (isSwept)
        AddToMap(port, data, RFMUX_FFF_RF_SETUP_SWEPT); // 1 port //freqtostore = 0 for all swept 
    else
    {
        AddToMap(port, freqToStore, RFMUX_FFF_RF_SETUP_VECTOR); // 1 port
    }
    
    if (needInterpolation && !isSwept) 
    {
      AddToMap(port, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_VECTOR);
    }
    
    using namespace REDDRAGON; //for PortList in RedDragonSupport
    PortList pListA, pListB;
    
    if (optionalPort != invalid_port) 
    { // 2 port version            
         //Handle "ALL" vs. specific ports by using loop and building the PortLists accordingly
         if (port==0) //ALL
         {
            for(int i=64;i>32; --i)
                pListA.push_front(i);
         }
         else if (port != invalid_port)
            pListA.push_front(port);

         if (optionalPort==0) //ALL
         {
            for(int i=64;i>32; --i)
                pListB.push_front(i);
         }
         else if (optionalPort != invalid_port)
            pListB.push_front(optionalPort);
         
         for (PortList::const_iterator portAIter(pListA.begin()), pEnd(pListA.end()); portAIter != pEnd; ++portAIter) 
         {
            port = *portAIter;

            for (PortList::const_iterator portBIter(pListB.begin()), pEnd(pListB.end()); portBIter != pEnd; ++portBIter) 
            {
                optionalPort = *portBIter; 
                
                rdEquivPort = port - 32;
                rdEquivOptPort = optionalPort - 32;
                
                //Restrictions to Multi-S are same QPM and cross brick
                if ( port % 2 != optionalPort % 2 )  //cross brick
                    continue;
                
                if ( port % 8 == optionalPort % 8 )  //same QPM
                    continue;
            


                bool isDirect = REDDRAGON::REDDRAGON_SUPPORT::IsDirectV2PCalPair(rdEquivPort, rdEquivOptPort);  //Check for direct cal, if direct no need for Multi-S derivations
            
                if (!isDirect)
                {
                   
                   multiS_DerivationPath(data, port, optionalPort, freqToStore, needInterpolation, freqToStoreForInterpolation); 
                    
                } //isDirect.... Port pair is a direct cal, Multi-S derivation not required
                else
                { 
                    for (PortList::const_iterator ptr(portPairsBase[rdEquivPort].begin()), pEnd(portPairsBase[rdEquivPort].end()); ptr != pEnd; ++ptr) 
                    {
                        // port2 come from RD list, need to convert to RFMUX port to be used below
                        int const port2 = *ptr + 32;
                        
                        if (rdEquivOptPort && (rdEquivOptPort) != *ptr)
                            continue; // the focus freq data for the optional port is not "ALL", do not add all port options
        
                        if (_debug) Debug("\tV2P: Direct AddToMap Ports %d & %d\n", port, port2);

                        
                        if(isSwept)
                        {
                            AddToMap(port, data, RFMUX_FFF_RF_SETUP_SWEPT_PORT2, port2);
                            if (optionalPort) // the focus freq data for the optional port is not "ALL", we need to add the opposite orientation to the 2-port swept map
                                AddToMap(port2, data, RFMUX_FFF_RF_SETUP_SWEPT_PORT2, port);
                            
                            AddToMap(port2, data, RFMUX_FFF_RF_SETUP_SWEPT); // requires 1 port swept to be calibrated for optional_port of the 2-port swept
                        }
                        else
                        {
                            AddToMap(port, freqToStore, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, port2);
        
                            AddToMap(port2, freqToStore, RFMUX_FFF_RF_SETUP_VECTOR); // requires 1 port swept to be calibrated for optional_port of the 2-port swept
                        }
                        
                        if (needInterpolation && !isSwept) 
                        {
                            AddToMap(port, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, port2);
                            if (optionalPort)
                                AddToMap(port2, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_VECTOR_PORT2, port);
                            AddToMap(port2, freqToStoreForInterpolation, RFMUX_FFF_RF_SETUP_VECTOR);
                        }//needInterpolation
                    }
                }
            } //For portListB
        }//For portListA    
    }//!invalid_port
    
}//setup_TwoPort()


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::CopyDcvAutomation()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_CAL_OBJECT::CopyDcvAutomation()
{
    const char *tester = getenv("LTX_TESTER");
    if (tester && *tester != '\0')
    {
        std::vector<std::string> files;
        files.push_back("Dcv_Auto_Run.py");
        files.push_back("smcplus.conf");
        files.push_back("smcplus_BoardUser_setuplist_automation.xml");
        
        for(auto filename : files)
        {       
            std::string copy_to = std::string("/ltx/testers/")+tester+std::string("/checker_data/dcv_automation/");
            
            if(!opendir(copy_to.c_str()))
                mkdir(copy_to.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
            
            copy_to += filename;
            
            if (!fileExist(copy_to))
            {
                std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("rfmux");
                std::string copy_from = diagTaskPaths[0] + "/dcv_automation/" + filename; 
                std::ifstream infile(copy_from.c_str(), std::ios_base::binary);
                std::ofstream outfile(copy_to.c_str(), std::ios_base::binary);
                
                //have to write part specific info to the config file
                if(filename.compare("smcplus.conf") == 0)
                {
                    std::string line;
                    bool lineFound = false;
                    
                    while(infile >> line)
                    {
                        //issue warning if line not found
                        if(line.compare("[PerRoleSettings/BoardUser/Inventory/Cage0]") == 0)
                        {
                            lineFound = true;
                            
                            //skip to the next line
                            line += "\n";
                            outfile << line;
                            infile >> line;
                            
                            std::string slot = std::to_string(RFMUX_HARDWARE::get().GetBrick()->getInstrInfo().getSlotId());
                            const char * sn = RFMUX_HARDWARE::get().GetBrick()->getInstrInfo().getId().serialNum().c_str();
                            
                            line = "[PerRoleSettings/BoardUser/Inventory/Cage0/Slot";
                            line += slot;
                            line += "]\n";
                            outfile << line;
                            
                            //next line is instrument                       
                            line = "instrument=LTXC_PORTEXP\n";
                            outfile << line;
                            
                            //next line is p/n
                            line = "part_nm=979-2028\n";
                            outfile << line;
                            
                            //next line is s/n
                            line = "serial_nm="; 
                            line += sn;
                            line += "\n";
                            outfile << line;
                            
                            //next line is pin select
                            line = "sel_pins=Slot";
                            line += slot;
                            line += "Pins\n";
                            outfile << line;

                            
                            //advance input to line after instrument selection
                            while(line.compare("[PerRoleSettings/BoardUser/Loadboard]") != 0)
                                infile >> line;
                        }
                        
                        //these specific lines get delimited by spaces, keep them a single line
                        if(line.compare("AutoSave=No") == 0 || line.compare("auto") == 0 || line.compare("Page=Char") == 0)
                            line += " ";
                        else
                            line += "\n";
                        
                        outfile << line;
                    }//while infile
                    
                    if(!lineFound)
                        std::cout << "\nSoftware Engineering internal warning: line [PerRoleSettings/BoardUser/Inventory/Cage0] not found in \n" <<
                            copy_from << ". \nDCV automation scripts may not function properly. This will not affect regular DCV use." << std::endl;
                
                }
                else
                    outfile << infile.rdbuf();
                               
            }//if !fileExist
        }//filename
    }//if tester
}

//copies the hut automation script from the diags dir in the build if the script isn't present on the current system
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::CopyHutAutomation()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_CAL_OBJECT::CopyHutAutomation()
{
    const char *tester = getenv("LTX_TESTER");
    if (tester && *tester != '\0')
    {
        std::vector<std::string> files;
        files.push_back("hut_auto_run.py");
        
        for(auto filename : files)
        {       
            std::string copy_to = std::string("/ltx/testers/")+tester+std::string("/checker_data/hut_automation/");
            
            if(!opendir(copy_to.c_str()))
                mkdir(copy_to.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
            
            copy_to += filename;
            
            if (!fileExist(copy_to))
            {
                std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("rfmux");
                std::string copy_from = diagTaskPaths[0] + "/hut_automation/" + filename; 
                std::ifstream infile(copy_from.c_str(), std::ios_base::binary);
                std::ofstream outfile(copy_to.c_str(), std::ios_base::binary);
                
                outfile << infile.rdbuf();
                               
            }//if !fileExist
        }//filename
    }//if tester
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::Debug()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_CAL_OBJECT::Debug(const char* format, ...)
{
    // format message
    va_list args;
    va_start(args, format);
    char str[1000];
    vsprintf(str, format, args);
    va_end(args);

    // show message
    std::string name = getenv("HOME");
    name += "/rfmux.log";
    FILE* log = fopen(name.c_str(), "a+");
    fprintf(log, "%s", str); 
    fclose(log);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_CAL_OBJECT::Get
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FACTOR_TYPE* RFMUX_CAL_OBJECT::Get(const RFMUX_CAL_FACTOR factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, const double frequency, const bool interpolate, FACTOR_TYPE* offset, int* num_factors, const bool error)
{
    // get calfactor from cal object
    FACTOR_TYPE* calFactors(NULL);

    if (factor < RFMUX_COEFFICIENT_NUM)
    {

        calFactors = UTL_CAL_OBJECT::Get((RFFactorTypeS)factor, key1, key2, key3, key4, key5, key6, key7, key8, frequency, interpolate, offset, num_factors);
        if (calFactors && _debug)
        {
            const char* name[] = {"SRC REF  ", "SRC DSA  ", "SRC PA ", "SRC GEN ", "MSR ABS  ", "MSR RFDSA", "MSR IFDSA", "MSR IFFRQ", "NOI MSR  ", "NOI SR/MR", "NOI SRC  ", "VEC 1P   ", "VEC 2P   ", "SWEPT 1P ", "SWEPT 2P ", "AWG MOD  ", "NOI SRCGA", "NOI MSRGA", "MOD CW   ", "MOD CWMSR"};
            switch (Keys(factor))
            {
            case 1: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            case 2: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << ":" << key2 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            case 3: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << ":" << key2 << ":" << key3 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            case 4: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << ":" << key2 << ":" << key3 << ":" << key4 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            case 5: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << ":" << key2 << ":" << key3 << ":" << key4 << ":" << key5 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            case 6: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << ":" << key2 << ":" << key3 << ":" << key4 << ":" << key5 << ":" << key6 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            case 7: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << ":" << key2 << ":" << key3 << ":" << key4 << ":" << key5 << ":" << key6 << ":" << key7 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            case 8: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << ":" << key2 << ":" << key3 << ":" << key4 << ":" << key5 << ":" << key6 << ":" << key7 << ":" << key8 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            case 9: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << ":" << key2 << ":" << key3 << ":" << key4 << ":" << key5 << ":" << key6 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            case 10: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << ":" << key2 << ":" << key3 << ":" << key4 << ":" << key5 << ":" << key6 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            case 11: std::cout << "CALFACTOR: " << name[factor] << "=" << calFactors[0] << " KEYS=" << key1 << ":" << key2 << ":" << key3 << ":" << key4 << ":" << key5 << ":" << key6 << " FREQ=" << frequency << " INT=" << interpolate << std::endl; break;
            default: break;
            }
        }
    }

    // check if valid
    if (!calFactors && error && !using_sim)
    {
        char key[100];
        sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", key1, key2, key3, key4, key5, key6, key7, key8);  
        switch(factor)
        {
        case RFMUX_SCALAR_SOURCE_PATH_GAIN:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "PortEXP: Invalid scalar source primary reference path gain calfactor", UTL_VOID, NO_SITES, "Port:Split:Path:Tone:GenOpt:Level:Adjacent", StringS(key), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;
        default: break; 
        }
    }

    // Calfactor Coverage Support
    if (_coverageCache.inUse())
        _coverageCache.cacheCalFactors(factor, key1, key2, key3, key4, key5, key6, key7, key8, frequency);

    // return factor (or NULL if not found)
    return calFactors;
}


void CoverageCache::instantiate(void) {
    // Create equivalent of 3D array [factor][module][key]
    if (_coverageKeyCache.empty())
        _coverageKeyCache.resize(RFMUX_COEFFICIENT_NUM * numModules * numKey7Values);
}


void CoverageCache::dispose(void) {
    _coverageKeyCache.clear();
}


void CoverageCache::cacheCalFactors(int factor, int key1, int key2, int key3, int key4, int key5, int key6, int key7, int key8, double frequency)
{
    // Assume key1 is channel (33-64)
    // Pick up another key (genOpt = key7?) to support 2-tone (0 = not used, 1 = gen1, 2 = gen2)
    UTL::CAL_KEY key(factor, key1, key2, key3, key4, key5, key6, key7, key8, frequency);
    if (factor == RFMUX_SCALAR_SOURCE_PATH_GAIN || factor == RFMUX_SCALAR_SOURCE_PATH_DELTA_GAIN) {
        if (key1 >= 33 && key1 <= 64 && key7 >= 0 && key7 <= 2) {
            int module = (key1-33)%8;
            coverageKeyCacheAccess(factor, module, key7) = key;
        } else {
            std::cout << __FILE__ " " STRINGIFY(__LINE__) ": cacheCalFactors: keys outside expected range: key1 = " << key1 << " key7 = " << key7 << "\n";
        }
    } else if (key1 >= 33 && key1 <= 64) {
        int module = (key1-33)%8;
        coverageKeyCacheAccess(factor, module, 0) = key;
    } else {
        std::cout << __FILE__ " " STRINGIFY(__LINE__) ": cacheCalFactors: keys outside expected range: key1 = " << key1 << "\n";
    }
}


void RFMUX_CAL_OBJECT::dumpStates(UTL::PinML pins, UTL::RFSetupModeS1D instr, const char* fileNamePrefix, RFMUXCoverage* coverage)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    utl_IPinMLIter i_pin = ipins.Begin();
    int numPins(pins.GetNumPins());
    for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
#if 0
        int chan(pins[pinIdx].GetSlotChannel()[SITE_1]);
#else
        // Bug in GetSlotChannel - off by 16
        int chan = (*i_pin).GetBoardChannel();
        ++i_pin;
#endif
        switch (instr[pinIdx]) {
        case RF_SOURCE_CW:
        case RF_SOURCE_MOD:
        case RF_SOURCE_2TONE:
        case RF_SOURCE_2TONE_MOD:
        case RF_SOURCE_2TONE_CW_MOD: {
            std::stringstream fname;
            fname << fileNamePrefix << "_Ch" << chan << "_SOURCE" << ".txt";
            std::ofstream stm { fname.str() };
            coverage->clearOverallCoverage();
            coverage->dumpStates(
                RFMUX_SCALAR_SOURCE_PATH_GAIN,
                "RFMUX_SCALAR_SOURCE_PATH_GAIN (port:split:path:toneMode:levelNum:adjMode:genOpt:0)",
                chan, stm);
            coverage->dumpOverallCoverage(stm);
            std::cout << "Coverage data written to file '" << fname.str() << "'\n";
            break;
        }
        case RF_MEASURE: {
            std::stringstream fname;
            fname << fileNamePrefix << "_Ch" << chan << "_MEASURE" << ".txt";
            std::ofstream stm { fname.str() };
            coverage->clearOverallCoverage();
            coverage->dumpStates(
                RFMUX_SCALAR_MEASURE_PATH_GAIN,
                "RFMUX_SCALAR_MEASURE_PATH_GAIN (port:path:disc:dip:ifFilt:MSBFilt:DigFilt:DigConv)",
                chan, stm);
#if 0
            coverage->dumpStates(
                RFMUX_SCALAR_MEASURE_PATH_DELTA_GAIN,
                "RFMUX_SCALAR_MEASURE_PATH_DELTA_GAIN (port:path:disc:dip:ifFilt:MSBFilt:DigFilt:DigConv)",
                chan, stm);
#endif
            coverage->dumpOverallCoverage(stm);
            std::cout << "Coverage data written to file '" << fname.str() << "'\n";
            break;
        }

        default:
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Case not handled in RFMUX_CAL_OBJECT::dumpStates()", pins, SITE_1, UTL::RFSetupModeS(instr[pinIdx]), __FILE__, __LINE__);
        }
    }
}


void RFMUX_CAL_OBJECT::startCacheingCoverageState(void)
{
    _coverageCache.instantiate();
}

void RFMUX_CAL_OBJECT::stopCacheingCoverageState(void)
{
    _coverageCache.dispose();
}


void RFMUX_CAL_OBJECT::markSourceFactors(UTL::PinM pin, bool secondTone, RFMUXCoverage* coverage)
{
    if (!_coverageCache.inUse())
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "Call startCacheingCoverageState() before markSourceFactors()", "");
    // What do we need to look up Source cal factors?
    // RFMUX_SCALAR_SOURCE_PATH_GAIN
    // RFMUX_SCALAR_SOURCE_PATH_DELTA_GAIN - not used
    // Get(RFMUX_SCALAR_SOURCE_PATH_GAIN, portNum/*port Number*/, isSplitMode ? 2: 1/*Mux or Split*/, (int)srcPath, toneMode,

    utl_IPinML pins = UTL_GetInternalPinML(pin);
    utl_IPinMLIter i_pin = pins.Begin();
    int chan = (*i_pin).GetBoardChannel();
    int module = (chan-33)%8;
    static const LTXC::Cosmos::BitMask mask0("0");

    UTL::CAL_KEY& key(_coverageCache.coverageKeyCacheAccess(RFMUX_SCALAR_SOURCE_PATH_GAIN, module, secondTone ? 2 : 1));
    coverage->markState(key, mask0);

    // RFMUX_SCALAR_SOURCE_DELTA_RF_DSA_GAIN
    // Not using DSA yet.  Use mask to select which DSA value is in use.
#if 0
    UTL::CAL_KEY& key(_coverageCache.coverageKeyCacheAccess(RFMUX_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, module, 0));

    char buff[11];
    snprintf(buff, 11, "%d", dsaValue);
    LTXC::Cosmos::BitMask mask0(buff);
    coverage->markState(key, mask);
#endif
}


void RFMUX_CAL_OBJECT::markMeasureFactors(UTL::PinM pin, RFMUXCoverage* coverage)
{
    if (!_coverageCache.inUse())
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "Call startCacheingCoverageState() before markSourceFactors()", "");
    // What do we need to look up Source cal factors?
    //  RFMUX_SCALAR_MEASURE_PATH_GAIN
    //  RFMUX_SCALAR_MEASURE_RF_DSA_DELTA_GAIN

    utl_IPinML pins = UTL_GetInternalPinML(pin);
    utl_IPinMLIter i_pin = pins.Begin();
    int chan = (*i_pin).GetBoardChannel();
    int module = (chan-33)%8;
    static const LTXC::Cosmos::BitMask mask0("0");

    UTL::CAL_KEY& key(_coverageCache.coverageKeyCacheAccess(RFMUX_SCALAR_MEASURE_PATH_GAIN, module, 0));
    coverage->markState(key, mask0);

    // TODO: DSA
}


void RFMUX_CAL_OBJECT::markCurrentState(UTL::PinML pins, UTL::RFSetupModeS1D instr, RFMUXCoverage* coverage)
{
    int numPins(pins.GetNumPins());
    for (int ppp = 0; ppp < numPins; ++ppp)
    {
        switch (instr[ppp]) {
        case RF_SOURCE_CW:
        case RF_SOURCE_MOD:
            markSourceFactors(pins[ppp], false, coverage);
            break;

        case RF_SOURCE_2TONE:
        case RF_SOURCE_2TONE_MOD:
        case RF_SOURCE_2TONE_CW_MOD:
            markSourceFactors(pins[ppp], false, coverage);  // first tone
            markSourceFactors(pins[ppp], true,  coverage);  // second tone
            break;

        case RF_MEASURE:
            markMeasureFactors(pins[ppp], coverage);
            break;

        default:
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Case not handled in RFMUX_CAL_OBJECT::markCurrentState()", pins, SITE_1, UTL::RFSetupModeS(instr[ppp]), __FILE__, __LINE__);
        }
    }
}
