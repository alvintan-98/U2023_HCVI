//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-04-12 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// unison
#include "rf32_driver.h"
#include "rf/rf32/rf32_hardware.h"
#include "include/target_name.h"
#include "dev/UTLRFConnectionMap.h"

// rf library
#include "support_lib/rf/rf_descriptor.h"
#include "support_lib/rf/rf_properties.h"

// idrivers/config
#include "xseries_rf32_brick/RF32_BRICKGlobals.h"

// lc-comp/core/testerbus
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"

// legacy
#include "SystemInit.h"

using namespace LTXC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL {
    RF_DEBUG RF32Debug = RF_DEBUG_DUMP;
    bool RF32DebugActive = true;
}

// driver object pointer
RF32_DRIVER* RF32DRV = NULL;

// RF32 hardware object pointer
RF32_HARDWARE* RF32HW = NULL;

// generic RF driver property manager object pointer
UTL_PROPERTY_MANAGER* RF32PM = NULL;

// setup manager object pointer
UTL_RF_SETUP_MANAGER* RF32SM = NULL;

// waveform manager object pointer
UTL_RF_WAVEFORM_MANAGER *RF32RFWM = NULL;

// waveform manager object pointer
UTL_WAVEFORM_MANAGER* RF32WM = NULL;

// resource manager object pointer
UTL_RESOURCE_MANAGER* RF32RM = NULL;

// generic DSP driver property manager object pointer
UTL_PROPERTY_MANAGER* RF32DSPPM = NULL;

// generic SYSTEM driver property manager object pointer
UTL_PROPERTY_MANAGER* RF32SYSPM = NULL;

// delay manager object pointer
UTL_DELAY_MANAGER* RF32DM = NULL;

// rf connection map to HSBs
extern	UTL_RF_CONNECTION_MAP	*rfConnMap;

// common properties object
RFS::PROPERTIES* RF32PRS = NULL;

// RF32 number of channel licenses acquired
int RF32_HBC4_License = 0;

// RF32 number of frequency licenses acquired
int RF32_HBF400_License = 0;

// RF32 number of Swept-S measurement licenses acquired
int RF32_SWEPTS_License = 0;
  
// RF32 number of QorvoDSA RxDSA Write licenses acquired
int RF32_QorvoDSA_License = 0;
  
