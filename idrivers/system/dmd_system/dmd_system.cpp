///////////////////////////////////////////////////////
// SYSTEM driver on Diamond
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "utl_support/UTLDMDHelpers.h" // including UnisonDriver.h
#include "dmd_system.h"
#include "dev/UTLSystem.h"
#include "CscDmd.h"
#include "support_lib/include/d96/DMD_ModelSupport.h"
#include "target_name.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLConnectionManager.h"
// lc-comp/core
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/i2c/I2cEepromAuto.h"
// idrivers/config/infrastructures
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "config/infrastructures/DmdInfrastruc/loadboard/LoadBoard.h"
#include "config/rack_hp34401/DMMGlobals.h"

#include "UTLSyncReference.h"
// need to detect DIBU to control power supplies properties
// may also need to detect BPM, disabled till IU can recognize slot0 BPM
//#define DETECT_BPM
#ifdef DETECT_BPM
#include "CSCFirmwareRevision.h"
#include "CSCFPGAVersion.h"
#include <string>
namespace CSC { // required because of issue with CSCOddBoardIdEeprom.h, should cleanup .h
  namespace Services {
    namespace Dibu {
      class DIBUCardImp;
    }
    class BPMSpiInterfaceImp;
  }
}
#include "CSCOddBoardIdEeprom.h"
#endif
#include "SYS_PR_DUTBOARD_DMD.h"
#include "DIBUType.h"

//#define DMD_SYNC_DEBUG

using namespace CSC::Services::Dibu;
using namespace CSC::DMD;
using namespace LTXC;
using namespace Diamond;

namespace {
  SYSTEM_DMD_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *sysPropMgr = NULL;

  typedef utl_IRWDataM1DIter<SV_STRING> utl_IRWStringM1DIter;

#ifdef DETECT_BPM
  char const BOARD_NAME_BUS[] = "DMD_BPM_BUS";
  char const BOARD_NAME_STAR[] = "DMD_BPM_STAR";
#endif
  char const BOARD_NAME[] = "DMD_DIBU";
  csc::teInstrumentType const DMD_TYPE(csc::keInstrumentType_DIBU);
  int const MAX_CAGES_PER_TESTER = 3;

  //Ch0..63 : Cbits
  int const P5VChannel     = 128; // Ch128 : P5V - the +5V utility power supply
  int const N5VChannel     = 129; // Ch129 : N5V - the -5V utility power supply
  int const R5VChannel     = 130; // Ch130 : R5V - the +5V relay utility power supply
  int const P12VChannel    = 131; // Ch131 : P12V - the +12V utility power supply
  int const F24VChannel    = 132; // Ch132 : F24V - the +24V floating utility power supply
  // Ch133..159 : reserved for future expansion of utility power supply
  int const DIBPresChannel = 160; // Ch160 : DIB presence sense - for software to determinate if DUT Interface Board is installed
  int const CalbusChannel  = 176; // Ch176 : Calbus Relay

  // This descriptor is for DIBU resources (power and cal bus), which are one of a kind per DIBU board.
  class UTL_DIBU_RESOURCE_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR
  {
  public:
    UTL_DIBU_RESOURCE_DESCRIPTOR(std::string const &typeName, int maxChannelsPerBoard, int resourcesPerChannel, evC_PinResourceType legacyResourceType, int channel = -1, bool notSlotChannelName = false ) :
      UTL_RESOURCE_DESCRIPTOR(typeName, maxChannelsPerBoard, resourcesPerChannel, 1, legacyResourceType, PINTYPE_RESOURCE_PIN, notSlotChannelName ), _channel(channel)
    {}

    void GetSlotAndChannel(int resource, int &slot, int &channel) const {
      UTL_RESOURCE_DESCRIPTOR::GetSlotAndChannel(resource, slot, channel);
      if      (_channel != -1) channel = _channel; // DMDchannel#
      else if (channel > 0) --channel;
    }

    void GetSlotAndAdapterChannel(int resource, int &slot, int &channel) const {
      UTL_RESOURCE_DESCRIPTOR::GetSlotAndChannel(resource, slot, channel);
    }

  private:
    int _channel;
  };

  class UTL_DIBU_SYSTRIG_RESOURCE_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR
  {
  public:
    UTL_DIBU_SYSTRIG_RESOURCE_DESCRIPTOR(std::string const &typeName, int maxChannelsPerBoard) :
      UTL_RESOURCE_DESCRIPTOR(typeName, maxChannelsPerBoard, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN, true)
    {}

    void GetSlotAndChannel(int resource, int &slot, int &channel) const {
      UTL_RESOURCE_DESCRIPTOR::GetSlotAndChannel(resource, slot, channel);
      if (channel > 0) channel -= GetChannelOffset();
    }
  };

  // System Sync References
  class SYSTEM_PR_TRIGGER_STATUS_CPU_DMD: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
  {
  public:
	  SYSTEM_PR_TRIGGER_STATUS_CPU_DMD( int maxResources ):
          UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (
          		SYSTEM_PR_TRIGGER_STATUS_CPU,
              UTL_PROPERTY_CACHE_ONLY, maxResources, CONNECT_OFF)
      {
          AddConstraint (CONNECT_ON);
          AddConstraint (CONNECT_OFF);
      }
	    void Read (const utl_IPinML& pins,   ConnectStateM1D& invalue);
  };


  class SYSTEM_PR_TRIGGER_SYNCREF_CPU_DMD: public UTL_PROPERTY_STRING_PM1D
  {
  public:
  	SYSTEM_PR_TRIGGER_SYNCREF_CPU_DMD( int maxResources ):
          UTL_PROPERTY_STRING_PM1D (SYSTEM_PR_TRIGGER_SYNCREF_CPU,
           	UTL_PROPERTY_CACHE_ONLY, maxResources, "") {}

    void Read (const utl_IPinML& pins,   StringM1D& invalue);
  };

  SYSTEM_PR_TRIGGER_STATUS_CPU_DMD  *SysPRTrigOutStatus;
  SYSTEM_PR_TRIGGER_SYNCREF_CPU_DMD *SysPRTrigOutSyncRef;
  SYSTEM_PR_TRIGGER_STATUS_CPU_DMD  *SysPRTrigInStatus;
  SYSTEM_PR_TRIGGER_SYNCREF_CPU_DMD *SysPRTrigInSyncRef;

  void SYSTEM_PR_TRIGGER_STATUS_CPU_DMD::Read (const utl_IPinML& pins,   ConnectStateM1D& invalue)
  {
      utl_IPinMLIter   pIter;
  	utl_IRWEnumM1DIter   invalueItr(invalue, pIter);
  	for (pIter = pins.Begin(); !pIter.End(); pIter++) {
  		int instance = (*pIter).GetInstance();
        utl_PinSRec const &pinSrec(*pIter);
  		if ( pinSrec.GetHardwareType() == SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGIn() )
  			*invalueItr = SysPRTrigInStatus->GetCache(instance);
  		else
  			*invalueItr = SysPRTrigOutStatus->GetCache(instance);
  	}
  }

  void SYSTEM_PR_TRIGGER_SYNCREF_CPU_DMD::Read (const utl_IPinML& pins,   StringM1D& invalue)
  {
      utl_IPinMLIter   pIter;
  	utl_IRWStringM1DIter   invalueItr(invalue, pIter);
  	for (pIter = pins.Begin(); !pIter.End(); pIter++) {
  		int instance = (*pIter).GetInstance();
        utl_PinSRec const &pinSrec(*pIter);
  		if ( pinSrec.GetHardwareType() == SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGIn() )
  			*invalueItr = SysPRTrigInSyncRef->GetCache(instance);
  		else
  			*invalueItr = SysPRTrigOutSyncRef->GetCache(instance);
  	}
  }

  // SYS.ConnectSyncRef(), SYS.DisconnectSyncRef()
  class SYSTEM_PR_SYNC_SETUP_DMD : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    SYSTEM_PR_SYNC_SETUP_DMD() :
      UTL_PROPERTY_STRUCT_PINML(SYSTEM_PR_SYNC_SETUP, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
  // SYS.GenerateTrigger()
  class SYSTEM_PR_SYNC_TRIGGER_DMD : public UTL_PROPERTY_INT_PINML
  {
  public:
    SYSTEM_PR_SYNC_TRIGGER_DMD() :
      UTL_PROPERTY_INT_PINML(SYSTEM_PR_SYNC_TRIGGER, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate(utl_IPinML const &pins, int const &value) const;
    bool Validate(int hwType, int pinIdx, int const &value) const;
    void Write(utl_IPinML const &pins, int const &value);
  };
  // SYS.ClearTrigger()
  class SYSTEM_PR_SYNC_CLEAR_TRIGGER_DMD : public UTL_PROPERTY_INT_PINML
  {
  public:
    SYSTEM_PR_SYNC_CLEAR_TRIGGER_DMD() :
      UTL_PROPERTY_INT_PINML(SYSTEM_PR_SYNC_CLEAR_TRIGGER, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate(utl_IPinML const &pins, int const &value) const;
    bool Validate(int hwType, int pinIdx, int const &value) const;
    void Write(utl_IPinML const &pins, int const &value);
  };
  // SYS.ReadTriggerState()
  class SYSTEM_PR_SYNC_READ_TRIGGER_DMD : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    SYSTEM_PR_SYNC_READ_TRIGGER_DMD() :
      UTL_PROPERTY_BOOL_PM1D(SYSTEM_PR_SYNC_READ_TRIGGER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_LOCAL_SS), 1, false) {}

    // no Validate for read only (never called)
    void Read(utl_IPinML const &pins, BoolM1D &value);
  };

  // System CalBus and Analog Bus
  class SYSTEM_PR_CONNECT_PIN_SETUP_DMD: public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PR_CONNECT_PIN_SETUP_DMD(UTL_PROPERTY_MANAGER *const viPropMgr, UTL_PROPERTY_MANAGER *const dmmPropMgr) :
      UTL_PROPERTY_STRUCT(SYSTEM_PR_CONNECT_PIN_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_LOCAL_SS)),
      viPropMgr(viPropMgr), dmmPropMgr(dmmPropMgr)
    {}
    ~SYSTEM_PR_CONNECT_PIN_SETUP_DMD() {}

    bool Validate(UTL_GENERIC_STRUCT const &value) const;
    void Write(UTL_GENERIC_STRUCT const &value);

  private:
    UTL_PROPERTY_MANAGER *const viPropMgr;
    UTL_PROPERTY_MANAGER *const dmmPropMgr;
  };

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////
  //
  //    GDT Classes
  //
  class SYSTEM_DMD_PWR_GDT_Instrument : public SYSTEM_GDT_Instrument
  {
  public:
    SYSTEM_DMD_PWR_GDT_Instrument(int hw_type) : SYSTEM_GDT_Instrument(hw_type) {}
    ~SYSTEM_DMD_PWR_GDT_Instrument() {}

    void InitializeSpecific();
  };

  class SYSTEM_DMD_I2C_GDT_Instrument : public SYSTEM_I2C_GDT_Instrument
  {
  public:
    SYSTEM_DMD_I2C_GDT_Instrument(int hw_type) : SYSTEM_I2C_GDT_Instrument(hw_type) {}
    ~SYSTEM_DMD_I2C_GDT_Instrument() {}

    void InitializeSpecific();
  };

  SYSTEM_PR_POWER_DMD *pDutPowerPr = 0;

  int const MAX_TRIGGER_CHANNELS_PER_BOARD(8);

  char const *const UTL_DMD_HWTYPE_SYSTRIGIN = "SYSTRIGIN";
  char const *const UTL_DMD_HWTYPE_SYSTRIGOUT = "SYSTRIGOUT";
  char const *const UTL_DMD_HWTYPE_SYSTEM = "SYSTEM";

  int hwTypePinless(UTL_INVALID_HARDWARE_TYPE);

} // namespace

extern bool DMD_ResourceManager_Initialized; // from dmd_system_models.cpp

int SYSTEM_DMD_DRIVER::DPIN96_32HWType = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::DPIN96_64HWType = UTL_INVALID_HARDWARE_TYPE;

int SYSTEM_DMD_DRIVER::hwTypeP5V  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::hwTypeN5V  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::hwTypeR5V  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::hwTypeP12V = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::hwTypeF24V = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::hwTypeI2C  = UTL_INVALID_HARDWARE_TYPE;
//int SYSTEM_DMD_DRIVER::hwTypeSPI  = UTL_INVALID_HARDWARE_TYPE; // out SPR 130295
int SYSTEM_DMD_DRIVER::hwTypeCAL  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::hwTypeDMM34401A  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::hwTypeDMM34461A  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::hwTypeDMM3458A   = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::hwTypeSYSTRIGIn  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_DMD_DRIVER::hwTypeSYSTRIGOut = UTL_INVALID_HARDWARE_TYPE;

