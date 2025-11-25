/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "rfnh.h"
#include "rfnh_driver.h"
#include "rfnh_properties.h"
#include "include/target_name.h"
#include "nh_synth_io.h"
#include "nh_cpe_io.h"
#include "nh_dig_io.h"
#include "nh_awg_io.h"

#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

bool StartTest=false;

// driver object pointer
RFNH_DRIVER* RFNHDRV = NULL;

// RFNH hardware object pointer
RFNH_HARDWARE* RFNHHW = NULL;

// generic RF driver property manager object pointer
UTL_PROPERTY_MANAGER* RFNHPM = NULL;

// resource manager object pointer
UTL_RESOURCE_MANAGER* RFNHRM = NULL;

UTL_RF_SETUP_MANAGER* RFNHSM = NULL;

UTL_PROPERTY_MANAGER* RFNHDSPPM = NULL;

// delay manager object pointer
UTL_DELAY_MANAGER* RFNHDM = NULL;

// waveform manager object pointer

UTL_WAVEFORM_MANAGER* RFNHWM = NULL;

NightHawkCalTable  * RFNHCAL [RFNH_BRICKS]; 
bool RFNHCAL_loaded [RFNH_BRICKS];  

static UTL_DRIVER::UTL_BOARD_ENTRY_LIST RFNHBoardList;

extern FILE * drvLogFD;
extern int ev_i_am_utlrt;
bool RFNHIsDiag = false;

// property pointers for cache
UTL_RFNH_PR_CONNECTION*                 RFNHConnection              = NULL;
UTL_RFNH_PR_SOURCE_SETUP*               RFNHSourceSetup             = NULL;
UTL_RFNH_PR_SOURCE_LEVEL_OFFSET *       RFNHSourceLevelOffset       = NULL;
UTL_RFNH_PR_MODULATION*                 RFNHModulation              = NULL;
UTL_RFNH_PR_AVERAGE_MODE*                RFNHAverageMode            = NULL;
UTL_RFNH_PR_AVERAGES*                    RFNHAverages               = NULL;
UTL_RFNH_PR_BIN*                         RFNHBin                    = NULL;
UTL_RFNH_PR_CARRIER*                     RFNHCarrier                = NULL;
UTL_RFNH_PR_CONVERTER_RATE*              RFNHConverterRate          = NULL;
UTL_RFNH_PR_DECIMATION_RATIO*            RFNHDecimationRatio        = NULL;
UTL_RFNH_PR_DIG_FILTER_FREQUENCY*        RFNHDigFilterFrequency     = NULL;
UTL_RFNH_PR_SOURCE_FILTER_FREQUENCY*     RFNHSrcFilterFrequency     = NULL;
UTL_RFNH_PR_DIG_IF_FREQUENCY*            RFNHDigIFFrequency         = NULL;
UTL_RFNH_PR_DIG_LO_FREQUENCY*            RFNHDigLOFrequency         = NULL;
UTL_RFNH_PR_DIPLEXER_FREQUENCY*          RFNHDiplexerFrequency      = NULL;
UTL_RFNH_PR_DOWN_CONVERSION*             RFNHDownConversion         = NULL;
UTL_RFNH_PR_DUT_GAIN*                    RFNHDUTGain                = NULL;
UTL_RFNH_PR_FILTER_FREQUENCY*            RFNHFilterFrequency        = NULL;
UTL_RFNH_PR_FILTER_TYPE*                 RFNHFilterType             = NULL;
UTL_RFNH_PR_FREQUENCY_TONE_1*            RFNHFrequencyTone1         = NULL;
UTL_RFNH_PR_DSA1_TONE_1*            		 RFNHDSA1Tone1         			= NULL;
UTL_RFNH_PR_DSA1_TONE_2*            		 RFNHDSA1Tone2         		  = NULL;
UTL_RFNH_PR_DSA2_TONE_1*            		 RFNHDSA2Tone1         			= NULL;
UTL_RFNH_PR_DSA2_TONE_2*            		 RFNHDSA2Tone2         		  = NULL;
UTL_RFNH_PR_DSA3_TONE_1*            		 RFNHDSA3Tone1         			= NULL;
UTL_RFNH_PR_DSA3_TONE_2*            		 RFNHDSA3Tone2         		  = NULL;
UTL_RFNH_PR_FREQUENCY_TYPE*              RFNHFrequencyType          = NULL;
UTL_RFNH_PR_HARMONIC*                    RFNHHarmonic               = NULL;
UTL_RFNH_PR_IF_FREQUENCY*                RFNHIFFrequency            = NULL;
UTL_RFNH_PR_IF_GAIN*                     RFNHIFGain                 = NULL;
UTL_RFNH_PR_IF_OUTPUT*                   RFNHIFOutput               = NULL;
UTL_RFNH_PR_IF_OUTPUT_PATH*              RFNHIFOutputPath           = NULL;
UTL_RFNH_PR_IF_RESPONSE*                 RFNHIFResponse             = NULL;
UTL_RFNH_PR_DUT_CLK_SETUP*               RFNHDutClk                 = NULL;
UTL_RFNH_PR_PHASE_NOISE_OPTIMIZATION*    RFNHPhaseNoiseOpt          = NULL;
UTL_RFNH_PR_INVALID_MEASURE_VALUE*       RFNHInvalidMeasureValue    = NULL;
UTL_RFNH_PR_LEVEL_TONE_1 *               RFNHLevelTone1             = NULL;
UTL_RFNH_PR_LO_OFFSET *                  RFNHLOOffset               = NULL;
UTL_RFNH_PR_LOW_SAMPLING*                RFNHLowSampling            = NULL;
UTL_RFNH_PR_MEASURE_FREQUENCY*           RFNHMeasureFrequency       = NULL;
UTL_RFNH_PR_MEASURE_LEVEL*               RFNHMeasureLevel           = NULL;
UTL_RFNH_PR_MEASURE_LEVEL_OFFSET*        RFNHMeasureLevelOffset     = NULL;
UTL_RFNH_PR_MEASURE_MODE *               RFNHMeasureMode            = NULL;
UTL_RFNH_PR_NOMINAL_CAL_FACTOR*          RFNHNominalCalFactor       = NULL;
UTL_RFNH_PR_OCCUPIED_BANDWIDTH*          RFNHOccupiedBandwidth      = NULL;
UTL_RFNH_PR_PATH_MODE*                   RFNHPathMode               = NULL;
UTL_RFNH_PR_POWER*                       RFNHPower                  = NULL;
UTL_RFNH_PR_PRECISION *                  RFNHPrecision              = NULL;
UTL_RFNH_PR_QUIET_MODE*                  RFNHQuietMode              = NULL;
UTL_RFNH_PR_RECEIVE_PATH *               RFNHReceivePath            = NULL;
UTL_RFNH_PR_RESOLUTION_BANDWIDTH*        RFNHResolutionBandwidth    = NULL;
UTL_RFNH_PR_RF_GAIN *                    RFNHRFGain                 = NULL;
UTL_RFNH_PR_RF_CALFACTOR *               RFNHRFCalfactor            = NULL;
UTL_RFNH_PR_SAMPLE_RATE*                 RFNHSampleRate             = NULL;
UTL_RFNH_PR_SEQUENCE_MODE*               RFNHSequenceMode           = NULL;
UTL_RFNH_PR_SLICE_SAMPLES*               RFNHSliceSamples           = NULL;
UTL_RFNH_PR_SOURCE_PATH *                RFNHSourcePath             = NULL;

