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
// reddragon_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// this is needed before including reddragon.h (only here)
#define	REDDRAGONDEBUG

// /vobs/idrivers
#include "reddragon.h"
#include "reddragon_driver.h"
#include "reddragon_properties.h"
#include "reddragon_external_mux.h"
#include "reddragon_background.h"

#include "include/dev/UTLRFConnectionMap.h"
#include "support_lib/data_buffer/namedBufferPerPin.h"
#include "support_lib/rf/rf_properties.h"
#include "support_lib/rf/rf_descriptor.h"

#include "dev/UTL_ModelSupport.h"

// idrivers/config
#include "xseries_rd_brick/RD_BRICKGlobals.h"

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "math/Math.h"
#include "math/FftPlugin.h"
#include "cosmlib/silo/Silo.h"

#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"
// src/include
#include "cfg_profile.hxx"
#include "UnisonPlugin.h"
// for filesystem and command line parse
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>
#include <boost/range/as_array.hpp>

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace REDDRAGON;
using namespace LTXC;
namespace bfs = boost::filesystem;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBALS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace REDDRAGON
{
  // driver object pointer
  static REDDRAGON_DRIVER* REDDRAGONDRV = NULL;

   // REDDRAGON hardware object pointer
  REDDRAGON_HARDWARE* REDDRAGONHW = NULL;
  
  // generic RF driver property manager object pointer
  UTL_PROPERTY_MANAGER* REDDRAGONPM = NULL;
  
  // setup manager object pointer
  UTL_RF_SETUP_MANAGER* REDDRAGONSM = NULL;
  
  // waveform manager object pointer
  UTL_WAVEFORM_MANAGER* REDDRAGONWM = NULL;
  UTL_RF_WAVEFORM_MANAGER *REDDRAGONRFWM = NULL;

  // resource manager object pointer
  UTL_RESOURCE_MANAGER* REDDRAGONRM = NULL;
  
  // generic DSP driver property manager object pointer
  UTL_PROPERTY_MANAGER* REDDRAGONDSPPM = NULL;
  
  // generic SYSTEM driver property manager object pointer
  UTL_PROPERTY_MANAGER* REDDRAGONSYSPM = NULL;
  
  // delay manager object pointer
  UTL_DELAY_MANAGER* REDDRAGONDM = NULL;
  
    // system wrapper
  X_SYSTEM_WRAPPER* systemWrapper = NULL;
  
  // common properties object
  RFS::PROPERTIES* PRS = NULL;
  
  // DUTSparameters M2D array for noise
  FloatM2D NoiseDUTSpar;
  
  // use extend delays flag
  int useolddelays = -1;
  