// constructor creates single object
// driver name is the unique driver directory name
SYSTEM_DMD_DRIVER::SYSTEM_DMD_DRIVER() :
  UTL_DRIVER(SYSTEM_DMD_NAME, SYSTEM_NAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwTypeP5V = RegisterHardwareType(UTL_DMD_HWTYPE_DIBUP5V);
  hwTypeN5V = RegisterHardwareType(UTL_DMD_HWTYPE_DIBUN5V);
  hwTypeR5V = RegisterHardwareType(UTL_DMD_HWTYPE_DIBUR5V);
  hwTypeP12V = RegisterHardwareType(UTL_DMD_HWTYPE_DIBUP12V);
  hwTypeF24V = RegisterHardwareType(UTL_DMD_HWTYPE_DIBUF24V);
  //hwTypeSPI = RegisterHardwareType(UTL_DMD_HWTYPE_DIBUSPI); // out SPR 130295
  hwTypeI2C = RegisterHardwareType(UTL_DMD_HWTYPE_DIBUI2C);
  hwTypeCAL = RegisterHardwareType(UTL_DMD_HWTYPE_DIBUCAL);
  hwTypeDMM34401A = RegisterHardwareType(UTL_DMM_HWTYPE_DMM34401A);
  hwTypeDMM34461A = RegisterHardwareType(UTL_DMM_HWTYPE_DMM34461A);
  hwTypeDMM3458A  = RegisterHardwareType(UTL_DMM_HWTYPE_DMM3458A);
  hwTypeSYSTRIGIn = RegisterHardwareType(UTL_DMD_HWTYPE_SYSTRIGIN);
  hwTypeSYSTRIGOut = RegisterHardwareType(UTL_DMD_HWTYPE_SYSTRIGOUT);
  DPIN96_32HWType = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_32, UTL_DMD_DIGITAL_TYPE_DD1096);
  DPIN96_64HWType = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_64, UTL_DMD_DIGITAL_TYPE_DD1096);
  hwTypePinless = RegisterPinlessHardwareType(UTL_DMD_HWTYPE_SYSTEM);
}

void SYSTEM_DMD_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("DMD"))
    return; // no tester type found (when no user_config) or not DMD tester

    // system drivers are initialized first or else this does not work here
  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  UTL_RESOURCE_MANAGER *const rsrcMgr(GetResourceManager());
  rsrcMgr->SetSlotsPerCage(translator.getMaxLogicalSlotsPerCage());
  rsrcMgr->SetCagesPerTester(MAX_CAGES_PER_TESTER);

  UTL_DRIVER_MANAGER *const driverMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptors:
    struct SystemRsrcs {
      int hwType; // resource hwType
      std::string name;         // resource type name
      int maxChansPerBoard; // channels per board
      int resourcesPerChannel;  // resources per channel
      std::string prefix;       // prefix to use with resource
      evC_PinResourceType type; // legacy resource type
      int channel; // channel resource
    };

    int const MAX_SYSTEMRSRCS(7);
    SystemRsrcs const rsrcs[MAX_SYSTEMRSRCS] = {
      {hwTypeP5V,  UTL_DMD_HWTYPE_DIBUP5V,  1, 1, "P5V",  EVc_AnalogPin, P5VChannel},
      {hwTypeN5V,  UTL_DMD_HWTYPE_DIBUN5V,  1, 1, "N5V",  EVc_AnalogPin, N5VChannel},
      {hwTypeR5V,  UTL_DMD_HWTYPE_DIBUR5V,  1, 1, "R5V",  EVc_AnalogPin, R5VChannel},
      {hwTypeP12V, UTL_DMD_HWTYPE_DIBUP12V, 1, 1, "P12V", EVc_AnalogPin, P12VChannel},
      {hwTypeF24V, UTL_DMD_HWTYPE_DIBUF24V, 1, 1, "F24V", EVc_AnalogPin, F24VChannel},
      {hwTypeI2C,  UTL_DMD_HWTYPE_DIBUI2C,  1, 1, "I2C",  EVc_AnalogPin, 0},
    //{hwTypeSPI,  UTL_DMD_HWTYPE_DIBUSPI,  1, 1, "SPI",  EVc_AnalogPin, 0}, // out SPR 130295
      {hwTypeCAL,  UTL_DMD_HWTYPE_DIBUCAL,  1, 1, "CAL",  EVc_AnalogPin, CalbusChannel},
    };
    UTL_RESOURCE_BOARD_INFO	boardInfo;
    boardInfo.BoardName    = BOARD_NAME;
    boardInfo.PartNumber   = "671-7045";
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;

    for (int idx(0); idx < MAX_SYSTEMRSRCS; ++idx) {
      SystemRsrcs const &cfg(rsrcs[idx]);
      // There can only be one DIBU per cage
      UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_DIBU_RESOURCE_DESCRIPTOR(cfg.name, cfg.maxChansPerBoard, cfg.resourcesPerChannel, cfg.type, cfg.channel);
      rsrc->SetPrefix(cfg.prefix);
      boardInfo.HardwareType = cfg.hwType;
      rsrc->AddHardwareType(cfg.hwType, boardInfo);
      RegisterResource(rsrc);
    }

    // required for GDT SYSTEM panel
    // let the other system driver install this if not a DMD tester
      if (rsrcMgr->GetResourceType(UTL_DMD_HWTYPE_SYSTEM) != -1)
        // already registered, do special registration
        RegisterResource(UTL_DMD_HWTYPE_SYSTEM);
      else { // not yet registered, do creation and initial registration
        UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_DIBU_RESOURCE_DESCRIPTOR(UTL_DMD_HWTYPE_SYSTEM, 1, 1, EVc_AnalogPin, 0, true);
        rsrc->SetPrefix(UTL_DMD_HWTYPE_SYSTEM);
        boardInfo.HardwareType = hwTypePinless;
        rsrc->AddHardwareType(hwTypePinless, boardInfo);
        RegisterResource(rsrc);
      }

      if (rsrcMgr->GetResourceType(UTL_DMD_HWTYPE_SYSTRIGIN) != -1)
        // already registered, do special registration
        RegisterResource(UTL_DMD_HWTYPE_SYSTRIGIN);
      else { // not yet registered, do creation and initial registration
        UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_DIBU_SYSTRIG_RESOURCE_DESCRIPTOR(UTL_DMD_HWTYPE_SYSTRIGIN, MAX_TRIGGER_CHANNELS_PER_BOARD);
        rsrc->SetPrefix(UTL_DMD_HWTYPE_SYSTRIGIN);
        boardInfo.HardwareType = hwTypeSYSTRIGIn;
        rsrc->AddHardwareType(hwTypeSYSTRIGIn, boardInfo);
        RegisterResource(rsrc);
      }
      if (rsrcMgr->GetResourceType(UTL_DMD_HWTYPE_SYSTRIGOUT) != -1)
        // already registered, do special registration
        RegisterResource(UTL_DMD_HWTYPE_SYSTRIGOUT);
      else { // not yet registered, do creation and initial registration
        UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_DIBU_SYSTRIG_RESOURCE_DESCRIPTOR(UTL_DMD_HWTYPE_SYSTRIGOUT, MAX_TRIGGER_CHANNELS_PER_BOARD);
        rsrc->SetPrefix(UTL_DMD_HWTYPE_SYSTRIGOUT);
        boardInfo.HardwareType = hwTypeSYSTRIGOut;
        rsrc->AddHardwareType(hwTypeSYSTRIGOut, boardInfo);
        RegisterResource(rsrc);
      }
  }
  UTLTestProgSupport::SetMasterClock(50e6, // Master clock default is 50MHz
    50e6, // Master clock minimum is 50MHz (0%)
    0.0); // no variable clock

  // Tell the pattern sim to use dmdx style loop counters
  UTLTestProgSupport::SetLoopCounterStyle(UTL_PatternGeneratorLoopCounterStyle_A);

  // register all properties
  // System Models
  InitializeModels();

  InitializeDiags();

  // System DUT Power
  RegisterProperty(pDutPowerPr = new SYSTEM_PR_POWER_DMD());

  // System Inventory
  RegisterProperty(new SYSTEM_PR_HEAD_POWER_DMD());
  RegisterProperty(new SYSTEM_PR_DB_PRESENT_DMD());
  RegisterProperty(new SYSTEM_PR_DB_POWER_DMD());
  RegisterProperty(new SYSTEM_PR_DB_IDPROM_DMD());
  RegisterProperty(new SYSTEM_PR_DB_EEPROM_SETUP_DMD());
  RegisterProperty(new SYSTEM_PR_DB_READ_EEPROM_DMD());
  RegisterProperty(new SYSTEM_PR_DB_PREFIX_DMD());
  RegisterProperty(new SYSTEM_PR_DB_PART_NUMBER_DMD());
  RegisterProperty(new SYSTEM_PR_DB_VARIATION_DMD());
  RegisterProperty(new SYSTEM_PR_DB_REVISION_DMD());
  RegisterProperty(new SYSTEM_PR_DB_SERIAL_NUMBER_DMD());
  RegisterProperty(new SYSTEM_PR_DB_DATE_DMD());
  RegisterProperty(new SYSTEM_PR_HEAD_TYPE_DMD());

  // System Sync References
  RegisterProperty(new SYSTEM_PR_SYNC_SETUP_DMD());
  RegisterProperty(new SYSTEM_PR_SYNC_TRIGGER_DMD());
  RegisterProperty(new SYSTEM_PR_SYNC_CLEAR_TRIGGER_DMD());
  RegisterProperty(new SYSTEM_PR_SYNC_READ_TRIGGER_DMD());
  RegisterProperty (SysPRTrigOutStatus  = new SYSTEM_PR_TRIGGER_STATUS_CPU_DMD( MAX_TRIGGER_CHANNELS_PER_BOARD ));
  RegisterProperty (SysPRTrigOutSyncRef = new SYSTEM_PR_TRIGGER_SYNCREF_CPU_DMD( MAX_TRIGGER_CHANNELS_PER_BOARD ));
  SysPRTrigInStatus  = new SYSTEM_PR_TRIGGER_STATUS_CPU_DMD( MAX_TRIGGER_CHANNELS_PER_BOARD );
  SysPRTrigInSyncRef = new SYSTEM_PR_TRIGGER_SYNCREF_CPU_DMD( MAX_TRIGGER_CHANNELS_PER_BOARD );

  // System Power Sequence Levels support
  RegisterProperty(new SYSTEM_MCL_EXECUTIVE(this));

  // System CalBus and Analog Bus
  RegisterProperty(new SYSTEM_PR_CONNECT_PIN_SETUP_DMD(driverMgr->GetPropertyManager("vi"), driverMgr->GetPropertyManager(DMM_NAME)));

  // System DUT Bus
  RegisterProperty(new SYSTEM_PR_CONFIG_BUS_SETUP_DMD());
  RegisterProperty(new SYSTEM_PR_BUS_IO_SETUP_DMD());
  RegisterProperty(new SYSTEM_PR_BUS_READ_DATA_DMD());
  RegisterProperty(new SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP_DMD());
  RegisterProperty(new SYSTEM_PR_BUS_NO_PIN_IO_SETUP_DMD());
  RegisterProperty(new SYSTEM_PR_BUS_NO_PIN_READ_DATA_DMD());

  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new SYSTEM_DMD_PWR_GDT_Instrument(SYSTEM_DMD_DRIVER::GetHWTypeP5V()));
  RegisterGDTInstrument(new SYSTEM_DMD_PWR_GDT_Instrument(SYSTEM_DMD_DRIVER::GetHWTypeN5V()));
  RegisterGDTInstrument(new SYSTEM_DMD_PWR_GDT_Instrument(SYSTEM_DMD_DRIVER::GetHWTypeR5V()));
  RegisterGDTInstrument(new SYSTEM_DMD_PWR_GDT_Instrument(SYSTEM_DMD_DRIVER::GetHWTypeP12V()));
  RegisterGDTInstrument(new SYSTEM_DMD_PWR_GDT_Instrument(SYSTEM_DMD_DRIVER::GetHWTypeF24V()));
  RegisterGDTInstrument(new SYSTEM_DMD_I2C_GDT_Instrument(SYSTEM_DMD_DRIVER::GetHWTypeI2C()));
}