// property pointers for cache
UTL_RF32_PR_AVERAGE_MODE*               RF32AverageMode             = NULL;
UTL_RF32_PR_AVERAGES*                   RF32Averages                = NULL;
UTL_RF32_PR_BIN*                        RF32Bin                     = NULL;
UTL_RF32_PR_CARRIER*                    RF32Carrier                 = NULL;
UTL_RF32_PR_CONNECTION*                 RF32Connection              = NULL;
UTL_RF32_PR_CONVERTER_RATE*             RF32ConverterRate           = NULL;
UTL_RF32_PR_DECIMATION_RATIO*           RF32DecimationRatio         = NULL;
UTL_PROPERTY_UNSIGNED_PM1D*             RF32DecimationRatioRead     = NULL;
UTL_RF32_PR_DIG_FILTER_FREQUENCY*       RF32DigFilterFrequency      = NULL;
UTL_RF32_PR_DIG_IF_FREQUENCY*           RF32DigIFFrequency          = NULL;
UTL_RF32_PR_DIG_LO_FREQUENCY*           RF32DigLOFrequency          = NULL;
UTL_RF32_PR_DIG_MEASURE_SETUP*          RF32DigMeasureSetup         = NULL;
UTL_RF32_PR_DIPLEXER_FREQUENCY*         RF32DiplexerFrequency       = NULL;
UTL_RF32_PR_DOWN_CONVERSION*            RF32DownConversion          = NULL;
UTL_PROPERTY_BOOL_PM1D*                 RF32DownConversionRead      = NULL;
UTL_RF32_PR_DUT_GAIN*                   RF32DUTGain                 = NULL;
UTL_RF32_PR_FILTER_FREQUENCY*           RF32FilterFrequency         = NULL;
UTL_RF32_PR_FILTER_TYPE*                RF32FilterType              = NULL;
UTL_PROPERTY_BOOL_PM1D*                 RF32FIRFilter               = NULL;
UTL_PROPERTY_BOOL_PM1D*                 RF32FIRFilterCopy           = NULL;
UTL_RF32_PR_FREQUENCY_DOMAIN_READ*      RF32FrequencyDomainRead     = NULL;
UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA* RF32FrequencyDomainReadData = NULL;
UTL_RF32_PR_FREQUENCY_TONE_1*           RF32FrequencyTone1          = NULL;
UTL_RF32_PR_FREQUENCY_TONE_2*           RF32FrequencyTone2          = NULL;
UTL_RF32_PR_FREQUENCY_TYPE*             RF32FrequencyType           = NULL;
UTL_RF32_PR_GENERATOR_ID_TONE_1*        RF32GenIDTone1              = NULL;
UTL_RF32_PR_GENERATOR_ID_TONE_2*        RF32GenIDTone2              = NULL;
UTL_RF32_PR_GENERATOR_LEVEL_TONE_1*     RF32GenLevelTone1           = NULL;
UTL_RF32_PR_GENERATOR_LEVEL_TONE_2*     RF32GenLevelTone2           = NULL;
UTL_PROPERTY_FLOAT_PM1D*                RF32SourceLevelRangeMin     = NULL;
UTL_PROPERTY_FLOAT_PM1D*                RF32SourceLevelRangeMax     = NULL;
UTL_RF32_PR_HARMONIC*                   RF32Harmonic                = NULL;
UTL_PROPERTY_FLOAT_PM1D*                RF32IFDSAGain               = NULL;
UTL_RF32_PR_IF_DET_TO_DIG_SLOPE*        RF32IFDetSlope              = NULL;
UTL_RF32_PR_IF_DET_TO_DIG_OFFSET*       RF32IFDetOffset             = NULL;
UTL_RF32_PR_IF_FREQUENCY*               RF32IFFrequency             = NULL;
UTL_RF32_PR_IF_GAIN*                    RF32IFGain                  = NULL;
UTL_RF32_PR_IF_OUTPUT*                  RF32IFOutput                = NULL;
UTL_RF32_PR_IF_OUTPUT_PATH*             RF32IFOutputPath            = NULL;
UTL_RF32_PR_IF_RESPONSE*                RF32IFResponse              = NULL;
UTL_RF32_PR_INITIALIZE*                 RF32Initialize              = NULL;
UTL_RF32_PR_INVALID_MEASURE_VALUE*      RF32InvalidMeasureValue     = NULL;
UTL_RF32_PR_LEVEL_TONE_1*               RF32LevelTone1              = NULL;
UTL_RF32_PR_LEVEL_TONE_2*               RF32LevelTone2              = NULL;
UTL_RF32_PR_LO_FREQUENCY*               RF32LOFrequency             = NULL;
UTL_RF32_PR_LO_OFFSET*                  RF32LOOffset                = NULL;
UTL_RF32_PR_LOOPS*                      RF32Loops                   = NULL;
UTL_RF32_PR_LOW_SAMPLING*               RF32LowSampling             = NULL;
UTL_RF32_PR_MEASURE_FREQUENCY*          RF32MeasureFrequency        = NULL;
UTL_RF32_PR_MEASURE_FREQUENCY_STEP*     RF32MeasureFrequencyStep    = NULL;
UTL_RF32_PR_MEASURE_LEVEL*              RF32MeasureLevel            = NULL;
UTL_RF32_PR_MEASURE_LEVEL_OFFSET*       RF32MeasureLevelOffset      = NULL;
UTL_RF32_PR_MEASURE_LO_FREQUENCY*       RF32MeasureLOFrequency      = NULL;
UTL_RF32_PR_MEASURE_SETUP*              RF32MeasureSetup            = NULL;
UTL_RF32_PR_MEASURE_MODE*               RF32MeasureMode             = NULL;
UTL_RF32_PR_MEASURE_PERFORMANCE*        RF32MeasurePerformance      = NULL;
UTL_RF32_PR_MEASURE_START*              RF32MeasureStart            = NULL;
UTL_RF32_PR_MODULATION*                 RF32Modulation              = NULL;
UTL_RF32_PR_NOISE_MEASURE_SETUP*        RF32NoiseMeasureSetup       = NULL;
UTL_RF32_PR_NOISE_POWER_COLD*           RF32NoisePowerCold          = NULL;
UTL_RF32_PR_NOISE_POWER_HOT*            RF32NoisePowerHot           = NULL;
UTL_RF32_PR_NOISE_SOURCE*               RF32NoiseSource             = NULL;
UTL_RF32_PR_NOISE_SOURCE_CONNECTION*    RF32NoiseSourceConnection   = NULL;
UTL_RF32_PR_NOISE_SOURCE_FREQUENCY*     RF32NoiseSourceFrequency    = NULL;
UTL_RF32_PR_NOMINAL_CAL_FACTOR*         RF32NominalCalFactor        = NULL;
UTL_RF32_PR_OCCUPIED_BANDWIDTH*         RF32OccupiedBandwidth       = NULL;
UTL_RF32_PR_PATH_MODE*                  RF32PathMode                = NULL;
UTL_RF32_PR_POWER*                      RF32Power                   = NULL;
UTL_RF32_PR_PRECISION*                  RF32Precision               = NULL;
UTL_RF32_PR_QUIET_MODE*                 RF32QuietMode               = NULL;
UTL_RF32_PR_READ_CALFACTORS*            RF32ReadCalFactors          = NULL;
UTL_RF32_PR_RECEIVE_PATH*               RF32ReceivePath             = NULL;
UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*    RF32ReceivePathFilter       = NULL;
UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH>*    RF32ReceivePathNoFilter     = NULL;
UTL_RF32_PR_RECV_RX_DSA *               RF32RecvRXDSA               = NULL;
UTL_RF32_PR_RESOLUTION_BANDWIDTH*       RF32ResolutionBandwidth     = NULL;
UTL_RF32_PR_RF_GAIN*                    RF32RFGain                  = NULL;
UTL_RF32_PR_RF_CALFACTOR *              RF32RFCalfactor             = NULL;
UTL_RF32_PR_SAMPLE_RATE*                RF32SampleRate              = NULL;
UTL_RF32_PR_SAMPLES*                    RF32Samples                 = NULL;
UTL_RF32_PR_SEQUENCE_MODE*              RF32SequenceMode            = NULL;
UTL_RF32_PR_SET_USERCAL*                RF32SetUserCal              = NULL;
UTL_RF32_PR_READ_SETUP*                 RF32ReadSetup               = NULL;
UTL_RF32_PR_SLICE_SAMPLES*              RF32SliceSamples            = NULL;
UTL_RF32_PR_SOURCE_LEVEL_OFFSET*        RF32SourceLevelOffset       = NULL;
UTL_RF32_PR_SOURCE_NOISE_SETUP*         RF32SourceNoiseSetup        = NULL;
UTL_RF32_PR_SOURCE_PATH*                RF32SourcePath              = NULL;
UTL_RF32_PR_SOURCE_PERFORMANCE*         RF32SourcePerformance       = NULL;
UTL_RF32_PR_SOURCE_SETUP*               RF32SourceSetup             = NULL;
UTL_RF32_PR_SOURCE_PAPR_TONE_1*         RF32SourcePAPRTone1         = NULL;
UTL_RF32_PR_SOURCE_PAPR_TONE_2*         RF32SourcePAPRTone2         = NULL;
UTL_RF32_PR_SYNC_MODE*                  RF32SyncMode                = NULL;
UTL_RF32_PR_TERMINATION*                RF32Termination             = NULL;
UTL_RF32_PR_TIME_DOMAIN_READ*           RF32TimeDomainRead          = NULL;
UTL_RF32_PR_TIME_DOMAIN_READ_DATA*      RF32TimeDomainReadData      = NULL;
UTL_RF32_PR_TO_DSP_GAIN_OFFSET*         RF32ToDSPGainOffset         = NULL;
UTL_PROPERTY_UNSIGNED_PM1D*             RF32UndersamplingFactor     = NULL;
UTL_RF32_PR_USER_MEASURE_READ_DATA*     RF32UserMeasureReadData     = NULL;
UTL_RF32_PR_USER_MEASURE_SETUP*         RF32UserMeasureSetup        = NULL;
UTL_RF32_PR_VECTOR_MEASURE_READ_DATA*   RF32VectorMeasureReadData   = NULL;
UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP* RF32Vector1PortMeasureSetup = NULL;
UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP* RF32Vector2PortMeasureSetup = NULL;
UTL_RF32_PR_VECTOR_WAIT*                RF32VectorWait              = NULL;
UTL_RF32_PR_SWEPT_MEASURE_READ_DATA*    RF32SweptMeasureReadData    = NULL;
UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP*  RF32Swept1PortMeasureSetup  = NULL;
UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP*  RF32Swept2PortMeasureSetup  = NULL;
UTL_RF32_PR_SWEPT_MEASURE_FREQUENCIES*  RF32SweptFrequencies        = NULL;
UTL_RF32_PR_SWEPT_NUM_REQUESTED_FREQS*  RF32SweptNumRequestedFreqs  = NULL;
extern int 	ev_i_am_ghost;
extern bool LtxSoftwareUnitTest;