  // property pointers for cache
  UTL_REDDRAGON_PR_AVERAGE_MODE*               REDDRAGONAverageMode             = NULL;
  UTL_REDDRAGON_PR_AVERAGES*                   REDDRAGONAverages                = NULL;
  UTL_PROPERTY_UNSIGNED_PM1D*                 REDDRAGONBin                     = NULL;
  UTL_REDDRAGON_PR_CARRIER*                    REDDRAGONCarrier                 = NULL;
  UTL_REDDRAGON_PR_CONNECTION*                 REDDRAGONConnection              = NULL;
  UTL_REDDRAGON_PR_CONVERTER_RATE*             REDDRAGONConverterRate           = NULL;
  UTL_REDDRAGON_PR_DECIMATION_RATIO*           REDDRAGONDecimationRatio         = NULL;
  UTL_PROPERTY_UNSIGNED_PM1D*              REDDRAGONDecimationRatioRead     = NULL;
  UTL_REDDRAGON_PR_DIG_FILTER_FREQUENCY*       REDDRAGONDigFilterFrequency      = NULL;
  UTL_REDDRAGON_PR_DIG_IF_FREQUENCY*           REDDRAGONDigIFFrequency          = NULL;
  UTL_REDDRAGON_PR_DIG_LO_FREQUENCY*           REDDRAGONDigLOFrequency          = NULL;
  UTL_REDDRAGON_PR_DIG_MEASURE_SETUP*          REDDRAGONDigMeasureSetup         = NULL;
  UTL_REDDRAGON_PR_DIPLEXER_FREQUENCY*         REDDRAGONDiplexerFrequency       = NULL;
  UTL_PROPERTY_BOOL_PM1D*                     REDDRAGONDownConversion          = NULL;
  UTL_PROPERTY_BOOL_PM1D*                  REDDRAGONDownConversionRead      = NULL;
  UTL_REDDRAGON_PR_DUT_GAIN*                   REDDRAGONDUTGain                 = NULL;
  UTL_REDDRAGON_PR_FILTER_FREQUENCY*           REDDRAGONFilterFrequency         = NULL;
  UTL_REDDRAGON_PR_FILTER_TYPE*                REDDRAGONFilterType              = NULL;
  UTL_PROPERTY_BOOL_PM1D*                  REDDRAGONFIRFilterEnabled            = NULL;
  UTL_PROPERTY_BOOL_PM1D*                  REDDRAGONFIRFilterEnabledCopy        = NULL;
  UTL_PROPERTY_BOOL_PM1D*                  REDDRAGONFIRFilterLoaded             = NULL;
  UTL_REDDRAGON_PR_FREQUENCY_DOMAIN_READ*      REDDRAGONFrequencyDomainRead     = NULL;
  UTL_REDDRAGON_PR_FREQUENCY_TONE_1*           REDDRAGONFrequencyTone1          = NULL;
  UTL_REDDRAGON_PR_FREQUENCY_TONE_2*           REDDRAGONFrequencyTone2          = NULL;
  UTL_REDDRAGON_PR_FREQUENCY_TYPE*             REDDRAGONFrequencyType           = NULL;
  UTL_REDDRAGON_PR_GENERATOR_ID_TONE_1*        REDDRAGONGenIDTone1              = NULL;
  UTL_REDDRAGON_PR_GENERATOR_ID_TONE_2*        REDDRAGONGenIDTone2              = NULL;
  UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_1*     REDDRAGONGenLevelTone1           = NULL;
  UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_2*     REDDRAGONGenLevelTone2           = NULL;
  UTL_REDDRAGON_PR_HARMONIC*                   REDDRAGONHarmonic                = NULL;
  UTL_PROPERTY_FLOAT_PM1D*                 REDDRAGONIFDSAGain               = NULL;
  UTL_REDDRAGON_PR_IF_DET_TO_DIG_SLOPE*        REDDRAGONIFDetSlope              = NULL;
  UTL_REDDRAGON_PR_IF_DET_TO_DIG_OFFSET*       REDDRAGONIFDetOffset             = NULL;
  UTL_REDDRAGON_PR_IF_FREQUENCY*               REDDRAGONIFFrequency             = NULL;
  UTL_REDDRAGON_PR_IF_GAIN*                    REDDRAGONIFGain                  = NULL;
  UTL_REDDRAGON_PR_IF_OUTPUT*                  REDDRAGONIFOutput                = NULL;
  UTL_REDDRAGON_PR_IF_OUTPUT_PATH*             REDDRAGONIFOutputPath            = NULL;
  UTL_REDDRAGON_PR_IF_RESPONSE*                REDDRAGONIFResponse              = NULL;
  UTL_REDDRAGON_PR_INITIALIZE*                 REDDRAGONInitialize              = NULL;
  UTL_REDDRAGON_PR_INVALID_MEASURE_VALUE*      REDDRAGONInvalidMeasureValue     = NULL;
  UTL_REDDRAGON_PR_LEVEL_TONE_1*               REDDRAGONLevelTone1              = NULL;
  UTL_REDDRAGON_PR_LEVEL_TONE_2*               REDDRAGONLevelTone2              = NULL;
  UTL_REDDRAGON_PR_LO_FREQUENCY*               REDDRAGONLOFrequency             = NULL;
  UTL_REDDRAGON_PR_LO_OFFSET*                  REDDRAGONLOOffset                = NULL;
  UTL_REDDRAGON_PR_LOOPS*                      REDDRAGONLoops                   = NULL;
  UTL_PROPERTY_BOOL_PM1D*                     REDDRAGONLowSampling             = NULL;
  UTL_REDDRAGON_PR_MEASURE_FREQUENCY*          REDDRAGONMeasureFrequency        = NULL;
  UTL_REDDRAGON_PR_MEASURE_FREQUENCY_STEP*     REDDRAGONMeasureFrequencyStep    = NULL;
  UTL_REDDRAGON_PR_MEASURE_LEVEL*              REDDRAGONMeasureLevel            = NULL;
  UTL_REDDRAGON_PR_MEASURE_LEVEL_OFFSET*       REDDRAGONMeasureLevelOffset      = NULL;
  UTL_REDDRAGON_PR_MEASURE_LO_FREQUENCY*       REDDRAGONMeasureLOFrequency      = NULL;
  UTL_REDDRAGON_PR_MEASURE_SETUP*              REDDRAGONMeasureSetup            = NULL;
  UTL_REDDRAGON_PR_MEASURE_MODE*               REDDRAGONMeasureMode             = NULL;
  UTL_REDDRAGON_PR_MEASURE_PERFORMANCE*        REDDRAGONMeasurePerformance      = NULL;
  UTL_REDDRAGON_PR_MEASURE_START*              REDDRAGONMeasureStart            = NULL;
  UTL_REDDRAGON_PR_MODULATION*                 REDDRAGONModulation              = NULL;
  UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP*        REDDRAGONNoiseMeasureSetup       = NULL;
  UTL_REDDRAGON_PR_NOISE_MODE*                 REDDRAGONNoiseMode               = NULL;
  UTL_REDDRAGON_PR_NOISE_POWER_COLD*           REDDRAGONNoisePowerCold          = NULL;
  UTL_REDDRAGON_PR_NOISE_POWER_HOT*            REDDRAGONNoisePowerHot           = NULL;
  UTL_REDDRAGON_PR_NOISE_SOURCE*               REDDRAGONNoiseSource             = NULL;
  UTL_REDDRAGON_PR_NOISE_SOURCE_CONNECTION*    REDDRAGONNoiseSourceConnection   = NULL;
  UTL_REDDRAGON_PR_NOISE_SOURCE_FREQUENCY*     REDDRAGONNoiseSourceFrequency    = NULL;
  UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR>* REDDRAGONNominalCalFactor        = NULL;
  UTL_REDDRAGON_PR_OCCUPIED_BANDWIDTH*         REDDRAGONOccupiedBandwidth       = NULL;
  UTL_REDDRAGON_PR_PATH_MODE*                  REDDRAGONPathMode                = NULL;
  UTL_REDDRAGON_PR_POWER*                      REDDRAGONPower                   = NULL;
  UTL_REDDRAGON_PR_PRECISION*                  REDDRAGONPrecision               = NULL;
  UTL_REDDRAGON_PR_QUIET_MODE*                 REDDRAGONQuietMode               = NULL;
  UTL_REDDRAGON_PR_READ_CALFACTORS*            REDDRAGONReadCalFactors          = NULL;
  UTL_REDDRAGON_PR_RECEIVE_PATH*               REDDRAGONReceivePath             = NULL;
  UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*     REDDRAGONReceivePathFilter       = NULL;
  UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*     REDDRAGONReceivePathNoFilter     = NULL;
  UTL_REDDRAGON_PR_RESOLUTION_BANDWIDTH*       REDDRAGONResolutionBandwidth     = NULL;
  UTL_REDDRAGON_PR_RF_GAIN*                    REDDRAGONRFGain                  = NULL;
  UTL_REDDRAGON_PR_RF_CALFACTOR *              REDDRAGONRFCalfactor             = NULL;
  UTL_REDDRAGON_PR_SAMPLE_RATE*                REDDRAGONSampleRate              = NULL;
  UTL_REDDRAGON_PR_SAMPLES*                    REDDRAGONSamples                 = NULL;
  UTL_REDDRAGON_PR_SEQUENCE_MODE*              REDDRAGONSequenceMode            = NULL;
  UTL_REDDRAGON_PR_SET_USERCAL*                REDDRAGONSetUserCal              = NULL;
  UTL_REDDRAGON_PR_READ_SETUP*                 REDDRAGONReadSetup               = NULL;
  UTL_REDDRAGON_PR_SLICE_SAMPLES*              REDDRAGONSliceSamples            = NULL;
  UTL_REDDRAGON_PR_SOURCE_LEVEL_OFFSET*        REDDRAGONSourceLevelOffset       = NULL;
  UTL_PROPERTY_FLOAT_PM1D*                     REDDRAGONSourceLevelRangeMin     = NULL;
  UTL_PROPERTY_FLOAT_PM1D*                     REDDRAGONSourceLevelRangeMax     = NULL;
  UTL_REDDRAGON_PR_SOURCE_NOISE_SETUP*         REDDRAGONSourceNoiseSetup        = NULL;
  UTL_REDDRAGON_PR_SOURCE_PATH*                REDDRAGONSourcePath              = NULL;
  UTL_REDDRAGON_PR_SOURCE_PERFORMANCE*         REDDRAGONSourcePerformance       = NULL;
  UTL_REDDRAGON_PR_SOURCE_SETUP*               REDDRAGONSourceSetup             = NULL;
  UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_1*         REDDRAGONSourcePAPRTone1         = NULL;
  UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_2*         REDDRAGONSourcePAPRTone2         = NULL;
  UTL_REDDRAGON_PR_SYNC_MODE*                  REDDRAGONSyncMode                = NULL;
  UTL_REDDRAGON_PR_TERMINATION*                REDDRAGONTermination             = NULL;
  UTL_REDDRAGON_PR_TIME_DOMAIN_READ*           REDDRAGONTimeDomainRead          = NULL;
  UTL_REDDRAGON_PR_TO_DSP_GAIN_OFFSET*         REDDRAGONToDSPGainOffset         = NULL;
  UTL_PROPERTY_UNSIGNED_PM1D*              REDDRAGONUndersamplingFactor     = NULL;
  UTL_REDDRAGON_PR_USER_MEASURE_SETUP*         REDDRAGONUserMeasureSetup        = NULL;
  UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP* REDDRAGONVector1PortMeasureSetup = NULL;
  UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP* REDDRAGONVector2PortMeasureSetup = NULL;
  UTL_REDDRAGON_PR_VECTOR_WAIT*                REDDRAGONVectorWait              = NULL;
  UTL_REDDRAGON_PR_VECTOR_RATIO_AVERAGES*      REDDRAGONVectorRatioAverages     = NULL;
  UTL_REDDRAGON_PR_SOURCE_ALC_MODE*            REDDRAGONSourceAlcModeTone1      = NULL;
  UTL_REDDRAGON_PR_SOURCE_ALC_MODE*            REDDRAGONSourceAlcModeTone2      = NULL;
  UTL_REDDRAGON_PR_RECV_RX_DSA*                REDDRAGONRecvRXDsa               = NULL;
  UTL_REDDRAGON_PR_RECV_IF_DSA*                REDDRAGONRecvIFDsa               = NULL;
  UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA*    REDDRAGONSweptMeasureReadData    = NULL;
  UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP*  REDDRAGONSwept1PortMeasureSetup  = NULL;
  UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP*  REDDRAGONSwept2PortMeasureSetup  = NULL;
  UTL_REDDRAGON_PR_SWEPT_MEASURE_FREQUENCIES*  REDDRAGONSweptFrequencies        = NULL;
  UTL_REDDRAGON_PR_SWEPT_NUM_REQUESTED_FREQS*  REDDRAGONSweptNumRequestedFreqs  = NULL;
  UTL_PROPERTY_FLOAT_PM1D*                     REDDRAGONFIRFilterScale          = NULL;
  UTL_REDDRAGON_PR_MODULATION_CAL_MODE*        REDDRAGONModulatonCalMode        = NULL;
  UTL_REDDRAGON_PR_DIGITIZER_LO_FREQUENCY*     REDDRAGONDigitizerLoFrequency    = NULL;
  UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_WRITE*     REDDRAGONWriteWidebandIQMode     = NULL;
  UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_READ*      REDDRAGONReadWidebandIQMode      = NULL;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf connection map to HSBs
extern UTL_RF_CONNECTION_MAP* UTL::rfConnMap;

// evtc or utlrt?
extern int ev_i_am_utlrt;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER CLASS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::REDDRAGON_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_DRIVER::REDDRAGON_DRIVER() : UTL_DRIVER(REDDRAGON_NAME, REDDRAGON_GENERIC_NAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL), HB_Frequency(250000000), HB_Channels(2), _rfs_id(-1), _brick_list{false, false, false, false}
{
	// setup for debug if applicable
	REDDRAGONDebug = RF_DEBUG_OFF; // (RF_DEBUG)(RF_DEBUG_HARDWARE | RF_DEBUG_MODULE | RF_DEBUG_REGISTERS | RF_DEBUG_INFO | RF_DEBUG_GENERATORS);
	if (getenv("REDDRAGON_DEBUG_FILE"))
		REDDRAGONDebug = RF_DEBUG_FILE;
	if (getenv("REDDRAGON_DEBUG_TRACE"))
		REDDRAGONDebug = (RF_DEBUG)(REDDRAGONDebug | RF_DEBUG_TRACE);
	if (getenv("REDDRAGON_DEBUG_HARDWARE"))
		REDDRAGONDebug = (RF_DEBUG)(REDDRAGONDebug | RF_DEBUG_HARDWARE);
	if (getenv("REDDRAGON_DEBUG_MODULE"))
		REDDRAGONDebug = (RF_DEBUG)(REDDRAGONDebug | RF_DEBUG_MODULE);
	if (getenv("REDDRAGON_DEBUG_INFO"))
		REDDRAGONDebug = (RF_DEBUG)(REDDRAGONDebug | RF_DEBUG_INFO);
	if (getenv("REDDRAGON_DEBUG_REGISTER"))
		REDDRAGONDebug = (RF_DEBUG)(REDDRAGONDebug | RF_DEBUG_REGISTERS);
	if (getenv("REDDRAGON_DEBUG_GENERATOR"))
		REDDRAGONDebug = (RF_DEBUG)(REDDRAGONDebug | RF_DEBUG_GENERATORS);
	if (getenv("REDDRAGON_DEBUG_DUMP"))
		REDDRAGONDebug = (RF_DEBUG)(REDDRAGONDebug | RF_DEBUG_DUMP);
    if (getenv("REDDRAGON_DEBUG_TIME"))
        REDDRAGONDebug = (RF_DEBUG)(REDDRAGONDebug | RF_DEBUG_TIME);
		
	REDDRAGONDebugActive = (REDDRAGONDebug != RF_DEBUG_OFF);
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("REDDRAGON_DRIVER::REDDRAGON_DRIVER()");

	// register all supported hardware types
	HWTypeREDDRAGON = RegisterHardwareType(LTXC::UTL_HWTYPE_RD);

	// property manager object pointer
	REDDRAGONPM = GetPropertyManager();

	// setup manager object pointer
	REDDRAGONSM = UTL_RF_SETUP_MANAGER::GetRFSetupManager();

	// waveform manager object pointer
	REDDRAGONWM = UTL_WAVEFORM_MANAGER::GetDSPInstance();
	REDDRAGONRFWM = UTL_RF_WAVEFORM_MANAGER::GetInstance();

	// resource manager object pointer
	REDDRAGONRM = UTL_RESOURCE_MANAGER::instance();

	// generic DSP driver property manager object pointer
	REDDRAGONDSPPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp");

	// generic SYSTEM driver property manager object pointer
	REDDRAGONSYSPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("system");

	// delay manager object pointer
	REDDRAGON::REDDRAGONDM = UTL_DELAY_MANAGER::GetDelayManager();
  
    // common properties object
    REDDRAGON::PRS = RFS::PROPERTIES::Instance();
        	
    // find extend delay option in options.cfg
    FindExtendDelay();
    
    new NAMEDBUFFER_PERPIN_DRIVER(REDDRAGON_NAME, GetHWTypeFilter()); // auto add itself as plugin physical idriver
}

//-------------------------------------------------------------------------------------------------------
// Static global get methods:
REDDRAGON_DRIVER *REDDRAGON_DRIVER::GetRDDriver() { return REDDRAGONDRV; } // Auto created on library load.

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::~REDDRAGON_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_DRIVER::~REDDRAGON_DRIVER()
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("REDDRAGON_DRIVER::~REDDRAGON_DRIVER()");