void SYSTEM_DMD_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.compare("DMD"))
    return; // no tester type found (when no user_config) or not supported here

  UTL_BOARD_ENTRY_LIST boards;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, boards, BOARD_NAME);
#ifdef DETECT_BPM
  bool OkayToUnloadBpm = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnloadBpm, boards, BOARD_NAME_BUS, board);
  if (OkayToUnloadBpm) // either one or the other BPM
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnloadBpm, boards, BOARD_NAME_STAR);
  OkayToUnload |= OkayToUnloadBpm; // need to detect both DIBU and BPM
#endif
}

// Probe the Diamond hardware for the DIBU (not BPM) and return board info if found.
// Set OkayToUnload flag appropriately.
// Returns a reference to the Board ID structures
UTL_DRIVER::UTL_BOARD_ENTRY_LIST &SYSTEM_DMD_DRIVER::GetBoardIDs(bool &OkayToUnload) const
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.compare("DMD")) {
    OkayToUnload = true;
    return BoardIDs; // no tester type found (when no user_config) or not supported here
  }

  UTL_DMDGetBoardIDs(DMD_TYPE, UTL_DMDGetBoardName(BOARD_NAME), BoardIDs);
#ifdef DETECT_BPM
  // BoardIDs was initialized in UTL_DMDGetBoardIDs
  // simulator and DMD real tester tests done in UTL_DMDGetBoardIDs

  // look for BPM
  unsigned int const chassis(0);
  if (CSCFirmwareRevision::getInstance()->getBpmVersion(chassis).empty())
  {
    OkayToUnload = true; // default
    return BoardIDs;
  }

  // BPM detected: fill in board info
  // CSCOddBrdEepromIntreface contains DMD Backplane Mezzanine (BPM) info
  CSCOddBrdEepromInterface *const bpm(new CSCOddBrdEepromInterface);
  // part number as ppp-nnnn-vvv
  char partNum[SIZE_OF_PART_NUMBER] = {'\0'};
  bpm->getPartNumber(chassis, partNum);
  std::string const partNumber(partNum);
  // SPR188783 and SPR188785
  unsigned short PNprefix(0); // Default to 0 if exception translating part number
  unsigned short PNnumber(0); // Default to 0 if exception translating part number
  unsigned short PNvariation(0); // Default to 0 if exception translating part number
  unsigned short PNrevision(0); // Default to 0 if exception translating part number
  try {
      std::string::size_type sz;
      PNprefix = std::stoi (partNumber,&sz);
      partNumber.erase(0,sz+1);
      PNnumber = std::stoi(partNumber,&sz);
      partNumber.erase(0,sz+1);
      PNvariation = std::stoi(partNumber,&sz);
      partNumber.erase(0,sz+1);
      char revNum[3] = {'\0', '\0', '\0' };
      strncpy(revNum, partNumber.c_str(), 2);
      PNrevision = ((revNum[0] << 8) & 0xFF00) + (revNum[1] & 0x00FF);
  }
  catch (...) {}
  unsigned long serial;
  {
    char serialStr[SIZE_OF_SERIAL_NUMBER] =
    {   '\0'};
    bpm->getSerialNumber(chassis, serialStr);
    serial = atol(serialStr);
  }

  //unsigned int version(0);
  //bpm->getVersionNumber(chassis, version);
  //unsigned int revision(0);
  //bpm->getRevisionNumber(chassis, revision);
  //unsigned int const type(0);
  //bpm->getBoardType(chassis, type);
  //unsigned int const vendorID(6192);

  UTL_BOARD_ENTRY board = { //       DMD                   =>   UTL
    105,                    // chassis/module 0            => crate     105
    0,                      // slot           N/A          => slot      0
    PNprefix,               // part number    PPP-nnnn-vvr => prefix    PPP
    PNnumber,               // part number    ppp-NNNN-vvr => number ID NNNN
    PNvariation,            // part number    ppp-nnnn-VVr => variation VV
    PNrevision,             // part number    ppp-nnnn-vvR => revision  RR
    0,                      // bank ?
    0,                      // padding
    serial,                 // serial number
    0,                      // hss_ptr N/A
    0,                      // hss offset N/A
    {0},                    // padding[]
    '\0'};                  // name  warning: must be literal C-String (no variable) in initialisation of char[]
  strcpy(board.brd_name, (CSCTHConfigMap::getInstance()->isStarBPM()) ? BOARD_NAME_STAR : BOARD_NAME_BUS);
  BoardIDs.push_back(board);
  delete bpm;
  OkayToUnload = BoardIDs.size() < 2;
#else
  OkayToUnload = BoardIDs.empty();
  if (!OkayToUnload) { // SPR129462 work-arround: report DIBU SN to slot0
    UTL_BOARD_ENTRY const &boardDibu(BoardIDs.front());
    UTL_BOARD_ENTRY board = { //       DMD                   =>   UTL
      105,                    // chassis/module 0            => crate     105
      255,                    // slot           N/A          => slot      255
      956,//boardDibu.pfx,    // part number    PPP-nnnn-vvr => prefix    PPP
      9997,//boardDibu.id,    // part number    ppp-NNNN-vvr => number ID NNNN
      0,//boardDibu.var,      // part number    ppp-nnnn-VVr => variation VV
      0,//boardDibu.rev,      // part number    ppp-nnnn-vvR => revision  RR
      0,                      // bank ?
      0,                      // padding
      boardDibu.snum,         // serial number
      0,                      // hss_ptr N/A
      0,                      // hss offset N/A
      {0},                    // padding[]
      "GENERIC_TESTHEAD"};
    BoardIDs.clear();  // remove boards because will be duplicate with what testerbus found
    BoardIDs.push_back(board);  // Add GENERIC_TESTHEAD
  }
#endif
  return BoardIDs;
}

void SYSTEM_DMD_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  UTL_DMDHelpers *dItf(UTL_DMDHelpers::Instance());
  // Handle the the reset events if you need to reset the system when the user resets the system.
  // DIBU cbits events handled in cbit_dibu
  // handle DIBU non-cbits and BPM events here
  try {
    switch (driver_event) {
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
      // Init all DMD boards for simulation; if HW is available, no init will happen
      DMD_Simulator::initAll();
      // each physical idrivers is responsible to init their own caches
      // initialize property cache to match the hardware
      syncLines.clear();
      break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
      SYSTEM_DMD_DRIVER::SyncActiveSites();
      //dItf->loadInit();

      // initialize all property cache to match the hardware
      for (int idx = GetPropertiesNum(); --idx >= 0;)
        if (GetProperty(idx))
          GetProperty(idx)->InitializeCache();
      break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
      break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
      // actions done in cbit_dibu:
      // close BPM power relays
      // init BPM trigger
      // init BPM
      // reset THMB
      if (DMD_ResourceManager_Initialized)
        dItf->unload();
      // initialize property cache to match the hardware
      break;
    case UTL_DRIVER_EVENT_PROGRAM_START:
      // actions done in cbit_dibu:
      // open calbus relay
      // turn off all power supplies if auto-off mode
      // disarm all (local) triggers (destinations)
      dItf->startOfTest();
      // initialize property cache to match the hardware
      GetProperty(SYSTEM_PR_POWER)->InitializeCache();
      break;
    case UTL_DRIVER_EVENT_END_OF_TEST:
      // actions done in cbit_dibu:
      // open calbus relay
      // turn off all power supplies if auto-off mode
      dItf->endOfTest();
      SysSyncReferenceMgr::Instance()->clearAllSyncRefBySectionNum();

      // initialize property cache to match the hardware
      GetProperty(SYSTEM_PR_POWER)->InitializeCache();
			UTL_WAVEFORM_MANAGER::GetDSPInstance()->SetPrepared(false);
			UTL_WAVEFORM_MANAGER::GetSERDESInstance()->SetPrepared(false);
			UTL_WAVEFORM_MANAGER::GetVIInstance()->SetPrepared(false);
      break;
    case UTL_DRIVER_EVENT_POWER_CYCLED:
      syncLines.clear();
      break;
    case UTL_DRIVER_EVENT_POST_INITIALIZE:
    default:
      break;
    }
  }
  UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

void SYSTEM_DMD_DRIVER::setSyncLine(int instance, int syncline)
{
  syncLines[instance] = syncline;
}

int SYSTEM_DMD_DRIVER::getSyncLine(int instance) const
{
  SyncLinesByInstance::const_iterator str(syncLines.find(instance));
  return (str == syncLines.end()) ? -1 : str->second;
}

void SYSTEM_DMD_DRIVER::eraseSyncLine(int instance)
{
  syncLines.erase(instance);
}

bool SYSTEM_PR_POWER_DMD::Validate(utl_IPinML const &pins, EnumM1D<SYS_POWER_STATE> const &value) const
{
  bool valid = true;
  for (utl_IPinMLIter ipin(pins.Begin()); !ipin.End() && valid; ++ipin) {
    // get HW type from the iterator and check if it's any of the power HW types
    int hwType = (*ipin).GetHardwareType();
    valid = (hwType == SYSTEM_DMD_DRIVER::GetHWTypeP5V() ||
        hwType == SYSTEM_DMD_DRIVER::GetHWTypeN5V() ||
        hwType == SYSTEM_DMD_DRIVER::GetHWTypeR5V() ||
        hwType == SYSTEM_DMD_DRIVER::GetHWTypeP12V() ||
        hwType == SYSTEM_DMD_DRIVER::GetHWTypeF24V() ||
        hwType == SYSTEM_DMD_DRIVER::GetHWTypeI2C() );
  }
  if (!valid) {
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
    return false;
  }

  return UTL_PROPERTY_ENUM_PM1D<SYS_POWER_STATE>::Validate(pins, value);
}

bool SYSTEM_PR_POWER_DMD::Validate(int hwType, EnumM<SYS_POWER_STATE> const &value) const
{
  if (hwType == SYSTEM_DMD_DRIVER::GetHWTypeP5V() ||
      hwType == SYSTEM_DMD_DRIVER::GetHWTypeN5V() ||
      hwType == SYSTEM_DMD_DRIVER::GetHWTypeR5V() ||
      hwType == SYSTEM_DMD_DRIVER::GetHWTypeP12V() ||
      hwType == SYSTEM_DMD_DRIVER::GetHWTypeF24V() ||
      hwType == SYSTEM_DMD_DRIVER::GetHWTypeI2C())
    return UTL_PROPERTY_ENUM_PM1D<SYS_POWER_STATE>::Validate(hwType, value);

  UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin", UTL_VOID, NO_SITES, "Value", GetName(), __FILE__, __LINE__);
  return false;
}

void SYSTEM_PR_POWER_DMD::Write(utl_IPinML const &pins, SYSPowerStateM1D const &status)
{
  utl_IPinMLIter pinItr;
  utl_IREnumM1DIter statusItr(status, pinItr);
  UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
  bool notRedundant = false;
  // use SignalID per pin per site as we do not broadcast
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // get signal per pin because signal per pingroup is not available
    // iterate per pin for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));
      int inst = (*pinItr).GetInstance();
      try {
        if (!PowerStateRedundant(sigrefID, *statusItr))
        {
          if (*statusItr == SYS_POWER_ON) {
//            if (!sysPropMgr->GetSimulation())
              if (instrument != NULL) {
            instrument->turnOnSupply(sigrefID, CSC::DMD::KEEP_ON/*AUTO_OFF*/);
              }
            SAPowerStatus[sigrefID] = true;
          }
          else if (*statusItr == SYS_POWER_OFF) {
//            if (!sysPropMgr->GetSimulation())
              if (instrument != NULL) {
            instrument->turnOffSupply(sigrefID);
              }
            SAPowerStatus.erase(sigrefID);
          }
          notRedundant = true;
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*sysPropMgr->GetCurrentPins(), site, sysPropMgr->GetPropertyName(SYSTEM_PR_POWER), status)
    }
  }
  if (notRedundant)
    driverInstance->GetDelayManager()->QueueSystemDelay(0.05);
}

