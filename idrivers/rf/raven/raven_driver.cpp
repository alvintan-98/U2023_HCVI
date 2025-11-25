//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// this is needed before including raven.h (only here)
#define	RAVENDEBUG

// /vobs/idrivers
#include "raven.h"
#include "include/target_name.h"
#include "include/dev/UTLRFConnectionMap.h"
#include "rf/raven/raven_debug.h"
#include "rf/raven/raven_external_mux.h"
#include "rf/raven/raven_externMapper.h"
#include "support_lib/rf_config/RFConfigManager.h"

// idrivers/config
#include "xseries_raven/RAVENGlobals.h"

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RAVEN;
using namespace LTXC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBALS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RAVEN
{
  // driver object pointer
  RAVEN_DRIVER* RAVENDRV = NULL;
  
  // RAVEN hardware object pointer
  RAVEN_HARDWARE* RAVENHW = NULL;
  
  // generic RF driver property manager object pointer
  UTL_PROPERTY_MANAGER* RAVENPM = NULL;
  
  // setup manager object pointer
  UTL_RF_SETUP_MANAGER* RAVENSM = NULL;
  
  // waveform manager object pointer
  UTL_WAVEFORM_MANAGER* RAVENWM = NULL;
  
  // resource manager object pointer
  UTL_RESOURCE_MANAGER* RAVENRM = NULL;
  
  // generic DSP driver property manager object pointer
  UTL_PROPERTY_MANAGER* RAVENDSPPM = NULL;
  
  // generic SYSTEM driver property manager object pointer
  UTL_PROPERTY_MANAGER* RAVENSYSPM = NULL;
  
  // delay manager object pointer
  UTL_DELAY_MANAGER* RAVENDM = NULL;
  
    // system wrapper
  X_SYSTEM_WRAPPER* systemWrapper = NULL;
  
  // common properties object
  RFS::PROPERTIES* PRS = NULL;
  
  // DUTSparameters M2D array for noise
  FloatM2D NoiseDUTSpar;
  
  // property pointers for cache
  UTL_RAVEN_PR_AVERAGE_MODE*               RAVENAverageMode             = NULL;
  UTL_RAVEN_PR_AVERAGES*                   RAVENAverages                = NULL;
  UTL_PROPERTY_UNSIGNED_PM1D*                 RAVENBin                     = NULL;
  UTL_RAVEN_PR_CARRIER*                    RAVENCarrier                 = NULL;
  UTL_RAVEN_PR_CONNECTION*                 RAVENConnection              = NULL;
  UTL_RAVEN_PR_CONVERTER_RATE*             RAVENConverterRate           = NULL;
  UTL_RAVEN_PR_DECIMATION_RATIO*           RAVENDecimationRatio         = NULL;
  UTL_PROPERTY_UNSIGNED_PM1D*              RAVENDecimationRatioRead     = NULL;
  UTL_RAVEN_PR_DIG_FILTER_FREQUENCY*       RAVENDigFilterFrequency      = NULL;
  UTL_RAVEN_PR_DIG_IF_FREQUENCY*           RAVENDigIFFrequency          = NULL;
  UTL_RAVEN_PR_DIG_LO_FREQUENCY*           RAVENDigLOFrequency          = NULL;
  UTL_RAVEN_PR_DIG_MEASURE_SETUP*          RAVENDigMeasureSetup         = NULL;
  UTL_PROPERTY_BOOL_PM1D*                     RAVENDownConversion          = NULL;
  UTL_PROPERTY_BOOL_PM1D*                  RAVENDownConversionRead      = NULL;
  UTL_RAVEN_PR_DUT_GAIN*                   RAVENDUTGain                 = NULL;
  UTL_RAVEN_PR_FILTER_FREQUENCY*           RAVENFilterFrequency         = NULL;
  UTL_RAVEN_PR_FILTER_TYPE*                RAVENFilterType              = NULL;
  UTL_PROPERTY_BOOL_PM1D*                  RAVENFIRFilter               = NULL;
  UTL_PROPERTY_BOOL_PM1D*                  RAVENFIRFilterCopy           = NULL;
  UTL_RAVEN_PR_FREQUENCY_DOMAIN_READ*      RAVENFrequencyDomainRead     = NULL;
  UTL_RAVEN_PR_FREQUENCY_TONE_1*           RAVENFrequencyTone1          = NULL;
  UTL_RAVEN_PR_FREQUENCY_TYPE*             RAVENFrequencyType           = NULL;
  UTL_RAVEN_PR_GENERATOR_ID_TONE_1*        RAVENGenIDTone1              = NULL;
  UTL_RAVEN_PR_GENERATOR_LEVEL_TONE_1*     RAVENGenLevelTone1           = NULL;
  UTL_PROPERTY_FLOAT_PM1D*                 RAVENIFDSAGain               = NULL;
  UTL_RAVEN_PR_IF_DET_TO_DIG_SLOPE*        RAVENIFDetSlope              = NULL;
  UTL_RAVEN_PR_IF_DET_TO_DIG_OFFSET*       RAVENIFDetOffset             = NULL;
  UTL_RAVEN_PR_IF_FREQUENCY*               RAVENIFFrequency             = NULL;
  UTL_RAVEN_PR_IF_GAIN*                    RAVENIFGain                  = NULL;
  UTL_RAVEN_PR_IF_OUTPUT*                  RAVENIFOutput                = NULL;
  UTL_RAVEN_PR_IF_OUTPUT_PATH*             RAVENIFOutputPath            = NULL;
  UTL_RAVEN_PR_IF_RESPONSE*                RAVENIFResponse              = NULL;
  UTL_RAVEN_PR_INITIALIZE*                 RAVENInitialize              = NULL;
  UTL_RAVEN_PR_INVALID_MEASURE_VALUE*      RAVENInvalidMeasureValue     = NULL;
  UTL_RAVEN_PR_LEVEL_TONE_1*               RAVENLevelTone1              = NULL;
  UTL_RAVEN_PR_LO_FREQUENCY*               RAVENLOFrequency             = NULL;
  UTL_RAVEN_PR_LO_OFFSET*                  RAVENLOOffset                = NULL;
  UTL_RAVEN_PR_LOOPS*                      RAVENLoops                   = NULL;
  UTL_PROPERTY_BOOL_PM1D*                     RAVENLowSampling             = NULL;
  UTL_RAVEN_PR_MEASURE_FREQUENCY*          RAVENMeasureFrequency        = NULL;
  UTL_RAVEN_PR_MEASURE_LEVEL*              RAVENMeasureLevel            = NULL;
  UTL_RAVEN_PR_MEASURE_LEVEL_OFFSET*       RAVENMeasureLevelOffset      = NULL;
  UTL_RAVEN_PR_MEASURE_LO_FREQUENCY*       RAVENMeasureLOFrequency      = NULL;
  UTL_RAVEN_PR_MEASURE_SETUP*              RAVENMeasureSetup            = NULL;
  UTL_RAVEN_PR_MEASURE_MODE*               RAVENMeasureMode             = NULL;
  UTL_RAVEN_PR_MEASURE_PERFORMANCE*        RAVENMeasurePerformance      = NULL;
  UTL_RAVEN_PR_MEASURE_START*              RAVENMeasureStart            = NULL;
  UTL_RAVEN_PR_MODULATION*                 RAVENModulation              = NULL;
  UTL_RAVEN_PR_NOISE_MEASURE_SETUP*        RAVENNoiseMeasureSetup       = NULL;
  UTL_RAVEN_PR_NOISE_POWER_COLD*           RAVENNoisePowerCold          = NULL;
  UTL_RAVEN_PR_NOISE_POWER_HOT*            RAVENNoisePowerHot           = NULL;
  UTL_RAVEN_PR_NOISE_SOURCE*               RAVENNoiseSource             = NULL;
  UTL_RAVEN_PR_NOISE_SOURCE_CONNECTION*    RAVENNoiseSourceConnection   = NULL;
  UTL_RAVEN_PR_NOISE_SOURCE_FREQUENCY*     RAVENNoiseSourceFrequency    = NULL;
  UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR>* RAVENNominalCalFactor        = NULL;
  UTL_RAVEN_PR_OCCUPIED_BANDWIDTH*         RAVENOccupiedBandwidth       = NULL;
  UTL_RAVEN_PR_PATH_MODE*                  RAVENPathMode                = NULL;
  UTL_RAVEN_PR_POWER*                      RAVENPower                   = NULL;
  UTL_RAVEN_PR_PRECISION*                  RAVENPrecision               = NULL;
  UTL_RAVEN_PR_QUIET_MODE*                 RAVENQuietMode               = NULL;
  UTL_RAVEN_PR_READ_CALFACTORS*            RAVENReadCalFactors          = NULL;
  UTL_RAVEN_PR_RECEIVE_PATH*               RAVENReceivePath             = NULL;
  UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*     RAVENReceivePathFilter       = NULL;
  UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*     RAVENReceivePathNoFilter     = NULL;
  UTL_RAVEN_PR_RESOLUTION_BANDWIDTH*       RAVENResolutionBandwidth     = NULL;
  UTL_RAVEN_PR_RF_GAIN*                    RAVENRFGain                  = NULL;
  UTL_RAVEN_PR_RF_CALFACTOR *              RAVENRFCalfactor             = NULL;
  UTL_RAVEN_PR_SAMPLE_RATE*                RAVENSampleRate              = NULL;
  UTL_RAVEN_PR_SAMPLES*                    RAVENSamples                 = NULL;
  UTL_RAVEN_PR_SEQUENCE_MODE*              RAVENSequenceMode            = NULL;
  UTL_RAVEN_PR_SET_USERCAL*                RAVENSetUserCal              = NULL;
  UTL_RAVEN_PR_READ_SETUP*                 RAVENReadSetup               = NULL;
  UTL_RAVEN_PR_SLICE_SAMPLES*              RAVENSliceSamples            = NULL;
  UTL_RAVEN_PR_SOURCE_LEVEL_OFFSET*        RAVENSourceLevelOffset       = NULL;
  UTL_RAVEN_PR_SOURCE_NOISE_SETUP*         RAVENSourceNoiseSetup        = NULL;
  UTL_RAVEN_PR_SOURCE_PATH*                RAVENSourcePath              = NULL;
  UTL_RAVEN_PR_SOURCE_PERFORMANCE*         RAVENSourcePerformance       = NULL;
  UTL_RAVEN_PR_SOURCE_SETUP*               RAVENSourceSetup             = NULL;
  UTL_RAVEN_PR_SYNC_MODE*                  RAVENSyncMode                = NULL;
  UTL_RAVEN_PR_TERMINATION*                RAVENTermination             = NULL;
  UTL_RAVEN_PR_TIME_DOMAIN_READ*           RAVENTimeDomainRead          = NULL;
  UTL_RAVEN_PR_TO_DSP_GAIN_OFFSET*         RAVENToDSPGainOffset         = NULL;
  UTL_PROPERTY_UNSIGNED_PM1D*              RAVENUndersamplingFactor     = NULL;
  UTL_RAVEN_PR_USER_MEASURE_SETUP*         RAVENUserMeasureSetup        = NULL;
  UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP* RAVENVector1PortMeasureSetup = NULL;
  UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP* RAVENVector2PortMeasureSetup = NULL;
  UTL_RAVEN_PR_VECTOR_WAIT*                RAVENVectorWait              = NULL;
  UTL_RAVEN_PR_VECTOR_RATIO_AVERAGES*      RAVENVectorRatioAverages     = NULL;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf connection map to HSBs
extern UTL_RF_CONNECTION_MAP* UTL::rfConnMap;

// evtc or utlrt?
extern int ev_i_am_utlrt;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER CLASS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER::RAVEN_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_DRIVER::RAVEN_DRIVER() : UTL_DRIVER(RAVEN_NAME, RAVEN_GENERIC_NAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL), HB_Frequency(250000000), HB_Channels(2), _rfs_id(-1), _brick_list{false, false, false, false}
{
	// setup for debug if applicable
	RAVENDebug = RF_DEBUG_OFF;
	if (getenv("RAVEN_DEBUG_FILE"))
		RAVENDebug = RF_DEBUG_FILE;
	if (getenv("RAVEN_DEBUG_TRACE"))
		RAVENDebug = (RF_DEBUG)(RAVENDebug | RF_DEBUG_TRACE);
	if (getenv("RAVEN_DEBUG_HARDWARE"))
		RAVENDebug = (RF_DEBUG)(RAVENDebug | RF_DEBUG_HARDWARE);
	if (getenv("RAVEN_DEBUG_MODULE"))
		RAVENDebug = (RF_DEBUG)(RAVENDebug | RF_DEBUG_MODULE);
	if (getenv("RAVEN_DEBUG_INFO"))
		RAVENDebug = (RF_DEBUG)(RAVENDebug | RF_DEBUG_INFO);
	if (getenv("RAVEN_DEBUG_REGISTER"))
		RAVENDebug = (RF_DEBUG)(RAVENDebug | RF_DEBUG_REGISTERS);
	if (getenv("RAVEN_DEBUG_GENERATOR"))
		RAVENDebug = (RF_DEBUG)(RAVENDebug | RF_DEBUG_GENERATORS);
	if (getenv("RAVEN_DEBUG_DUMP"))
		RAVENDebug = (RF_DEBUG)(RAVENDebug | RF_DEBUG_DUMP);
	RAVENDebugActive = (RAVENDebug != RF_DEBUG_OFF);
	if (RAVENDebugActive)
		RAVEN_DEBUG("RAVEN_DRIVER::RAVEN_DRIVER()");

	// register all supported hardware types
	HWTypeRAVEN = RegisterHardwareType(UTL_HWTYPE_RAVEN);

	// property manager object pointer
	RAVENPM = GetPropertyManager();

	// setup manager object pointer
	RAVENSM = UTL_RF_SETUP_MANAGER::GetRFSetupManager();

	// waveform manager object pointer
	RAVENWM = UTL_WAVEFORM_MANAGER::GetDSPInstance();

	// resource manager object pointer
	RAVENRM = UTL_RESOURCE_MANAGER::instance();

	// generic DSP driver property manager object pointer
	RAVENDSPPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp");

	// generic SYSTEM driver property manager object pointer
	RAVENSYSPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("system");

	// delay manager object pointer
	RAVEN::RAVENDM = UTL_DELAY_MANAGER::GetDelayManager();
  
  // common properties object
  RAVEN::PRS = RFS::PROPERTIES::Instance();
  
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER::~RAVEN_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_DRIVER::~RAVEN_DRIVER()
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("RAVEN_DRIVER::~RAVEN_DRIVER()");

	// delete hardware object
	// delete system wrapper (only on restart tester)
	if (!ev_i_am_utlrt)
	{
		delete systemWrapper;
		systemWrapper = NULL;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("RAVEN_DRIVER::Initialize(mode=%d)", driver_mode);

	// determine tester type, must be done only after board inventory in UTLDriverManager::bootTP()
	std::string const& tester_type(Core::TesterBusIf().getSystemConfiguratorName());

	// in runtime mode
	int max_resources(0);
	if (UTL_DRIVER_MODE_RUNTIME == driver_mode)
	{
		// define max resources per bucket
		max_resources = MAX_CHANNELS_PER_RAVEN_BRICK * 2;

        if (RAVENHW)
        {
            if (RAVENHW->GetBrick(RF_BRICK_1))
                _brick_list[0] = true;
            if (RAVENHW->GetBrick(RF_BRICK_2))
                _brick_list[1] = true;
            if (RAVENHW->GetBrick(RF_BRICK_3)) //possible test brick slot
                _brick_list[2] = true;
            if (RAVENHW->GetBrick(RF_BRICK_4)) //possible test brick slot
                _brick_list[3] = true;  
            
        }
        else
        {
            _brick_list[1] = true;
        }
		// create resource descriptor
		RFS::DESCRIPTOR *rsrc(new RFS::DESCRIPTOR(UTL_HWTYPE_RAVEN, MAX_CHANNELS_PER_RAVEN_BRICK, 1, 1, EVc_AnalogPin, _brick_list));

    // check resource descriptor
    if (rsrc)
    {
		  // add hardware types
		  UTL_RESOURCE_BOARD_INFO	board_info;
		  board_info.HardwareType = HWTypeRAVEN;
		  board_info.BoardName    = "RAVEN";
		  board_info.PartNumber   = "979-1773";
		  board_info.Revision     = "";
		  board_info.MinVariation = 0;
		  board_info.MaxVariation = 255;
		  rsrc->AddHardwareType(HWTypeRAVEN, board_info);

		  // register resource descriptor
	  	RegisterResource(rsrc);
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
 // RegisterGDTInstrument(new RAVEN_GDT_Instrument(HWTypeRAVEN));

  // "raven_externMapper.h"
  RegisterProperty (new RAVEN::ExternDspMapper_PR_DoWrite());
  RegisterProperty (new RAVEN::ExternDspMapper_PR_DoRead());
  RegisterProperty (new RAVEN::ExternDspMapper_PR_ResultM2D());
  RegisterProperty (new RAVEN::ExternDspMapper_PR_ResultM1D(max_resources));

  // initialize hardware
  if (RAVENHW)
  {
    RAVENQuietMode->Write(false);
    RAVENHW->Initialize(true);
  	 if (RAVENDebugActive)
	   	RAVEN_DEBUG(RF_DEBUG_INFO, "DRIVER INITIALIZED\n");
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER::InitializeEntirePropertyCache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_DRIVER::InitializeEntirePropertyCache()
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("RAVEN_DRIVER::InitializeEntirePropertyCache()");

	// clear cache of each property
  for (short id = 0 ; id < GetPropertiesNum() ; id++)
		if (GetProperty(id))
			GetProperty(id)->InitializeCache();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER::ProcessEvent()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("RAVEN_DRIVER::ProcessEvent(event=%d)", driver_event);

    RAVENHW = RAVEN_HARDWARE::get();
	// process events
	switch(driver_event)
	{
		case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            RAVENHW->FindDIGResources();            
			break;

		case UTL_DRIVER_EVENT_END_OF_TEST:
			// make sure to turn on the SBC clock
			if (RAVENQuietMode)
				RAVENQuietMode->Write(false);
			break;

		case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            RAVENHW->EnableSBCClock();
			break;

        case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_ON:
		   for (RF_GENERATOR gen = RF_GENERATOR_1; gen <= RF_GENERATOR_2; ++gen)
		   {
			   if (RAVENHW->GetGenerator(gen)) //
				   if(RAVENHW->GetGenerator(gen)->CanModulate())
					   RAVENHW->GetGenerator(gen)->SetModulation(true);
		   }
		   break; 

	   case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_OFF:
		   for (RF_GENERATOR gen = RF_GENERATOR_1; gen <= RF_GENERATOR_2; ++gen)
		   {
			   if (RAVENHW->GetGenerator(gen)) //
				   if(RAVENHW->GetGenerator(gen)->CanModulate())
					   RAVENHW->GetGenerator(gen)->SetModulation(false);
		   }
			break;

		default:
			break;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER::SetBoardIDs()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST& crate_board_info, bool& okay_to_unload)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("RAVEN_DRIVER::SetBoardIDs()");

	// determine tester type
	bool phx_tester = Core::TesterBusIf().getSystemConfiguratorName() == "PHX";

	// find adapter and brick
	okay_to_unload = true;
	bool no_adapter = true;
	bool no_brick = true;
	UTL_DRIVER::SetBoardIDs(crate_board_info, no_adapter, BoardIDs, phx_tester ? "PHX_RF32_ADAPTER" : "CX_SBC");
	UTL_DRIVER::SetBoardIDs(crate_board_info, no_brick, BoardIDs, "RAVEN");
	okay_to_unload = no_adapter || no_brick;

	// if hardware found
	if (!okay_to_unload || (!ev_i_am_utlrt && !LtxSoftwareUnitTest)) {

		// create hardware object
        RAVENHW = RAVEN_HARDWARE::get();

		if (!rfConnMap) { //	create connection map to HSBs
			rfConnMap = &UTL_RF_CONNECTION_MAP::get();
			rfConnMap->ReadRFConnectionMap();
		}

        RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
        if (!rfConfig.isConfigValid()) return;

        Cosmos::BitMask detectedSlots;
        Core::Resource ravenRsrcs("RAVEN"); 
        for(Core::SlotRsrcIter slotItr(ravenRsrcs); !slotItr.atEnd(); ++slotItr) {
            detectedSlots += slotItr.getSlotId();
            const Core::InstrumentInfo &brickInfo(slotItr.getInstrInfo());
            RAVENHW->AddHardware(RFSystem::BrickRsrcType, brickInfo, 0);

            const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem()); 
            const RFSystem::RfConnectionList &loGens(rfConfig.getBrickLoList(slotRItem));
            for(int i(0); i < loGens.size(); ++i) {
                const Core::InstrumentInfo &loInfo(loGens[i]->getSrc().getInstrInfo());
                if (!detectedSlots[loInfo.getSlotId()]) {
                    detectedSlots += loInfo.getSlotId();
                    RAVENHW->AddHardware(RFSystem::LoRsrcType, loInfo, loGens[i]);
                }
            }
            const RFSystem::RfConnectionList &rfGens(rfConfig.getBrickGenList(slotRItem));
            for(int i(0); i < rfGens.size(); ++i) {
                const Core::InstrumentInfo &genInfo(rfGens[i]->getSrc().getInstrInfo());
                if (!detectedSlots[genInfo.getSlotId()]) {
                    detectedSlots += genInfo.getSlotId();
                    RAVENHW->AddHardware(RFSystem::GenRsrcType, genInfo, rfGens[i]);
                }
                const RFSystem::RfConnectionList &awgs(rfConfig.getGenAwgList(rfGens[i]->getSrc()));
                for(int i(0); i < awgs.size(); ++i) {
                    const Core::InstrumentInfo &awgInfo(awgs[i]->getSrc().getInstrInfo());
                    if (!detectedSlots[awgInfo.getSlotId()]) {
                        detectedSlots += awgInfo.getSlotId();
                        RAVENHW->AddHardware(RFSystem::AwgRsrcType, awgInfo, awgs[i]);
                    }
                }
            }
            const RFSystem::RfConnectionList &digs(rfConfig.getBrickDigList(slotRItem));
            for(int i(0); i < digs.size(); ++i) {
                const Core::InstrumentInfo &digInfo(digs[i]->getDest().getInstrInfo());
                if (!detectedSlots[digInfo.getSlotId()]) {
                    detectedSlots += digInfo.getSlotId();
                    RAVENHW->AddHardware(RFSystem::DigRsrcType, digInfo, digs[i]);
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER::RegisterAppsProperties()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_DRIVER::RegisterAppsProperties(int maxChannels)
{
	// define descriptions
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE      = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ_ONLY  = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP      = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP_ONLY = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE      = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ);

  // register cache only properties
 	RegisterProperty (RAVENAverageMode           = new UTL_RAVEN_PR_AVERAGE_MODE            (UTL_RF_PR_AVERAGE_MODE,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENAverages              = new UTL_RAVEN_PR_AVERAGES                (UTL_RF_PR_AVERAGES,                DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RAVENBin                   = new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_RF_PR_BIN,                     DESCRIPTION_CACHE_ONLY, maxChannels, 1));
 	RegisterProperty (RAVENCarrier               = new UTL_RAVEN_PR_CARRIER                 (UTL_RF_PR_CARRIER,                 DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENConnection            = new UTL_RAVEN_PR_CONNECTION              (UTL_RF_PR_CONNECTION,              DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENConverterRate         = new UTL_RAVEN_PR_CONVERTER_RATE          (UTL_RF_PR_CONVERTER_RATE,          DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENDecimationRatio       = new UTL_RAVEN_PR_DECIMATION_RATIO        (UTL_RF_PR_DECIMATION_RATIO,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENDecimationRatioRead   = new UTL_PROPERTY_UNSIGNED_PM1D           (UTL_RF_PR_DECIMATION_RATIO_READ,   DESCRIPTION_CACHE_ONLY, maxChannels, 1));
 	RegisterProperty (RAVENDigFilterFrequency    = new UTL_RAVEN_PR_DIG_FILTER_FREQUENCY    (UTL_RF_PR_DIG_FILTER_FREQUENCY,    DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENDigIFFrequency        = new UTL_RAVEN_PR_DIG_IF_FREQUENCY        (UTL_RF_PR_DIG_IF_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENDigLOFrequency        = new UTL_RAVEN_PR_DIG_LO_FREQUENCY        (UTL_RF_PR_DIG_LO_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RAVENDownConversion        = new UTL_PROPERTY_BOOL_PM1D                     (UTL_RF_PR_DOWN_CONVERSION,         DESCRIPTION_CACHE_ONLY, maxChannels, false));
 	RegisterProperty (RAVENDownConversionRead    = new UTL_PROPERTY_BOOL_PM1D               (UTL_RF_PR_DOWN_CONVERSION_READ,    DESCRIPTION_CACHE_ONLY, maxChannels, false));
 	RegisterProperty (RAVENDUTGain               = new UTL_RAVEN_PR_DUT_GAIN                (UTL_RF_PR_DUT_GAIN,                DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENFilterFrequency       = new UTL_RAVEN_PR_FILTER_FREQUENCY        (UTL_RF_PR_FILTER_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
	RegisterProperty (RAVENFilterType            = new UTL_RAVEN_PR_FILTER_TYPE             (UTL_RF_PR_FILTER_TYPE,             DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENFIRFilter             = new UTL_PROPERTY_BOOL_PM1D               (UTL_RF_PR_FIR_FILTER,              DESCRIPTION_CACHE_ONLY, maxChannels, false));
 	RegisterProperty (RAVENFIRFilterCopy         = new UTL_PROPERTY_BOOL_PM1D               (UTL_RF_PR_FIR_FILTER_COPY,         DESCRIPTION_CACHE_ONLY, maxChannels, false));
 	RegisterProperty (RAVENFrequencyTone1        = new UTL_RAVEN_PR_FREQUENCY_TONE_1        (UTL_RF_PR_FREQUENCY_TONE_1,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENFrequencyType         = new UTL_RAVEN_PR_FREQUENCY_TYPE          (UTL_RF_PR_FREQUENCY_TYPE,          DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENGenIDTone1            = new UTL_RAVEN_PR_GENERATOR_ID_TONE_1     (UTL_RF_PR_GENERATOR_ID_TONE_1,     DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENGenLevelTone1         = new UTL_RAVEN_PR_GENERATOR_LEVEL_TONE_1  (UTL_RF_PR_GENERATOR_LEVEL_TONE_1,  DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENIFDSAGain             = new UTL_PROPERTY_FLOAT_PM1D              (UTL_RF_PR_IF_DSA_GAIN,             DESCRIPTION_CACHE_ONLY, maxChannels, 0.0));
 	RegisterProperty (RAVENIFFrequency           = new UTL_RAVEN_PR_IF_FREQUENCY            (UTL_RF_PR_IF_FREQUENCY,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENIFGain                = new UTL_RAVEN_PR_IF_GAIN                 (UTL_RF_PR_IF_GAIN,                 DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENIFDetSlope            = new UTL_RAVEN_PR_IF_DET_TO_DIG_SLOPE     (UTL_RF_PR_IF_DET_TO_DIG_SLOPE,     DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENIFDetOffset           = new UTL_RAVEN_PR_IF_DET_TO_DIG_OFFSET    (UTL_RF_PR_IF_DET_TO_DIG_OFFSET,    DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENIFOutput              = new UTL_RAVEN_PR_IF_OUTPUT               (UTL_RF_PR_IF_OUTPUT,               DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENIFOutputPath          = new UTL_RAVEN_PR_IF_OUTPUT_PATH          (UTL_RF_PR_IF_OUTPUT_PATH,          DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENIFResponse            = new UTL_RAVEN_PR_IF_RESPONSE             (UTL_RF_PR_IF_RESPONSE,             DESCRIPTION_CACHE));
 	RegisterProperty (RAVENInvalidMeasureValue   = new UTL_RAVEN_PR_INVALID_MEASURE_VALUE   (UTL_RF_PR_INVALID_MEASURE_VALUE,   DESCRIPTION_CACHE_ONLY, maxChannels));
 	RegisterProperty (RAVENLevelTone1            = new UTL_RAVEN_PR_LEVEL_TONE_1            (UTL_RF_PR_LEVEL_TONE_1,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENLOOffset              = new UTL_RAVEN_PR_LO_OFFSET               (UTL_RF_PR_LO_OFFSET,               DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENLoops                 = new UTL_RAVEN_PR_LOOPS                   (UTL_RF_PR_LOOPS,                   DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RAVENLowSampling           = new UTL_PROPERTY_BOOL_PM1D                     (UTL_RF_PR_LOW_SAMPLING,            DESCRIPTION_CACHE_ONLY, maxChannels, false));
 	RegisterProperty (RAVENMeasureFrequency      = new UTL_RAVEN_PR_MEASURE_FREQUENCY       (UTL_RF_PR_MEASURE_FREQUENCY,       DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENMeasureLevel          = new UTL_RAVEN_PR_MEASURE_LEVEL           (UTL_RF_PR_MEASURE_LEVEL,           DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENMeasureLevelOffset    = new UTL_RAVEN_PR_MEASURE_LEVEL_OFFSET    (UTL_RF_PR_MEASURE_LEVEL_OFFSET,    DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENMeasureMode           = new UTL_RAVEN_PR_MEASURE_MODE            (UTL_RF_PR_MEASURE_MODE,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENMeasurePerformance    = new UTL_RAVEN_PR_MEASURE_PERFORMANCE     (UTL_RF_PR_MEASURE_PERFORMANCE,     DESCRIPTION_CACHE_ONLY));
 	RegisterProperty (RAVENNoisePowerCold        = new UTL_RAVEN_PR_NOISE_POWER_COLD        (UTL_RF_PR_NOISE_POWER_COLD,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENNoisePowerHot         = new UTL_RAVEN_PR_NOISE_POWER_HOT         (UTL_RF_PR_NOISE_POWER_HOT,         DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENNoiseSourceConnection = new UTL_RAVEN_PR_NOISE_SOURCE_CONNECTION (UTL_RF_PR_NOISE_SOURCE_CONNECTION, DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENNoiseSourceFrequency  = new UTL_RAVEN_PR_NOISE_SOURCE_FREQUENCY  (UTL_RF_PR_NOISE_SOURCE_FREQUENCY,  DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RAVENNominalCalFactor      = new UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR> (UTL_RF_PR_NOMINAL_CAL_FACTOR,      DESCRIPTION_CACHE_ONLY, RF_NOMINAL_CAL_FACTOR_NONE));
 	RegisterProperty (RAVENOccupiedBandwidth     = new UTL_RAVEN_PR_OCCUPIED_BANDWIDTH      (UTL_RF_PR_OCCUPIED_BANDWIDTH,      DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENPathMode              = new UTL_RAVEN_PR_PATH_MODE               (UTL_RF_PR_PATH_MODE,               DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENPower                 = new UTL_RAVEN_PR_POWER                   (UTL_RF_PR_POWER,                   DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENPrecision             = new UTL_RAVEN_PR_PRECISION               (UTL_RF_PR_PRECISION,               DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENReceivePath           = new UTL_RAVEN_PR_RECEIVE_PATH            (UTL_RF_PR_RECEIVE_PATH,            DESCRIPTION_CACHE, maxChannels));
	RegisterProperty (RAVENReceivePathFilter     = new UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>  (UTL_RF_PR_RECEIVE_PATH_FILTER,     DESCRIPTION_CACHE_ONLY, maxChannels, RF_RCV_PATH_1));
	RegisterProperty (RAVENReceivePathNoFilter   = new UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>  (UTL_RF_PR_RECEIVE_PATH_NO_FILTER,  DESCRIPTION_CACHE_ONLY, maxChannels, RF_RCV_PATH_1));
 	RegisterProperty (RAVENResolutionBandwidth   = new UTL_RAVEN_PR_RESOLUTION_BANDWIDTH    (UTL_RF_PR_RESOLUTION_BANDWIDTH,    DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENRFGain                = new UTL_RAVEN_PR_RF_GAIN                 (UTL_RF_PR_RF_GAIN,                 DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENRFCalfactor           = new UTL_RAVEN_PR_RF_CALFACTOR            (UTL_RF_PR_RF_CALFACTOR,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENSampleRate            = new UTL_RAVEN_PR_SAMPLE_RATE             (UTL_RF_PR_SAMPLE_RATE,             DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENSamples               = new UTL_RAVEN_PR_SAMPLES                 (UTL_RF_PR_SAMPLES,                 DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENSequenceMode          = new UTL_RAVEN_PR_SEQUENCE_MODE           (UTL_RF_PR_SEQUENCE_MODE,           DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENSliceSamples          = new UTL_RAVEN_PR_SLICE_SAMPLES           (UTL_RF_PR_SLICE_SAMPLES,           DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENSourceLevelOffset     = new UTL_RAVEN_PR_SOURCE_LEVEL_OFFSET     (UTL_RF_PR_SOURCE_LEVEL_OFFSET,     DESCRIPTION_CACHE, maxChannels));
	RegisterProperty (RAVENSourcePath            = new UTL_RAVEN_PR_SOURCE_PATH             (UTL_RF_PR_SOURCE_PATH,             DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENSourcePerformance     = new UTL_RAVEN_PR_SOURCE_PERFORMANCE      (UTL_RF_PR_SOURCE_PERFORMANCE,      DESCRIPTION_CACHE_ONLY));
 	RegisterProperty (RAVENSyncMode              = new UTL_RAVEN_PR_SYNC_MODE               (UTL_RF_PR_SYNC_MODE,               DESCRIPTION_CACHE_ONLY));
	RegisterProperty (RAVENUndersamplingFactor   = new UTL_PROPERTY_UNSIGNED_PM1D           (UTL_RF_PR_UNDERSAMPLING_FACTOR,    DESCRIPTION_CACHE_ONLY, maxChannels, 1));
 	RegisterProperty (RAVENVectorWait            = new UTL_RAVEN_PR_VECTOR_WAIT             (UTL_RF_PR_VECTOR_WAIT,             DESCRIPTION_CACHE, maxChannels));
	RegisterProperty (RAVENVectorRatioAverages   = new UTL_RAVEN_PR_VECTOR_RATIO_AVERAGES   (UTL_RF_PR_VECTOR_RATIO_AVERAGES,   DESCRIPTION_CACHE, maxChannels));

  // register struct pinml, int pinml or read only properties
 	RegisterProperty (RAVENDigMeasureSetup         = new UTL_RAVEN_PR_DIG_MEASURE_SETUP          (UTL_RF_PR_DIG_MEASURE_SETUP,           DESCRIPTION_SETUP));
	RegisterProperty (                               new UTL_RAVEN_PR_ENVELOPE_POWER             (UTL_RF_PR_ENVELOPE_POWER,              DESCRIPTION_SETUP));
	RegisterProperty (                               new UTL_RAVEN_PR_ENVELOPE_POWER_READ        (UTL_RF_PR_ENVELOPE_POWER_READ,         DESCRIPTION_READ, maxChannels));
 	RegisterProperty (RAVENFrequencyDomainRead     = new UTL_RAVEN_PR_FREQUENCY_DOMAIN_READ      (UTL_RF_PR_FREQUENCY_DOMAIN_READ,       DESCRIPTION_READ));
 	RegisterProperty (                               new UTL_RAVEN_PR_GENERATOR_COMMAND          (UTL_RF_PR_GENERATOR_COMMAND,           DESCRIPTION_SETUP));
 	RegisterProperty (                               new UTL_RAVEN_PR_IF_OUTPUT_SETUP            (UTL_RF_PR_IF_OUTPUT_SETUP,             DESCRIPTION_SETUP));
 	RegisterProperty (RAVENInitialize              = new UTL_RAVEN_PR_INITIALIZE                 (UTL_RF_PR_INITIALIZE,                  DESCRIPTION_WRITE));
 	RegisterProperty (RAVENLOFrequency             = new UTL_RAVEN_PR_LO_FREQUENCY               (UTL_RF_PR_LO_FREQUENCY,                DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RAVENMeasureLOFrequency      = new UTL_RAVEN_PR_MEASURE_LO_FREQUENCY       (UTL_RF_PR_MEASURE_LO_FREQUENCY,        DESCRIPTION_WRITE ));
 	RegisterProperty (                               new UTL_RAVEN_PR_MEASURE_READ               (UTL_RF_PR_MEASURE_READ,                DESCRIPTION_READ, maxChannels));
 	RegisterProperty (RAVENMeasureSetup            = new UTL_RAVEN_PR_MEASURE_SETUP              (UTL_RF_PR_MEASURE_SETUP,               DESCRIPTION_SETUP));
 	RegisterProperty (RAVENMeasureStart            = new UTL_RAVEN_PR_MEASURE_START              (UTL_RF_PR_MEASURE_START,               DESCRIPTION_SETUP_ONLY,UTL_RF_MEASURE_TASK_NUM )); // init to bogus value
 	RegisterProperty (RAVENModulation              = new UTL_RAVEN_PR_MODULATION                 (UTL_RF_PR_MODULATION,                  DESCRIPTION_WRITE, maxChannels));
 	RegisterProperty (                               new UTL_RAVEN_PR_NOISE_MEASURE_READ         (UTL_RF_PR_NOISE_MEASURE_READ,          DESCRIPTION_READ));
 	RegisterProperty (RAVENNoiseMeasureSetup       = new UTL_RAVEN_PR_NOISE_MEASURE_SETUP        (UTL_RF_PR_NOISE_MEASURE_SETUP,         DESCRIPTION_SETUP));
 	RegisterProperty (RAVENNoiseSource             = new UTL_RAVEN_PR_NOISE_SOURCE               (UTL_RF_PR_NOISE_SOURCE,                DESCRIPTION_WRITE_ONLY, maxChannels));
 	RegisterProperty (                               new UTL_RAVEN_PR_PREPARE                    (UTL_RF_PR_PREPARE,                     DESCRIPTION_SETUP_ONLY));
 	RegisterProperty (RAVENQuietMode               = new UTL_RAVEN_PR_QUIET_MODE                 (UTL_RF_PR_QUIET_MODE,                  DESCRIPTION_WRITE));
 	RegisterProperty (RAVENReadCalFactors 			      = new UTL_RAVEN_PR_READ_CALFACTORS            (UTL_RF_PR_READ_CALFACTORS  ,           DESCRIPTION_WRITE)); 
	RegisterProperty (RAVENReadSetup               = new UTL_RAVEN_PR_READ_SETUP                 (UTL_RF_PR_READ_SETUP,                  DESCRIPTION_SETUP_ONLY));
 	RegisterProperty (RAVENSetUserCal              = new UTL_RAVEN_PR_SET_USERCAL                (UTL_RF_PR_SET_USERCAL,                 DESCRIPTION_WRITE)); 
 	RegisterProperty (                               new UTL_RAVEN_PR_SETUP                      (UTL_RF_PR_SETUP,                       DESCRIPTION_SETUP_ONLY));
 	RegisterProperty (RAVENSourceNoiseSetup        = new UTL_RAVEN_PR_SOURCE_NOISE_SETUP         (UTL_RF_PR_SOURCE_NOISE_SETUP,          DESCRIPTION_WRITE_ONLY, maxChannels));
 	RegisterProperty (RAVENSourceSetup             = new UTL_RAVEN_PR_SOURCE_SETUP               (UTL_RF_PR_SOURCE_SETUP,                DESCRIPTION_SETUP));
 	RegisterProperty (                               new UTL_RAVEN_PR_START                      (UTL_RF_PR_START,                       DESCRIPTION_SETUP_ONLY));
 	RegisterProperty (RAVENTermination             = new UTL_RAVEN_PR_TERMINATION                (UTL_RF_PR_TERMINATION,                 DESCRIPTION_SETUP_ONLY));
 	RegisterProperty (RAVENTimeDomainRead          = new UTL_RAVEN_PR_TIME_DOMAIN_READ           (UTL_RF_PR_TIME_DOMAIN_READ,            DESCRIPTION_READ));
 	RegisterProperty (RAVENToDSPGainOffset         = new UTL_RAVEN_PR_TO_DSP_GAIN_OFFSET         (UTL_RF_PR_TO_DSP_GAIN_OFFSET,          DESCRIPTION_SETUP));
 	RegisterProperty (                               new UTL_RAVEN_PR_USER_MEASURE_READ          (UTL_RF_PR_USER_MEASURE_READ,           DESCRIPTION_READ));
 	RegisterProperty (RAVENUserMeasureSetup        = new UTL_RAVEN_PR_USER_MEASURE_SETUP         (UTL_RF_PR_USER_MEASURE_SETUP,          DESCRIPTION_SETUP));
 	RegisterProperty (                               new UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_READ  (UTL_RF_PR_VECTOR_1PORT_MEASURE_READ,   DESCRIPTION_READ));
 	RegisterProperty (RAVENVector1PortMeasureSetup = new UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP (UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP,  DESCRIPTION_SETUP));
 	RegisterProperty (                               new UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_READ  (UTL_RF_PR_VECTOR_2PORT_MEASURE_READ,   DESCRIPTION_READ));
 	RegisterProperty (RAVENVector2PortMeasureSetup = new UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP (UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP,  DESCRIPTION_SETUP));
 	RegisterProperty (                               new UTL_RAVEN_PR_WAVEFORM_LOAD              (UTL_RF_PR_WAVEFORM_LOAD,               DESCRIPTION_READ));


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

  std::vector<UTL_DRIVER*> drivers;

   //register UTL_RF_PR_RF_AWG_EXTERNAL property if not yet registered by other (reddragon) driver
   RAVENPM->GetDrivers(UTL_RF_PR_RF_AWG_EXTERNAL, drivers);
   if (drivers.empty())
       RegisterProperty (new UTL_RAVEN_PR_AWG_EXTERNAL               (UTL_RF_PR_RF_AWG_EXTERNAL,             DESCRIPTION_WRITE));

  // register common properties not yet registered by previous driver (use 1st one to check)
  RAVENPM->GetDrivers(UTL_RF_PR_AUTOCAL_CLOSE, drivers);
  if (drivers.empty())
  {
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_CLOSE));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_FILEINFO));
    RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_NOISE));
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
// get_raven_driver_instance()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern "C"
UTL_DRIVER* get_raven_driver_instance()
{
	if (!RAVENDRV)
		RAVENDRV = new RAVEN_DRIVER();
	return RAVENDRV;
}