namespace {
}

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER CLASS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER::RF32_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_DRIVER::RF32_DRIVER() : UTL_DRIVER(RF32_NAME, RF32_GENERIC_NAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL), HB_Frequency(250000000), HB_Channels(2)
{
  // setup for debug if applicable
	RF32Debug = RF_DEBUG_OFF; 
   
  if (getenv("RF32_DEBUG_FILE"))
  {
    RF32Debug = RF_DEBUG_FILE; 
    string name = getenv("HOME");
    name += "/rf32.log";
    FILE* log = fopen(name.c_str(), "w"); 
    fclose(log);
  }

	// setup for debug if applicable
	if (getenv("RF32_DEBUG_TRACE"))
		RF32Debug = (RF_DEBUG)(RF32Debug | RF_DEBUG_TRACE);
	if (getenv("RF32_DEBUG_HARDWARE"))
		RF32Debug = (RF_DEBUG)(RF32Debug | RF_DEBUG_HARDWARE);
	if (getenv("RF32_DEBUG_INFO"))
		RF32Debug = (RF_DEBUG)(RF32Debug | RF_DEBUG_INFO);
	if (getenv("RF32_DEBUG_REGISTERS"))
		RF32Debug = (RF_DEBUG)(RF32Debug | RF_DEBUG_REGISTERS);
	if (getenv("RF32_DEBUG_GENERATORS"))
		RF32Debug = (RF_DEBUG)(RF32Debug | RF_DEBUG_GENERATORS);
    if (getenv("RF32_DEBUG_DUMP"))
        RF32Debug = (RF_DEBUG)(RF32Debug | RF_DEBUG_DUMP);

	// set debug active global variable
	RF32DebugActive = (RF32Debug != RF_DEBUG_OFF);

  // debug
  if (RF32DebugActive) RF32_DEBUG("RF32_DRIVER::RF32_DRIVER()");

	// check for apss or diag program
	Diag = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG;

  // register all supported hardware types
  HWTypeRF32 = RegisterHardwareType(LTXC::UTL_HWTYPE_RF32);

  // property manager object pointer
  RF32PM = GetPropertyManager();

  // setup manager object pointer
  RF32SM = UTL_RF_SETUP_MANAGER::GetRFSetupManager();

  // waveform manager object pointer
  RF32WM  = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  RF32RFWM = UTL_RF_WAVEFORM_MANAGER::GetInstance();

  // resource manager object pointer
  RF32RM = UTL_RESOURCE_MANAGER::instance();

  // generic DSP driver property manager object pointer
  RF32DSPPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp");

  // generic SYSTEM driver property manager object pointer
  RF32SYSPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("system");

  // delay manager object pointer
  RF32DM = UTL_DELAY_MANAGER::GetDelayManager();

  // common properties object
  RF32PRS = RFS::PROPERTIES::Instance();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER::~RF32_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_DRIVER::~RF32_DRIVER()
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("RF32_DRIVER::~RF32_DRIVER()");
}