	// delete hardware object
	if (REDDRAGONHW)
	{
		delete REDDRAGONHW;
		REDDRAGONHW = NULL;
	}

	// delete system wrapper (only on restart tester)
	if (!ev_i_am_utlrt)
	{
		delete systemWrapper;
		systemWrapper = NULL;
	}
}

std::ostream &REDDRAGON_DRIVER::getDebugLog()
{
    if (REDDRAGONDebug & RF_DEBUG_FILE) {
        static std::ofstream ofile;
        if (!ofile.is_open()) {
            std::string name = getenv("HOME");
            name += "/rf.log";
            ofile.open(name.c_str(), std::ios_base::app);
        }
        else  // Incase multiple ostreams reference the same disk-file (in this process or others). 
            ofile.seekp(std::ios_base::end); // Assure we set our ofile to the file current end position.

        return ofile;
    }
    return std::cout;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("REDDRAGON_DRIVER::Initialize(mode=%d)", driver_mode);

	// determine tester type, must be done only after board inventory in UTLDriverManager::bootTP()
	std::string const& tester_type(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

	// in runtime mode
	int max_resources(0);
	if (UTL_DRIVER_MODE_RUNTIME == driver_mode)
	{
		// define max resources per bucket
		max_resources = LTXC::MAX_CHANNELS_PER_RD_BRICK * 2;
        
        if (REDDRAGONHW)
        {
            if (REDDRAGONHW->GetBrick(RF_BRICK_1))
                _brick_list[0] = true;
            if (REDDRAGONHW->GetBrick(RF_BRICK_2))
                _brick_list[1] = true;
            if (REDDRAGONHW->GetBrick(RF_BRICK_3)) //possible test brick slot
                _brick_list[2] = true;
            if (REDDRAGONHW->GetBrick(RF_BRICK_4)) //possible test brick slot
                _brick_list[3] = true;  
            
        }
        else
        {
            _brick_list[0] = true;
        }
        
		// create resource descriptor
        int rdVer = REDDRAGON_SUPPORT::GetRDVersion();
        
        if (rdVer == 8)
        {
            RFS::DESCRIPTOR *rsrc(new RFS::DESCRIPTOR(LTXC::UTL_HWTYPE_RD, LTXC::MAX_CHANNELS_PER_RD_BRICK, 1, 1, EVc_AnalogPin, _brick_list));

            // check resource descriptor
            if (rsrc)
            {
                  // add hardware types
                  UTL_RESOURCE_BOARD_INFO board_info;
                  board_info.HardwareType = HWTypeREDDRAGON;
                  board_info.BoardName    = "RED_DRAGON";
                  board_info.PartNumber   = "979-1748";
                  board_info.Revision     = "";
                  board_info.MinVariation = 0;
                  board_info.MaxVariation = 255;
                  rsrc->AddHardwareType(HWTypeREDDRAGON, board_info);
        
                  // register resource descriptor
                RegisterResource(rsrc);
            }
        }
        else if (rdVer == 6)
        {
            RFS::DESCRIPTOR *rsrc(new RFS::DESCRIPTOR(LTXC::UTL_HWTYPE_RD6, LTXC::MAX_CHANNELS_PER_RD_BRICK, 1, 1, EVc_AnalogPin, _brick_list));

            // check resource descriptor
            if (rsrc)
            {
                  // add hardware types
                  UTL_RESOURCE_BOARD_INFO board_info;
                  board_info.HardwareType = HWTypeREDDRAGON;
                  board_info.BoardName    = "RED_DRAGON_6G";  //TODO : Should we do this here or is this more work and no benefit?
                  board_info.PartNumber   = "979-1764";
                  board_info.Revision     = "";
                  board_info.MinVariation = 0;
                  board_info.MaxVariation = 255;
                  rsrc->AddHardwareType(HWTypeREDDRAGON, board_info);
        
                  // register resource descriptor
                RegisterResource(rsrc);
            }
        
        }  //RD6
	}

	REDDRAGONRFWM->AddCapability(UTL_RF_WAVEFORM_MANAGER::CAPABILITY_ALL);

	// startup system and initialize hardware if REDDRAGON_BRICKS were found
	LTXC::Core::TesterBusIf tester_bus_if;
	if (!(tester_bus_if.isSimMode() || ev_i_am_utlrt || LtxSoftwareUnitTest))
	{
		bool okay_to_unload = true;
		std::vector<UTL_DRIVER::UTL_BOARD_ENTRY> tester_boards;
		SetBoardIDs(tester_boards, okay_to_unload);
		if (REDDRAGONHW && !okay_to_unload)
		{
			systemWrapper = new X_SYSTEM_WRAPPER(tester_type == "PHX");
			if (systemWrapper)
			{
				systemWrapper->SystemStartup();
				REDDRAGONHW->Initialize(true);
			}
		}
	}

  // register apps properties
  RegisterAppsProperties(max_resources);

  // register read cal properties
  RegisterReadCalProperties(max_resources);

  // register diag properties
  if (IsDiag())
    RegisterDiagProperties(max_resources);

  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new REDDRAGON_GDT_Instrument(HWTypeREDDRAGON));

  // initialize hardware
  if (REDDRAGONHW)
  {
    REDDRAGONQuietMode->Write(false);
    REDDRAGONHW->Initialize(true);
  	 if (REDDRAGONDebugActive)
	   	REDDRAGON_DEBUG(RF_DEBUG_INFO, "DRIVER INITIALIZED\n");
  }
  
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::InitializeEntirePropertyCache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DRIVER::InitializeEntirePropertyCache()
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("REDDRAGON_DRIVER::InitializeEntirePropertyCache()");

	// clear cache of each property
  for (short id = 0 ; id < GetPropertiesNum() ; id++)
		if (GetProperty(id))
			GetProperty(id)->InitializeCache();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::ProcessEvent()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("REDDRAGON_DRIVER::ProcessEvent(event=%d)", driver_event);

    BackGroundMgr &bgMgr(BackGroundMgr::get());
	// process events
	switch(driver_event)
	{
		case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            REDDRAGONHW->FindDIGResources();
			break;

		case UTL_DRIVER_EVENT_END_OF_TEST:
			// make sure to turn on the SBC clock
			if (REDDRAGONQuietMode)
				REDDRAGONQuietMode->Write(false);
			break;

		case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
			if (REDDRAGONHW) 
				REDDRAGONHW->setSbcClock(Core::HWContext::getCurrentThreadHWContext(), 1);
			break;

	   case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_ON:
           if (REDDRAGONHW)
               for (RF_GENERATOR genId = RF_GENERATOR_1; genId <= RF_GENERATOR_NUM; ++genId) {
                   auto gen = REDDRAGONHW->GetGenerator(genId);
                   RFS::GENERATOR *rfsGen(gen ? gen->rfsGen() : nullptr);
                   if (rfsGen) {
                       bgMgr.waitForGenBusy(genId);
                       if(rfsGen->CanModulate())
                           rfsGen->SetModulation(true);
                   }
               }
		   break; 

	   case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_OFF:
           if (REDDRAGONHW)
               for (RF_GENERATOR genId = RF_GENERATOR_1; genId <= RF_GENERATOR_NUM; ++genId) {
                   auto gen = REDDRAGONHW->GetGenerator(genId);
                   RFS::GENERATOR *rfsGen(gen ? gen->rfsGen() : nullptr);
                   if (rfsGen) {
                       bgMgr.waitForGenBusy(genId);
                       if(rfsGen->CanModulate()) {
                           rfsGen->SetModulation(false);
                           //When turning the modulation back off after swg calibration toggle the rf output
                           //state of the generator to reset the baseband protection circuit in the generator
                           rfsGen->SendCommand(RFS::OUTPUT_OFF);  
                           rfsGen->SendCommand(RFS::OUTPUT_ON);       
                       }
                   }
               }
		   break; 

		default:
			break;
	}
}