void SYSTEM_PR_POWER_DMD::Read(utl_IPinML const &pins, SYSPowerStateM1D &status)
{
  utl_IPinMLIter pinItr;
  utl_IRWEnumM1DIter statusItr(status, pinItr);
  UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
  // use SignalID per pin per site as we do not broadcast
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // get signal per pin because signal per pingroup is not available
    // iterate per pin for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));
      if (instrument == NULL) {
          status = GetInitValue();
          return;
      }

      int inst = (*pinItr).GetInstance();
      try {
        CSC::DMD::CSCSupplyStatus sStatus = instrument->getSupplyStatus(sigrefID); // read hardware
        // convert data format from DMD to UTL
        if (!sysPropMgr->GetSimulation()) {
        *statusItr = (CSC::DMD::SUPPLY_ON == sStatus) ? SYS_POWER_ON : SYS_POWER_OFF;
        }
        else {
          *statusItr = (SAPowerStatus.find(sigrefID) == SAPowerStatus.end()) ?
              SYS_POWER_OFF : SYS_POWER_ON;
        }
//        pDutPowerPr->SetCache(inst, *statusItr);
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*sysPropMgr->GetCurrentPins(), site, sysPropMgr->GetPropertyName(SYSTEM_PR_POWER), status)
    }
  }
}

bool SYSTEM_PR_POWER_DMD::PowerStateRedundant(csc::SignalID const &signal, int const &state)
{
  if (SAPowerStatus.find(signal) == SAPowerStatus.end()) {
    // power OFF
    if (state == SYS_POWER_OFF)
      return true;
  }
  else {
    // power ON
    if (state == SYS_POWER_ON)
      return true;
  }
  return false;
}

void SYSTEM_PR_HEAD_POWER_DMD::Read(BoolS &value)
{
  value = true;
}

//True if the DUT board power is on, false otherwise.
//For Diamond it is true if at least one DUT power pin is enabled
//and false if all of them are disabled.
void SYSTEM_PR_DB_POWER_DMD::Read(BoolS &value)
{
  value = !pDutPowerPr->NotPowered();
}

void SYSTEM_PR_DB_PRESENT_DMD::Read(BoolS &value)
{
  // Simulating a loadboard in the unison_config file is internal-use-only-feature
  // and must not be provided to customers. It can only be used in unit tests.
  // This API does not support the unit test feature.
  if (sysPropMgr->GetSimulation()) {
    value = true;
    return;
  }
  value = false;
  Core::Resource handlerRsrc("LoadBoardHandler");
  if (handlerRsrc.empty()) {
    return;
  }
  Core::Resource rsrc224(handlerRsrc.getFirstResourceItem());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher pusher(hwc, rsrc224);
  value = (static_cast<CommonSys::LoadBoard &>(rsrc224.getInstrument())).getHwInterface().isLbrdPresent(hwc);
}

// ******************
// LoadBoard EEPROM
//
// (Based on info from /vobs/dmd/system/sys/syscal/LoadBoardAccalEeprom.h)
// ******************
void SYSTEM_PR_DB_IDPROM_DMD::Write(const DUTBoardIDPromS &IDProm)
{
  // Initialize the Cache() for all corresponding properties to "no loadboard"
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_PREFIX, UnsignedS(0));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_PART_NUMBER, UnsignedS(0));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_VARIATION, UnsignedS(0));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_REVISION, StringS(""));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_SERIAL_NUMBER, StringS(""));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_DATE, StringS(""));

  // SPR 138956: Check parameter
  if (IDProm != DUT_BOARD_MAIN) {
    std::string msg("InstrumentId not found for LoadBoard IDProm: ");
    msg += idPromToString(IDProm);
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.c_str(), NO_SITES, IDProm, __FILE__, __LINE__);
    return;
  }

  Core::Resource lbrdHandlers("LoadBoardHandler");
  if (lbrdHandlers.empty()) {
    // Can't happen - Lew
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    "LoadBoardHandler not found. Is a DIBU installed?",
                    NO_SITES, IDProm, __FILE__, __LINE__);
    return;
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);
  CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
  CommonSys::LoadBoardHandler &lbh = static_cast<CommonSys::LoadBoardHandler &>(loadBoard.getHwInterface().getHandler());

  lbh.initialize(hwc); // Reads the eeprom

  const Core::InstrumentId &instId(loadBoard.getId());
  std::string lbName(instId.partName());
  // Simulating a loadboard in the unison_config file is internal-use-only-feature.
  // This API supports the unit test feature by assuming that neither a real or simulated loadboard
  // will be called "NotPresent".  "NotPresent" is a fake name created by the LoadBoardHandler.
  // For customers running in simulation mode, (or real tester with no loadboard) this API returns all zeros.
  if ( !lbName.compare("NotPresent")) {
	return;
  }

  //  SetCache() for all corresponding properties
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_PREFIX, UnsignedS(extractPrefix(instId.partNum())));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_PART_NUMBER, UnsignedS(extractPartNumber(instId.partNum())));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_VARIATION, UnsignedS(extractVariation (instId.variationId())));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_REVISION, StringS(instId.revisionId().c_str()));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_SERIAL_NUMBER, StringS(instId.serialNum().c_str()));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_DATE, StringS(""));
}

// Used for error messages (MAIN is the only ID eeprom on DMD loadboards)
std::string SYSTEM_PR_DB_IDPROM_DMD::idPromToString(DUTBoardIDPromS const &IDProm)
{
  switch (IDProm) {
  case DUT_BOARD_MAIN: return "DUT_BOARD_MAIN";
  case DUT_BOARD_AUX1: return "DUT_BOARD_AUX1";
  case DUT_BOARD_AUX2: return "DUT_BOARD_AUX2";
  case DUT_BOARD_AUX3: return "DUT_BOARD_AUX3";
  case DUT_BOARD_AUX4: return "DUT_BOARD_AUX4";
  case DUT_BOARD_AUX5: return "DUT_BOARD_AUX5";
  case DUT_BOARD_AUX6: return "DUT_BOARD_AUX6";
  case DUT_BOARD_AUX7: return "DUT_BOARD_AUX7";
  default: return "Unexpected IDProm";
  }
}

//--------------------------------------------
// expected format is ppp-nnnn, where 
//   ppp  is prefix, 
//   nnnn is part number 
//--------------------------------------------
unsigned int SYSTEM_PR_DB_IDPROM_DMD::extractPrefix(std::string const &str)
{
  if (str.length() < 8 || '-' != str.at(3))
    return 0; // not of minimum length and format for "ppp-"

  unsigned int var(atoi(str.substr(0, 3).c_str()));
  return var;
}

unsigned int SYSTEM_PR_DB_IDPROM_DMD::extractPartNumber(std::string const &str)
{
  if (str.length() < 8 || '-' != str.at(3))
    return 0; // not of minimum length and format for "ppp-nnnn"

  unsigned int partNum(atoi(str.substr(4, 4).c_str()));
  return partNum;
}

unsigned int SYSTEM_PR_DB_IDPROM_DMD::extractVariation(std::string const &str)
{
  unsigned int var(atoi(str.c_str()));
  return var;
}

void SYSTEM_PR_HEAD_TYPE_DMD::Read(StringS &value)
{
  value = "DMD";
  //   CSCCmdTestHeadInfo *THInfo = new CSCCmdTestHeadInfo;
  //   value = (THInfo->getName()).c_str();
  //   delete THInfo;
}

bool SYSTEM_PR_SYNC_SETUP_DMD::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  bool isValid(true);
  SYSTEM_SYNC_SETUP_STRUCT const &val(static_cast<SYSTEM_SYNC_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case SYSTEM_SYNC_CONNECT_TASK:
  case SYSTEM_SYNC_DISCONNECT_TASK:
    // Applies to SYSTRIGOUTs and SYSTRIGINs only
    for (utl_IPinMLIter pinItr(pins.Begin()); isValid && !pinItr.End(); ++pinItr) {
      int const hwType((*pinItr).GetHardwareType());
      isValid = (SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGOut() == hwType ||
                 SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGIn() == hwType);
    }
    if (!isValid)
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
                      *sysPropMgr->GetCurrentPins(), NO_SITES,
                      "Property", GetName(), __FILE__, __LINE__);
    // no validation of val.SyncRefSource (all values accepted)
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (SYSTEM_DMD/SYS_SYNC_CONNECT)", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    isValid = false;
  }
  return isValid;
}

bool SYSTEM_PR_SYNC_SETUP_DMD::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{
  bool isValid(true);
  SYSTEM_SYNC_SETUP_STRUCT const &val(static_cast<SYSTEM_SYNC_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case SYSTEM_SYNC_CONNECT_TASK:
  case SYSTEM_SYNC_DISCONNECT_TASK:
    // Applies to SYSTRIGOUTs and SYSTRIGINs only
    isValid = (SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGOut() == hwType ||
               SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGIn() == hwType);
    if (!isValid)
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin", hwType,
                      "Property", GetName(), __FILE__, __LINE__);
    // no validation of val.SyncRefSource (all values accepted)
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (SYSTEM_DMD/SYS_SYNC_CONNECT)", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    isValid = false;
  }
  return isValid;
}

void SYSTEM_PR_SYNC_SETUP_DMD::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // Applies to SYSTRIGOUTs and SYSTRIGINs only
  SYSTEM_SYNC_SETUP_STRUCT const &val(static_cast<SYSTEM_SYNC_SETUP_STRUCT const &>(value));
  DIBUType *instrument(static_cast<DIBUType *>(UTL_DMDGetInstrumentType(DMD_TYPE))); // pinless
  utl_IPinMLIter pinItr;
  switch (val.Task) {
  case SYSTEM_SYNC_CONNECT_TASK: {
    utl_IRIntM1DIter syncRefLineItr(val.SyncRefLine, pinItr);
    // loop through active sites and set DMD HW sites
    UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        utl_PinSRec const &pinSrec(*pinItr);
        int const syncRefLine(*syncRefLineItr);
        if (syncRefLine < 0)
          continue; // invalid syncref

        // if here, Validate() guarantees pin is SYSTRIGINx or SYSTRIGOUTx
#ifdef DMD_SYNC_DEBUG
        std::cout << "connect trigger pin=" << pinSrec.GetPinName() << " SITE_" << site << ", syncLine=" << syncRefLine << std::endl;
#endif
        try {
          // FIXME: Arm the DIBU for the destination lines only (???)
          if (instrument) {
          if (pinSrec.GetHardwareType() == SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGIn()) {

              Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
              int module;
              translator.systemSlot2physicalCageSlot(pinSrec.GetBoardSlot(), module);
              DIBUCardImp *pDIBUCard(instrument->getDibuCardImpBySlot(translator.physicalCageSlot2systemSlot(module, 9)));
            pDIBUCard->armDibu(syncRefLine, syncRefLine);
        	SysPRTrigInStatus->SetCache (inst, CONNECT_ON);
        	SysPRTrigInSyncRef->SetCache (inst, val.Name);
            if (syncRefLine != driverInstance->getSyncLine(inst))
            {
            	SysPRTrigOutStatus->SetCache(inst, CONNECT_OFF);
            	SysPRTrigOutSyncRef->SetCache(inst, "");
            }
          }
          else
          {
          	SysPRTrigOutStatus->SetCache (inst, CONNECT_ON);
          	SysPRTrigOutSyncRef->SetCache (inst, val.Name);
            if (syncRefLine != driverInstance->getSyncLine(inst))
            {
            	SysPRTrigInStatus->SetCache(inst, CONNECT_OFF);
            	SysPRTrigInSyncRef->SetCache(inst, "");
            }
          }
        }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*sysPropMgr->GetCurrentPins(), site, sysPropMgr->GetPropertyName(SYSTEM_PR_SYNC_SETUP))
        driverInstance->setSyncLine(pinSrec.GetInstance(), syncRefLine);
      }
    break;
  }
  case SYSTEM_SYNC_DISCONNECT_TASK: {
    // loop through active sites and set DMD HW sites
    UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        utl_PinSRec const &pinSrec(*pinItr);
        int const syncLine(driverInstance->getSyncLine(pinSrec.GetInstance()));
        if (syncLine < 0)
          continue; // invalid syncref error?

        try {
          if (instrument) {
            Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
            int module;
            translator.systemSlot2physicalCageSlot(pinSrec.GetBoardSlot(), module);
            DIBUCardImp *pDIBUCard(instrument->getDibuCardImpBySlot(translator.physicalCageSlot2systemSlot(module, 9)));
            pDIBUCard->disarmDibu(syncLine);
          }
#ifdef DMD_SYNC_DEBUG
          std::cout << "disconnect trigger pin=" << pinSrec.GetPinName() << " SITE_" << site << ", syncLine=" << syncLine << std::endl;
#endif
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*sysPropMgr->GetCurrentPins(), site, sysPropMgr->GetPropertyName(SYSTEM_PR_SYNC_SETUP))
       	SysPRTrigInStatus->SetCache(inst, CONNECT_OFF);
       	SysPRTrigInSyncRef->SetCache(inst, "");
       	SysPRTrigOutStatus->SetCache(inst, CONNECT_OFF);
       	SysPRTrigOutSyncRef->SetCache(inst, "");
        driverInstance->eraseSyncLine(pinSrec.GetInstance());
      }
    break;
  }
  default:
    break; // should never reach here thanks to Validate
  }
}