UTL_RFNH_PR_TIME_DOMAIN_READ_DATA*       RFNHTimeDomainReadData     = NULL;
UTL_RFNH_PR_TIME_DOMAIN_READ*            RFNHTimeDomainRead         = NULL;
UTL_RFNH_PR_INTEGER_TIME_DOMAIN_READ*    RFNHIntegerTimeDomainRead = NULL;
UTL_RFNH_PR_SAMPLES *                    RFNHSamples                = NULL;
UTL_RFNH_PR_LOOPS *                      RFNHLoops                  = NULL;
UTL_RFNH_PR_DIG_MEASURE_SETUP *          RFNHDigMeasureSetup        = NULL;
UTL_RFNH_PR_MEASURE_SETUP *              RFNHMeasureSetup           = NULL;
UTL_RFNH_PR_USER_MEASURE_READ_DATA *     RFNHUserMeasureReadData    = NULL;
UTL_RFNH_PR_USER_MEASURE_SETUP *         RFNHUserMeasureSetup       = NULL;
UTL_RFNH_PR_FREQUENCY_DOMAIN_READ *      RFNHFrequencyDomainRead    = NULL;
UTL_RFNH_PR_FREQUENCY_DOMAIN_READ_DATA * RFNHFrequencyDomainReadData= NULL;
UTL_RFNH_PR_SYNC_MODE *                  RFNHSyncMode               = NULL;
UTL_RFNH_PR_LO_FREQUENCY *               RFNHLOFrequency            = NULL;
UTL_RFNH_PR_MEASURE_PERFORMANCE *        RFNHMeasurePerformance     = NULL;
UTL_RFNH_PR_TERMINATION *                RFNHTermination            = NULL;
UTL_RFNH_PR_TO_DSP_GAIN_OFFSET*          RFNHDSPGainOffsetSetup     = NULL;
UTL_RFNH_PR_READ_CALFACTORS*          	 RFNHReadCalFactors         = NULL;
UTL_RFNH_PR_IF_OUTPUT_SETUP*			 RFNHIFOutputSetup			= NULL;
//BOB_GDT UTL_RFNH_PR_SRC_GDT_HOOK*                RFNHSrcGDTHook             = NULL;

/*****************************************
 * RFNH_DRIVER::RFNH_DRIVER
 ****************************************/
RFNH_DRIVER::RFNH_DRIVER() : UTL_DRIVER(RFNH_NAME, RFNH_GENERIC_NAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL) 
{
  RFNHHW = NULL;

  if(getenv("RFNH_DEBUG_PWRUP"))  RFNH_DEBUG_PWRUP = true;
  else RFNH_DEBUG_PWRUP = false;
  setLogFileName("rfnh");
  logStatus("IN: RFNH_DRIVER constructor");
  // register all supported hardware types
  HWTypeRFNH = RegisterHardwareType(UTL_NH_HWTYPE_RFNH);
  logStatus("IN: RFNH_DRIVER after RegisterHardwareType");
  RFNHPM=GetPropertyManager();
  RFNHRM = UTL_RESOURCE_MANAGER::instance();
  RFNHSM=UTL_RF_SETUP_MANAGER::GetRFSetupManager();
  // generic DSP driver property manager object pointer
  RFNHDSPPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp");
  // waveform manager object pointer
  RFNHWM  = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  // delay manager object pointer
  RFNHDM = UTL_DELAY_MANAGER::GetDelayManager();
  logStatus("END: RFNH_DRIVER constructor");

}

