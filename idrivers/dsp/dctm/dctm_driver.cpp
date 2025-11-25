//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-07-09 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "target_name.h"

// dctm
#include "dctm_properties.h"

// IDrivers
#include "Dctm/Dctm.h"
#include "InitTester.h"
#include "xseries_dctm/DCTMGlobals.h"

const UTL_PROPERTY_PINBASE_INDEXER *dctmIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// pointer to unison driver object
DCTM_DRIVER  *DCTMDRV = NULL;

// pointer to sti idriver object
Dctm* DCTMIDRV = NULL;

// pointer to DSP property manager object
UTL_PROPERTY_MANAGER* DCTMPM = NULL;
 
// pointer to waveform manager
UTL_WAVEFORM_MANAGER* DCTMWM = NULL;

// board list
static UTL_DRIVER::UTL_BOARD_ENTRY_LIST DCTMBoardList;

// debug
bool DCTMDBG = false;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY POINTERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_DCTM_PR_AMPLITUDE* 									DCTMAmplitude = NULL;
UTL_DCTM_PR_CONFIGURATION_AC* 					DCTMConfigurationAC = NULL;
UTL_DCTM_PR_CONFIGURATION_DC* 					DCTMConfigurationDC = NULL;
UTL_DCTM_PR_CONNECT_MODE_ABUS_AC* 			DCTMConnectModeABUSAC = NULL;
UTL_DCTM_PR_CONNECT_MODE_ABUS_DC* 			DCTMConnectModeABUSDC = NULL;
UTL_DCTM_PR_CONNECT_MODE_DUT_AC* 				DCTMConnectModeDUTAC = NULL;
UTL_DCTM_PR_CONNECT_MODE_DUT_DC* 				DCTMConnectModeDUTDC = NULL;
UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_AC*		DCTMConnectModeDUTABUSAC = NULL;
UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_DC* 	DCTMConnectModeDUTABUSDC = NULL;
UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_AC* 	DCTMConnectModeLoopbackAC = NULL;
UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_DC* 	DCTMConnectModeLoopbackDC = NULL;
UTL_DCTM_PR_CONNECT_STATE_ABUS_AC* 			DCTMConnectStateABUSAC = NULL;
UTL_DCTM_PR_CONNECT_STATE_ABUS_DC* 			DCTMConnectStateABUSDC = NULL;
UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_AC*	DCTMConnectStateDUTABUSAC = NULL;
UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_DC*	DCTMConnectStateDUTABUSDC = NULL;
UTL_DCTM_PR_CONNECT_STATE_DUT_AC* 			DCTMConnectStateDUTAC = NULL;
UTL_DCTM_PR_CONNECT_STATE_DUT_DC* 			DCTMConnectStateDUTDC = NULL;
UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_AC*	DCTMConnectStateLoopbackAC = NULL;
UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_DC*	DCTMConnectStateLoopbackDC = NULL;
UTL_DCTM_PR_DC_OFFSET*									DCTMDCOffset = NULL;
UTL_DCTM_PR_FILTER_AC*									DCTMFilterAC = NULL;
UTL_DCTM_PR_FILTER_DC*									DCTMFilterDC = NULL;
UTL_DCTM_PR_FREQUENCY*									DCTMFrequency = NULL;
UTL_DCTM_PR_FUNCTION*										DCTMFunction = NULL;
//UTL_DCTM_PR_FUNCTION_AC*								DCTMFunctionAC = NULL;
//UTL_DCTM_PR_FUNCTION_DC*								DCTMFunctionDC = NULL;
UTL_DCTM_PR_INVALID_MEASURE_VALUE*			DCTMInvalidMeasureValue = NULL;
UTL_DCTM_PR_INVALID_MEASURE_VALUE_AC*			DCTMInvalidMeasureValueAC = NULL;
UTL_DCTM_PR_INVALID_MEASURE_VALUE_DC*			DCTMInvalidMeasureValueDC = NULL;
UTL_DCTM_PR_MEASURE_MODE*               DCTMMeasureMode = NULL;
UTL_DCTM_PR_OFFSET_AC*									DCTMOffsetAC = NULL;
UTL_DCTM_PR_OFFSET_DC*									DCTMOffsetDC = NULL;
UTL_DCTM_PR_OFFSET*											DCTMOffset = NULL;
UTL_DCTM_PR_OFFSET_MODE_AC*							DCTMOffsetModeAC = NULL;
UTL_DCTM_PR_OFFSET_MODE_DC*							DCTMOffsetModeDC = NULL;
UTL_DCTM_PR_OVERRANGE_MODE*							DCTMOverrangeMode = NULL;
UTL_DCTM_PR_OVERRANGE_MODE_AC*							DCTMOverrangeModeAC = NULL;
UTL_DCTM_PR_OVERRANGE_MODE_DC*							DCTMOverrangeModeDC = NULL;
UTL_DCTM_PR_OFFSET_MODE*								DCTMOffsetMode = NULL;
UTL_DCTM_PR_POINTS*											DCTMPoints = NULL;
UTL_DCTM_PR_RANGE_AC*										DCTMRangeAC = NULL;
UTL_DCTM_PR_RANGE_DC*										DCTMRangeDC = NULL;
UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE*			DCTMSampleClockReference = NULL;
UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_AC*			DCTMSampleClockReferenceAC = NULL;
UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_DC*			DCTMSampleClockReferenceDC = NULL;
UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_AC*			DCTMSampleClockSourceAC = NULL;
UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_DC*			DCTMSampleClockSourceDC = NULL;
UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE*				DCTMSampleClockSource = NULL;
UTL_DCTM_PR_SAMPLE_RATE*								DCTMSampleRate = NULL;
UTL_DCTM_PR_SAMPLE_RATE_AC*								DCTMSampleRateAC = NULL;
UTL_DCTM_PR_SAMPLE_RATE_DC*								DCTMSampleRateDC = NULL;
UTL_DCTM_PR_SAMPLES_PER_POINT*					DCTMSamplesPerPoint = NULL;
UTL_DCTM_PR_SELECTED_PATTERN_NAME_AC*		DCTMSelectedPatternNameAC = NULL;
UTL_DCTM_PR_SELECTED_PATTERN_NAME_DC*		DCTMSelectedPatternNameDC = NULL;
UTL_DCTM_PR_STATIC_DC*									DCTMStaticDC = NULL;
UTL_DCTM_PR_STEPS*											DCTMSteps = NULL;
UTL_DCTM_PR_TIMEOUT*										DCTMTimeout = NULL;
UTL_DCTM_PR_TRIGGER_DELAY*							DCTMTriggerDelay = NULL;
UTL_DCTM_PR_TRIGGER_DELAY_AC*							DCTMTriggerDelayAC = NULL;
UTL_DCTM_PR_TRIGGER_DELAY_DC*							DCTMTriggerDelayDC = NULL;
UTL_DCTM_PR_TRIGGER_COUNT_STEP*					DCTMTriggerCountStep = NULL;
UTL_DCTM_PR_TRIGGER_PERIOD_STEP*				DCTMTriggerPeriodStep = NULL;
UTL_DCTM_PR_TRIGGER_SOURCE_STEP*				DCTMTriggerSourceStep = NULL;
UTL_DCTM_PR_CONNECT_DZ*					DCTMConnectDz = NULL;
UTL_DCTM_PR_CONNECT_DZ_AC*					DCTMConnectDzAC = NULL;
UTL_DCTM_PR_CONNECT_DZ_DC*					DCTMConnectDzDC = NULL;
UTL_DCTM_PR_DUT_IMPEDANCE*		DCTMPrDutImpedence = NULL;
UTL_DCTM_PR_DUT_IMPEDANCE_AC*		DCTMPrDutImpedenceAC = NULL;
UTL_DCTM_PR_DUT_IMPEDANCE_DC*		DCTMPrDutImpedenceDC = NULL;
UTL_DCTM_PR_TRIGGER_STATUS_START*	DCTMTriggerStatusStart = NULL;
UTL_DCTM_PR_TRIGGER_STATUS_START_AC*	DCTMTriggerStatusStartAC = NULL;
UTL_DCTM_PR_TRIGGER_STATUS_START_DC*	DCTMTriggerStatusStartDC = NULL;
UTL_DCTM_PR_TRIGGER_STATUS_STEP*		DCTMTriggerStatusStep = NULL;
UTL_DCTM_PR_TRIGGER_SYNCLINE_START*							DCTMTriggerSyncLineStart = NULL;
UTL_DCTM_PR_TRIGGER_SYNCLINE_START_AC*							DCTMTriggerSyncLineStartAC = NULL;
UTL_DCTM_PR_TRIGGER_SYNCLINE_START_DC*							DCTMTriggerSyncLineStartDC = NULL;
UTL_PROPERTY_INT_PM1D*									DCTMTriggerSyncLineStep = NULL;
UTL_PROPERTY_STRING_PM1D*								DCTMTriggerSyncRefStart = NULL;
UTL_PROPERTY_STRING_PM1D*								DCTMTriggerSyncRefStep = NULL;
UTL_DCTM_PR_UTP_AVERAGES*								DCTMUTPAverages = NULL;
UTL_DCTM_PR_WAIT*												DCTMWait = NULL;
UTL_DCTM_PR_WAVEFORM_DATA*							DCTMWaveformData = NULL;
UTL_DCTM_PR_WAVEFORM_READ*							DCTMWaveformRead = NULL;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCTM_DRIVER CLASS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCTM_DRIVER::DCTM_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DCTM_DRIVER::DCTM_DRIVER() : UTL_DRIVER("dctm", "dsp", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL), m_dvm(0), maxResources(0), modeFlags(0), noTester(false), isX(true)
{
	m_dvm = 0;

  // register all supported hardware types
  HWTypeDCTM = RegisterHardwareType(LTXC::UTL_HWTYPE_DCTM);
  HWTypeDCTMACMTX = RegisterHardwareType(LTXC::UTL_HWTYPE_DCTMAC_MTX);
  HWTypeDCTMDCMTX = RegisterHardwareType(LTXC::UTL_HWTYPE_DCTMDC_MTX);

	// debug
	DCTMDBG = getenv("DCTM_DEBUG");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCTM_DRIVER::~DCTM_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DCTM_DRIVER::~DCTM_DRIVER()
{
	// delete dvm object
	if ( m_dvm != NULL )
	{
		delete m_dvm;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCTM_DRIVER::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DCTM_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
	{
		noTester = true;
    return; // no tester type found (when no user_config)
	}
	if (!testerType.compare("Xseries"))
		isX = true;
	else if (!testerType.compare("PHX"))
		isX = false;

    int maxBoards(0);

	// if runtime 
	if (UTL_DRIVER_MODE_RUNTIME ==  driver_mode)
	{
        // Register the resource descriptor:
        UTL_RESOURCE_DSP_DESCRIPTOR *dctm_resource(0);
        UTL_RESOURCE_DSP_DESCRIPTOR *dctm_resource_ac(0);
        UTL_RESOURCE_DSP_DESCRIPTOR *dctm_resource_dc(0);

		UTL_RESOURCE_BOARD_INFO	boardInfo;
		boardInfo.HardwareType = HWTypeDCTM;
		boardInfo.BoardName    = "DCTM";
		boardInfo.Revision     = "";
		boardInfo.MinVariation = 0;
		boardInfo.MaxVariation = 255;

        if (IsX()) { // legacy tester
            maxBoards = LTXC::MAX_BOARDS_X;
            maxResources = maxBoards * LTXC::MAX_RESOURCES_PER_BOARD_DCTM;
            // create new resource descriptor
            dctm_resource = new UTL_RESOURCE_DSP_DESCRIPTOR(LTXC::UTL_HWTYPE_DCTM, LTXC::MAX_CHANNELS_PER_BOARD_DCTM, 
															LTXC::MAX_RESOURCES_PER_CHANNEL_DCTM, 1, EVc_AnalogPin);

			// add hardware types
			boardInfo.PartNumber   = "974-1123";
		dctm_resource->AddHardwareType(HWTypeDCTM, boardInfo);

	    std::vector< std::string > dctmPrefixes;
	    dctmPrefixes.push_back( "DCTM" );
	    dctm_resource->SetPrefixes( dctmPrefixes );

	    std::vector< std::string > dctmSuffixes;
	    dctmSuffixes.push_back( "HF" );
	    dctmSuffixes.push_back( "LF" );
	    dctmSuffixes.push_back( "MH" );
	    dctmSuffixes.push_back( "ML" );
	    dctm_resource->SetSuffixes( dctmSuffixes );

		// register descriptor with resource manager
		RegisterResource(dctm_resource);

			modeFlags = 0;

			//  register the GDT instrument for the hardware type
			RegisterGDTInstrument( new DCTM_GDT_Instrument( HWTypeDCTM, INSTR_TYPE_XS ) );
        }
        else if (IsPHX()) { // PHX tester
			LTXC::Core::Resource dctmxRsrcs("PHX_DCTM");
			if (dctmxRsrcs.any())
				dctmIndexer = new DCTMxPinIndexer(dctmxRsrcs.getInstrTypeInfo());

            maxBoards = 20/*LTXC::MAX_PHYSICAL_SLOTS_PER_BUCKET*/;// TODO OSPREY_from_UDIG merge: need to review 
            maxResources = maxBoards * LTXC::MAX_RESOURCES_PER_BOARD_DCTM;

			std::vector< std::string > dctmSuffixes;
			dctmSuffixes.push_back( "A_HF" );
			dctmSuffixes.push_back( "A_LF" );
			dctmSuffixes.push_back( "B_HF" );
			dctmSuffixes.push_back( "B_LF" );
			dctmSuffixes.push_back( "C_HF" );
			dctmSuffixes.push_back( "C_LF" );
			dctmSuffixes.push_back( "D_HF" );
			dctmSuffixes.push_back( "D_LF" );
			dctmSuffixes.push_back( "AltA_HF" );
			dctmSuffixes.push_back( "AltA_LF" );
			dctmSuffixes.push_back( "A_MH" );
			dctmSuffixes.push_back( "A_ML" );
			dctmSuffixes.push_back( "B_MH" );
			dctmSuffixes.push_back( "B_ML" );
			dctmSuffixes.push_back( "C_MH" );
			dctmSuffixes.push_back( "C_ML" );
			dctmSuffixes.push_back( "D_MH" );
			dctmSuffixes.push_back( "D_ML" );
			dctmSuffixes.push_back( "AltA_MH" );
			dctmSuffixes.push_back( "AltA_ML" );
			dctmSuffixes.push_back( "AltB_MH" ); // AC-Meter has AltB path in addition to the others.
			dctmSuffixes.push_back( "AltB_ML" );

            //--------------------------------------
            // create new AC resource descriptor
			dctm_resource_ac = new UTL_RESOURCE_DSP_DESCRIPTOR(LTXC::UTL_HWTYPE_DCTMAC_MTX, LTXC::MAX_CHANNELS_PER_BOARD_DCTM,
															   dctmSuffixes.size(), 1, EVc_AnalogPin);
			// add hardware types
			boardInfo.HardwareType = HWTypeDCTMACMTX;
			boardInfo.PartNumber   = "979-1571"; // Always use FRU part# seen by customer.
			dctm_resource_ac->AddHardwareType(HWTypeDCTMACMTX, boardInfo);
			boardInfo.PartNumber   = "974-1571"; // Include bare board.
			dctm_resource_ac->AddHardwareType(HWTypeDCTMACMTX, boardInfo);

			std::vector< std::string > dctmPrefixesAC;
			dctmPrefixesAC.push_back( "DCTMAC" );
			dctm_resource_ac->SetPrefixes( dctmPrefixesAC );
			dctm_resource_ac->SetSuffixes( dctmSuffixes );
			// register descriptor with resource manager
			RegisterResource(dctm_resource_ac);

            //--------------------------------------
            // create new DC resource descriptor
			dctmSuffixes.pop_back();
			dctmSuffixes.pop_back();

			dctm_resource_dc = new UTL_RESOURCE_DSP_DESCRIPTOR(LTXC::UTL_HWTYPE_DCTMDC_MTX, LTXC::MAX_CHANNELS_PER_BOARD_DCTM,
															   dctmSuffixes.size(), 1, EVc_AnalogPin);
			// add hardware types
			boardInfo.HardwareType = HWTypeDCTMDCMTX;
			boardInfo.PartNumber   = "979-1571"; // Always use FRU part# seen by customer.
			dctm_resource_dc->AddHardwareType(HWTypeDCTMDCMTX, boardInfo);
			boardInfo.PartNumber   = "974-1571"; // Include bare board.
			dctm_resource_dc->AddHardwareType(HWTypeDCTMDCMTX, boardInfo);

			std::vector< std::string > dctmPrefixesDC;
			dctmPrefixesDC.push_back( "DCTMDC" );
			dctm_resource_dc->SetPrefixes( dctmPrefixesDC );
			dctm_resource_dc->SetSuffixes( dctmSuffixes );
			// register descriptor with resource manager
			RegisterResource(dctm_resource_dc);

			modeFlags = HasMatrix | HasParaCap;

			//  register the GDT instrument for the hardware type
			RegisterGDTInstrument( new DCTM_GDT_Instrument( HWTypeDCTMACMTX, INSTR_TYPE_PHX_AC ) );

			//  register the GDT instrument for the hardware type
			RegisterGDTInstrument( new DCTM_GDT_Instrument( HWTypeDCTMDCMTX, INSTR_TYPE_PHX_DC ) );
        }
        else // this idriver does not support this tester type
            return;  // Skip registering all properties.
	}

	{
		// property modes
		UTL_PROPERTY_DESCRIPTION UTL_PROPERTY_CACHE      = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ                                                             );  
		UTL_PROPERTY_DESCRIPTION UTL_PROPERTY_CACHE_ONLY = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ |                              UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION UTL_PROPERTY_READ       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE |                             UTL_PROPERTY_WITHOUT_CACHE                                );  
		UTL_PROPERTY_DESCRIPTION UTL_PROPERTY_READ_ONLY  = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE |                             UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION UTL_PROPERTY_READ_WRITE = (UTL_PROPERTY_DESCRIPTION)(                                                         UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION UTL_PROPERTY_WRITE      = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE                                );  
		UTL_PROPERTY_DESCRIPTION UTL_PROPERTY_WRITE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION UTL_PROPERTY_VALIDATE   = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE                                );  
		UTL_PROPERTY_DESCRIPTION UTL_PROPERTY_NO_SUPPORT = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION DCTM_PROPERTY_THREAD_SAFE = (IsPHX()) ? UTL_PROPERTY_THREAD_SAFE : (UTL_PROPERTY_DESCRIPTION)0;

		// register properties
		//RegisterProperty (DCTMFunctionAC	      = new UTL_DCTM_PR_FUNCTION_AC			(UTL_DSP_PR_FUNCTION_AC,		UTL_PROPERTY_CACHE_ONLY, maxResources));
		//RegisterProperty (DCTMFunctionDC	      = new UTL_DCTM_PR_FUNCTION_DC			(UTL_DSP_PR_FUNCTION_DC,		UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMFunction                = new UTL_DCTM_PR_FUNCTION                        (UTL_DSP_PR_FUNCTION,                   UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMInvalidMeasureValueAC   = new UTL_DCTM_PR_INVALID_MEASURE_VALUE_AC        (UTL_DSP_PR_INVALID_MEASURE_VALUE_AC,   UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMInvalidMeasureValueDC   = new UTL_DCTM_PR_INVALID_MEASURE_VALUE_DC        (UTL_DSP_PR_INVALID_MEASURE_VALUE_DC,   UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMInvalidMeasureValue     = new UTL_DCTM_PR_INVALID_MEASURE_VALUE           (UTL_DSP_PR_INVALID_MEASURE_VALUE,      UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMOverrangeModeAC         = new UTL_DCTM_PR_OVERRANGE_MODE_AC               (UTL_DSP_PR_OVERRANGE_MODE_AC,          UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMOverrangeModeDC         = new UTL_DCTM_PR_OVERRANGE_MODE_DC               (UTL_DSP_PR_OVERRANGE_MODE_DC,          UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMOverrangeMode           = new UTL_DCTM_PR_OVERRANGE_MODE                  (UTL_DSP_PR_OVERRANGE_MODE,             UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMSampleClockReferenceAC  = new UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_AC       (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_AC,  UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMSampleClockReferenceDC  = new UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE_DC       (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_DC,  UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMSampleClockReference    = new UTL_DCTM_PR_SAMPLE_CLOCK_REFERENCE          (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE,     UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMTriggerDelayAC          = new UTL_DCTM_PR_TRIGGER_DELAY_AC                (UTL_DSP_PR_TRIGGER_DELAY_AC,           UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMTriggerDelayDC          = new UTL_DCTM_PR_TRIGGER_DELAY_DC                (UTL_DSP_PR_TRIGGER_DELAY_DC,           UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMTriggerDelay            = new UTL_DCTM_PR_TRIGGER_DELAY                   (UTL_DSP_PR_TRIGGER_DELAY,              UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConnectDzAC             = new UTL_DCTM_PR_CONNECT_DZ_AC                   (UTL_DSP_PR_CONNECT_DZ_AC,              UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMConnectDzDC             = new UTL_DCTM_PR_CONNECT_DZ_DC                   (UTL_DSP_PR_CONNECT_DZ_DC,              UTL_PROPERTY_CACHE_ONLY, maxResources));
#if 1
		RegisterProperty (DCTMConnectDz               = new UTL_DCTM_PR_CONNECT_DZ                      (UTL_DSP_PR_CONNECT_DZ,                 UTL_PROPERTY_WITHOUT_READ, maxResources));
#else
		RegisterProperty (DCTMConnectDz               = new UTL_DCTM_PR_CONNECT_DZ                      (UTL_DSP_PR_CONNECT_DZ,                 UTL_PROPERTY_READ_WRITE, maxResources));
#endif
		RegisterProperty (DCTMSampleRateAC            = new UTL_DCTM_PR_SAMPLE_RATE_AC                  (UTL_DSP_PR_SAMPLE_RATE_AC,             UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMSampleRateDC            = new UTL_DCTM_PR_SAMPLE_RATE_DC                  (UTL_DSP_PR_SAMPLE_RATE_DC,             UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMSampleRate              = new UTL_DCTM_PR_SAMPLE_RATE                     (UTL_DSP_PR_SAMPLE_RATE,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ|UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResources));

		RegisterProperty (DCTMTriggerSourceStep       = new UTL_DCTM_PR_TRIGGER_SOURCE_STEP             (UTL_DSP_PR_TRIGGER_SOURCE_STEP,        UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMTriggerPeriodStep       = new UTL_DCTM_PR_TRIGGER_PERIOD_STEP             (UTL_DSP_PR_TRIGGER_PERIOD_STEP,        UTL_PROPERTY_WITHOUT_READ, maxResources));
		RegisterProperty (DCTMTriggerCountStep        = new UTL_DCTM_PR_TRIGGER_COUNT_STEP              (UTL_DSP_PR_TRIGGER_COUNT_STEP,         UTL_PROPERTY_CACHE, maxResources));

		RegisterProperty (DCTMStaticDC                = new UTL_DCTM_PR_STATIC_DC                       (UTL_DSP_PR_STATIC_DC,                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | DCTM_PROPERTY_THREAD_SAFE), maxResources));
		RegisterProperty (DCTMTimeout                 = new UTL_DCTM_PR_TIMEOUT                         (UTL_DSP_PR_TIMEOUT,                    UTL_PROPERTY_CACHE));
		RegisterProperty (DCTMDCOffset                = new UTL_DCTM_PR_DC_OFFSET                       (UTL_DSP_PR_DC_OFFSET,                  UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConfigurationAC         = new UTL_DCTM_PR_CONFIGURATION_AC                (UTL_DSP_PR_CONFIGURATION_AC,           UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConfigurationDC         = new UTL_DCTM_PR_CONFIGURATION_DC                (UTL_DSP_PR_CONFIGURATION_DC,           UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConnectModeABUSAC       = new UTL_DCTM_PR_CONNECT_MODE_ABUS_AC            (UTL_DSP_PR_CONNECT_MODE_ABUS_AC,       UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConnectModeABUSDC       = new UTL_DCTM_PR_CONNECT_MODE_ABUS_DC            (UTL_DSP_PR_CONNECT_MODE_ABUS_DC,       UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConnectModeDUTAC        = new UTL_DCTM_PR_CONNECT_MODE_DUT_AC             (UTL_DSP_PR_CONNECT_MODE_DUT_AC,        UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConnectModeDUTDC        = new UTL_DCTM_PR_CONNECT_MODE_DUT_DC             (UTL_DSP_PR_CONNECT_MODE_DUT_DC,        UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConnectModeDUTABUSAC    = new UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_AC        (UTL_DSP_PR_CONNECT_MODE_DUT_ABUS_AC,   UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConnectModeDUTABUSDC    = new UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS_DC        (UTL_DSP_PR_CONNECT_MODE_DUT_ABUS_DC,   UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConnectModeLoopbackAC   = new UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_AC        (UTL_DSP_PR_CONNECT_MODE_LOOPBACK_AC,   UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConnectModeLoopbackDC   = new UTL_DCTM_PR_CONNECT_MODE_LOOPBACK_DC        (UTL_DSP_PR_CONNECT_MODE_LOOPBACK_DC,   UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMConnectStateABUSAC      = new UTL_DCTM_PR_CONNECT_STATE_ABUS_AC           (UTL_DSP_PR_CONNECT_STATE_ABUS_AC,      UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMConnectStateABUSDC      = new UTL_DCTM_PR_CONNECT_STATE_ABUS_DC           (UTL_DSP_PR_CONNECT_STATE_ABUS_DC,      UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMConnectStateDUTAC       = new UTL_DCTM_PR_CONNECT_STATE_DUT_AC            (UTL_DSP_PR_CONNECT_STATE_DUT_AC,       UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMConnectStateDUTDC       = new UTL_DCTM_PR_CONNECT_STATE_DUT_DC            (UTL_DSP_PR_CONNECT_STATE_DUT_DC,       UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMConnectStateDUTABUSAC   = new UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_AC       (UTL_DSP_PR_CONNECT_STATE_DUT_ABUS_AC,  UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMConnectStateDUTABUSDC   = new UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS_DC       (UTL_DSP_PR_CONNECT_STATE_DUT_ABUS_DC,  UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMConnectStateLoopbackAC  = new UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_AC       (UTL_DSP_PR_CONNECT_STATE_LOOPBACK_AC,  UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMConnectStateLoopbackDC  = new UTL_DCTM_PR_CONNECT_STATE_LOOPBACK_DC       (UTL_DSP_PR_CONNECT_STATE_LOOPBACK_DC,  UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMFilterAC                = new UTL_DCTM_PR_FILTER_AC                       (UTL_DSP_PR_FILTER_AC,                  UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMFilterDC                = new UTL_DCTM_PR_FILTER_DC                       (UTL_DSP_PR_FILTER_DC,                  UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMOffsetAC                = new UTL_DCTM_PR_OFFSET_AC                       (UTL_DSP_PR_OFFSET_AC,                  UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMOffsetDC                = new UTL_DCTM_PR_OFFSET_DC                       (UTL_DSP_PR_OFFSET_DC,                  UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMOffsetModeAC            = new UTL_DCTM_PR_OFFSET_MODE_AC                  (UTL_DSP_PR_OFFSET_MODE_AC,             UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMOffsetModeDC            = new UTL_DCTM_PR_OFFSET_MODE_DC                  (UTL_DSP_PR_OFFSET_MODE_DC,             UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMRangeAC                 = new UTL_DCTM_PR_RANGE_AC                        (UTL_DSP_PR_RANGE_AC,                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE|UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResources));
		RegisterProperty (DCTMRangeDC                 = new UTL_DCTM_PR_RANGE_DC                        (UTL_DSP_PR_RANGE_DC,                   UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMSampleClockSourceAC     = new UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_AC          (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_AC,     UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMSampleClockSourceDC     = new UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_DC          (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_DC,     UTL_PROPERTY_CACHE, maxResources));
		RegisterProperty (DCTMSelectedPatternNameAC   = new UTL_DCTM_PR_SELECTED_PATTERN_NAME_AC        (UTL_DSP_PR_SELECTED_PATTERN_NAME_AC,   UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMSelectedPatternNameDC   = new UTL_DCTM_PR_SELECTED_PATTERN_NAME_DC        (UTL_DSP_PR_SELECTED_PATTERN_NAME_DC,   UTL_PROPERTY_CACHE_ONLY, maxResources));

		RegisterProperty (                              new UTL_DCTM_PR_ABUS_CONNECT_QUERY              (UTL_DSP_PR_ABUS_CONNECT_QUERY,         UTL_PROPERTY_READ_ONLY));
		RegisterProperty (                              new UTL_DCTM_PR_ABUS_CONNECT_SETUP              (UTL_DSP_PR_ABUS_CONNECT_SETUP,         UTL_PROPERTY_WRITE_ONLY));
		RegisterProperty (DCTMAmplitude               = new UTL_DCTM_PR_AMPLITUDE                       (UTL_DSP_PR_AMPLITUDE,                  UTL_PROPERTY_VALIDATE, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_CLOCK_PHASE                     (UTL_DSP_PR_CLOCK_PHASE,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | DCTM_PROPERTY_THREAD_SAFE), maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_CONFIGURATION                   (UTL_DSP_PR_CONFIGURATION,              UTL_PROPERTY_WITHOUT_CACHE, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_CONNECT                         (UTL_DSP_PR_CONNECT,                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE | DCTM_PROPERTY_THREAD_SAFE)));
		RegisterProperty (                              new UTL_DCTM_PR_CONNECT_MODE_ABUS               (UTL_DSP_PR_CONNECT_MODE_ABUS,          UTL_PROPERTY_READ_ONLY, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_CONNECT_MODE_DUT                (UTL_DSP_PR_CONNECT_MODE_DUT,           UTL_PROPERTY_READ_ONLY, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS           (UTL_DSP_PR_CONNECT_MODE_DUT_ABUS,      UTL_PROPERTY_READ_ONLY, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_CONNECT_MODE_LOOPBACK           (UTL_DSP_PR_CONNECT_MODE_LOOPBACK,      UTL_PROPERTY_READ_ONLY, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_CONNECT_STATE_ABUS              (UTL_DSP_PR_CONNECT_STATE_ABUS,         UTL_PROPERTY_READ_ONLY, maxResources)); 
		RegisterProperty (                              new UTL_DCTM_PR_CONNECT_STATE_DUT               (UTL_DSP_PR_CONNECT_STATE_DUT,          UTL_PROPERTY_READ_ONLY, maxResources)); 
		RegisterProperty (                              new UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS          (UTL_DSP_PR_CONNECT_STATE_DUT_ABUS,     UTL_PROPERTY_READ_ONLY, maxResources)); 
		RegisterProperty (                              new UTL_DCTM_PR_CONNECT_STATE_LOOPBACK          (UTL_DSP_PR_CONNECT_STATE_LOOPBACK,     UTL_PROPERTY_READ_ONLY, maxResources)); 
		RegisterProperty (DCTMFrequency               = new UTL_DCTM_PR_FREQUENCY                       (UTL_DSP_PR_FREQUENCY,                  UTL_PROPERTY_VALIDATE, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_GENERATE_TRIGGERS               (UTL_DSP_PR_GENERATE_TRIGGERS,          UTL_PROPERTY_WRITE));
		RegisterProperty (                              new UTL_DCTM_PR_INITIALIZE                      (UTL_DSP_PR_INITIALIZE,                 UTL_PROPERTY_WRITE_ONLY));
		RegisterProperty (                              new UTL_DCTM_PR_MEASURE_INVERT_FLAG_VALUE       (UTL_DSP_PR_MEASURE_INVERT_FLAG_VALUE,  UTL_PROPERTY_READ_ONLY, maxResources));
		RegisterProperty (DCTMMeasureMode             = new UTL_DCTM_PR_MEASURE_MODE                    (UTL_DSP_PR_MEASURE_MODE,               UTL_PROPERTY_VALIDATE, maxResources));
		RegisterProperty (DCTMOffset                  = new UTL_DCTM_PR_OFFSET                          (UTL_DSP_PR_OFFSET,                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | DCTM_PROPERTY_THREAD_SAFE), maxResources));
		RegisterProperty (DCTMOffsetMode              = new UTL_DCTM_PR_OFFSET_MODE                     (UTL_DSP_PR_OFFSET_MODE,                UTL_PROPERTY_WITHOUT_CACHE, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_OVERRANGE_FLAG                  (UTL_DSP_PR_OVERRANGE_FLAG,             UTL_PROPERTY_READ_ONLY, maxResources));
		RegisterProperty (DCTMPoints                  = new UTL_DCTM_PR_POINTS                          (UTL_DSP_PR_POINTS,                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_VALIDATE|UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_PREPARE                         (UTL_DSP_PR_PREPARE,                    UTL_PROPERTY_WRITE));
		RegisterProperty (                              new UTL_DCTM_PR_SAMPLE_CLOCK                    (UTL_DSP_PR_SAMPLE_CLOCK,               UTL_PROPERTY_WRITE));
		RegisterProperty (DCTMSampleClockSource       = new UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE             (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE,        UTL_PROPERTY_READ_ONLY, maxResources));
		RegisterProperty (DCTMSamplesPerPoint         = new UTL_DCTM_PR_SAMPLES_PER_POINT               (UTL_DSP_PR_SAMPLES_PER_POINT,          UTL_PROPERTY_VALIDATE, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_SELECTED_PATTERN_NAME           (UTL_DSP_PR_SELECTED_PATTERN_NAME,      UTL_PROPERTY_READ_WRITE, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_START                           (UTL_DSP_PR_START,                      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | DCTM_PROPERTY_THREAD_SAFE)));
		RegisterProperty (DCTMSteps                   = new UTL_DCTM_PR_STEPS                           (UTL_DSP_PR_STEPS,                      UTL_PROPERTY_VALIDATE, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_STOP                            (UTL_DSP_PR_STOP,                       UTL_PROPERTY_WRITE_ONLY));
		RegisterProperty (                              new UTL_DCTM_PR_TRIGGER_CONNECT                 (UTL_DSP_PR_TRIGGER_CONNECT,            UTL_PROPERTY_WRITE));
		RegisterProperty (DCTMUTPAverages             = new UTL_DCTM_PR_UTP_AVERAGES                    (UTL_DSP_PR_UTP_AVERAGES,               UTL_PROPERTY_VALIDATE, maxResources));
		RegisterProperty (DCTMWait                    = new UTL_DCTM_PR_WAIT                            (UTL_DSP_PR_WAIT,                       UTL_PROPERTY_READ_ONLY, maxResources));
		RegisterProperty (                              new UTL_DCTM_PR_EXECUTE_DC_SRC_CAL              (UTL_DSP_PR_EXECUTE_DC_SRC_CAL,         UTL_PROPERTY_READ_ONLY));
		RegisterProperty (DCTMWaveformData            = new UTL_DCTM_PR_WAVEFORM_DATA                   (UTL_DSP_PR_WAVEFORM_DATA,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | DCTM_PROPERTY_THREAD_SAFE)));
		RegisterProperty (DCTMWaveformRead            = new UTL_DCTM_PR_WAVEFORM_READ                   (UTL_DSP_PR_WAVEFORM_READ,              UTL_PROPERTY_WRITE));
		RegisterProperty (                              new UTL_DCTM_PR_WAVEFORM_SETUP_READ             (UTL_DSP_PR_WAVEFORM_SETUP_READ,        UTL_PROPERTY_READ_ONLY));

		// classless properties
		RegisterProperty (DCTMPrDutImpedenceAC        = new UTL_DCTM_PR_DUT_IMPEDANCE_AC                (UTL_DSP_PR_DUT_IMPEDANCE_AC,           UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMPrDutImpedenceDC        = new UTL_DCTM_PR_DUT_IMPEDANCE_DC                (UTL_DSP_PR_DUT_IMPEDANCE_DC,           UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMPrDutImpedence          = new UTL_DCTM_PR_DUT_IMPEDANCE                   (UTL_DSP_PR_DUT_IMPEDANCE,              UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMTriggerStatusStartAC    = new UTL_DCTM_PR_TRIGGER_STATUS_START_AC         (UTL_DSP_PR_TRIGGER_STATUS_START_AC,    UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMTriggerStatusStartDC    = new UTL_DCTM_PR_TRIGGER_STATUS_START_DC         (UTL_DSP_PR_TRIGGER_STATUS_START_DC,    UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMTriggerStatusStart      = new UTL_DCTM_PR_TRIGGER_STATUS_START            (UTL_DSP_PR_TRIGGER_STATUS_START,       UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMTriggerSyncLineStartAC  = new UTL_DCTM_PR_TRIGGER_SYNCLINE_START_AC       (UTL_DSP_PR_TRIGGER_SYNCLINE_START_AC,  UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMTriggerSyncLineStartDC  = new UTL_DCTM_PR_TRIGGER_SYNCLINE_START_DC       (UTL_DSP_PR_TRIGGER_SYNCLINE_START_DC,  UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMTriggerSyncLineStart    = new UTL_DCTM_PR_TRIGGER_SYNCLINE_START          (UTL_DSP_PR_TRIGGER_SYNCLINE_START,     UTL_PROPERTY_CACHE_ONLY, maxResources));

		RegisterProperty (DCTMTriggerStatusStep       = new UTL_DCTM_PR_TRIGGER_STATUS_STEP       		(UTL_DSP_PR_TRIGGER_STATUS_STEP,        UTL_PROPERTY_CACHE_ONLY, maxResources));
		RegisterProperty (DCTMTriggerSyncRefStart     = new UTL_PROPERTY_STRING_PM1D                    (UTL_DSP_PR_TRIGGER_SYNCREF_START,      UTL_PROPERTY_CACHE_ONLY, maxResources, "", *dctmIndexer));
		RegisterProperty (DCTMTriggerSyncRefStep      = new UTL_PROPERTY_STRING_PM1D                    (UTL_DSP_PR_TRIGGER_SYNCREF_STEP,       UTL_PROPERTY_CACHE_ONLY, maxResources, "", *dctmIndexer));
		RegisterProperty (DCTMTriggerSyncLineStep     = new UTL_PROPERTY_INT_PM1D                       (UTL_DSP_PR_TRIGGER_SYNCLINE_STEP,      UTL_PROPERTY_CACHE_ONLY, maxResources, -1, *dctmIndexer));

		RegisterProperty (                              new UTL_PROPERTY_UNSIGNED_PM1D                  (UTL_DSP_PR_DECIMATION_RATIO,           UTL_PROPERTY_NO_SUPPORT, maxResources, 1, *dctmIndexer));
		RegisterProperty (                              new UTL_PROPERTY_UNSIGNED_PM1D                  (UTL_DSP_PR_INTERPOLATION_RATIO,        UTL_PROPERTY_NO_SUPPORT, maxResources, 1, *dctmIndexer));
		RegisterProperty (                              new UTL_PROPERTY_BOOL_PM1D                      (UTL_DSP_PR_INTERPOLATION_MODE,         UTL_PROPERTY_NO_SUPPORT, maxResources, false, *dctmIndexer));
		RegisterProperty (                              new UTL_PROPERTY_BOOL_PM1D                      (UTL_DSP_PR_LOW_PRECISION_MODE,         UTL_PROPERTY_NO_SUPPORT, maxResources, false, *dctmIndexer));
		RegisterProperty (                              new UTL_PROPERTY_BOOL_PM1D                      (UTL_DSP_PR_LOW_SAMPLING_MODE,          UTL_PROPERTY_NO_SUPPORT, maxResources, false, *dctmIndexer));
		RegisterProperty (                              new UTL_PROPERTY_ENUM_PM1D<DSP_RESOLUTION>      (UTL_DSP_PR_RESOLUTION,                 UTL_PROPERTY_NO_SUPPORT, maxResources, DSP_RESOLUTION_HR, *dctmIndexer));
		RegisterProperty (                              new UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_EVENT>   (UTL_DSP_PR_TRIGGER_EVENT_START,        UTL_PROPERTY_NO_SUPPORT, maxResources, DSP_TRIGGER_RISING, *dctmIndexer));
		RegisterProperty (                              new UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_EVENT>   (UTL_DSP_PR_TRIGGER_EVENT_STEP,         UTL_PROPERTY_NO_SUPPORT, maxResources, DSP_TRIGGER_RISING, *dctmIndexer));
		RegisterProperty (                              new UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE>  (UTL_DSP_PR_TRIGGER_SOURCE_START,       UTL_PROPERTY_NO_SUPPORT, maxResources, DSP_TRIGGER_SYNCBUS, *dctmIndexer));
		RegisterProperty (                              new UTL_PROPERTY_STRUCT                         (UTL_DSP_PR_WAVEFORM,                   UTL_PROPERTY_NO_SUPPORT));
		RegisterProperty (                              new UTL_PROPERTY_STRUCT_PINML                   (UTL_DSP_PR_WAVEFORM_LOAD,              UTL_PROPERTY_NO_SUPPORT));

		// get instance of property manager
		DCTMPM = GetPropertyManager();

		// get instance of waveform manager
		DCTMWM = UTL_WAVEFORM_MANAGER::GetDSPInstance();

		// create DVM object
		if (!m_dvm)
			m_dvm = new DVM_CHCD_DRIVER();

		// init DVM driver
		if (m_dvm)
			m_dvm->BoardInit();

		// get idriver pointer
		DCTMIDRV = (Dctm*) GetIDriverPointer (TH_SLOT_DCTM);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCTM_DRIVER::ProcessEvent()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DCTM_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "DCTM_DRIVER::ProcessEvent:  ENTERING, driver_event=%i\n", driver_event);
        fflush(fp);
    }

	switch (driver_event)
	{
		case UTL_DRIVER_EVENT_POWER_CYCLED: 					DCTMIDRV->AllBoardInit();
		case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       InitializeEntirePropertyCache (); break;
		case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:      				    										break;
		case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        break;
		case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       break;
		case UTL_DRIVER_EVENT_PROGRAM_START:                                            break;
		case UTL_DRIVER_EVENT_END_OF_TEST:            				    											break;
		case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     break;
		case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   break;
		case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     break;
		default:                                                                        break;
	}

    if( pwrUpDebug )
    {
        fprintf(fp, "DCTM_DRIVER::ProcessEvent:  EXITING\n");
        fclose(fp);
        fflush(fp);
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCTM_DRIVER::InitializeEntirePropertyCache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DCTM_DRIVER::InitializeEntirePropertyCache (const int instance)
{
	for (short id = 0 ; id < GetPropertiesNum() ; id++)
	{
		if (GetProperty (id))
		{
			if (instance == -1)
			{
				GetProperty(id)->InitializeCache();
			}
			else
			{
				GetProperty(id)->InitializeCache( (instance & 0xfffffffe) );
				GetProperty(id)->InitializeCache( (instance & 0xfffffffe) + 1 );
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCTM_DRIVER::SetBoardIDs()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DCTM_DRIVER::SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool& ok_to_unload)
{
  ok_to_unload = true;
  for (short i = 0 ; i < crate_board_info.size() ; i++)
	{
		if ((crate_board_info[i].pfx == 974) && (crate_board_info[i].id == 1123))
		{
			DCTMBoardList.clear();
			ok_to_unload = false;

			// add board structure to return list
			DCTMBoardList.push_back(crate_board_info[i]);
			UTL_DRIVER::SetBoardIDs(crate_board_info, ok_to_unload, BoardIDs, LTXC::UTL_HWTYPE_DCTM);
		}
		else if (crate_board_info[i].id == 1571)
		{
			DCTMBoardList.clear();
			ok_to_unload = false;

			// add board structure to return list
			DCTMBoardList.push_back(crate_board_info[i]);
			UTL_DRIVER::SetBoardIDs(crate_board_info, ok_to_unload, BoardIDs, LTXC::UTL_HWTYPE_DCTMAC_MTX);
			UTL_DRIVER::SetBoardIDs(crate_board_info, ok_to_unload, BoardIDs, LTXC::UTL_HWTYPE_DCTMDC_MTX);
		}
    }  
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// get_dctm_driver_instance()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_dctm_driver_instance()
{
  if (!DCTMDRV)
    DCTMDRV = new DCTM_DRIVER();
  return DCTMDRV;
}

bool DCTM_DRIVER::HasSmartMatrixCap()  { return static_cast<DCTM_DRIVER*>(get_dctm_driver_instance())->modeFlags & HasMatrix; }