bool SYSTEM_PR_SYNC_TRIGGER_DMD::Validate(utl_IPinML const &pins, int const &value) const
{
  // only SYSTRIGOut can generate triggers
  bool isValid(true);
  for (utl_IPinMLIter pinItr(pins.Begin()); isValid && !pinItr.End(); ++pinItr) {
    if (SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGOut() != (*pinItr).GetHardwareType()) {
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
                      *sysPropMgr->GetCurrentPins(), NO_SITES,
                      "Property", GetName(), __FILE__, __LINE__);
      isValid = false;
    }
    else if (driverInstance->getSyncLine((*pinItr).GetInstance()) < 0) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "SyncRef is not connected for the specified pin",
                        *sysPropMgr->GetCurrentPins(), NO_SITES,
                        "Property", GetName(), __FILE__, __LINE__);
      isValid = false;
    }
  }
  return isValid;
}

bool SYSTEM_PR_SYNC_TRIGGER_DMD::Validate(int hwType, int pinIdx, const int &Value) const
{
  // only SYSTRIGOut can generate triggers
  bool isValid(hwType == SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGOut());
  if (!isValid)
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin", hwType,
                    "Property", GetName(), __FILE__, __LINE__);
  /* how to retrieve instance?
  else {
    if (driverInstance->getSyncLine((*pinItr).GetInstance()) < 0)
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "SyncRef is not connected for the specified pin",
                      hwType, "Property", GetName(), __FILE__, __LINE__);
    isValid = false;
  }*/
  return isValid;
}

void SYSTEM_PR_SYNC_TRIGGER_DMD::Write(utl_IPinML const &pins, int const &value)
{
  // only SYSTRIGOut can generate triggers
  DIBUType *instrument(static_cast<DIBUType *>(UTL_DMDGetInstrumentType(DMD_TYPE))); // pinless
  utl_IPinMLIter pinItr;
  // no need for site loop as this code is siteless
  // warning: utl_IPinML::Remove used when necessary only since it's slow and corrupts iterated data value
  // Must be used here to avoid multiple event generation
  for (pinItr = pins.Begin(utl_IPinML::Remove); !pinItr.End(); ++pinItr) {
    utl_PinSRec const &pinSrec(*pinItr);
    int const syncLine(driverInstance->getSyncLine(pinSrec.GetInstance())); // Validate guarantees it's valid
    try {
      if (instrument) {
        Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
        int module;
        translator.systemSlot2physicalCageSlot(pinSrec.GetBoardSlot(), module);
        DIBUCardImp *pDIBUCard(instrument->getDibuCardImpBySlot(translator.physicalCageSlot2systemSlot(module, 9)));
      pDIBUCard->sendDibuTrigger(syncLine);
      pDIBUCard->disConnectDibuTrigger();
      }
#ifdef DMD_SYNC_DEBUG
      std::cout << "generate trigger pin=" << pinSrec.GetPinName() << " SITE_" << pinSrec.GetSite() << ", Slot.Channel=" << pinSrec.GetBoardSlot() << '.' << pinSrec.GetBoardChannel()  << ", syncline=" << syncLine << std::endl;
#endif
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*sysPropMgr->GetCurrentPins(), pinSrec.GetSite(), sysPropMgr->GetPropertyName(SYSTEM_PR_SYNC_TRIGGER))
  }
}

bool SYSTEM_PR_SYNC_CLEAR_TRIGGER_DMD::Validate(utl_IPinML const &pins, int const &value) const
{
  // only SYSTRIGIn can control triggers state
  bool isValid(true);
  for (utl_IPinMLIter pinItr(pins.Begin()); isValid && !pinItr.End(); ++pinItr) {
    if (SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGIn() != (*pinItr).GetHardwareType()) {
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
                      *sysPropMgr->GetCurrentPins(), NO_SITES,
                      "Property", GetName(), __FILE__, __LINE__);
      isValid = false;
    }
    else if (driverInstance->getSyncLine((*pinItr).GetInstance()) < 0) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "SyncRef is not connected for the specified pin",
                        *sysPropMgr->GetCurrentPins(), NO_SITES,
                        "Property", GetName(), __FILE__, __LINE__);
      isValid = false;
    }
  }
  return isValid;
}

bool SYSTEM_PR_SYNC_CLEAR_TRIGGER_DMD::Validate(int hwType, int pinIdx, int const &value) const
{
  // only SYSTRIGIn can control triggers state
  bool isValid(SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGIn() == hwType);
  if (!isValid)
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin", hwType,
                    "Property", GetName(), __FILE__, __LINE__);
  /* how to retrieve instance?
  else {
    if (driverInstance->getSyncLine((*pinItr).GetInstance()) < 0)
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "SyncRef is not connected for the specified pin",
                      hwType, "Property", GetName(), __FILE__, __LINE__);
    isValid = false;
  }*/
  return isValid;
}

void SYSTEM_PR_SYNC_CLEAR_TRIGGER_DMD::Write(utl_IPinML const &pins, const int &value)
{
  // only SYSTRIGIn can control triggers state
  DIBUType *instrument(static_cast<DIBUType *>(UTL_DMDGetInstrumentType(DMD_TYPE))); // pinless
  utl_IPinMLIter pinItr;
  // loop through active sites and set DMD HW sites
  UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      utl_PinSRec const &pinSrec(*pinItr);
      int const syncLine(driverInstance->getSyncLine(pinSrec.GetInstance())); // Validate guarantees it's valid
      try {
        if (instrument) {
          Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
          int module;
          translator.systemSlot2physicalCageSlot(pinSrec.GetBoardSlot(), module);
          DIBUCardImp *pDIBUCard(instrument->getDibuCardImpBySlot(translator.physicalCageSlot2systemSlot(module, 9)));
        pDIBUCard->disarmDibu(syncLine);
        pDIBUCard->armDibu(syncLine, syncLine);
        }
#ifdef DMD_SYNC_DEBUG
        std::cout << "clear trigger pin=" << pinSrec.GetPinName() << " SITE_" << pinSrec.GetSite() << ", Slot.Channel=" << pinSrec.GetBoardSlot() << '.' << pinSrec.GetBoardChannel()  << ", syncline=" << syncLine << std::endl;
#endif
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*sysPropMgr->GetCurrentPins(), site, sysPropMgr->GetPropertyName(SYSTEM_PR_SYNC_CLEAR_TRIGGER))
    }
}

void SYSTEM_PR_SYNC_READ_TRIGGER_DMD::Read(utl_IPinML const &pins, BoolM1D &value)
{
  // only SYSTRIGIn can control triggers state
  DIBUType *instrument(static_cast<DIBUType *>(UTL_DMDGetInstrumentType(DMD_TYPE))); // pinless
  if (instrument == NULL) {
      value = GetInitValue();
      return; // resources not used (not created): nothing to do
  }
#ifdef DMD_SYNC_DEBUG
  std::cout << "get trigger states pins=" << (*sysPropMgr->GetCurrentPins()) << ", synclines=";
#endif
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr(value, pinItr);
  // loop through active sites and set DMD HW sites
  UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      utl_PinSRec const &pinSrec(*pinItr);
      if (SYSTEM_DMD_DRIVER::GetHWTypeSYSTRIGIn() != pinSrec.GetHardwareType()) {
        UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
                        *sysPropMgr->GetCurrentPins(), NO_SITES,
                        "Property", GetName(), __FILE__, __LINE__);
        return;
      }
      int const syncLine(driverInstance->getSyncLine(pinSrec.GetInstance()));
#ifdef DMD_SYNC_DEBUG
      std::cout << syncLine << ",";
#endif
      if (syncLine < 0) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "SyncRef is not connected for the specified pin",
                        *sysPropMgr->GetCurrentPins(), NO_SITES,
                        "Property", GetName(), __FILE__, __LINE__);
        return;
      }

      try {
        if (instrument) {
          Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
          int module;
          translator.systemSlot2physicalCageSlot(pinSrec.GetBoardSlot(), module);
          DIBUCardImp *pDIBUCard(instrument->getDibuCardImpBySlot(translator.physicalCageSlot2systemSlot(module, 9)));
        *valueItr = pDIBUCard->getDibuArmState(syncLine);
      }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*sysPropMgr->GetCurrentPins(), site, sysPropMgr->GetPropertyName(SYSTEM_PR_SYNC_CLEAR_TRIGGER))
    }
#ifdef DMD_SYNC_DEBUG
std::cout << " value=" << value << std::endl;
#endif
}