/*****************************************
 * RFNH_DRIVER::SetBoardIDs
 ****************************************/
void RFNH_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool& OkayToUnload)
{
	OkayToUnload = true;

	std::string const &systemType(Core::TesterBusIf().getSystemConfiguratorName());
	logStatus("IN: SetBoardIDS. systemType=%s",systemType.c_str());

  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_NIGHTHAWK);

  if (OkayToUnload) {
    logStatus("SetBoardIDs: OkayToUnload true, no Nighthawk boards found. lets get out");
    return;
  }
	if ( NULL == RFNHHW ) {
		RFNHHW = new RFNH_HARDWARE();
	}

  Core::TesterBusIf testerBusIf;
  Core::TesterBus::InstrumentTable      &instTable  (Core::TesterBus::InstrumentTable::getInstrumentTable() );
  Core::TesterBus::InstrumentTable::InstrBaseList const &instruments( instTable.getInstruments() );
  Cosmos::BitMask const &nhSlots(instTable.getLabeledSlots(BOARD_NAME_NIGHTHAWK)); // available only after testerBusIf.initBus()
  for ( Core::TesterBus::InstrumentTable::InstrBaseList::const_iterator itrInstr(instruments.begin()), iEnd(instruments.end()); itrInstr != iEnd; ++itrInstr ) {
    Core::InstrumentBase *const instBase( *itrInstr );
    Core::InstrumentId const &instID(instBase->getId());

    std::string const &boardName(instID.getName());
    if (!boardName.compare(BOARD_NAME_NIGHTHAWK))
    {
      int	slot(instBase->getSlotId());
      std::string const& partNumber(instID.partNum());
      // SPR188783 and SPR188785
      unsigned short PNprefix(0); // Default to 0 if exception translating part number
      unsigned short PNnumber(0); // Default to 0 if exception translating part number
      try {
          std::string::size_type sz;
          PNprefix = std::stoi (partNumber,&sz);
          PNnumber = std::stoi(partNumber.substr(sz+1,std::string::npos));
      }
      catch (...) {}
      unsigned short const	PNvariation(atoi(instID.variationId().c_str()));
      unsigned int			serial(atol(instID.serialNum().c_str()));

      std::string const& revision(instID.revisionId());
      char revNum[3] = {'\0', '\0', '\0' };
      strncpy(revNum, revision.c_str(), 2);
      unsigned short const	PNrevision(((revNum[0] << 8) & 0xFF00) + (revNum[1] & 0x00FF));

			BoardPartInfo   boardInfo;
			boardInfo.pfx   = PNprefix;
			boardInfo.id    = PNnumber;
			boardInfo.var   = PNvariation;
			boardInfo.rev   = PNrevision;
			boardInfo.serNum = serial;

      logStatus("     Slot # %3d  : board name %-20s : P/N %-14s : var %3d : rev %-3s / %4X : S/N %8d\n", 
                slot, boardName.c_str(), partNumber.c_str(), PNvariation, revision.c_str(), PNrevision, serial);

      if (nhSlots[slot])
      {
        RFNHHW->AddHardware(boardName, slot, boardInfo);
      }
    }
  }
}

/*****************************************
 * RFNH_DRIVER::ProcessEvent
 ****************************************/
void RFNH_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
  logStatus("IN: ProcessEvent");
  switch (driver_event)
  {
    case UTL_DRIVER_EVENT_PROGRAM_PINMAP:  
      logStatus("    UTL_DRIVER_EVENT_PROGRAM_PINMAP");
      break;     

    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:  
      logStatus("    UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD");     
      break;

    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
      break; 

    case UTL_DRIVER_EVENT_PROGRAM_START: 
      incLogTestCount();                                           
      logStatus("    UTL_DRIVER_EVENT_PROGRAM_START");     
      StartTest=true;
      SRC_IO::StartTest();
      RECV_IO::StartTest();
      break;

    case UTL_DRIVER_EVENT_END_OF_TEST:            
      logStatus("    UTL_DRIVER_EVENT_END_OF_TEST"); 
      SYN_IO::EndOfTest(); 
	  if (drvLogFD != NULL)
	  {
		  fprintf(drvLogFD,"\n\n*************************************** NEW TEST ***************************************\n\n");
		  fflush(drvLogFD);  
	  }
      SRC_IO::EndTest();
      RECV_IO::EndTest();
      break;

    case UTL_DRIVER_EVENT_POWER_CYCLED:
      logStatus("    UTL_DRIVER_EVENT_POWER_CYCLED"); 
      CPE_IO::DUTPowerCycled();
      break;

    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       
      logStatus("    UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD"); 
	  
      break;

    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
      logStatus("    UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD");    
	    RFNHHW->Initialize();
      //BOBInitializeEntirePropertyCache (); 
      break;

    case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     
      logStatus("    UTL_DRIVER_GLOBAL_STORED_STATE_OPENED");     
      break;

    case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   
      logStatus("    UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED");     
      break;

    case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     
      logStatus("    UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED");     
      break;

  case UTL_DRIVER_EVENT_POST_INITIALIZE:
    break;
    default:    
      break;
  }
}