std::ostream &UTL_RF32_DEBUG::getDebugLog()
  {
    if (RF32Debug & RF_DEBUG_FILE) {
        static std::ofstream ofile;
        if (!ofile.is_open()) {
            std::string name = getenv("HOME");
            name += "/rf32.log";
            ofile.open(name.c_str(), std::ios_base::app);
        }
        else  // Incase multiple ostreams reference the same disk-file (in this process or others). 
            ofile.seekp(std::ios_base::end); // Assure we set our ofile to the file current end position.

        return ofile;
    }
    return std::cout;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("RF32_DRIVER::Initialize(mode=%d)", driver_mode );

	// determine tester type
	// must be done only after board inventory in UTLDriverManager::bootTP()
		std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX")))
		return; // no tester type found (when no user_config)

    static bool _brickList[4] = { false, false, false, false };
    if (RF32HW) {
        if (RF32HW->GetBrick(RF_BRICK_1))
            _brickList[0] = true;
        if (RF32HW->GetBrick(RF_BRICK_2))
            _brickList[1] = true;
        if (RF32HW->GetBrick(RF_BRICK_3)) //possible test brick slot
            _brickList[2] = true;
        if (RF32HW->GetBrick(RF_BRICK_4)) //possible test brick slot
            _brickList[3] = true;  
    }
    else {
        _brickList[0] = true;
    }
	
	// in runtime mode
	if (UTL_DRIVER_MODE_RUNTIME == driver_mode) 
	{
		UTL_RESOURCE_DESCRIPTOR *rsrc (new RFS::DESCRIPTOR(LTXC::UTL_HWTYPE_RF32, LTXC::MAX_CHANNELS_PER_RF32_BRICK, 1, 1, EVc_AnalogPin, _brickList));

		// add hardware types
		UTL_RESOURCE_BOARD_INFO	boardInfo;
		boardInfo.HardwareType = HWTypeRF32;
		boardInfo.BoardName    = "RF32";
		boardInfo.PartNumber   = "979-1259";
		boardInfo.Revision     = "";
		boardInfo.MinVariation = 0;
		boardInfo.MaxVariation = 255;
		rsrc->AddHardwareType(HWTypeRF32, boardInfo);

		std::vector< std::string > rf32Prefixes;
		rf32Prefixes.push_back( "RF" );
		rsrc->SetPrefixes( rf32Prefixes );

		// register resource descriptor
		RegisterResource(rsrc);

	}

	RF32RFWM->AddCapability(UTL_RF_WAVEFORM_MANAGER::CAPABILITY_ALL);

	RF32RFWM->AddCapability(UTL_RF_WAVEFORM_MANAGER::CAPABILITY_ALL);

	// define max resources per bucket
	int maxRsrcsPerBucket(LTXC::MAX_RESOURCES_PER_BOARD_RF32);

	// register apps properties
	RegisterAppsProperties(maxRsrcsPerBucket);

	// register common cal support properties
	// FOR RED DRAGON REGISTER ALSO THE OTHER COMMON PROPERTIES AS IN RAVEN AND CARDINAL!
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_CONNECT));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_CONNECT_MODE));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_FACTORS_READ));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_POWER_READ));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_POWER_READ_DATA));
    
    // register common autocal properties not yet registered by previous driver (use 1st one to check)
	// FOR RED DRAGON REGISTER ALSO THE OTHER COMMON PROPERTIES AS IN RAVEN AND CARDINAL!
    std::vector<UTL_DRIVER*> drivers;
    RF32PM->GetDrivers(UTL_RF_PR_AUTOCAL_CLOSE, drivers);
    if (drivers.empty())
    {
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_CLOSE));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_FILEINFO));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_NOISE));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_OPEN));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_RELAY_COUNT));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_SERIAL));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_TYPE));
    RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_ZERO_POWER_METERS));
    if (UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG)
      RegisterProperty(RF32PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER));
    }

	// register read cal properties 
	RegisterReadCalProperties(maxRsrcsPerBucket);

	// register cal support properties
	RegisterCalSupportProperties(maxRsrcsPerBucket);
	
	// register diag properties
		if (IsDiag())
		RegisterDiagProperties(maxRsrcsPerBucket);

	//	register the GDT instrument for the hardware type
		RegisterGDTInstrument(new RF32_GDT_Instrument(HWTypeRF32));

	// initialize hardware
    RF32QuietMode->Write(false);
    RF32_HARDWARE::get()->Initialize(true);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER::InitializeEntirePropertyCache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_DRIVER::InitializeEntirePropertyCache ()
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("RF32_DRIVER::InitializeEntirePropertyCache()");

	// clear cache of each property
  for (short id = 0 ; id < GetPropertiesNum() ; id++)
    if (GetProperty (id))
      GetProperty(id)->InitializeCache();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER::ProcessEvent()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("RF32_DRIVER::ProcessEvent(event=%d)", driver_event);

  // process events
  switch (driver_event)
  {
    case UTL_DRIVER_EVENT_PROGRAM_PINMAP:       
	{
		if ( rfConnMap->RFConnectionMapExists() )
			rfConnMap->UpdateHSBResources();
      break;
	}

    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
		
	// update DIG tables
      RF32HW = RF32_HARDWARE::get();
      if (!RF32HW->IsDIGHSB())
		RF32HW->BuildDIGTables();
		
	break;
		
     
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
      break; 

    case UTL_DRIVER_EVENT_PROGRAM_START:                                            
      break;

    case UTL_DRIVER_EVENT_END_OF_TEST:            
	// make sure to turn on the SBC clock
	if (RF32QuietMode)
	    RF32QuietMode->Write(false);
      break;

    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       
      RF32_HARDWARE::get()->EnableSBCClock();
      break;

    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
      //write switch count back to EEPROM
      if (RF32HW)
      {
          for (RF_BRICK brick = RF_BRICK_1; brick <= RF_BRICK_4; ++brick) 
              if (RF32HW->GetBrick(RF_BRICK(brick)))
                  RF32HW->GetBrick(RF_BRICK(brick))->WriteEEpromRelayCountData();
      }

	  RF32Initialize->Write(1);
      InitializeEntirePropertyCache (); 
      break;

    case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     
      break;

    case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   
      break;

    case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     
      break;			

    case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_ON:
       RF32HW = RF32_HARDWARE::get();
       for (int g = RF_GENERATOR_1; g < RF_GENERATOR_NUM; ++g)
       {
           RF_GENERATOR gen = static_cast<RF_GENERATOR>(g);
               if (RF32HW->GetGenerator(gen))  {
                   if(RF32HW->GetGenerator(gen)->CanModulate())
                   {
                       //When turning the modulation back off after swg calibration toggle the rf output
                       //state of the generator to reset the baseband protection circuit in the generator
                       RF32HW->GetGenerator(gen)->SendCommand(RF_GENERATOR_OUTPUT_OFF);
                       TIME.Wait(0.1);
                       RF32HW->GetGenerator(gen)->SendCommand(RF_GENERATOR_OUTPUT_ON);
                       TIME.Wait(0.1); 
                       
                       // Turn Modulation Mode ON (50Ohm Input Impedance)
                       RF32HW->GetGenerator(gen)->SetModulation(true);
                       TIME.Wait(0.1);
                   }
               }
           }
       break; 

	case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_OFF:
       RF32HW = RF32_HARDWARE::get();
       for (int g = RF_GENERATOR_1; g < RF_GENERATOR_NUM; ++g)
       {
           RF_GENERATOR gen = static_cast<RF_GENERATOR>(g);
               if (RF32HW->GetGenerator(gen)) 
                   if(RF32HW->GetGenerator(gen)->CanModulate())
                   {
                       // Turn Modulation Mode OFF
                       RF32HW->GetGenerator(gen)->SetModulation(false);
                       TIME.Wait(0.1);
                       
                       //When turning the modulation back off after swg calibration toggle the rf output
                       //state of the generator to reset the baseband protection circuit in the generator
                       RF32HW->GetGenerator(gen)->SendCommand(RF_GENERATOR_OUTPUT_OFF);
                       TIME.Wait(0.1);
                       RF32HW->GetGenerator(gen)->SendCommand(RF_GENERATOR_OUTPUT_ON);
                       TIME.Wait(0.1); 
                   }
           }
        break;			

    default:                                                                        
      break;
  }
}

// board list
static UTL_DRIVER::UTL_BOARD_ENTRY_LIST RF32BoardList;