bool SYSTEM_PR_CONNECT_PIN_SETUP_DMD::Validate(UTL_GENERIC_STRUCT const &value) const
{
  SYSTEM_CONNECT_PIN_SETUP_STRUCT const &val(static_cast<SYSTEM_CONNECT_PIN_SETUP_STRUCT const &>(value));
  bool valid = false;
  // Pins are UTL_VOIDS on DisconnectAll
  if (val.Task == SYSTEM_DISCONNECT_ALL_TASK)
    return true;

  PinML pins1(val.Pins1), pins2(val.Pins2);
  if (pins1.Valid() && pins2.Valid()) {
    if (pins1.GetNumPins() == pins2.GetNumPins() ||
        pins1.GetNumPins() == 1 || pins2.GetNumPins() == 1) {
      if (val.Task == SYSTEM_DISCONNECT_PIN_TASK)
        valid = true;
      else {
        // Valid mode values are between 0 and SYS_LAST_CONNECT_MODE
        if (val.Mode1 >= SYS_DSP_MODE_SE && val.Mode1 <= SYS_MODE_ABUS &&
            val.Mode2 >= SYS_DSP_MODE_SE && val.Mode2 <= SYS_MODE_ABUS) {
          if (val.Path1 >= SYS_PATH_INSTRUMENT && val.Path1 <= SYS_PATH_RIPPLE &&
              val.Path2 >= SYS_PATH_INSTRUMENT && val.Path2 <= SYS_PATH_RIPPLE)
            valid = true;
          else
            UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid Path", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        else
          UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid Mode", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      } 
    }
    else
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid Pin numbers", NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }
  else
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin", NO_SITES, UTL_VOID, __FILE__, __LINE__);
  return valid;
}

void SYSTEM_PR_CONNECT_PIN_SETUP_DMD::Write(UTL_GENERIC_STRUCT const &value)
{
  SYSTEM_CONNECT_PIN_SETUP_STRUCT const &val(static_cast<SYSTEM_CONNECT_PIN_SETUP_STRUCT const &>(value));

  if (val.Task == SYSTEM_DISCONNECT_ALL_TASK) {
    UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
    const UTL_SYS_CONNECTION *conn;
    int conn_num = conn_mgr->GetConnectionNum();
    for (int conn_index = conn_num - 1; conn_index >= 0; --conn_index) {
      conn = &(conn_mgr->GetConnection(conn_index));
      PinML pins1 = conn->GetPin1();
      PinML pins2 = conn->GetPin2();
      SYSTEM_CONNECT_PIN_SETUP_STRUCT conStruct(SYSTEM_DISCONNECT_PIN_TASK, pins1, pins2);
      Write(conStruct);
    }
    return;
  }
  utl_IPinMLIter pinItr1, pinItr2;
  UTL_DMDSites sites;
  utl_IPinML const pins1 = UTL_GetInternalPinML(val.Pins1);
  utl_IPinML const pins2 = UTL_GetInternalPinML(val.Pins2);
  UnsignedM1D connID1(pins1.GetNumPins(), 0),     connID2(pins2.GetNumPins(), 0) ;
  UnsignedM1D connPoints1(pins1.GetNumPins(), 0), connPoints2(pins2.GetNumPins(), 0);
  SYSConnectPathS path1(val.Path1), path2(val.Path2);
  SYSConnectModeS mode1(val.Mode1), mode2(val.Mode2);
  bool isPinViMode1=false, isPinViMode2=false;

  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // TODO: if Pin is hwTypeDMM34401A, hwTypeDMM34461A or hwTypeDMM3458A store the mode in SYSTEM_PR_DMM_MEASURE_MODE property
    for (pinItr1 = pins1.Begin(site), pinItr2 = pins2.Begin(site); !pinItr1.End(), !pinItr2.End(); ++pinItr1, ++pinItr2) {
      utl_PinSRec connectPin;
      SYSConnectModeS connectMode;
      PinML pins;
      int hwType1((*pinItr1).GetHardwareType());
      int hwType2((*pinItr2).GetHardwareType());
      if (hwType1 == SYSTEM_DMD_DRIVER::GetHWTypeCAL() &&
          (hwType2 == SYSTEM_DMD_DRIVER::GetHWTypeDMM34401A() || hwType2 == SYSTEM_DMD_DRIVER::GetHWTypeDMM34461A() || hwType2 == SYSTEM_DMD_DRIVER::GetHWTypeDMM3458A())) {
        connectPin = (*pinItr1);
        connectMode = val.Mode2;
        pins = val.Pins2;
      }
      else if ((hwType1 == SYSTEM_DMD_DRIVER::GetHWTypeDMM34401A() || hwType1 == SYSTEM_DMD_DRIVER::GetHWTypeDMM34461A() || hwType1 == SYSTEM_DMD_DRIVER::GetHWTypeDMM3458A()) &&
               hwType2 == SYSTEM_DMD_DRIVER::GetHWTypeCAL()) {
        connectPin = (*pinItr2);
        connectMode = val.Mode1;
        pins = val.Pins1;
      }
      // if pin2 is of DPIN HWtype then call the Vi to connect. Currently it only supports DPin96
      else if ((hwType1 == SYSTEM_DMD_DRIVER::GetHWTypeDMM34401A() || hwType1 == SYSTEM_DMD_DRIVER::GetHWTypeDMM34461A() || hwType1 == SYSTEM_DMD_DRIVER::GetHWTypeDMM3458A()) &&
               (hwType2 == SYSTEM_DMD_DRIVER::GetDPIN96_32HWType()||
                hwType2 == SYSTEM_DMD_DRIVER::GetDPIN96_64HWType())) {
        isPinViMode2=true;
        if (val.Task == SYSTEM_CONNECT_PIN_TASK)
          viPropMgr->WriteProperty(VI_PR_ABUS_CONNECT_SETUP, val.Pins2, UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_CONNECT_TASK, path2, mode2, connID2, connPoints2));
        else
          viPropMgr->WriteProperty(VI_PR_ABUS_CONNECT_SETUP, val.Pins2, UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_DISCONNECT_TASK, path2, mode2, connID2, connPoints2));

        connectPin = (*pinItr1);
        connectMode = val.Mode1;
        pins = val.Pins1;
      }
      // if pin1 is of DPIN HWtype then call the Vi to connect. Currently it only supports DPin96
      else if ((hwType1 == SYSTEM_DMD_DRIVER::GetDPIN96_32HWType()||
                hwType1 == SYSTEM_DMD_DRIVER::GetDPIN96_64HWType()) &&
               (hwType2 == SYSTEM_DMD_DRIVER::GetHWTypeDMM34401A() || hwType2 == SYSTEM_DMD_DRIVER::GetHWTypeDMM34461A() || hwType2 == SYSTEM_DMD_DRIVER::GetHWTypeDMM3458A())) {
        isPinViMode1=true;
        if (val.Task == SYSTEM_CONNECT_PIN_TASK)
          viPropMgr->WriteProperty(VI_PR_ABUS_CONNECT_SETUP, val.Pins1, UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_CONNECT_TASK, path1, mode1, connID1, connPoints1));
        else
          viPropMgr->WriteProperty(VI_PR_ABUS_CONNECT_SETUP, val.Pins1, UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_DISCONNECT_TASK, path1, mode1, connID1, connPoints1));
        connectPin = (*pinItr2);
        connectMode = val.Mode2;
        pins = val.Pins2;
      }
      else {
        // TODO: Error
        break;
      }
      csc::SignalID sigrefID(UTL_DMDGetSignalID(connectPin));
      CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));
      try {
        if (val.Task == SYSTEM_CONNECT_PIN_TASK) {
          // there is no Calpin connection.
          if (!isPinViMode1 && !isPinViMode2 && instrument)
            instrument->connect(sigrefID);

          DMM_MEASURE_MODE mMode;
          switch (connectMode) {
          case SYS_DMM_MODE_MEASURE_V:
            mMode = DMM_MODE_MEASURE_V;
            break;
          case SYS_DMM_MODE_MEASURE_I:
            mMode = DMM_MODE_MEASURE_I;
            break;
          case SYS_DMM_MODE_MEASURE_R2W:
            mMode = DMM_MODE_MEASURE_R2W;
            break;
          case SYS_DMM_MODE_MEASURE_R4W:
            mMode = DMM_MODE_MEASURE_R4W;
            break;
          default:
            UTL_ReportError(UTL_ERR_INVALID_SETUP, "Invalid measure mode for DMM", NO_SITES, connectMode.GetStringS(), __FILE__, __LINE__);
            break;
          }
          DMMMeasureModeM1D measureMode(pins.GetNumPins(), mMode);
          dmmPropMgr->WriteProperty(DMM_PR_MEASURE_MODE, pins, measureMode);
		  ConnectStateM1D connectStateM1D(1, CONNECT_ON);
		  dmmPropMgr->WriteProperty(DMM_PR_CONNECT_STATE, pins, connectStateM1D);
        }
        else if (val.Task == SYSTEM_DISCONNECT_PIN_TASK) {
          // There is no Calpin connection.
          if (!isPinViMode1 && !isPinViMode2 && instrument)
            instrument->disconnect(sigrefID);

		  ConnectStateM1D connectStateM1D(1, CONNECT_OFF);
		  dmmPropMgr->WriteProperty(DMM_PR_CONNECT_STATE, pins, connectStateM1D);

        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*sysPropMgr->GetCurrentPins(), NO_SITES, sysPropMgr->GetPropertyName(SYSTEM_PR_CONNECT_PIN_SETUP))
    }
  }
  if (val.Task == SYSTEM_CONNECT_PIN_TASK) {
    // Report the connection to the connection manager:
    UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
    UnsignedM1D dummy(val.Pins1.GetNumPins());
    dummy = 0;
    conn_mgr->AddConnection(val.Pins1, val.Pins2,
                            val.Path1, val.Path2,
                            val.Mode1, val.Mode2,
                            dummy, dummy, dummy, dummy, ActiveSites, false);
  }
  else if (val.Task == SYSTEM_DISCONNECT_PIN_TASK) {
    // Delete the connection from the connection manager:
    UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
    const UTL_SYS_CONNECTION *conn;
    int conn_num = conn_mgr->GetConnectionNum();
    for (int conn_index = 0; conn_index < conn_num; ++conn_index) {
      conn = &(conn_mgr->GetConnection(conn_index));
      if ((val.Pins1 == conn->GetPin1() && val.Pins2 == conn->GetPin2()) ||
          (val.Pins2 == conn->GetPin1() && val.Pins1 == conn->GetPin2())) {
        conn_mgr->DeleteConnection(conn_index);
        break;
      }
    }
  }
}

/*********************************************************************/
// I2C Interface

namespace {
  unsigned int const MIN_SLAVEID=0; 
  unsigned int const MAX_SLAVEID=0x7F;
  unsigned int const MIN_ADD_LENGTH=0x0; 
  unsigned int const MAX_ADD_LENGTH=0x4; 
  unsigned int const MIN_ADDRESS=0; 
  unsigned int const MAX_ADDRESS=0xff; 
  unsigned int const MIN_DATA=0; 
  unsigned int const MAX_DATA=0xff; 
  unsigned int const WR_EN=0xfe;
  unsigned int const RD_EN=0x01;
  unsigned int const EIGHT_BITMASK=0xff;
  unsigned int const MIN_BUSINSTANCE=0; // 0 based
  unsigned int const MAX_BUSINSTANCE=3; //4 max DIBU (in IMA). 0 Based

  SYSTEM_BUS_IO_SETUP_STRUCT *busReadSetup = NULL;
  SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT *noPinBusReadSetup = NULL;
  SYSTEM_DUT_BOARD_DATA_STRUCT *dutBoardReadSetup = NULL;

  bool _readOnce=false; // we only want to generate the loadBoard interface once
 
  struct configBusSetupStruct
  {
    float ClockFrequency;
    unsigned int SlaveIDAdj; // shifted left by 1.
    unsigned int AddressLength;
  };

  typedef std::map<int,  configBusSetupStruct> BusConfigSetupMap; // int is the slot#
  BusConfigSetupMap _BusConfigSetupMap;
 

  typedef std::map<int,  Diamond::LoadBoard::HwInterface*> LbrdIfMap; // int is the slot#
  LbrdIfMap _lbInterfaces;

  Core::I2C_Bus::Speed  _i2cSpeed = Core::I2C_Bus::S100k;       
  int  _i2cDevId =0, _addrLen = 1;

  Core::I2C_Bus::Speed convertI2CBusSpeed(FloatS freq)
  {
    if (freq >= 4000e+3)
      return Core::I2C_Bus::S4M; 
    else  if (freq >= 1000e+3)
      return Core::I2C_Bus::S1M;
    else  if (freq >= 400e+3)
      return Core::I2C_Bus::S400k;
    else
      return Core::I2C_Bus::S100k;
  }

  // Loop on all the hwSlots and save the Lbrd HW interface for each Dibu slot
  bool getLbrdInterface ( ) 
  {
    if (_readOnce)
      return true;
    
    bool found(false);
    Core::Resource lbRrc("LoadBoardHandler");
    for(Core::RsrcItemIter busItr(lbRrc); !busItr.atEnd(); ++busItr) {
      Diamond::LoadBoard::HwInterface &hwIf(static_cast<Diamond::LoadBoard&>(busItr.getInstrument()).getHwInterface());
      _lbInterfaces[hwIf.getProvider().getSlotId()]= &hwIf;
      found=true; 
    }
    if (!found)// at least find one slot.
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, 
                      "No LoadBoard-handler board (ie: Dibu board) found on the tester",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    else
      _readOnce =true;
    
    return found;
  }
 
  /* Example Read with 7-bit slave ID, Address length 2.
     The Data cycle repeats "dataSize" times.
     The first 4 cycles shown as || contain ACK from the slave to the master;
	 the remaining (Data) cycles contain ACK from the master to the slave,
	 except the last Data cycle, which contains NACK (from master to slave).
       ___________________________________________________________________________________
      |7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||
      | SlaveID{7:1} W||   AddressMSB  ||   AddressLSB  ||    SlaveID   R||   Data        ||
      ----------------||---------------||---------------||---------------||---------------||
      | wcmd [0]           wcmd [1]         wcmd [2]          rcmd            Data

  */
  //read from the selected slot 
  bool DutBusI2cRead ( int slot, int addr, int dataSize, unsigned char *dataChar ) {
    
    unsigned char wcmd[6]; // 2 DevID + upto 4 address bytes.
    unsigned char rcmd; //, dataChar[dataSize];
    
    getLbrdInterface ( );
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    bool found(false);
    LbrdIfMap::iterator loadBrdItr(_lbInterfaces.find(slot));
    if (loadBrdItr != _lbInterfaces.end()){
      Cosmos::Mutex::Lock portLock(loadBrdItr->second->i2cBus().getMutex()); // Get access to port.
      Core::I2C_Bus::Speed  i2cSpeed = convertI2CBusSpeed(_BusConfigSetupMap[slot].ClockFrequency);
      loadBrdItr->second->i2cBus().init(hwc, i2cSpeed);		 		 // Select port and set scan speed.
      
      int wcSize=_BusConfigSetupMap[slot].AddressLength;
      
      rcmd    = _BusConfigSetupMap[slot].SlaveIDAdj | RD_EN; // Assure bit0 = 1 for read.
      wcmd[0] = _BusConfigSetupMap[slot].SlaveIDAdj & WR_EN; // Assure bit0 = 0 for write.
      //     stuff bytes in to wcmd.  wcmd[1] == highOrderByte wcmd[n] == LoadOrderByte.
      if (_BusConfigSetupMap[slot].AddressLength > 0){
        for (int idx=1; idx <= wcSize; idx++){
          int shift= (wcSize-idx)<<3; // shift by 0, 8, 16, 24 (depending if the Address length is 1,2,3 or 4), MSB first
          wcmd[idx] = (addr>>shift) & EIGHT_BITMASK;
        }
      }

      loadBrdItr->second->i2cBus().blockRead(hwc, wcmd, wcSize+1, &rcmd, 1, dataChar, dataSize);
      loadBrdItr->second->i2cBus().disable(hwc);		 		 		 // Done, disable access.
      
      found = true;
    }
    if (!found)
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, 
                      "No LoadBoardHandler found, in the given pin/instance",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    
    return found;
  }  

