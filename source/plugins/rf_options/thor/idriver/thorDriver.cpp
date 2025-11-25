/*************************************************************************\
* (c) Copyright 2019-2000, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "thorDriver.h"
#include "target_name.h"
#include "cap/area/CapArea.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/ResourceManager.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"

// rf library
#include "UTLRFSupport.h"
#include "support_lib/rf/rf_properties.h"

using namespace LTXC;
using Thor::ThorDRIVER;

#define THOR_VERSION BUILD_ID

namespace {
  unsigned const MAX_RESOURCES_PER_BOARD_THOR = 1;
  unsigned const MAX_NUM_SITES = 8;
  char const *const THOR_PHYSICAL_NAME = "thor";
  char const *const THOR_HWTYPE_NAME   = "THOR_RF";
  char const *const THOR_CHAN_PREFIX   = "THORRF";
  // Need to use the existing rf family name (or area name) in order to load the thor library in
  // the plugin directory ($CUSTOMER_DIR/plugins/idrivers/required/rf/thor); otherwise, we need
  // to create the new family name (thor) and a dummy apps or diags in it similar to tailor.
  char const *const THOR_GENERIC_NAME  = "rf";
}

// to avoid exception when calling rf APIs that don't have PinML in parameter, need to implement
// the folowing default properties.

class UTL_THOR_PR_SETUP : public UTL_PROPERTY_STRING_S
{
public:
  // constructor
  UTL_THOR_PR_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description)
    : UTL_PROPERTY_STRING_S (property_id, description, "") {}
  // write
  void Write(const StringS& value) {}
};

class UTL_THOR_PR_PREPARE : public UTL_PROPERTY_INT
{
public:
  // constructor
  UTL_THOR_PR_PREPARE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description)
    : UTL_PROPERTY_INT (property_id, description) {}
  // write
  void Write(const int& value) {}
};

class UTL_THOR_PR_INITIALIZE : public UTL_PROPERTY_INT
{
public:
  // constructor
  UTL_THOR_PR_INITIALIZE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description)
    : UTL_PROPERTY_INT (property_id, description) {}

  // write
  void Write(const int& value) {}
};

class UTL_THOR_PR_QUIET_MODE : public UTL_PROPERTY_BOOL_S
{
public:
  // constructor
  UTL_THOR_PR_QUIET_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description)
    : UTL_PROPERTY_BOOL_S (property_id, description, false) {}

  // write
  void Write(const BoolS& QuietMode) {}
};

class UTL_THOR_PR_SET_USERCAL : public UTL_PROPERTY_STRUCT
{
public:
  UTL_THOR_PR_SET_USERCAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description)
    : UTL_PROPERTY_STRUCT (property_id, description), userCal(NULL) {}
  void Write (const UTL_GENERIC_STRUCT& value);
  RFUserCal* getUserCal() { return (userCal ? (userCal->isOn() ? userCal : NULL) : NULL); }
private:
  RFUserCal* userCal;
};

void UTL_THOR_PR_SET_USERCAL::Write(const UTL_GENERIC_STRUCT& value)
{
  //converts the given generic struct value into the USERCAL_STRUCT, then extracts the RFUserCal data
  userCal = ((const UTL_RF_SET_USERCAL_STRUCT&)value).data;

  return;
}

class UTL_THOR_PR_MODIFY_CAL_FILE : public UTL_PROPERTY_STRUCT
{
public:
  UTL_THOR_PR_MODIFY_CAL_FILE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_STRUCT(property_id, description) { }

  bool Validate (const UTL_GENERIC_STRUCT& value) const { return true; }
  bool Validate (int hw_type, const UTL_GENERIC_STRUCT& value) const { return true; }
  void Write (const UTL_GENERIC_STRUCT& value) {}
};

ThorDRIVER::ThorDRIVER():
  UTL_DRIVER(THOR_PHYSICAL_NAME, THOR_GENERIC_NAME, THOR_VERSION, UTL_DRIVER_TYPE_PHYSICAL),
  hwType(UTL_INVALID_HARDWARE_TYPE), hwTypeName(THOR_HWTYPE_NAME)
{
  // Register all supported hardware types:
  hwType = RegisterHardwareType(THOR_HWTYPE_NAME);
}

ThorDRIVER::~ThorDRIVER() {
}

void ThorDRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  LTXC::Core::Resource thorRsrcs(THOR_HWTYPE_NAME);
  OkayToUnload = thorRsrcs.empty();
}

void ThorDRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // May need to create a resource for SMC+ to work correctly.
  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptor:
    UTL_RESOURCE_ANALOG_DESCRIPTOR *rsrc = new UTL_RESOURCE_ANALOG_DESCRIPTOR(
      THOR_HWTYPE_NAME,
      MAX_RESOURCES_PER_BOARD_THOR,
      1,
      1,
      EVc_AnalogPin,
      PINTYPE_RESOURCE_PIN);
    UTL_RESOURCE_BOARD_INFO boardInfo;
    rsrc->SetPrefix(THOR_CHAN_PREFIX);
    rsrc->SetMaxSite(MAX_NUM_SITES);
    boardInfo.HardwareType      = hwType;
    boardInfo.BoardName         = hwTypeName;
    boardInfo.PartNumber        = "974-1798"; // ThorRF TIB1
    boardInfo.Revision          = "";
    boardInfo.MinVariation      = 0;
    boardInfo.MaxVariation      = 255;
    rsrc->AddHardwareType( hwType, boardInfo );
    boardInfo.PartNumber        = "999-2222"; // ThorRF TIB2
    rsrc->AddHardwareType( hwType, boardInfo );
    boardInfo.PartNumber        = "974-1819"; // ThorRF HPRF DI Motherboard
    rsrc->AddHardwareType( hwType, boardInfo );
    boardInfo.PartNumber        = "979-1819"; // ThorRF HPRF DI (Top Level Assembly)
    rsrc->AddHardwareType( hwType, boardInfo );

    RegisterResource(rsrc);

    // register apps properties
    RegisterAppsProperties(MAX_RESOURCES_PER_BOARD_THOR);
  }
}

void ThorDRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  // no cache, no hw reset, thus noop
  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  break; //No Action at this time
  case UTL_DRIVER_EVENT_POWER_CYCLED:
    //reset ecbits module so that CPLD design rev can be read back
    //enclosures
    {
      Core::Resource myRsrc("THOR_RF");
      Core::Instrument &myInstr(myRsrc.getFirstResourceItem().getInstrInfo().getInstr());
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      for(unsigned e = 1; e <= MAX_NUM_SITES; ++e){
        std::stringstream moduleNameStream;
        moduleNameStream << "HPRFEnc" << e;
        LTXC::Core::InstrumentModule *myModulePtr = myInstr.findModule(moduleNameStream.str());
        if (myModulePtr != NULL) {
          if (myModulePtr->doesExist()){
            std::stringstream busNameStream;
            busNameStream << "EncBus" << e;
            reg.setRegisterBus(myInstr.getRegisterBusByName(busNameStream.str()));
            reg.write(3,0); //select ecbit module 0
            reg.write(1,1); //issue reset
            reg.waitForTag(reg.getTag(50)); //50 us
          }
        }
      }
    }
  break;
  default:
  break;
  }
}

void ThorDRIVER::RegisterAppsProperties(int maxChannels)
{
  UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP_ONLY = (UTL_PROPERTY_DESCRIPTION)(
    UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
  UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE = (UTL_PROPERTY_DESCRIPTION)(
    UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);

  RegisterProperty (new UTL_THOR_PR_SETUP(UTL_RF_PR_SETUP, DESCRIPTION_SETUP_ONLY));
  RegisterProperty (new UTL_THOR_PR_PREPARE(UTL_RF_PR_PREPARE, DESCRIPTION_SETUP_ONLY));
  RegisterProperty (new UTL_THOR_PR_INITIALIZE(UTL_RF_PR_INITIALIZE, DESCRIPTION_WRITE));
  RegisterProperty (new UTL_THOR_PR_QUIET_MODE(UTL_RF_PR_QUIET_MODE, DESCRIPTION_WRITE));
  RegisterProperty (new UTL_THOR_PR_SET_USERCAL(UTL_RF_PR_SET_USERCAL, DESCRIPTION_WRITE));
  RegisterProperty (new UTL_THOR_PR_MODIFY_CAL_FILE(UTL_RF_PR_MODIFY_CAL_FILE,
    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ)));
}

namespace {
  ThorDRIVER *driverInstance(0);
}

// This is standard Unison driver instanciation method.
// Library name must be "libthor.so"
extern "C" UTL_DRIVER *get_thor_driver_instance()
{
  if (!driverInstance) driverInstance = new ThorDRIVER();

  return driverInstance;
}