//	#define	SHOW_TESTER_TYPE
//	#define	SHOW_GENS
//	#define	SHOW_BOARDS
//	#define	SHOW_MODULES

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER::SetBoardIDs()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool& OkayToUnload)
{
    // debug
    if (RF32DebugActive) RF32_DEBUG("RF32_DRIVER::SetBoardIDs()");

#if 0
	printf("********** %s INIT **********\n", ev_i_am_utlrt ? "UTLRT" : "UTLINV" );
#endif

    OkayToUnload = true;
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if ( testerType.compare("PHX") == 0 ) {
        bool hasNoAdapter = true;
        bool hasNoViper   = true;
        bool hasNoBrick	 = true;

        UTL_DRIVER::SetBoardIDs(crate_board_info, hasNoAdapter, BoardIDs, "PHX_RF32_ADAPTER");
        UTL_DRIVER::SetBoardIDs(crate_board_info, hasNoViper, 	BoardIDs, "PHX_VIPER");
        UTL_DRIVER::SetBoardIDs(crate_board_info, hasNoBrick, 	BoardIDs, "RF32_BRICK");

        OkayToUnload = (hasNoAdapter && hasNoViper) || hasNoBrick;

#if 0
        fprintf( stderr, "\t RF32 DMDx  NoAdapter %d  NoBrick %d : Unload %d\n", hasNoAdapter, hasNoBrick, OkayToUnload );
        fflush( stderr );
#endif
    }
    else if ( testerType.compare("Xseries") == 0 ) {
        bool hasNoSBC   = true;
        bool hasNoBrick	= true;

        UTL_DRIVER::SetBoardIDs(crate_board_info, hasNoSBC,   BoardIDs, "CX_SBC");
        UTL_DRIVER::SetBoardIDs(crate_board_info, hasNoBrick, BoardIDs, "RF32_BRICK");

        OkayToUnload = hasNoSBC || hasNoBrick;

#if 0
        fprintf( stderr, "\t RF32  Xseries : OkayToUnload %d\n", OkayToUnload );
        fflush( stderr );
#endif
    }

	//	must find at least an adapter for a PHX or a SBC for a X series tester
  	//	if this is restart_tester, continue on
    //
	if ( OkayToUnload )
		return;

    // get access to the hardware object
    RF32HW = RF32_HARDWARE::get();

    if (!rfConnMap) { //	create connection map to HSBs
        rfConnMap = &UTL_RF_CONNECTION_MAP::get();
        rfConnMap->ReadRFConnectionMap();
    }

    RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
    if (!rfConfig.isConfigValid()) return;

    Cosmos::BitMask detectedSlots;
    Core::Resource brickRsrcs("RF32_BRICK"); 
    for(Core::SlotRsrcIter slotItr(brickRsrcs); !slotItr.atEnd(); ++slotItr) {
        detectedSlots += slotItr.getSlotId();
        const Core::InstrumentInfo &brickInfo(slotItr.getInstrInfo());
        RF32HW->AddHardware(RFSystem::BrickRsrcType, brickInfo, 0);

        const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem()); 
        const RFSystem::RfConnectionList &loGens(rfConfig.getBrickLoList(slotRItem));
        for(unsigned int i(0); i < loGens.size(); ++i) {
            const Core::InstrumentInfo &loInfo(loGens[i]->getSrc().getInstrInfo());
            if (!detectedSlots[loInfo.getSlotId()]) {
                detectedSlots += loInfo.getSlotId();
                RF32HW->AddHardware(RFSystem::LoRsrcType, loInfo, loGens[i]);
            }
        }
        const RFSystem::RfConnectionList &rfGens(rfConfig.getBrickGenList(slotRItem));
        for(unsigned int i(0); i < rfGens.size(); ++i) {
            const Core::InstrumentInfo &genInfo(rfGens[i]->getSrc().getInstrInfo());
            if (!detectedSlots[genInfo.getSlotId()]) {
                detectedSlots += genInfo.getSlotId();
                RF32HW->AddHardware(RFSystem::GenRsrcType, genInfo, rfGens[i]);
            }
            const RFSystem::RfConnectionList &awgs(rfConfig.getGenAwgList(rfGens[i]->getSrc()));
            for(unsigned int i(0); i < awgs.size(); ++i) {
                const Core::InstrumentInfo &awgInfo(awgs[i]->getSrc().getInstrInfo());
                if (!detectedSlots[awgInfo.getSlotId()]) {
                    detectedSlots += awgInfo.getSlotId();
                    RF32HW->AddHardware(RFSystem::AwgRsrcType, awgInfo, awgs[i]);
                }
            }
        }
        const RFSystem::RfConnectionList &digs(rfConfig.getBrickDigList(slotRItem));
        for(unsigned int i(0); i < digs.size(); ++i) {
            const Core::InstrumentInfo &digInfo(digs[i]->getDest().getInstrInfo());
            if (!detectedSlots[digInfo.getSlotId()]) {
                detectedSlots += digInfo.getSlotId();
                RF32HW->AddHardware(RFSystem::DigRsrcType, digInfo, digs[i]);
            }
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER::RegisterAppsProperties()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_DRIVER::RegisterAppsProperties(int maxChannels)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("RegisterAppsProperties(channels=%d)", maxChannels);

	// define descriptions
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE      = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ_ONLY  = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP      = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP_ONLY = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE      = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ);
	UTL_PROPERTY_DESCRIPTION DESCRIPTION_NO_SUPPORT = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);

  // register cache only properties
 	RegisterProperty (RF32AverageMode           = new UTL_RF32_PR_AVERAGE_MODE            (UTL_RF_PR_AVERAGE_MODE,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32Averages              = new UTL_RF32_PR_AVERAGES                (UTL_RF_PR_AVERAGES,                DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32Bin                   = new UTL_RF32_PR_BIN                     (UTL_RF_PR_BIN,                     DESCRIPTION_CACHE_ONLY, maxChannels));
 	RegisterProperty (RF32Carrier               = new UTL_RF32_PR_CARRIER                 (UTL_RF_PR_CARRIER,                 DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32Connection            = new UTL_RF32_PR_CONNECTION              (UTL_RF_PR_CONNECTION,              DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32ConverterRate         = new UTL_RF32_PR_CONVERTER_RATE          (UTL_RF_PR_CONVERTER_RATE,          DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32DecimationRatio       = new UTL_RF32_PR_DECIMATION_RATIO        (UTL_RF_PR_DECIMATION_RATIO,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32DecimationRatioRead   = new UTL_PROPERTY_UNSIGNED_PM1D          (UTL_RF_PR_DECIMATION_RATIO_READ,   DESCRIPTION_CACHE_ONLY, maxChannels, 1));
 	RegisterProperty (RF32DigFilterFrequency    = new UTL_RF32_PR_DIG_FILTER_FREQUENCY    (UTL_RF_PR_DIG_FILTER_FREQUENCY,    DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32DigIFFrequency        = new UTL_RF32_PR_DIG_IF_FREQUENCY        (UTL_RF_PR_DIG_IF_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32DigLOFrequency        = new UTL_RF32_PR_DIG_LO_FREQUENCY        (UTL_RF_PR_DIG_LO_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32DiplexerFrequency     = new UTL_RF32_PR_DIPLEXER_FREQUENCY      (UTL_RF_PR_DIPLEXER_FREQUENCY,      DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32DownConversion        = new UTL_RF32_PR_DOWN_CONVERSION         (UTL_RF_PR_DOWN_CONVERSION,         DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32DownConversionRead    = new UTL_PROPERTY_BOOL_PM1D              (UTL_RF_PR_DOWN_CONVERSION_READ,    DESCRIPTION_CACHE_ONLY, maxChannels, false));
 	RegisterProperty (RF32DUTGain               = new UTL_RF32_PR_DUT_GAIN                (UTL_RF_PR_DUT_GAIN,                DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32FilterFrequency       = new UTL_RF32_PR_FILTER_FREQUENCY        (UTL_RF_PR_FILTER_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32FilterType            = new UTL_RF32_PR_FILTER_TYPE             (UTL_RF_PR_FILTER_TYPE,             DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32FIRFilter             = new UTL_PROPERTY_BOOL_PM1D              (UTL_RF_PR_FIR_FILTER,              DESCRIPTION_CACHE_ONLY, maxChannels, false));
 	RegisterProperty (RF32FIRFilterCopy         = new UTL_PROPERTY_BOOL_PM1D              (UTL_RF_PR_FIR_FILTER_COPY,         DESCRIPTION_CACHE_ONLY, maxChannels, false));
 	RegisterProperty (RF32FrequencyTone1        = new UTL_RF32_PR_FREQUENCY_TONE_1        (UTL_RF_PR_FREQUENCY_TONE_1,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32FrequencyTone2        = new UTL_RF32_PR_FREQUENCY_TONE_2        (UTL_RF_PR_FREQUENCY_TONE_2,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32FrequencyType         = new UTL_RF32_PR_FREQUENCY_TYPE          (UTL_RF_PR_FREQUENCY_TYPE,          DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32GenIDTone1            = new UTL_RF32_PR_GENERATOR_ID_TONE_1     (UTL_RF_PR_GENERATOR_ID_TONE_1,     DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32GenIDTone2            = new UTL_RF32_PR_GENERATOR_ID_TONE_2     (UTL_RF_PR_GENERATOR_ID_TONE_2,     DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32GenLevelTone1         = new UTL_RF32_PR_GENERATOR_LEVEL_TONE_1  (UTL_RF_PR_GENERATOR_LEVEL_TONE_1,  DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32GenLevelTone2         = new UTL_RF32_PR_GENERATOR_LEVEL_TONE_2  (UTL_RF_PR_GENERATOR_LEVEL_TONE_2,  DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32Harmonic              = new UTL_RF32_PR_HARMONIC                (UTL_RF_PR_HARMONIC,                DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32IFDSAGain             = new UTL_PROPERTY_FLOAT_PM1D             (UTL_RF_PR_IF_DSA_GAIN,             DESCRIPTION_CACHE_ONLY, maxChannels, 0.0));
 	RegisterProperty (RF32IFFrequency           = new UTL_RF32_PR_IF_FREQUENCY            (UTL_RF_PR_IF_FREQUENCY,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32IFGain                = new UTL_RF32_PR_IF_GAIN                 (UTL_RF_PR_IF_GAIN,                 DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32IFDetSlope            = new UTL_RF32_PR_IF_DET_TO_DIG_SLOPE     (UTL_RF_PR_IF_DET_TO_DIG_SLOPE,     DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32IFDetOffset           = new UTL_RF32_PR_IF_DET_TO_DIG_OFFSET    (UTL_RF_PR_IF_DET_TO_DIG_OFFSET,    DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32IFOutput              = new UTL_RF32_PR_IF_OUTPUT               (UTL_RF_PR_IF_OUTPUT,               DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32IFOutputPath          = new UTL_RF32_PR_IF_OUTPUT_PATH          (UTL_RF_PR_IF_OUTPUT_PATH,          DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32IFResponse            = new UTL_RF32_PR_IF_RESPONSE             (UTL_RF_PR_IF_RESPONSE,             DESCRIPTION_CACHE));
 	RegisterProperty (RF32InvalidMeasureValue   = new UTL_RF32_PR_INVALID_MEASURE_VALUE   (UTL_RF_PR_INVALID_MEASURE_VALUE,   DESCRIPTION_CACHE_ONLY, maxChannels));
 	RegisterProperty (RF32LevelTone1            = new UTL_RF32_PR_LEVEL_TONE_1            (UTL_RF_PR_LEVEL_TONE_1,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32LevelTone2            = new UTL_RF32_PR_LEVEL_TONE_2            (UTL_RF_PR_LEVEL_TONE_2,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32LOOffset              = new UTL_RF32_PR_LO_OFFSET               (UTL_RF_PR_LO_OFFSET,               DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32Loops                 = new UTL_RF32_PR_LOOPS                   (UTL_RF_PR_LOOPS,                   DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32LowSampling           = new UTL_RF32_PR_LOW_SAMPLING            (UTL_RF_PR_LOW_SAMPLING,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32MeasureFrequency      = new UTL_RF32_PR_MEASURE_FREQUENCY       (UTL_RF_PR_MEASURE_FREQUENCY,       DESCRIPTION_CACHE, maxChannels));
	RegisterProperty (RF32MeasureFrequencyStep  = new UTL_RF32_PR_MEASURE_FREQUENCY_STEP  (UTL_RF_PR_MEASURE_FREQUENCY_STEP,  DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32MeasureLevel          = new UTL_RF32_PR_MEASURE_LEVEL           (UTL_RF_PR_MEASURE_LEVEL,           DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32MeasureLevelOffset    = new UTL_RF32_PR_MEASURE_LEVEL_OFFSET    (UTL_RF_PR_MEASURE_LEVEL_OFFSET,    DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32MeasureMode           = new UTL_RF32_PR_MEASURE_MODE            (UTL_RF_PR_MEASURE_MODE,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32MeasurePerformance    = new UTL_RF32_PR_MEASURE_PERFORMANCE     (UTL_RF_PR_MEASURE_PERFORMANCE,     DESCRIPTION_CACHE_ONLY));
 	RegisterProperty (RF32NoisePowerCold        = new UTL_RF32_PR_NOISE_POWER_COLD        (UTL_RF_PR_NOISE_POWER_COLD,        DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32NoisePowerHot         = new UTL_RF32_PR_NOISE_POWER_HOT         (UTL_RF_PR_NOISE_POWER_HOT,         DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32NoiseSourceConnection = new UTL_RF32_PR_NOISE_SOURCE_CONNECTION (UTL_RF_PR_NOISE_SOURCE_CONNECTION, DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32NoiseSourceFrequency  = new UTL_RF32_PR_NOISE_SOURCE_FREQUENCY  (UTL_RF_PR_NOISE_SOURCE_FREQUENCY,  DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32NominalCalFactor      = new UTL_RF32_PR_NOMINAL_CAL_FACTOR      (UTL_RF_PR_NOMINAL_CAL_FACTOR,      DESCRIPTION_CACHE_ONLY));
 	RegisterProperty (RF32OccupiedBandwidth     = new UTL_RF32_PR_OCCUPIED_BANDWIDTH      (UTL_RF_PR_OCCUPIED_BANDWIDTH,      DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32PathMode              = new UTL_RF32_PR_PATH_MODE               (UTL_RF_PR_PATH_MODE,               DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32Power                 = new UTL_RF32_PR_POWER                   (UTL_RF_PR_POWER,                   DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32Precision             = new UTL_RF32_PR_PRECISION               (UTL_RF_PR_PRECISION,               DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32ReceivePath           = new UTL_RF32_PR_RECEIVE_PATH            (UTL_RF_PR_RECEIVE_PATH,            DESCRIPTION_CACHE, maxChannels));
	RegisterProperty (RF32ReceivePathFilter     = new UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH> (UTL_RF_PR_RECEIVE_PATH_FILTER,     DESCRIPTION_CACHE_ONLY, maxChannels, RF_RCV_PATH_1));
	RegisterProperty (RF32ReceivePathNoFilter   = new UTL_PROPERTY_ENUM_PM1D<RF_RCV_PATH> (UTL_RF_PR_RECEIVE_PATH_NO_FILTER,  DESCRIPTION_CACHE_ONLY, maxChannels, RF_RCV_PATH_1));
 	RegisterProperty (RF32ResolutionBandwidth   = new UTL_RF32_PR_RESOLUTION_BANDWIDTH    (UTL_RF_PR_RESOLUTION_BANDWIDTH,    DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32RFGain                = new UTL_RF32_PR_RF_GAIN                 (UTL_RF_PR_RF_GAIN,                 DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32RFCalfactor           = new UTL_RF32_PR_RF_CALFACTOR            (UTL_RF_PR_RF_CALFACTOR,            DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32SampleRate            = new UTL_RF32_PR_SAMPLE_RATE             (UTL_RF_PR_SAMPLE_RATE,             DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32Samples               = new UTL_RF32_PR_SAMPLES                 (UTL_RF_PR_SAMPLES,                 DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32SequenceMode          = new UTL_RF32_PR_SEQUENCE_MODE           (UTL_RF_PR_SEQUENCE_MODE,           DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32SliceSamples          = new UTL_RF32_PR_SLICE_SAMPLES           (UTL_RF_PR_SLICE_SAMPLES,           DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32SourceLevelOffset     = new UTL_RF32_PR_SOURCE_LEVEL_OFFSET     (UTL_RF_PR_SOURCE_LEVEL_OFFSET,     DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32SourcePath            = new UTL_RF32_PR_SOURCE_PATH             (UTL_RF_PR_SOURCE_PATH,             DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32SourcePerformance     = new UTL_RF32_PR_SOURCE_PERFORMANCE      (UTL_RF_PR_SOURCE_PERFORMANCE,      DESCRIPTION_CACHE_ONLY));
    RegisterProperty (RF32SourcePAPRTone1       = new UTL_RF32_PR_SOURCE_PAPR_TONE_1      (UTL_RF_PR_SOURCE_PAPR_TONE_1,      DESCRIPTION_CACHE_ONLY, maxChannels));
    RegisterProperty (RF32SourcePAPRTone2       = new UTL_RF32_PR_SOURCE_PAPR_TONE_2      (UTL_RF_PR_SOURCE_PAPR_TONE_2,      DESCRIPTION_CACHE_ONLY, maxChannels));
    RegisterProperty (RF32SourceLevelRangeMin   = new UTL_PROPERTY_FLOAT_PM1D             (UTL_RF_PR_SOURCE_LEVEL_RANGE_MIN,  DESCRIPTION_CACHE_ONLY, maxChannels, RF32_SOURCE_MIN_LEVEL));
    RegisterProperty (RF32SourceLevelRangeMax   = new UTL_PROPERTY_FLOAT_PM1D             (UTL_RF_PR_SOURCE_LEVEL_RANGE_MAX,  DESCRIPTION_CACHE_ONLY, maxChannels, RF32_SOURCE_MAX_LEVEL));
 	RegisterProperty (RF32SyncMode              = new UTL_RF32_PR_SYNC_MODE               (UTL_RF_PR_SYNC_MODE,               DESCRIPTION_CACHE_ONLY));
	RegisterProperty (RF32UndersamplingFactor   = new UTL_PROPERTY_UNSIGNED_PM1D          (UTL_RF_PR_UNDERSAMPLING_FACTOR,    DESCRIPTION_CACHE_ONLY, maxChannels, 1));
 	RegisterProperty (RF32VectorWait            = new UTL_RF32_PR_VECTOR_WAIT             (UTL_RF_PR_VECTOR_WAIT,             DESCRIPTION_CACHE, maxChannels));

  // register struct pinml, int pinml or read only properties
 	RegisterProperty (RF32DigMeasureSetup         = new UTL_RF32_PR_DIG_MEASURE_SETUP          (UTL_RF_PR_DIG_MEASURE_SETUP,           DESCRIPTION_SETUP));
	RegisterProperty (                              new UTL_RF32_PR_ENVELOPE_POWER             (UTL_RF_PR_ENVELOPE_POWER,              DESCRIPTION_SETUP));
	RegisterProperty (                              new UTL_RF32_PR_ENVELOPE_POWER_READ        (UTL_RF_PR_ENVELOPE_POWER_READ,         DESCRIPTION_READ, maxChannels));
 	RegisterProperty (RF32FrequencyDomainRead     = new UTL_RF32_PR_FREQUENCY_DOMAIN_READ      (UTL_RF_PR_FREQUENCY_DOMAIN_READ,       DESCRIPTION_READ));
 	RegisterProperty (RF32FrequencyDomainReadData = new UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA (UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA,  DESCRIPTION_SETUP));
 	RegisterProperty (                              new UTL_RF32_PR_GENERATOR_COMMAND          (UTL_RF_PR_GENERATOR_COMMAND,           DESCRIPTION_SETUP));
 	RegisterProperty (                              new UTL_RF32_PR_IF_OUTPUT_SETUP            (UTL_RF_PR_IF_OUTPUT_SETUP,             DESCRIPTION_SETUP));
 	RegisterProperty (RF32Initialize              = new UTL_RF32_PR_INITIALIZE                 (UTL_RF_PR_INITIALIZE,                  DESCRIPTION_WRITE));
 	RegisterProperty (RF32LOFrequency             = new UTL_RF32_PR_LO_FREQUENCY               (UTL_RF_PR_LO_FREQUENCY,                DESCRIPTION_CACHE, maxChannels));
 	RegisterProperty (RF32MeasureLOFrequency      = new UTL_RF32_PR_MEASURE_LO_FREQUENCY       (UTL_RF_PR_MEASURE_LO_FREQUENCY,        DESCRIPTION_WRITE ));
 	RegisterProperty (                              new UTL_RF32_PR_MEASURE_READ               (UTL_RF_PR_MEASURE_READ,                DESCRIPTION_READ, maxChannels));
 	RegisterProperty (RF32MeasureSetup            = new UTL_RF32_PR_MEASURE_SETUP              (UTL_RF_PR_MEASURE_SETUP,               DESCRIPTION_SETUP));
 	RegisterProperty (RF32MeasureStart            = new UTL_RF32_PR_MEASURE_START              (UTL_RF_PR_MEASURE_START,               DESCRIPTION_SETUP));
 	RegisterProperty (RF32Modulation              = new UTL_RF32_PR_MODULATION                 (UTL_RF_PR_MODULATION,                  DESCRIPTION_WRITE, maxChannels));
 	RegisterProperty (                              new UTL_RF32_PR_NOISE_MEASURE_READ         (UTL_RF_PR_NOISE_MEASURE_READ,          DESCRIPTION_READ));
 	RegisterProperty (RF32NoiseMeasureSetup       = new UTL_RF32_PR_NOISE_MEASURE_SETUP        (UTL_RF_PR_NOISE_MEASURE_SETUP,         DESCRIPTION_SETUP));
 	RegisterProperty (RF32NoiseSource             = new UTL_RF32_PR_NOISE_SOURCE               (UTL_RF_PR_NOISE_SOURCE,                DESCRIPTION_WRITE_ONLY, maxChannels));
 	RegisterProperty (                              new UTL_RF32_PR_PREPARE                    (UTL_RF_PR_PREPARE,                     DESCRIPTION_SETUP_ONLY));
 	RegisterProperty (RF32QuietMode               = new UTL_RF32_PR_QUIET_MODE                 (UTL_RF_PR_QUIET_MODE,                  DESCRIPTION_WRITE));
 	RegisterProperty (RF32ReadCalFactors 			    = new UTL_RF32_PR_READ_CALFACTORS            (UTL_RF_PR_READ_CALFACTORS  ,           DESCRIPTION_WRITE_ONLY)); 
	RegisterProperty (RF32ReadSetup               = new UTL_RF32_PR_READ_SETUP                 (UTL_RF_PR_READ_SETUP,                  DESCRIPTION_SETUP_ONLY));
    RegisterProperty (RF32RecvRXDSA               = new UTL_RF32_PR_RECV_RX_DSA                (UTL_RF_PR_RECV_RX_DSA,              DESCRIPTION_CACHE_ONLY, maxChannels));
    RegisterProperty (                              new UTL_RF32_PR_RECV_RX_DSA_WRITE          (UTL_RF_PR_RECV_RX_DSA_WRITE,           DESCRIPTION_SETUP));
 	RegisterProperty (RF32SetUserCal              = new UTL_RF32_PR_SET_USERCAL                (UTL_RF_PR_SET_USERCAL,                 DESCRIPTION_WRITE)); 
 	RegisterProperty (                              new UTL_RF32_PR_SETUP                      (UTL_RF_PR_SETUP,                       DESCRIPTION_SETUP_ONLY));
 	RegisterProperty (RF32SourceNoiseSetup        = new UTL_RF32_PR_SOURCE_NOISE_SETUP         (UTL_RF_PR_SOURCE_NOISE_SETUP,          DESCRIPTION_WRITE_ONLY, maxChannels));
 	RegisterProperty (RF32SourceSetup             = new UTL_RF32_PR_SOURCE_SETUP               (UTL_RF_PR_SOURCE_SETUP,                DESCRIPTION_SETUP));
 	RegisterProperty (                              new UTL_RF32_PR_START                      (UTL_RF_PR_START,                       DESCRIPTION_SETUP_ONLY));
 	RegisterProperty (RF32Termination             = new UTL_RF32_PR_TERMINATION                (UTL_RF_PR_TERMINATION,                 DESCRIPTION_SETUP_ONLY));
 	RegisterProperty (RF32TimeDomainRead          = new UTL_RF32_PR_TIME_DOMAIN_READ           (UTL_RF_PR_TIME_DOMAIN_READ,            DESCRIPTION_READ));
 	RegisterProperty (RF32TimeDomainReadData      = new UTL_RF32_PR_TIME_DOMAIN_READ_DATA      (UTL_RF_PR_TIME_DOMAIN_READ_DATA,       DESCRIPTION_SETUP));
 	RegisterProperty (RF32ToDSPGainOffset         = new UTL_RF32_PR_TO_DSP_GAIN_OFFSET         (UTL_RF_PR_TO_DSP_GAIN_OFFSET,          DESCRIPTION_SETUP));
 	RegisterProperty (                              new UTL_RF32_PR_USER_MEASURE_READ          (UTL_RF_PR_USER_MEASURE_READ,           DESCRIPTION_READ));
 	RegisterProperty (RF32UserMeasureReadData     = new UTL_RF32_PR_USER_MEASURE_READ_DATA     (UTL_RF_PR_USER_MEASURE_READ_DATA,      DESCRIPTION_SETUP));
 	RegisterProperty (RF32UserMeasureSetup        = new UTL_RF32_PR_USER_MEASURE_SETUP         (UTL_RF_PR_USER_MEASURE_SETUP,          DESCRIPTION_SETUP));
 	RegisterProperty (RF32VectorMeasureReadData   = new UTL_RF32_PR_VECTOR_MEASURE_READ_DATA   (UTL_RF_PR_VECTOR_MEASURE_READ_DATA,    DESCRIPTION_SETUP));
 	RegisterProperty (                              new UTL_RF32_PR_VECTOR_1PORT_MEASURE_READ  (UTL_RF_PR_VECTOR_1PORT_MEASURE_READ,   DESCRIPTION_READ));
 	RegisterProperty (RF32Vector1PortMeasureSetup = new UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP (UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP,  DESCRIPTION_SETUP));
 	RegisterProperty (                              new UTL_RF32_PR_VECTOR_2PORT_MEASURE_READ  (UTL_RF_PR_VECTOR_2PORT_MEASURE_READ,   DESCRIPTION_READ));
 	RegisterProperty (RF32Vector2PortMeasureSetup = new UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP (UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP,  DESCRIPTION_SETUP));
	RegisterProperty (RF32SweptMeasureReadData    = new UTL_RF32_PR_SWEPT_MEASURE_READ_DATA    (UTL_RF_PR_SWEPT_MEASURE_READ_DATA,     DESCRIPTION_SETUP));
	RegisterProperty (                              new UTL_RF32_PR_SWEPT_1PORT_MEASURE_READ   (UTL_RF_PR_SWEPT_1PORT_MEASURE_READ,    DESCRIPTION_READ));
	RegisterProperty (RF32Swept1PortMeasureSetup  = new UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP  (UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP,   DESCRIPTION_SETUP));
	RegisterProperty (                              new UTL_RF32_PR_SWEPT_2PORT_MEASURE_READ   (UTL_RF_PR_SWEPT_2PORT_MEASURE_READ,    DESCRIPTION_READ));
	RegisterProperty (RF32Swept2PortMeasureSetup  = new UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP  (UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP,   DESCRIPTION_SETUP));
	RegisterProperty (RF32SweptFrequencies        = new UTL_RF32_PR_SWEPT_MEASURE_FREQUENCIES  (UTL_RF_PR_SWEPT_MEASURE_FREQUENCIES,   DESCRIPTION_CACHE_ONLY));
	RegisterProperty (RF32SweptNumRequestedFreqs  = new UTL_RF32_PR_SWEPT_NUM_REQUESTED_FREQS  (UTL_RF_PR_SWEPT_NUM_REQUESTED_FREQS,   DESCRIPTION_CACHE_ONLY));

	RegisterProperty (                              new UTL_RF32_PR_OVERLAY_CONTROL            (UTL_RF_PR_OVERLAY_CONTROL,             DESCRIPTION_SETUP_ONLY));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// get_rf32_driver_instance()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern "C" UTL_DRIVER* get_rf32_driver_instance()
{
  if (!RF32DRV)
    RF32DRV = new RF32_DRIVER();
  return RF32DRV;
}