  /* Example Write with 7-bit slave ID, Address length 2
     The Data cycle repeats "dataSize" times.
     Cycles shown as || contain ACK from the slave
       ___________________________________________________________________
      |7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||
      | SlaveID{7:1} W||   AddressMSB  ||   AddressLSB  ||   Data        ||
      ----------------||---------------||---------------||---------------||
      | wcmd [0]           wcmd [1]         wcmd [2]         Data

  */
  int DutBusI2cWrite ( int slot, int addr, int dataSize, const unsigned char *dataChar) {
    
    unsigned char wcmd[6]; // 2 DevID + upto 4 address bytes.
    
    getLbrdInterface ( );
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    
    bool found(false);
    LbrdIfMap::iterator loadBrdItr(_lbInterfaces.find(slot));
    
    if ( loadBrdItr!= _lbInterfaces.end()){
      Cosmos::Mutex::Lock portLock(loadBrdItr->second->i2cBus().getMutex()); // Get access to port.
      Core::I2C_Bus::Speed  i2cSpeed = convertI2CBusSpeed(_BusConfigSetupMap[slot].ClockFrequency);
      loadBrdItr->second->i2cBus().init(hwc, i2cSpeed);		 		 // Select port and set scan speed.
      
      int wcSize=_BusConfigSetupMap[slot].AddressLength;
      
      wcmd[0] = _BusConfigSetupMap[slot].SlaveIDAdj  & WR_EN; // Assure bit0 = 0 for write.
      //     stuff bytes in to wcmd.  wcmd[1] == highOrderByte wcmd[n] == LoadOrderByte.
      if (_BusConfigSetupMap[slot].AddressLength > 0){
        for (int idx=1; idx <= wcSize; idx++){
          int shift= (wcSize-idx)<<3; // shift by 0, 8, 16, 24 (depending if the Address length is 1,2,3 or 4), MSB first
          wcmd[idx] = (addr&(EIGHT_BITMASK<<shift))>> shift; 
        }
      }
      loadBrdItr->second->i2cBus().blockWrite(hwc, wcmd, wcSize+1, dataChar, dataSize);
      loadBrdItr->second->i2cBus().disable(hwc);		 		 		 // Done, disable access.
      found = true;
    }
    
    if (!found)
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, 
                      "No LoadBoardHandler found, in the given pin/instance",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    
    return found;
  }
  
} // namespace

bool SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP_DMD::Validate(const UTL_GENERIC_STRUCT &value) const
{

  SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT const &val(static_cast<SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT const &>(value));
  bool isValid(true);

  // Address Length is 0 to 4.
  if ( (val.AddressLength<MIN_ADD_LENGTH)||(val.AddressLength>MAX_ADD_LENGTH)){
    isValid=false;
    
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                    "Invalid Address length.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Address Length", val.AddressLength,
                    "Min", (UnsignedS)MIN_ADD_LENGTH,
                    "Max", (UnsignedS)MAX_ADD_LENGTH,
                    __FILE__, __LINE__);
  }
  
  // Only SlaveID of 7 bits is supported.
  if ((val.SlaveID < MIN_SLAVEID ) ||(val.SlaveID > MAX_SLAVEID ))
    {
      isValid=false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid SlaveID.",
                   UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SlaveID", (UnsignedS)val.SlaveID,
                    "Min", (UnsignedS)MIN_SLAVEID,
                    "Max", (UnsignedS)MAX_SLAVEID,
                    __FILE__, __LINE__);
  }

   // only supports instances 0 - 3
    if ( (val.BusInstance < MIN_BUSINSTANCE) || (val.BusInstance > MAX_BUSINSTANCE)) {
	    isValid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "InValid bus instance.",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Bus Instance", val.BusInstance,
                      "Min", (UnsignedS)MIN_BUSINSTANCE,
                      "Max", (UnsignedS)MAX_BUSINSTANCE,
                      __FILE__, __LINE__);
    }

    // only supports bus type I2c for now
    if ((val.BusType != SYSBusTypeS(SYS_BUS_I2C))) {
	    isValid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Invalid bus type; DMD only supports SYS_BUS_I2C.",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Bus Type", val.BusType,
                      __FILE__, __LINE__);
    }

  return isValid;

}


void SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP_DMD::Write(UTL_GENERIC_STRUCT const &value)
{
  SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT& val= (SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT&)value;
  int slot  (9); // DIBU is always in slot 9.
    _BusConfigSetupMap[slot].ClockFrequency= val.ClockFrequency;
    _BusConfigSetupMap[slot].SlaveIDAdj= (val.SlaveID << 1);
    _BusConfigSetupMap[slot].AddressLength= val.AddressLength; 
}

class systemEeprom {
  Core::I2C_EepromAuto     _i2cEep;
  bool _isValid;
  Diamond::LBEepUserSec userSection;

public:
  systemEeprom(Core::HWContext &hwc, CommonSys::LoadBoard::HwInterface &hwif, const DUTBoardIDPromS &IDProm);
  bool isValid() { return _isValid; }
  Core::Eeprom &getSection() { return userSection; }

private: // Disallow copies of any kind.
  systemEeprom(const systemEeprom&);
  systemEeprom &operator=(const systemEeprom&);
};

systemEeprom::systemEeprom(Core::HWContext &hwc, CommonSys::LoadBoard::HwInterface &hwIf, const DUTBoardIDPromS &IDProm) :
  _i2cEep(hwIf.getProvider(), "lbrdEep", hwIf.idI2c(), IDProm - DUT_BOARD_MAIN),
  userSection(_i2cEep)
{
	_i2cEep.detect(hwc);
	_isValid = _i2cEep.isAvailable(hwc);
}

void SYSTEM_PR_DB_EEPROM_SETUP_DMD::Write(const UTL_GENERIC_STRUCT& value)
{
	SYSTEM_DUT_BOARD_DATA_STRUCT& st = (SYSTEM_DUT_BOARD_DATA_STRUCT&)value;

	if (sysPropMgr->GetSimulation())
		return;

    switch (st.Task)
    {
    	case SYSTEM_DUT_WRITE_TASK:
    	{
    		Core::Resource lbrdHandlers("LoadBoardHandler");
    		CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
    		CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());

    		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    		Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);

    		systemEeprom sysEep(hwc, hwIf, st.IDProm);
		if (!sysEep.isValid()) {
		        std::stringstream element;
			element << "Eeprom at chip ID" << st.IDProm - DUT_BOARD_MAIN << ", was not found";
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, element.str().c_str());
			return;
		}
		Core::Eeprom &user_section(sysEep.getSection());

    		int size = st.Data.GetSize();
    		unsigned char data[size];

			//write process will be terminated if the customer
			//tries to write more bytes than will fit into eeprom
			if ((st.Address + size) > user_section.getSize())
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Address + Count is out of eeprom user space");
				return;
			}

    		for(int i = 0; i < size; ++i)
    		{
    			if (st.Data[i] < 0 || st.Data[i] > 255)
    			{
    				std::stringstream element;
    				element << "Data element[" << i << "]=" << st.Data[i] << " exceeds range. Value must be 0 to 255.";
    				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, element.str().c_str());
    				return;
    			}
    			data[i] = (unsigned int)st.Data[i];
    		}

    		user_section.write(hwc, st.Address, data, size, true, false); //will write array of 1-byte data into eeprom
    	}
    	break;

    	case SYSTEM_DUT_READ_TASK:
    	{
    		//save the setup to global variable 'dutBoardReadSetup'
    		//'dutBoardReadSetup' is used in SYSTEM_PR_DB_READ_EEPROM property
    		dutBoardReadSetup = &st;
    		//SYSTEM_PR_DB_READ_EEPROM_DMD property is called
    		//from generic driver to finish reading data
    	}
    	break;
    }
}

void SYSTEM_PR_DB_READ_EEPROM_DMD::Read(UnsignedS1D& data)
{

	Core::Resource lbrdHandlers("LoadBoardHandler");
	CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
	CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);

	systemEeprom sysEep(hwc, hwIf, dutBoardReadSetup->IDProm);
	if (!sysEep.isValid()) {
	  std::stringstream element;
	  element << "Eeprom at chip ID" << dutBoardReadSetup->IDProm - DUT_BOARD_MAIN << ", was not found";
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, element.str().c_str());
	  return;
	}
	Core::Eeprom &user_section(sysEep.getSection());

	//read process will be terminated if the customer
	//tries to read more bytes than will fit into eeprom
	if ((dutBoardReadSetup->Address + dutBoardReadSetup->Count) > user_section.getSize())
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Address + Count is out of eeprom user space");
		return;
	}

	unsigned char result[(unsigned int)dutBoardReadSetup->Count];
	user_section.read(hwc, dutBoardReadSetup->Address, result, dutBoardReadSetup->Count);
	for(int i = 0; i < (unsigned int)dutBoardReadSetup->Count; ++i)
		data[i] = (unsigned int)result[i];
}

bool SYSTEM_PR_BUS_NO_PIN_IO_SETUP_DMD::Validate(const UTL_GENERIC_STRUCT& value) const {
    SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT& busSetup = (SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT&)value;
    bool valid = true;
    
    // only supports read and write of word
    if (busSetup.Task != SYSTEM_BUS_WRITE_WORD_TASK
        && busSetup.Task != SYSTEM_BUS_READ_WORD_TASK
        && busSetup.Task != SYSTEM_BUS_WRITE_ARRAY_TASK
        && busSetup.Task != SYSTEM_BUS_READ_ARRAY_TASK){
      valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "DUT Bus. Only supports Write Word and Read Word",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      __FILE__, __LINE__);
      
    }
    
    // only supports instances 0 - 3
    if ( (busSetup.BusInstance < MIN_BUSINSTANCE) || (busSetup.BusInstance > MAX_BUSINSTANCE)) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "InValid bus instance.",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Bus Instance", busSetup.BusInstance,
                      "Min", (UnsignedS)MIN_BUSINSTANCE,
                      "Max", (UnsignedS)MAX_BUSINSTANCE,
                      __FILE__, __LINE__);
    }

    // only supports bus type I2c for now
    if ((busSetup.BusType != SYSBusTypeS(SYS_BUS_I2C))) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Invalid bus type; DMD only supports SYS_BUS_I2C.",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Bus Type", busSetup.BusType,
                      __FILE__, __LINE__);
    }

    // valid Address range is 0 thru 0xff 
     if (busSetup.Address < MIN_ADDRESS || busSetup.Address >  MAX_ADDRESS) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "InValid Address range.",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Address", busSetup.Address,
                      "Min", (UnsignedS)MIN_ADDRESS,
                      "Max", (UnsignedS)MAX_ADDRESS,
                      __FILE__, __LINE__);
    }

    // valid Data range is 0 thru 0xff.
     // There is nothing to check for Read.
    if (busSetup.Task == SYSTEM_BUS_WRITE_WORD_TASK || busSetup.Task == SYSTEM_BUS_WRITE_ARRAY_TASK){
      unsigned int count = (int)unsigned(busSetup.Count);
      for (int idx=0; (idx<count) && (idx<busSetup.Data.GetSize()); idx++)
        {
          unsigned int dataUInt = (unsigned int)busSetup.Data[idx];
          if (dataUInt < MIN_DATA  || dataUInt > MAX_DATA ) {
            valid = false;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                            "InValid Data range.",
                            UTL_VOID, NO_SITES,
                            "Property", this->GetName(),
                            "Data", (UnsignedS)dataUInt,
                            "Min", (UnsignedS)MIN_DATA,
                            "Max", (UnsignedS)MAX_DATA,
                            __FILE__, __LINE__);
          }
        }
    }  

    return valid;
  }

  // write
void SYSTEM_PR_BUS_NO_PIN_IO_SETUP_DMD::Write(const UTL_GENERIC_STRUCT& value) {
    SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT& busSetup = (SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT&)value;

    switch (busSetup.Task) {
    case SYSTEM_BUS_WRITE_WORD_TASK: 
    case SYSTEM_BUS_WRITE_ARRAY_TASK: {
      int slot(9); // DIBU slot is always 9.
      int regAddr (busSetup.Address);
      
      if (busSetup.BusType == SYSBusTypeS(SYS_BUS_I2C)){
        int asize = busSetup.Data.GetSize();
        unsigned char *buffer = new unsigned char[asize];
        for (int iloop = 0; iloop < asize; iloop++)
          {
            buffer[iloop] = (unsigned char) busSetup.Data[iloop];
          }
        DutBusI2cWrite (  slot,  regAddr, asize, buffer);
        delete[] buffer;
      } 
    }
      break;
      
    case SYSTEM_BUS_READ_WORD_TASK:
    case SYSTEM_BUS_READ_ARRAY_TASK:{
      // save the setup to global variable 'noPinBusReadSetup'
      // 'noPinBusReadSetup' is used in SYSTEM_PR_BUS_NO_PIN_READ_DATA property
      noPinBusReadSetup = &busSetup;  
      
      // SYSTEM_PR_BUS_NO_PIN_READ_DATA_DMD property is called 
      // from generic driver to finish reading data
    }
      break;
      
    } //switch (busSetup.Task) 
}