/*****************************************
 * RFNH_DRIVER::~RFNH_DRIVER
 ****************************************/
RFNH_DRIVER::~RFNH_DRIVER()
{
  // delete hardware object
  if (RFNHHW != NULL)
    delete RFNHHW;
}

/*************************************************
 * RFNH::Initialize()
 *****************************************************/
void RFNH_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
  if(RFNH_DEBUG_PWRUP) logStatus("IN: RFNH_DRIVER::Initialize mode=%d",driver_mode);

  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty()){
    logStatus("    no tester Type");
    return; // no tester type found (when no user_config)
  }

  if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {
    // Register the resource descriptor:
    UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DESCRIPTOR(UTL_NH_HWTYPE_RFNH, MAX_NH_RESOURCES_PER_BRICK, 1, 1, EVc_AnalogPin, PINTYPE_RF_PIN ));
    UTL_RESOURCE_BOARD_INFO	boardInfo;
    boardInfo.HardwareType = HWTypeRFNH;
    boardInfo.BoardName = BOARD_NAME_NIGHTHAWK;
    boardInfo.PartNumber = "979-1455";
    boardInfo.Revision = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 0xff;
    rsrc->SetPrefix("RF");
    rsrc->AddHardwareType(HWTypeRFNH, boardInfo);
    RegisterResource(rsrc);
    if(RFNH_DEBUG_PWRUP)
      logStatus("IN: RFNH_DRIVER::Initialize mode=%d testerType=%s",driver_mode,testerType.c_str());
  }

  int maxResourcesPerBucket(MAX_NH_RESOURCES_PER_BRICK * MAX_NH_BRICK_PER_BUCKET);
  RegisterAppsProperties(maxResourcesPerBucket);

  // Register autocal loadboard properties only if there are no other RF drivers installed,
  // otherwise the old and new RFAutocal support will collide.
  // We only need RFAutocal props registered here for the manufacturing config and fixture
  if (RFNHPM->GetRegisteredDrivers().size() == 1);
  RegisterAutoCalProperties(maxResourcesPerBucket); 

  RFNHIsDiag = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG;
  if (RFNHIsDiag){
    logStatus("    IsDiag");
    RegisterDiagProperties(maxResourcesPerBucket);
  }

  if(RFNHHW)
    RFNHHW->Initialize(true);
  
 //	register the GDT instrument for the hardware type
 //	RegisterGDTInstrument( new UTL_RFNH_GDT_Instrument( HWTypeRFNH ) );
}



/*************************************************
 * RFNH_DRIVER::InitializeEntirePropertyCache
 ***********************************************/
void RFNH_DRIVER::InitializeEntirePropertyCache ()
{
  for (short id = 0 ; id < GetPropertiesNum() ; id++){
    if (GetProperty (id))
      GetProperty(id)->InitializeCache();
  }
  SET_CACHE_8(RFNHInvalidMeasureValue,1,2e33);
}

/************************************************
 *  get_rfnh_driver_instance()
 **************************************************/
extern "C" UTL_DRIVER* get_rfnh_driver_instance()
{
  if (!RFNHDRV)
    RFNHDRV = new RFNH_DRIVER();
  return RFNHDRV;
}

/*****************************************************
 * RFNH_DRIVER::RegisterAppsProperties()
 **************************************************/