// board list
static UTL_DRIVER::UTL_BOARD_ENTRY_LIST REDDRAGONBoardList;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::SetBoardIDs()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST& crate_board_info, bool& okay_to_unload)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("REDDRAGON_DRIVER::SetBoardIDs()");

    // determine tester type
    bool phx_tester = LTXC::Core::TesterBusIf().getSystemConfiguratorName() == "PHX";

    // find adapter and brick
    okay_to_unload = true;
    bool no_adapter = true;
    bool no_brick = true;
	UTL_DRIVER::SetBoardIDs(crate_board_info, no_adapter, BoardIDs, phx_tester ? "PHX_RF32_ADAPTER" : "CX_SBC");
    UTL_DRIVER::SetBoardIDs(crate_board_info, no_brick, BoardIDs, "RED_DRAGON");

    if ( no_brick )
    {
        UTL_DRIVER::SetBoardIDs( crate_board_info, no_brick, BoardIDs, "RED_DRAGON_6G" );
        if (!no_brick)
        {
            //RD6 identifier
            REDDRAGON_SUPPORT::SetRDVersion(6);
        }
    }
    else
    {
       //RD8 base identifier as switch
        REDDRAGON_SUPPORT::SetRDVersion(8);
    }
    
	if (REDDRAGONDebugActive)
	{
        if (no_brick)
            REDDRAGON_DEBUG("RED_DRAGON BoardID NOT Found.");
        else        
            REDDRAGON_DEBUG("RED_DRAGON BoardID Found.");
    }

    okay_to_unload = no_adapter || no_brick;

    // if hardware found
    if (!okay_to_unload || (!ev_i_am_utlrt && !LtxSoftwareUnitTest)) {
        // create hardware object
		if (!REDDRAGONHW)
			REDDRAGONHW = new REDDRAGON_HARDWARE(phx_tester);

		if (!rfConnMap) { //	create connection map to HSBs
			rfConnMap = &UTL_RF_CONNECTION_MAP::get();
			rfConnMap->ReadRFConnectionMap();
		}

        RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
        if (!rfConfig.isConfigValid()) return;

        Cosmos::BitMask detectedSlots;
        
        std::string rdString;
        if (REDDRAGON_SUPPORT::GetRDVersion() == 6)
            rdString = "RED_DRAGON_6G";
        else
            rdString = "RED_DRAGON";
        
        Core::Resource rdRsrcs(rdString); 
        
        if (!getenv("DO_VALGRIND")) {
            if (rdRsrcs.any() and not getenv("MKL_FFT_DISABLE"))
            {
                LTXC::Cosmos::FftManager::PluginItf::installPluginLibrary(Cosmos::FileUtil::getArchPath() + "/lib64/libltxcmklmath.so", true); // installs MKL FFT library
            }
        }
        for(Core::SlotRsrcIter slotItr(rdRsrcs); !slotItr.atEnd(); ++slotItr) {
            detectedSlots += slotItr.getSlotId();
            const Core::InstrumentInfo &brickInfo(slotItr.getInstrInfo());
            REDDRAGONHW->AddHardware(RFSystem::BrickRsrcType, brickInfo, 0);

            const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem()); 
            const RFSystem::RfConnectionList &loGens(rfConfig.getBrickLoList(slotRItem));
            for(unsigned int i(0); i < loGens.size(); ++i) {
                const Core::InstrumentInfo &loInfo(loGens[i]->getSrc().getInstrInfo());
                if (!detectedSlots[loInfo.getSlotId()]) {
                    detectedSlots += loInfo.getSlotId();
                    REDDRAGONHW->AddHardware(RFSystem::LoRsrcType, loInfo, loGens[i]);
                }
            }
            const RFSystem::RfConnectionList &rfGens(rfConfig.getBrickGenList(slotRItem));
            for(unsigned int i(0); i < rfGens.size(); ++i) {
                const Core::InstrumentInfo &genInfo(rfGens[i]->getSrc().getInstrInfo());
                if (!detectedSlots[genInfo.getSlotId()]) {
                    detectedSlots += genInfo.getSlotId();
                    REDDRAGONHW->AddHardware(RFSystem::GenRsrcType, genInfo, rfGens[i]);
                }
                const RFSystem::RfConnectionList &awgs(rfConfig.getGenAwgList(rfGens[i]->getSrc()));
                for(unsigned int i(0); i < awgs.size(); ++i) {
                    const Core::InstrumentInfo &awgInfo(awgs[i]->getSrc().getInstrInfo());
                    if (!detectedSlots[awgInfo.getSlotId()]) {
                        detectedSlots += awgInfo.getSlotId();
                        REDDRAGONHW->AddHardware(RFSystem::AwgRsrcType, awgInfo, awgs[i]);
                    }
                }
            }
            const RFSystem::RfConnectionList &digs(rfConfig.getBrickDigList(slotRItem));
            for(unsigned int i(0); i < digs.size(); ++i) {
                const Core::InstrumentInfo &digInfo(digs[i]->getDest().getInstrInfo());
                if (!detectedSlots[digInfo.getSlotId()]) {
                    detectedSlots += digInfo.getSlotId();
                    REDDRAGONHW->AddHardware(RFSystem::DigRsrcType, digInfo, digs[i]);
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::RegisterAppsProperties()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DRIVER::RegisterAppsProperties(int maxChannels)
{
    // define descriptions
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE      = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
    // UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ_ONLY  = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP      = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP_ONLY = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE      = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ);

    // register cache only properties
    RegisterProperty (REDDRAGONAverageMode             = new UTL_REDDRAGON_PR_AVERAGE_MODE               (UTL_RF_PR_AVERAGE_MODE,            DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONAverages                = new UTL_REDDRAGON_PR_AVERAGES                   (UTL_RF_PR_AVERAGES,                DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONBin                     = new UTL_PROPERTY_UNSIGNED_PM1D                  (UTL_RF_PR_BIN,                     DESCRIPTION_CACHE_ONLY, maxChannels, 1));
    RegisterProperty (REDDRAGONCarrier                 = new UTL_REDDRAGON_PR_CARRIER                    (UTL_RF_PR_CARRIER,                 DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONConnection              = new UTL_REDDRAGON_PR_CONNECTION                 (UTL_RF_PR_CONNECTION,              DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONConverterRate           = new UTL_REDDRAGON_PR_CONVERTER_RATE             (UTL_RF_PR_CONVERTER_RATE,          DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONDecimationRatio         = new UTL_REDDRAGON_PR_DECIMATION_RATIO           (UTL_RF_PR_DECIMATION_RATIO,        DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONDecimationRatioRead     = new UTL_PROPERTY_UNSIGNED_PM1D                  (UTL_RF_PR_DECIMATION_RATIO_READ,   DESCRIPTION_CACHE_ONLY, maxChannels, 1));
    RegisterProperty (REDDRAGONDigFilterFrequency      = new UTL_REDDRAGON_PR_DIG_FILTER_FREQUENCY       (UTL_RF_PR_DIG_FILTER_FREQUENCY,    DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONDigIFFrequency          = new UTL_REDDRAGON_PR_DIG_IF_FREQUENCY           (UTL_RF_PR_DIG_IF_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONDigLOFrequency          = new UTL_REDDRAGON_PR_DIG_LO_FREQUENCY           (UTL_RF_PR_DIG_LO_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONDiplexerFrequency       = new UTL_REDDRAGON_PR_DIPLEXER_FREQUENCY         (UTL_RF_PR_DIPLEXER_FREQUENCY,      DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONDownConversion          = new UTL_PROPERTY_BOOL_PM1D                      (UTL_RF_PR_DOWN_CONVERSION,         DESCRIPTION_CACHE_ONLY, maxChannels, false));
    RegisterProperty (REDDRAGONDownConversionRead      = new UTL_PROPERTY_BOOL_PM1D                      (UTL_RF_PR_DOWN_CONVERSION_READ,    DESCRIPTION_CACHE_ONLY, maxChannels, false));
    RegisterProperty (REDDRAGONDUTGain                 = new UTL_REDDRAGON_PR_DUT_GAIN                   (UTL_RF_PR_DUT_GAIN,                DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONFilterFrequency         = new UTL_REDDRAGON_PR_FILTER_FREQUENCY           (UTL_RF_PR_FILTER_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONFilterType              = new UTL_REDDRAGON_PR_FILTER_TYPE                (UTL_RF_PR_FILTER_TYPE,             DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONFIRFilterEnabled        = new UTL_PROPERTY_BOOL_PM1D                      (UTL_RF_PR_FIR_FILTER,              DESCRIPTION_CACHE_ONLY, maxChannels, false));
    RegisterProperty (REDDRAGONFIRFilterEnabledCopy    = new UTL_PROPERTY_BOOL_PM1D                      (UTL_RF_PR_FIR_FILTER_COPY,         DESCRIPTION_CACHE_ONLY, maxChannels, false));
    RegisterProperty (REDDRAGONFIRFilterLoaded         = new UTL_PROPERTY_BOOL_PM1D                      (UTL_RF_PR_FIR_FILTER_LOADED,       DESCRIPTION_CACHE_ONLY, maxChannels, false));
    RegisterProperty (REDDRAGONFrequencyTone1          = new UTL_REDDRAGON_PR_FREQUENCY_TONE_1           (UTL_RF_PR_FREQUENCY_TONE_1,        DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONFrequencyTone2          = new UTL_REDDRAGON_PR_FREQUENCY_TONE_2           (UTL_RF_PR_FREQUENCY_TONE_2,        DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONFrequencyType           = new UTL_REDDRAGON_PR_FREQUENCY_TYPE             (UTL_RF_PR_FREQUENCY_TYPE,          DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONGenIDTone1              = new UTL_REDDRAGON_PR_GENERATOR_ID_TONE_1        (UTL_RF_PR_GENERATOR_ID_TONE_1,     DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONGenIDTone2              = new UTL_REDDRAGON_PR_GENERATOR_ID_TONE_2        (UTL_RF_PR_GENERATOR_ID_TONE_2,     DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONGenLevelTone1           = new UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_1     (UTL_RF_PR_GENERATOR_LEVEL_TONE_1,  DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONGenLevelTone2           = new UTL_REDDRAGON_PR_GENERATOR_LEVEL_TONE_2     (UTL_RF_PR_GENERATOR_LEVEL_TONE_2,  DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONHarmonic                = new UTL_REDDRAGON_PR_HARMONIC                   (UTL_RF_PR_HARMONIC,                DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONIFDSAGain               = new UTL_PROPERTY_FLOAT_PM1D                     (UTL_RF_PR_IF_DSA_GAIN,             DESCRIPTION_CACHE_ONLY, maxChannels, 0.0));
    RegisterProperty (REDDRAGONIFFrequency             = new UTL_REDDRAGON_PR_IF_FREQUENCY               (UTL_RF_PR_IF_FREQUENCY,            DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONIFGain                  = new UTL_REDDRAGON_PR_IF_GAIN                    (UTL_RF_PR_IF_GAIN,                 DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONIFDetSlope              = new UTL_REDDRAGON_PR_IF_DET_TO_DIG_SLOPE        (UTL_RF_PR_IF_DET_TO_DIG_SLOPE,     DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONIFDetOffset             = new UTL_REDDRAGON_PR_IF_DET_TO_DIG_OFFSET       (UTL_RF_PR_IF_DET_TO_DIG_OFFSET,    DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONIFOutput                = new UTL_REDDRAGON_PR_IF_OUTPUT                  (UTL_RF_PR_IF_OUTPUT,               DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONIFOutputPath            = new UTL_REDDRAGON_PR_IF_OUTPUT_PATH             (UTL_RF_PR_IF_OUTPUT_PATH,          DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONIFResponse              = new UTL_REDDRAGON_PR_IF_RESPONSE                (UTL_RF_PR_IF_RESPONSE,             DESCRIPTION_CACHE_ONLY, maxChannels));
    RegisterProperty (REDDRAGONInvalidMeasureValue     = new UTL_REDDRAGON_PR_INVALID_MEASURE_VALUE      (UTL_RF_PR_INVALID_MEASURE_VALUE,   DESCRIPTION_CACHE_ONLY, maxChannels));
    RegisterProperty (REDDRAGONLevelTone1              = new UTL_REDDRAGON_PR_LEVEL_TONE_1               (UTL_RF_PR_LEVEL_TONE_1,            DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONLevelTone2              = new UTL_REDDRAGON_PR_LEVEL_TONE_2               (UTL_RF_PR_LEVEL_TONE_2,            DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONLOOffset                = new UTL_REDDRAGON_PR_LO_OFFSET                  (UTL_RF_PR_LO_OFFSET,               DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONLoops                   = new UTL_REDDRAGON_PR_LOOPS                      (UTL_RF_PR_LOOPS,                   DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONLowSampling             = new UTL_PROPERTY_BOOL_PM1D                      (UTL_RF_PR_LOW_SAMPLING,            DESCRIPTION_CACHE_ONLY, maxChannels, false));
    RegisterProperty (REDDRAGONMeasureFrequency        = new UTL_REDDRAGON_PR_MEASURE_FREQUENCY          (UTL_RF_PR_MEASURE_FREQUENCY,       DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONMeasureFrequencyStep    = new UTL_REDDRAGON_PR_MEASURE_FREQUENCY_STEP     (UTL_RF_PR_MEASURE_FREQUENCY_STEP,  DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONMeasureLevel            = new UTL_REDDRAGON_PR_MEASURE_LEVEL              (UTL_RF_PR_MEASURE_LEVEL,           DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONMeasureLevelOffset      = new UTL_REDDRAGON_PR_MEASURE_LEVEL_OFFSET       (UTL_RF_PR_MEASURE_LEVEL_OFFSET,    DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONMeasureMode             = new UTL_REDDRAGON_PR_MEASURE_MODE               (UTL_RF_PR_MEASURE_MODE,            DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONMeasurePerformance      = new UTL_REDDRAGON_PR_MEASURE_PERFORMANCE        (UTL_RF_PR_MEASURE_PERFORMANCE,     DESCRIPTION_CACHE_ONLY));
    RegisterProperty (REDDRAGONNoisePowerCold          = new UTL_REDDRAGON_PR_NOISE_POWER_COLD           (UTL_RF_PR_NOISE_POWER_COLD,        DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONNoisePowerHot           = new UTL_REDDRAGON_PR_NOISE_POWER_HOT            (UTL_RF_PR_NOISE_POWER_HOT,         DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONNoiseSourceConnection   = new UTL_REDDRAGON_PR_NOISE_SOURCE_CONNECTION    (UTL_RF_PR_NOISE_SOURCE_CONNECTION, DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONNoiseSourceFrequency    = new UTL_REDDRAGON_PR_NOISE_SOURCE_FREQUENCY     (UTL_RF_PR_NOISE_SOURCE_FREQUENCY,  DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONNominalCalFactor        = new UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR>  (UTL_RF_PR_NOMINAL_CAL_FACTOR,      DESCRIPTION_CACHE_ONLY, RF_NOMINAL_CAL_FACTOR_NONE));
    RegisterProperty (REDDRAGONOccupiedBandwidth       = new UTL_REDDRAGON_PR_OCCUPIED_BANDWIDTH         (UTL_RF_PR_OCCUPIED_BANDWIDTH,      DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONPathMode                = new UTL_REDDRAGON_PR_PATH_MODE                  (UTL_RF_PR_PATH_MODE,               DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONPower                   = new UTL_REDDRAGON_PR_POWER                      (UTL_RF_PR_POWER,                   DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONPrecision               = new UTL_REDDRAGON_PR_PRECISION                  (UTL_RF_PR_PRECISION,               DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONReceivePath             = new UTL_REDDRAGON_PR_RECEIVE_PATH               (UTL_RF_PR_RECEIVE_PATH,            DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONReceivePathFilter       = new UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>         (UTL_RF_PR_RECEIVE_PATH_FILTER,     DESCRIPTION_CACHE_ONLY, maxChannels, RF_RCV_PATH_1));
    RegisterProperty (REDDRAGONReceivePathNoFilter     = new UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>         (UTL_RF_PR_RECEIVE_PATH_NO_FILTER,  DESCRIPTION_CACHE_ONLY, maxChannels, RF_RCV_PATH_1));
    RegisterProperty (REDDRAGONResolutionBandwidth     = new UTL_REDDRAGON_PR_RESOLUTION_BANDWIDTH       (UTL_RF_PR_RESOLUTION_BANDWIDTH,    DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONRFGain                  = new UTL_REDDRAGON_PR_RF_GAIN                    (UTL_RF_PR_RF_GAIN,                 DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONRFCalfactor             = new UTL_REDDRAGON_PR_RF_CALFACTOR               (UTL_RF_PR_RF_CALFACTOR,            DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONSampleRate              = new UTL_REDDRAGON_PR_SAMPLE_RATE                (UTL_RF_PR_SAMPLE_RATE,             DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONSamples                 = new UTL_REDDRAGON_PR_SAMPLES                    (UTL_RF_PR_SAMPLES,                 DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONSequenceMode            = new UTL_REDDRAGON_PR_SEQUENCE_MODE              (UTL_RF_PR_SEQUENCE_MODE,           DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONSliceSamples            = new UTL_REDDRAGON_PR_SLICE_SAMPLES              (UTL_RF_PR_SLICE_SAMPLES,           DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONSourceLevelOffset       = new UTL_REDDRAGON_PR_SOURCE_LEVEL_OFFSET        (UTL_RF_PR_SOURCE_LEVEL_OFFSET,     DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONSourcePath              = new UTL_REDDRAGON_PR_SOURCE_PATH                (UTL_RF_PR_SOURCE_PATH,             DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONSourcePerformance       = new UTL_REDDRAGON_PR_SOURCE_PERFORMANCE         (UTL_RF_PR_SOURCE_PERFORMANCE,      DESCRIPTION_CACHE_ONLY));
    RegisterProperty (REDDRAGONSourcePAPRTone1         = new UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_1         (UTL_RF_PR_SOURCE_PAPR_TONE_1,      DESCRIPTION_CACHE_ONLY, maxChannels));
    RegisterProperty (REDDRAGONSourcePAPRTone2         = new UTL_REDDRAGON_PR_SOURCE_PAPR_TONE_2         (UTL_RF_PR_SOURCE_PAPR_TONE_2,      DESCRIPTION_CACHE_ONLY, maxChannels)); 
    RegisterProperty (REDDRAGONSourceLevelRangeMin     = new UTL_PROPERTY_FLOAT_PM1D                     (UTL_RF_PR_SOURCE_LEVEL_RANGE_MIN,  DESCRIPTION_CACHE_ONLY, maxChannels, REDDRAGON_SOURCE_MIN_LEVEL));
    RegisterProperty (REDDRAGONSourceLevelRangeMax     = new UTL_PROPERTY_FLOAT_PM1D                     (UTL_RF_PR_SOURCE_LEVEL_RANGE_MAX,  DESCRIPTION_CACHE_ONLY, maxChannels, REDDRAGON_SOURCE_MAX_LEVEL));
    RegisterProperty (REDDRAGONSyncMode                = new UTL_REDDRAGON_PR_SYNC_MODE                  (UTL_RF_PR_SYNC_MODE,               DESCRIPTION_CACHE_ONLY));
    RegisterProperty (REDDRAGONUndersamplingFactor     = new UTL_PROPERTY_UNSIGNED_PM1D                  (UTL_RF_PR_UNDERSAMPLING_FACTOR,    DESCRIPTION_CACHE_ONLY, maxChannels, 1));
    RegisterProperty (REDDRAGONVectorWait              = new UTL_REDDRAGON_PR_VECTOR_WAIT                (UTL_RF_PR_VECTOR_WAIT,             DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONVectorRatioAverages     = new UTL_REDDRAGON_PR_VECTOR_RATIO_AVERAGES      (UTL_RF_PR_VECTOR_RATIO_AVERAGES,   DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONSourceAlcModeTone1      = new UTL_REDDRAGON_PR_SOURCE_ALC_MODE            (UTL_RF_PR_SOURCE_ALC_MODE_TONE_1,  UTL_PROPERTY_WITHOUT_READ, maxChannels, RF_TONE_1, RF_ALC_AUTO, {RF_ALC_ON, RF_ALC_OFF, RF_ALC_TABLE_ON, RF_ALC_AUTO}));
    RegisterProperty (REDDRAGONSourceAlcModeTone2      = new UTL_REDDRAGON_PR_SOURCE_ALC_MODE            (UTL_RF_PR_SOURCE_ALC_MODE_TONE_2,  UTL_PROPERTY_WITHOUT_READ, maxChannels, RF_TONE_2, RF_ALC_AUTO, {RF_ALC_ON, RF_ALC_OFF, RF_ALC_TABLE_ON, RF_ALC_AUTO}));
    RegisterProperty (REDDRAGONRecvRXDsa               = new UTL_REDDRAGON_PR_RECV_RX_DSA                (UTL_RF_PR_RECV_RX_DSA,             DESCRIPTION_CACHE_ONLY, maxChannels));
    RegisterProperty (REDDRAGONRecvIFDsa               = new UTL_REDDRAGON_PR_RECV_IF_DSA                (UTL_RF_PR_RECV_IF_DSA,             DESCRIPTION_CACHE_ONLY, maxChannels));
    RegisterProperty (REDDRAGONFIRFilterScale          = new UTL_PROPERTY_FLOAT_PM1D                     (UTL_RF_PR_FIR_FILTER_SCALE,        DESCRIPTION_CACHE_ONLY, maxChannels, 0.0));

    // register struct pinml, int pinml or read only properties
    RegisterProperty (REDDRAGONDigMeasureSetup         = new UTL_REDDRAGON_PR_DIG_MEASURE_SETUP          (UTL_RF_PR_DIG_MEASURE_SETUP,           DESCRIPTION_SETUP));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_ENVELOPE_POWER             (UTL_RF_PR_ENVELOPE_POWER,              DESCRIPTION_SETUP));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_ENVELOPE_POWER_READ        (UTL_RF_PR_ENVELOPE_POWER_READ,         DESCRIPTION_READ, maxChannels));
    RegisterProperty (REDDRAGONFrequencyDomainRead     = new UTL_REDDRAGON_PR_FREQUENCY_DOMAIN_READ      (UTL_RF_PR_FREQUENCY_DOMAIN_READ,       DESCRIPTION_READ));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_GENERATOR_COMMAND          (UTL_RF_PR_GENERATOR_COMMAND,           DESCRIPTION_SETUP));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_IF_OUTPUT_SETUP            (UTL_RF_PR_IF_OUTPUT_SETUP,             DESCRIPTION_SETUP));
    RegisterProperty (REDDRAGONInitialize              = new UTL_REDDRAGON_PR_INITIALIZE                 (UTL_RF_PR_INITIALIZE,                  DESCRIPTION_WRITE));
    RegisterProperty (REDDRAGONLOFrequency             = new UTL_REDDRAGON_PR_LO_FREQUENCY               (UTL_RF_PR_LO_FREQUENCY,                DESCRIPTION_CACHE, maxChannels));
    RegisterProperty (REDDRAGONMeasureLOFrequency      = new UTL_REDDRAGON_PR_MEASURE_LO_FREQUENCY       (UTL_RF_PR_MEASURE_LO_FREQUENCY,        DESCRIPTION_WRITE ));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_MEASURE_READ               (UTL_RF_PR_MEASURE_READ,                DESCRIPTION_READ, maxChannels));
    RegisterProperty (REDDRAGONMeasureSetup            = new UTL_REDDRAGON_PR_MEASURE_SETUP              (UTL_RF_PR_MEASURE_SETUP,               DESCRIPTION_SETUP));
    RegisterProperty (REDDRAGONMeasureStart            = new UTL_REDDRAGON_PR_MEASURE_START              (UTL_RF_PR_MEASURE_START,               DESCRIPTION_SETUP_ONLY, UTL_RF_MEASURE_TASK_NUM)); // init to bogus value
    RegisterProperty (REDDRAGONModulation              = new UTL_REDDRAGON_PR_MODULATION                 (UTL_RF_PR_MODULATION,                  DESCRIPTION_WRITE, maxChannels));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_NOISE_MEASURE_READ         (UTL_RF_PR_NOISE_MEASURE_READ,          DESCRIPTION_READ));
    RegisterProperty (REDDRAGONNoiseMeasureSetup       = new UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP        (UTL_RF_PR_NOISE_MEASURE_SETUP,         DESCRIPTION_SETUP));
    RegisterProperty (REDDRAGONNoiseMode               = new UTL_REDDRAGON_PR_NOISE_MODE                  (UTL_RF_PR_NOISE_MODE,                  DESCRIPTION_CACHE_ONLY));
    RegisterProperty (REDDRAGONNoiseSource             = new UTL_REDDRAGON_PR_NOISE_SOURCE               (UTL_RF_PR_NOISE_SOURCE,                DESCRIPTION_WRITE_ONLY, maxChannels));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_PREPARE                    (UTL_RF_PR_PREPARE,                     DESCRIPTION_SETUP_ONLY));
    RegisterProperty (REDDRAGONQuietMode               = new UTL_REDDRAGON_PR_QUIET_MODE                 (UTL_RF_PR_QUIET_MODE,                  DESCRIPTION_WRITE));
    RegisterProperty (REDDRAGONReadCalFactors          = new UTL_REDDRAGON_PR_READ_CALFACTORS            (UTL_RF_PR_READ_CALFACTORS  ,           DESCRIPTION_WRITE)); 
    RegisterProperty (REDDRAGONReadSetup               = new UTL_REDDRAGON_PR_READ_SETUP                 (UTL_RF_PR_READ_SETUP,                  DESCRIPTION_SETUP));
    RegisterProperty (REDDRAGONSetUserCal              = new UTL_REDDRAGON_PR_SET_USERCAL                (UTL_RF_PR_SET_USERCAL,                 DESCRIPTION_WRITE)); 
    RegisterProperty (                                   new UTL_REDDRAGON_PR_SETUP                      (UTL_RF_PR_SETUP,                       DESCRIPTION_SETUP_ONLY));
    RegisterProperty (REDDRAGONSourceNoiseSetup        = new UTL_REDDRAGON_PR_SOURCE_NOISE_SETUP         (UTL_RF_PR_SOURCE_NOISE_SETUP,          DESCRIPTION_WRITE_ONLY, maxChannels));
    RegisterProperty (REDDRAGONSourceSetup             = new UTL_REDDRAGON_PR_SOURCE_SETUP               (UTL_RF_PR_SOURCE_SETUP,                DESCRIPTION_SETUP));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_START                      (UTL_RF_PR_START,                       DESCRIPTION_SETUP_ONLY));
    RegisterProperty (REDDRAGONTermination             = new UTL_REDDRAGON_PR_TERMINATION                (UTL_RF_PR_TERMINATION,                 DESCRIPTION_SETUP_ONLY));
    RegisterProperty (REDDRAGONTimeDomainRead          = new UTL_REDDRAGON_PR_TIME_DOMAIN_READ           (UTL_RF_PR_TIME_DOMAIN_READ,            DESCRIPTION_READ));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_TIMEDOMAIN_TO_DATABUFF     (UTL_RF_PR_TIMEDOMAIN_TO_DATABUFF,      DESCRIPTION_SETUP_ONLY));
    RegisterProperty (REDDRAGONToDSPGainOffset         = new UTL_REDDRAGON_PR_TO_DSP_GAIN_OFFSET         (UTL_RF_PR_TO_DSP_GAIN_OFFSET,          DESCRIPTION_SETUP));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_USER_MEASURE_READ          (UTL_RF_PR_USER_MEASURE_READ,           DESCRIPTION_READ));
    RegisterProperty (REDDRAGONUserMeasureSetup        = new UTL_REDDRAGON_PR_USER_MEASURE_SETUP         (UTL_RF_PR_USER_MEASURE_SETUP,          DESCRIPTION_SETUP));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_READ  (UTL_RF_PR_VECTOR_1PORT_MEASURE_READ,   DESCRIPTION_READ));
    RegisterProperty (REDDRAGONVector1PortMeasureSetup = new UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP (UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP,  DESCRIPTION_SETUP));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_READ  (UTL_RF_PR_VECTOR_2PORT_MEASURE_READ,   DESCRIPTION_READ));
    RegisterProperty (REDDRAGONVector2PortMeasureSetup = new UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP (UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP,  DESCRIPTION_SETUP));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_WAVEFORM_LOAD              (UTL_RF_PR_WAVEFORM_LOAD,               DESCRIPTION_READ));
    RegisterProperty (REDDRAGONSweptMeasureReadData    = new UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA    (UTL_RF_PR_SWEPT_MEASURE_READ_DATA,     DESCRIPTION_SETUP_ONLY/*TODO was DESCRIPTION_SETUP*/));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_READ   (UTL_RF_PR_SWEPT_1PORT_MEASURE_READ,    DESCRIPTION_READ));
    RegisterProperty (REDDRAGONSwept1PortMeasureSetup  = new UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP  (UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP,   DESCRIPTION_SETUP));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_READ   (UTL_RF_PR_SWEPT_2PORT_MEASURE_READ,    DESCRIPTION_READ));
    RegisterProperty (REDDRAGONSwept2PortMeasureSetup  = new UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP  (UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP,   DESCRIPTION_SETUP));
    RegisterProperty (REDDRAGONSweptFrequencies        = new UTL_REDDRAGON_PR_SWEPT_MEASURE_FREQUENCIES  (UTL_RF_PR_SWEPT_MEASURE_FREQUENCIES,   DESCRIPTION_CACHE_ONLY));
    RegisterProperty (REDDRAGONSweptNumRequestedFreqs  = new UTL_REDDRAGON_PR_SWEPT_NUM_REQUESTED_FREQS  (UTL_RF_PR_SWEPT_NUM_REQUESTED_FREQS,   DESCRIPTION_CACHE_ONLY));
    RegisterProperty ( new UTL_REDDRAGON_PR_OVERLAY_CONTROL (UTL_RF_PR_OVERLAY_CONTROL, DESCRIPTION_SETUP_ONLY));
    RegisterProperty (REDDRAGONModulatonCalMode        = new UTL_REDDRAGON_PR_MODULATION_CAL_MODE        (UTL_RF_PR_MODULATION_CAL_MODE,         DESCRIPTION_CACHE_ONLY));
    RegisterProperty (                                   new UTL_REDDRAGON_PR_READ_TEMPERATURE           (UTL_RF_PR_READ_TEMPERATURE,            DESCRIPTION_READ));
    RegisterProperty (REDDRAGONDigitizerLoFrequency    = new UTL_REDDRAGON_PR_DIGITIZER_LO_FREQUENCY     (UTL_RF_PR_DIGITIZER_LO_FREQUENCY,      DESCRIPTION_WRITE, maxChannels));
    RegisterProperty (REDDRAGONWriteWidebandIQMode     = new UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_WRITE     (UTL_RF_PR_WIDEBAND_IQ_MODE_WRITE,      DESCRIPTION_WRITE));
    RegisterProperty (REDDRAGONReadWidebandIQMode      = new UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_READ      (UTL_RF_PR_WIDEBAND_IQ_MODE_READ,       DESCRIPTION_READ));
    RegisterProperty ( new UTL_REDDRAGON_PR_SETUP_CACHEDATA (UTL_RF_PR_SETUP_CACHEDATA, DESCRIPTION_SETUP_ONLY)); 
    RegisterProperty (                                   new UTL_REDDRAGON_PR_WAIT                       (UTL_RF_PR_WAIT,                        DESCRIPTION_WRITE)); 

    // register common properties
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_CONNECT));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_CONNECT_MODE));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_FACTORS_READ));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_POWER_READ));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_POWER_READ_DATA));
    RegisterProperty(PRS->Add(UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA));
    RegisterProperty(PRS->Add(UTL_RF_PR_MODIFY_CAL_FILE));
    RegisterProperty(PRS->Add(UTL_RF_PR_TIME_DOMAIN_READ_DATA));
    RegisterProperty(PRS->Add(UTL_RF_PR_USER_MEASURE_READ_DATA));
    RegisterProperty(PRS->Add(UTL_RF_PR_VECTOR_MEASURE_READ_DATA));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_NOISE));


    std::vector<UTL_DRIVER*> drivers;

    // register UTL_RF_PR_RF_AWG_EXTERNAL property if not yet registered by other (raven) driver
    REDDRAGONPM->GetDrivers(UTL_RF_PR_RF_AWG_EXTERNAL, drivers);
    if (drivers.empty())
        RegisterProperty (new UTL_REDDRAGON_PR_AWG_EXTERNAL               (UTL_RF_PR_RF_AWG_EXTERNAL,             DESCRIPTION_WRITE));

    // register common properties not yet registered by previous driver (use 1st one to check)
    REDDRAGONPM->GetDrivers(UTL_RF_PR_AUTOCAL_CLOSE, drivers);
    if (drivers.empty())
    {
        RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_CLOSE));
        RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF));
        RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_FILEINFO));
        //RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_NOISE));
        RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_OPEN));
        RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_RELAY_COUNT));
        RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_SERIAL));
        RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_TYPE));
        RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_ZERO_POWER_METERS));
        if (UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG)
            RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER));
    }
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::FindExtendDelay()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DRIVER::FindExtendDelay()
{
    // check use of extended system delay
    const std::string sectionName("user_controls");
    const std::string optionName("reddragon_extend_delays");
    const std::string filepath("/opt/ltx/site/options.cfg");
    const std::string notFoundStr("not_found");
    
    std::string localcfg = FindLocalConfig();
    std::string optionStr;
    
    if(!localcfg.empty() && access( localcfg.c_str(), R_OK ) == 0)
    {
        CfgProfile cfg( localcfg.c_str() );
        if (cfg.SetSection(sectionName.c_str()))
        {
            optionStr = cfg.GetStr(optionName.c_str(), notFoundStr.c_str());
            // make sure the optionStr is either true, false, 1, or 0; otherwise, it is an invalid value.
            if (strcasecmp(optionStr.c_str(),"true")==0 || strcasecmp(optionStr.c_str(),"false")==0 || optionStr=="1" || optionStr=="0") 
            {
                useolddelays = cfg.GetBool(optionName.c_str());
            }
        }
    }
    else if (!filepath.empty() && access( filepath.c_str(), R_OK ) == 0) // Check options.cfg if local_options.cfg does not exist
    {
        CfgProfile cfg( filepath.c_str() );
        if (cfg.SetSection(sectionName.c_str()))
        {
            optionStr = cfg.GetStr(optionName.c_str(), notFoundStr.c_str());
            // make sure the optionStr is either true, false, 1, or 0; otherwise, it is an invalid value.
            if (strcasecmp(optionStr.c_str(),"true")==0 || strcasecmp(optionStr.c_str(),"false")==0 || optionStr=="1" || optionStr=="0") 
            {
                useolddelays = cfg.GetBool(optionName.c_str());
            }
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::FindLocalConfig()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::string REDDRAGON_DRIVER::FindLocalConfig()
{  
    std::string localcfg;
    std::ifstream cmdline("/proc/self/cmdline", std::ios::binary | std::ios::in);
    std::stringstream buffer;
    buffer << cmdline.rdbuf();
    std::string bufferStr = buffer.str();
    std::vector<std::string> args;
    boost::split(args, bufferStr, boost::is_any_of(boost::as_array("\0")));
    
    bfs::path programPath;
    for (auto it = args.begin(); it != args.end(); ++it)
    {
        std::string const& str = *it;
        // Looking for keyword to find loaded program
        if ((str != "-load") && (str != "-smcplus"))
            continue;
        ++it;
        if (it == args.end())
            return localcfg; //return empty string if reach end of args
        if (str == "-load")
        {
            programPath = *it;
            programPath = programPath.parent_path();
        }
        else if (str == "-smcplus")
        {
            std::vector<std::string> unaPath = UTL::Plugin::GetDiagnosticUNAPaths("reddragon");
            programPath = unaPath[0];
        }
        break;
    }
    // Check if the path is a directory
    if (bfs::is_directory(programPath))
        localcfg = (programPath / "local_options.cfg").string();  
        
    return localcfg; 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// get_reddragon_driver_instance()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern "C"
UTL_DRIVER* get_reddragon_driver_instance()
{
	if (!REDDRAGONDRV)
		REDDRAGONDRV = new REDDRAGON_DRIVER();
	return REDDRAGONDRV;
}