void SYSTEM_PR_BUS_NO_PIN_READ_DATA_DMD::Read (UnsignedS1D& data) {

  int regAddr  = (unsigned short)(noPinBusReadSetup->Address);
  int value = 0; 
  int slot(9); //Dibu slot is always 9.

  if (noPinBusReadSetup->BusType == SYSBusTypeS(SYS_BUS_I2C)){
    int asize (noPinBusReadSetup->Count);
    unsigned char *buffer = new unsigned char[asize];
    DutBusI2cRead (slot, regAddr, asize, buffer);
    for (int iloop = 0; iloop < asize; iloop++)
      {
          data[iloop] = buffer[iloop];
      }
    delete[] buffer;
  } 
}



bool SYSTEM_PR_CONFIG_BUS_SETUP_DMD::Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT &value) const
{

  SYSTEM_CONFIG_BUS_SETUP_STRUCT const &val(static_cast<SYSTEM_CONFIG_BUS_SETUP_STRUCT const &>(value));
  bool isValid(true);

  // Address Length is 0 to 4.
  if ( (val.AddressLength<MIN_ADD_LENGTH)||(val.AddressLength>MAX_ADD_LENGTH)){
    isValid=false;
    
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                    "Invalid Address length.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Address Length", val.AddressLength,
                    "Min", (UnsignedS)MIN_ADD_LENGTH,
                    "Max", (UnsignedS)MAX_ADD_LENGTH,
                    __FILE__, __LINE__);
  }
  
  // Only SlaveID of 7 bits is supported.
  if ((val.SlaveID < MIN_SLAVEID ) ||(val.SlaveID > MAX_SLAVEID ))
    {
      isValid=false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid SlaveID.",
                   UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SlaveID", (UnsignedS)val.SlaveID,
                    "Min", (UnsignedS)MIN_SLAVEID,
                    "Max", (UnsignedS)MAX_SLAVEID,
                    __FILE__, __LINE__);
  }

  return isValid;

}


bool SYSTEM_PR_CONFIG_BUS_SETUP_DMD::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{
  SYSTEM_CONFIG_BUS_SETUP_STRUCT const &val(static_cast<SYSTEM_CONFIG_BUS_SETUP_STRUCT const &>(value));
  bool isValid(true);
  
  isValid = SYSTEM_DMD_DRIVER::GetHWTypeI2C() == hwType ; // only supports I2C not DUTIO.
  if (!isValid)
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
                    hwType,
                    "Property", GetName(),
                    __FILE__, __LINE__);
  
  // Address Length is 0 to 4.
  if ( (val.AddressLength<MIN_ADD_LENGTH)||(val.AddressLength>MAX_ADD_LENGTH)){
    isValid=false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                    "Invalid Address length.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Address Length", val.AddressLength,
                    "Min", (UnsignedS)MIN_ADD_LENGTH,
                    "Max", (UnsignedS)MAX_ADD_LENGTH,
                    __FILE__, __LINE__);
  }

  // Only SlaveID of 7 bits is supported.
  if ((val.SlaveID < MIN_SLAVEID ) ||(val.SlaveID > MAX_SLAVEID ))
    {
      isValid=false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid SlaveID.",
                   UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SlaveID", (UnsignedS)val.SlaveID,
                    "Min", (UnsignedS)MIN_SLAVEID,
                    "Max", (UnsignedS)MAX_SLAVEID,
                    __FILE__, __LINE__);
  }

  return isValid;
}


void SYSTEM_PR_CONFIG_BUS_SETUP_DMD::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  SYSTEM_CONFIG_BUS_SETUP_STRUCT& val= (SYSTEM_CONFIG_BUS_SETUP_STRUCT&)value;
  // Save the configurations/setings per slot
  for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {    
    int slot  ((*pinItr).GetBoardSlot());
    _BusConfigSetupMap[slot].ClockFrequency= val.ClockFrequency;
    _BusConfigSetupMap[slot].SlaveIDAdj= (val.SlaveID << 1);
    _BusConfigSetupMap[slot].AddressLength= val.AddressLength;
  } 
}


bool SYSTEM_PR_BUS_IO_SETUP_DMD::Validate(utl_IPinML const &pins,UTL_GENERIC_STRUCT  const &value) const
{
  SYSTEM_BUS_IO_SETUP_STRUCT const &val(static_cast<SYSTEM_BUS_IO_SETUP_STRUCT const &>(value));
  bool isValid(true);

  for (utl_IPinMLIter pinItr(pins.Begin()); isValid && !pinItr.End(); ++pinItr) {
    int const hwType((*pinItr).GetHardwareType());
    isValid = (SYSTEM_DMD_DRIVER::GetHWTypeI2C() == hwType );
   
    if (!isValid){
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin type, DIBUI2C1.",
                      *sysPropMgr->GetCurrentPins(), NO_SITES,
                      "Property", GetName(),
                      __FILE__, __LINE__);
      break;
    }

    // valid Address range is 0 thru 0xff 
    if ((val.Address < MIN_ADDRESS) || (val.Address > MAX_ADDRESS)){
      isValid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "InValid Address range.",
                      UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Address", val.Address,
                      "Min", (UnsignedS)MIN_ADDRESS,
                      "Max", (UnsignedS)MAX_ADDRESS,
                      __FILE__, __LINE__);
    }
    
    // valid Data range is 0 thru 0xff 
    if ((val.Data < MIN_DATA) || (val.Data > MAX_DATA )){
      isValid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "InValid Data range .",
                      UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Data", val.Data,
                      "Min", (UnsignedS)MIN_DATA,
                      "Max", (UnsignedS)MAX_DATA,
                      __FILE__, __LINE__);
    } 
    if (!isValid)
      break;
  }
  
  return isValid;
}

bool SYSTEM_PR_BUS_IO_SETUP_DMD::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{

  SYSTEM_BUS_IO_SETUP_STRUCT const &val(static_cast<SYSTEM_BUS_IO_SETUP_STRUCT const &>(value));
  bool isValid(true);
  
  isValid = (SYSTEM_DMD_DRIVER::GetHWTypeI2C() == hwType);
  if (!isValid)
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
                    hwType,
                    "Property", GetName(),
                    __FILE__, __LINE__);
  
  
  // valid Address range is 0 thru 0xff 
  if ((val.Address < MIN_ADDRESS) || (val.Address >  MAX_ADDRESS)){
    isValid = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                    "InValid Address range.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Address", val.Address,
                    "Min", (UnsignedS)MIN_ADDRESS,
                    "Max", (UnsignedS)MAX_ADDRESS,
                    __FILE__, __LINE__);
    
  }
  
  // valid Data range is 0 thru 0xff 
  if ((val.Data < MIN_DATA) || (val.Data > MAX_DATA )) {
    isValid = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                    "InValid Data range.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Data", val.Data,
                    "Min", (UnsignedS)MIN_DATA,
                    "Max", (UnsignedS)MAX_DATA,
                    __FILE__, __LINE__);
  } 
  
  return isValid;
}

void SYSTEM_PR_BUS_IO_SETUP_DMD::Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT &value)
{
  SYSTEM_BUS_IO_SETUP_STRUCT  &val = (SYSTEM_BUS_IO_SETUP_STRUCT &)value;

  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter dataItr(val.Data, pinItr);
  // need to save the slots that we already iterated on so we can skip the redundant resources.
  typedef std::list<int> IntList; 
  IntList intList;

  bool  foundRedundantSlot= false;

  switch (val.Task) {
  case SYSTEM_BUS_WRITE_WORD_TASK:
  case SYSTEM_BUS_WRITE_ARRAY_TASK:{
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) { 
      // get HW type from the iterator and check if it's HW types
      int hwType = (*pinItr).GetHardwareType();
      int slot  ((*pinItr).GetBoardSlot());
      
      //iterate in the slot list and check if the current slot is in the list.
      //The list will contain the slots that are not redundant. 
      foundRedundantSlot=false;
      for (IntList::const_iterator str(intList.begin()), sEnd(intList.end()); str != sEnd; ++str) {
        if (slot == *str) {
          foundRedundantSlot=true;
          break;
        }
      }
      //if the slot is redundant then, skip to the next one.
      if (foundRedundantSlot) 
        continue;
      
      intList.push_back(slot); // save this new slot to the list

      int regAddr  = (val.Address);

      if (hwType == SYSTEM_DMD_DRIVER::GetHWTypeI2C()){        
        int asize = val.Data.GetSize();
        unsigned char *buffer = new unsigned char[asize];
        SITE site = (*pinItr).GetSite();
        for (int iloop = 0; iloop < asize; iloop++)
          {
            buffer[iloop] = (unsigned char) val.Data[site][iloop];
          }
        DutBusI2cWrite (  slot,  regAddr, asize, buffer);
        delete[] buffer;
      }//if hwtypw is I2c bus

    }
  }
    break;

  case SYSTEM_BUS_READ_WORD_TASK:
  case SYSTEM_BUS_READ_ARRAY_TASK:{
    // save the setup to global variable 'busReadSetup'
    // 'busReadSetup' is used in SYSTEM_PR_BUS_READ_DATA property
     busReadSetup = &val;  
  }
    break;
  } //switch (val.Task) {
}

void SYSTEM_PR_BUS_READ_DATA_DMD::Read(utl_IPinML const &pins, UnsignedM1D &data)
{
  utl_IPinMLIter pinItr;
  int value = 0;
  // need to save the slots and sites that we already iterated on so we can skip the redundant slots.
  typedef std::map<int, SITE> SlotSiteMap; // slot, site#
  SlotSiteMap slotSiteMap;
  bool foundRedundantSlot=false;
  SITE savedSite;

  utl_IRWUnsignedM1DIter dataItr(data, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const hwType((*pinItr).GetHardwareType());
    int slot  ((*pinItr).GetBoardSlot());

 
    // if the slot is redundant, then copy the saved data to the current site and skip this slot.
    //iterate in the slot list and check if the current slot is in the saved map.
    //The Map will contain the slots that are not redundant. 
    foundRedundantSlot=false;

    SlotSiteMap::iterator slotSiteItr;
    for ( slotSiteItr=slotSiteMap.begin(); slotSiteItr!= slotSiteMap.end(); slotSiteItr++ ){
      if (slot == (*slotSiteItr).first){
        foundRedundantSlot=true;
        savedSite = (*slotSiteItr).second;
        break;
      }
    }

    if (!foundRedundantSlot)
      slotSiteMap[slot]=(*pinItr).GetSite(); //if not redundant,then save this new slot and site   
    

    if(SYSTEM_DMD_DRIVER::GetHWTypeI2C() == hwType ) {
      SITE site = (*pinItr).GetSite();
    //if the slot is redundant then save the data of current site then skip to the next slot.
      int asize (busReadSetup->Count);
      if (foundRedundantSlot) {
        for (int iloop1 = 0; iloop1 < asize; iloop1++)
          {
            data[site][iloop1] = data[savedSite][iloop1];
          }
        continue;
      }

      int addrRd =  busReadSetup->Address;
      unsigned char *buffer = new unsigned char[asize];

      DutBusI2cRead (slot, busReadSetup->Address, asize, buffer);
       for (int iloop = 0; iloop < asize; iloop++)
        {
          data[site][iloop] = buffer[iloop];
        }
      delete[] buffer;
    } 
  }
}

// keep instance name below lower case
// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_dmd_system_driver_instance()
{
  if (!driverInstance)
    driverInstance = new SYSTEM_DMD_DRIVER();
  sysPropMgr = driverInstance->GetPropertyManager();
  return driverInstance;
}

void SYSTEM_DMD_I2C_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  RegisterPanel(SYSTEM_DMD_NAME, I2C_GDT_PANEL, new UTL_GDT_PANEL("GDT_SYS_Link6", "SYS_i2c.xml", "DMD_I2C", GetHardwareType()));
}

void SYSTEM_DMD_PWR_GDT_Instrument::InitializeSpecific(void)
{
  RegisterPanel(SYSTEM_DMD_NAME, SYS_GDT_PANEL, new UTL_GDT_PANEL("GDT_SYS_Link1", "SYS_PowerStatus.xml", "DMD_SYSTEM", GetHardwareType()));
}