void RFNH_DRIVER::RegisterAppsProperties(int maxChannels)
{
  logStatus("RegisterAppsProperties");

  // define descriptions
  const UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE      = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ);
  const UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE_ONLY = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
  const UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE);
  const UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ_ONLY  = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE);
  const UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP      = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ);
  const UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP_ONLY = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
  const UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE      = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
  const UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE_ONLY = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ);
	const UTL_PROPERTY_DESCRIPTION DESCRIPTION_NO_SUPPORT = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);

  // register cache only properties
  RegisterProperty (                            new UTL_RFNH_PR_INITIALIZE              (UTL_RF_PR_INITIALIZE,              DESCRIPTION_WRITE));
  RegisterProperty (RFNHSourceSetup           = new UTL_RFNH_PR_SOURCE_SETUP            (UTL_RF_PR_SOURCE_SETUP,            DESCRIPTION_SETUP));
  RegisterProperty (                            new UTL_RFNH_PR_SETUP                   (UTL_RF_PR_SETUP,                   DESCRIPTION_SETUP_ONLY));

  // register struct pinml, int pinml or read only properties
  // register cache only properties
  RegisterProperty (RFNHConnection            = new UTL_RFNH_PR_CONNECTION              (UTL_RF_PR_CONNECTION,              DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHSourceLevelOffset     = new UTL_RFNH_PR_SOURCE_LEVEL_OFFSET     (UTL_RF_PR_SOURCE_LEVEL_OFFSET,     DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHModulation            = new UTL_RFNH_PR_MODULATION              (UTL_RF_PR_MODULATION,              DESCRIPTION_WRITE, maxChannels));

  RegisterProperty (RFNHAverageMode           = new UTL_RFNH_PR_AVERAGE_MODE            (UTL_RF_PR_AVERAGE_MODE,            DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHAverages              = new UTL_RFNH_PR_AVERAGES                (UTL_RF_PR_AVERAGES,                DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHBin                   = new UTL_RFNH_PR_BIN                     (UTL_RF_PR_BIN,                     DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHCarrier               = new UTL_RFNH_PR_CARRIER                 (UTL_RF_PR_CARRIER,                 DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHConverterRate         = new UTL_RFNH_PR_CONVERTER_RATE          (UTL_RF_PR_CONVERTER_RATE,          DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHDecimationRatio       = new UTL_RFNH_PR_DECIMATION_RATIO        (UTL_RF_PR_DECIMATION_RATIO,        DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHDigFilterFrequency    = new UTL_RFNH_PR_DIG_FILTER_FREQUENCY    (UTL_RF_PR_DIG_FILTER_FREQUENCY,    DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHDigIFFrequency        = new UTL_RFNH_PR_DIG_IF_FREQUENCY        (UTL_RF_PR_DIG_IF_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHDigLOFrequency        = new UTL_RFNH_PR_DIG_LO_FREQUENCY        (UTL_RF_PR_DIG_LO_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHDiplexerFrequency     = new UTL_RFNH_PR_DIPLEXER_FREQUENCY      (UTL_RF_PR_DIPLEXER_FREQUENCY,      DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHDownConversion        = new UTL_RFNH_PR_DOWN_CONVERSION         (UTL_RF_PR_DOWN_CONVERSION,         DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHDUTGain               = new UTL_RFNH_PR_DUT_GAIN                (UTL_RF_PR_DUT_GAIN,                DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHFilterFrequency       = new UTL_RFNH_PR_FILTER_FREQUENCY        (UTL_RF_PR_FILTER_FREQUENCY,        DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHFilterType            = new UTL_RFNH_PR_FILTER_TYPE             (UTL_RF_PR_FILTER_TYPE,             DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHFrequencyTone1        = new UTL_RFNH_PR_FREQUENCY_TONE_1        (UTL_RF_PR_FREQUENCY_TONE_1,        DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHDSA1Tone1        			= new UTL_RFNH_PR_DSA1_TONE_1        			(UTL_RF_PR_DSA1_TONE_1,        			DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHDSA1Tone2       			= new UTL_RFNH_PR_DSA1_TONE_2        			(UTL_RF_PR_DSA1_TONE_2,        			DESCRIPTION_CACHE, maxChannels));
	RegisterProperty (RFNHDSA2Tone1        			= new UTL_RFNH_PR_DSA2_TONE_1        			(UTL_RF_PR_DSA2_TONE_1,        			DESCRIPTION_CACHE, maxChannels));
	RegisterProperty (RFNHDSA2Tone2        			= new UTL_RFNH_PR_DSA2_TONE_2        			(UTL_RF_PR_DSA2_TONE_2,        			DESCRIPTION_CACHE, maxChannels));
	RegisterProperty (RFNHDSA3Tone1        			= new UTL_RFNH_PR_DSA3_TONE_1        			(UTL_RF_PR_DSA3_TONE_1,        			DESCRIPTION_CACHE, maxChannels));
	RegisterProperty (RFNHDSA3Tone2        			= new UTL_RFNH_PR_DSA3_TONE_2        			(UTL_RF_PR_DSA3_TONE_2,        			DESCRIPTION_CACHE, maxChannels));


  RegisterProperty (RFNHFrequencyType         = new UTL_RFNH_PR_FREQUENCY_TYPE          (UTL_RF_PR_FREQUENCY_TYPE,          DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHHarmonic              = new UTL_RFNH_PR_HARMONIC                (UTL_RF_PR_HARMONIC,                DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHIFFrequency           = new UTL_RFNH_PR_IF_FREQUENCY            (UTL_RF_PR_IF_FREQUENCY,            DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHIFGain                = new UTL_RFNH_PR_IF_GAIN                 (UTL_RF_PR_IF_GAIN,                 DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHIFOutput              = new UTL_RFNH_PR_IF_OUTPUT               (UTL_RF_PR_IF_OUTPUT,               DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHIFOutputPath          = new UTL_RFNH_PR_IF_OUTPUT_PATH          (UTL_RF_PR_IF_OUTPUT_PATH,          DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHIFResponse            = new UTL_RFNH_PR_IF_RESPONSE             (UTL_RF_PR_IF_RESPONSE,             DESCRIPTION_CACHE));
  RegisterProperty (RFNHDutClk                = new UTL_RFNH_PR_DUT_CLK_SETUP           (UTL_RF_PR_DUT_CLK_SETUP,           DESCRIPTION_SETUP));
  RegisterProperty (RFNHPhaseNoiseOpt         = new UTL_RFNH_PR_PHASE_NOISE_OPTIMIZATION  (UTL_RF_PR_PHASE_NOISE_OPTIMIZATION, DESCRIPTION_WRITE_ONLY, maxChannels));
 
  RegisterProperty (RFNHInvalidMeasureValue   = new UTL_RFNH_PR_INVALID_MEASURE_VALUE   (UTL_RF_PR_INVALID_MEASURE_VALUE,   DESCRIPTION_WRITE, maxChannels));

  RegisterProperty (RFNHLevelTone1            = new UTL_RFNH_PR_LEVEL_TONE_1            (UTL_RF_PR_LEVEL_TONE_1,            DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHLOOffset              = new UTL_RFNH_PR_LO_OFFSET               (UTL_RF_PR_LO_OFFSET,               DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHLoops                 = new UTL_RFNH_PR_LOOPS                   (UTL_RF_PR_LOOPS,                   DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHLowSampling           = new UTL_RFNH_PR_LOW_SAMPLING            (UTL_RF_PR_LOW_SAMPLING,            DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHMeasureFrequency      = new UTL_RFNH_PR_MEASURE_FREQUENCY       (UTL_RF_PR_MEASURE_FREQUENCY,       DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHMeasureLevel          = new UTL_RFNH_PR_MEASURE_LEVEL           (UTL_RF_PR_MEASURE_LEVEL,           DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHMeasureLevelOffset    = new UTL_RFNH_PR_MEASURE_LEVEL_OFFSET    (UTL_RF_PR_MEASURE_LEVEL_OFFSET,    DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHMeasureMode           = new UTL_RFNH_PR_MEASURE_MODE            (UTL_RF_PR_MEASURE_MODE,            DESCRIPTION_CACHE, maxChannels));

  RegisterProperty (RFNHNominalCalFactor      = new UTL_RFNH_PR_NOMINAL_CAL_FACTOR      (UTL_RF_PR_NOMINAL_CAL_FACTOR,      DESCRIPTION_CACHE_ONLY));

  RegisterProperty (RFNHOccupiedBandwidth     = new UTL_RFNH_PR_OCCUPIED_BANDWIDTH      (UTL_RF_PR_OCCUPIED_BANDWIDTH,      DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHPathMode              = new UTL_RFNH_PR_PATH_MODE               (UTL_RF_PR_PATH_MODE,               DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHPower                 = new UTL_RFNH_PR_POWER                   (UTL_RF_PR_POWER,                   DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHPrecision             = new UTL_RFNH_PR_PRECISION               (UTL_RF_PR_PRECISION,               DESCRIPTION_CACHE, maxChannels));

  RegisterProperty (RFNHQuietMode             = new UTL_RFNH_PR_QUIET_MODE              (UTL_RF_PR_QUIET_MODE,              DESCRIPTION_WRITE));

  RegisterProperty (RFNHReceivePath           = new UTL_RFNH_PR_RECEIVE_PATH            (UTL_RF_PR_RECEIVE_PATH,            DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHResolutionBandwidth   = new UTL_RFNH_PR_RESOLUTION_BANDWIDTH    (UTL_RF_PR_RESOLUTION_BANDWIDTH,    DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHRFGain                = new UTL_RFNH_PR_RF_GAIN                 (UTL_RF_PR_RF_GAIN,                 DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHRFCalfactor           = new UTL_RFNH_PR_RF_CALFACTOR            (UTL_RF_PR_RF_CALFACTOR,            DESCRIPTION_CACHE, maxChannels));

  RegisterProperty (RFNHSampleRate            = new UTL_RFNH_PR_SAMPLE_RATE             (UTL_RF_PR_SAMPLE_RATE,             DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHSamples               = new UTL_RFNH_PR_SAMPLES                 (UTL_RF_PR_SAMPLES,                 DESCRIPTION_CACHE, maxChannels));

  RegisterProperty (RFNHSequenceMode          = new UTL_RFNH_PR_SEQUENCE_MODE           (UTL_RF_PR_SEQUENCE_MODE,           DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHSliceSamples          = new UTL_RFNH_PR_SLICE_SAMPLES           (UTL_RF_PR_SLICE_SAMPLES,           DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHSourcePath            = new UTL_RFNH_PR_SOURCE_PATH             (UTL_RF_PR_SOURCE_PATH,             DESCRIPTION_CACHE, maxChannels));
  RegisterProperty (RFNHSyncMode              = new UTL_RFNH_PR_SYNC_MODE               (UTL_RF_PR_SYNC_MODE,               DESCRIPTION_CACHE_ONLY));


  RegisterProperty (                            new UTL_RFNH_PR_PREPARE                 (UTL_RF_PR_PREPARE,                 DESCRIPTION_SETUP_ONLY));
  RegisterProperty (                            new UTL_RFNH_PR_START                   (UTL_RF_PR_START,                   DESCRIPTION_SETUP_ONLY));


  // register struct pinml, int pinml or read only properties
  RegisterProperty (RFNHTimeDomainReadData      = new UTL_RFNH_PR_TIME_DOMAIN_READ_DATA      (UTL_RF_PR_TIME_DOMAIN_READ_DATA,       DESCRIPTION_SETUP));
  RegisterProperty (RFNHTimeDomainRead          = new UTL_RFNH_PR_TIME_DOMAIN_READ           (UTL_RF_PR_TIME_DOMAIN_READ,            DESCRIPTION_READ));
  RegisterProperty (RFNHIntegerTimeDomainRead  = new UTL_RFNH_PR_INTEGER_TIME_DOMAIN_READ  (UTL_RF_PR_INTEGER_TIME_DOMAIN_READ,   DESCRIPTION_READ));
  RegisterProperty (RFNHDigMeasureSetup         = new UTL_RFNH_PR_DIG_MEASURE_SETUP          (UTL_RF_PR_DIG_MEASURE_SETUP,           DESCRIPTION_SETUP));
  RegisterProperty (RFNHMeasureSetup            = new UTL_RFNH_PR_MEASURE_SETUP              (UTL_RF_PR_MEASURE_SETUP,               DESCRIPTION_SETUP));
  RegisterProperty (                              new UTL_RFNH_PR_MEASURE_READ               (UTL_RF_PR_MEASURE_READ,                DESCRIPTION_READ, maxChannels));

  RegisterProperty (                              new UTL_RFNH_PR_USER_MEASURE_READ          (UTL_RF_PR_USER_MEASURE_READ,           DESCRIPTION_READ));
  RegisterProperty (RFNHUserMeasureReadData     = new UTL_RFNH_PR_USER_MEASURE_READ_DATA     (UTL_RF_PR_USER_MEASURE_READ_DATA,      DESCRIPTION_SETUP));
  RegisterProperty (RFNHUserMeasureSetup        = new UTL_RFNH_PR_USER_MEASURE_SETUP         (UTL_RF_PR_USER_MEASURE_SETUP,          DESCRIPTION_SETUP));
  RegisterProperty (RFNHFrequencyDomainRead     = new UTL_RFNH_PR_FREQUENCY_DOMAIN_READ      (UTL_RF_PR_FREQUENCY_DOMAIN_READ,       DESCRIPTION_READ));
  RegisterProperty (RFNHFrequencyDomainReadData = new UTL_RFNH_PR_FREQUENCY_DOMAIN_READ_DATA (UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA,  DESCRIPTION_SETUP));
  RegisterProperty (RFNHLOFrequency             = new UTL_RFNH_PR_LO_FREQUENCY               (UTL_RF_PR_LO_FREQUENCY,                DESCRIPTION_WRITE_ONLY, maxChannels));
  RegisterProperty (                              new UTL_RFNH_PR_MEASURE_START              (UTL_RF_PR_MEASURE_START,               DESCRIPTION_SETUP));
  RegisterProperty (RFNHMeasurePerformance      = new UTL_RFNH_PR_MEASURE_PERFORMANCE        (UTL_RF_PR_MEASURE_PERFORMANCE,         DESCRIPTION_CACHE_ONLY));


  RegisterProperty (RFNHSrcDsa1                 = new UTL_RFNH_PR_NH_SRC_DSA_ONE             (UTL_RF_PR_NH_SRC_DSA_ONE,              DESCRIPTION_CACHE_ONLY, maxChannels));
  RegisterProperty (RFNHSrcDsa2                 = new UTL_RFNH_PR_NH_SRC_DSA_TWO             (UTL_RF_PR_NH_SRC_DSA_TWO,              DESCRIPTION_CACHE_ONLY, maxChannels));
  RegisterProperty (RFNHRecvSrcDsa               = new UTL_RFNH_PR_NH_RECV_SRC_DSA            (UTL_RF_PR_NH_RECV_SRC_DSA,              DESCRIPTION_CACHE_ONLY, maxChannels));


  RegisterProperty (RFNHRecvRXDsa               = new UTL_RFNH_PR_NH_RECV_RX_DSA             (UTL_RF_PR_RECV_RX_DSA,                 DESCRIPTION_CACHE_ONLY, maxChannels));
  RegisterProperty (RFNHRecvIFDsa               = new UTL_RFNH_PR_NH_RECV_IF_DSA             (UTL_RF_PR_RECV_IF_DSA,                 DESCRIPTION_CACHE_ONLY, maxChannels));
  RegisterProperty (RFNHTermination             = new UTL_RFNH_PR_TERMINATION                (UTL_RF_PR_TERMINATION,                 DESCRIPTION_SETUP_ONLY));
  RegisterProperty (RFNHReadCalFactors          = new UTL_RFNH_PR_READ_CALFACTORS            (UTL_RF_PR_READ_CALFACTORS,             DESCRIPTION_WRITE));
  RegisterProperty (                              new UTL_RFNH_PR_READ_IF_CALFACTORS         (UTL_RF_PR_READ_IF_CALFACTORS,          DESCRIPTION_READ, maxChannels));

  // register struct pinml, int pinml or read only properties
  RegisterProperty (RFNHIFOutputSetup           = new UTL_RFNH_PR_IF_OUTPUT_SETUP            (UTL_RF_PR_IF_OUTPUT_SETUP,             DESCRIPTION_SETUP));

#ifdef BOB
  RegisterProperty (                              new UTL_RF32_PR_INITIALIZE                 (UTL_RF_PR_INITIALIZE,                  DESCRIPTION_WRITE));

  RegisterProperty (RF32SourceSetup             = new UTL_RF32_PR_SOURCE_SETUP               (UTL_RF_PR_SOURCE_SETUP,                DESCRIPTION_SETUP));
  RegisterProperty (                              new UTL_RF32_PR_TERMINATION                (UTL_RF_PR_TERMINATION,                 DESCRIPTION_SETUP_ONLY));
#endif


// unused S-Type Properties
 RegisterProperty (new UTL_RFNH_PR_MODIFY_CAL_FILE    (UTL_RF_PR_MODIFY_CAL_FILE,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ)));

 RegisterProperty(                          new UTL_RFNH_PR_DRIVER                     (UTL_RF_PR_DRIVER,                      DESCRIPTION_WRITE)); 
 RegisterProperty(                          new UTL_RFNH_PR_NH_DSP_CALFACTOR_DATA      (UTL_RF_PR_DSP_CALFACTOR_DATA,          DESCRIPTION_WRITE)); 
 RegisterProperty (RFNHDSPGainOffsetSetup = new UTL_RFNH_PR_TO_DSP_GAIN_OFFSET         (UTL_RF_PR_TO_DSP_GAIN_OFFSET,          DESCRIPTION_SETUP));
 RegisterProperty (RFNHSrcFilterFrequency    = new UTL_RFNH_PR_SOURCE_FILTER_FREQUENCY (UTL_RF_PR_SOURCE_FILTER_FREQUENCY, DESCRIPTION_CACHE_ONLY, maxChannels));

 //BOB_GDT  RegisterProperty ( new UTL_RFNH_PR_SRC_GDT_HOOK  (UTL_RF_PR_SRC_GDT_HOOK, DESCRIPTION_WRITE));
}



void UTL_RFNH_PR_NH_DSP_CALFACTOR_DATA::Write(const UTL_GENERIC_STRUCT &value)
{
    const UTL_RF_DSP_CALFACTOR_DATA_STRUCT& st = (const UTL_RF_DSP_CALFACTOR_DATA_STRUCT&)value;
    
    st.Valid=false;
    if(st.Brick != 1 &&  st.Brick !=2){
      return;
    }
    if(RFNHCAL_loaded[st.Brick-1] == false){
      return;
    }
    
    if(st.Task == UTL_RF_DSP_CALFACTOR_DATA_GET_AWG_CAL_TASK){
      if(st.NumElements != 4)
	return;
      if(st.AWGAdcSlope==NULL ||  st.AWGAdcIntercept==NULL ||  st.AWGmDacOffsetSlope==NULL || st.AWGmDacOffsetIntercept==NULL ||
	 st.AWGmDacAmpSlope==NULL || st.AWGmDacAmpIntercept==NULL || st.AWGoDacSlopez==NULL || st.AWGoDacInterceptz==NULL || st.AWGIQSkew==NULL){
	return;
      }
      *st.AWGAdcSlope = RFNHCAL[st.Brick-1]->Awg.GetCalAdcSlope();
      *st.AWGAdcIntercept = RFNHCAL[st.Brick-1]->Awg.GetCalAdcIntercept();
      for(int chan =0; chan <4; chan++){
	RFNHCAL[st.Brick-1]->Awg.GetCalFactors(chan,st.AWGmDacOffsetSlope[chan],st.AWGmDacOffsetIntercept[chan],
					  st.AWGmDacAmpSlope[chan], st.AWGmDacAmpIntercept[chan], 
					  st.AWGoDacSlopez[chan], st.AWGoDacInterceptz[chan]);
      }
      st.AWGIQSkew[0] = RFNHCAL[st.Brick-1]->Mod.GetAvgIqSkew(true); // IQ_FILTER_BYPASS
      st.AWGIQSkew[1] = RFNHCAL[st.Brick-1]->Mod.GetAvgIqSkew(false); // IQ_FILTER_50MHZ
      
      *st.CalFileVersion = RFNHCAL[st.Brick-1]->GetCalFileVersion();
      if(*st.CalFileVersion >2){
	static bool flag=true;
	//while(flag);
	RFNHCAL[st.Brick-1]->Awg.GetCurrentDacCoefficients(0,st.AWGCurrentDacCoefficientsChan1 );
	RFNHCAL[st.Brick-1]->Awg.GetCurrentDacCoefficients(1,st.AWGCurrentDacCoefficientsChan2 );
	RFNHCAL[st.Brick-1]->Awg.GetCurrentDacCoefficients(2,st.AWGCurrentDacCoefficientsChan3 );
	RFNHCAL[st.Brick-1]->Awg.GetCurrentDacCoefficients(3,st.AWGCurrentDacCoefficientsChan4 );
      }

      st.Valid=true;
      return;
    }else if (st.Task == UTL_RF_DSP_CALFACTOR_DATA_GET_DIG_IF_CAL_TASK){
      if(st.NumElements != 4)
	return;
      for(int chan = 0; chan <4; chan++)
	st.DIGIfPathDcNull[chan]=RFNHCAL[st.Brick-1]->Digitizer.GetIfPathDcNull(chan);
      st.Valid=true;
      return;
    }else if (st.Task == UTL_RF_DSP_CALFACTOR_DATA_GET_DIG_BB_CAL_TASK){
      if(st.NumElements != sizeof(DigBBCalfactors)/sizeof(double))
	return;
      DigBBCalfactors cf;
      double cfa[6];
      if(CAL_FILE_ERROR == RFNHCAL[st.Brick-1]->Digitizer.GetBBCalfactor(st.Channel, st.Gain, st.Impedance,cf))
	return;
      st.BBCalFactors[0]=cf.oDacGain;
      st.BBCalFactors[1]=cf.oDacIntercept;
      st.BBCalFactors[2]=cf.oDacGainCodePerVolt;
      st.BBCalFactors[3]=cf.oDacNullCode;
      st.BBCalFactors[4]=cf.pathGain;
      st.BBCalFactors[5]=cf.pathOffset;
      st.Valid=true;
      return;
    }
}

