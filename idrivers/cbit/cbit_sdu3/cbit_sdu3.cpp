///////////////////////////////////////////////////////
// CBIT driver for SDU on Phoenix
///////////////////////////////////////////////////////

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include "UnisonDriver.h"
#include "cbit_sdu3.h"
#include "phx_vbp/VTAPGlobals.h"
#include "registers/PHX_VTAP.h"

#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "UTL_CosmosExceptions.h"
#include "target_name.h" // SPR 134936 -- this is in the $CUSTOMER_DIR/include

//#define DEBUG_CBIT_SDU
#ifdef DEBUG_CBIT_SDU
#include <iterator>
#endif

using namespace LTXC;
using namespace PHX_VTAP;
namespace {
  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_RESOURCE_ANALOG_DESCRIPTOR *rsrcDesc =  NULL;
  char const BOARD_NAME_SDU3[] = "PHX_SDU3";
  char const BOARD_NAME_VBP[] = "PHX_VBP"; // Necessary to keep the cbit driver from unloading since the SDU3 is created later

  // cbit sdu properties
  class CBIT_SDU3_PR_OPEN_CLOSE : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    CBIT_SDU3_PR_OPEN_CLOSE(int maxResourcesPerBucket);
    void Write(utl_IPinML const &pins, BoolM1D const &value);
  };

  class CBIT_SDU3_PR_READ_STATUS : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    CBIT_SDU3_PR_READ_STATUS(int maxResourcesPerBucket);
    void Read(utl_IPinML const &pins, BoolM1D &value);
  };

  // Classes used to create the CBIT GDT panels and enumerations.
  class CBIT_SDU3_GDT_Instrument : public CBIT_GDT_Instrument
  {
  public:
    CBIT_SDU3_GDT_Instrument(int hwtype) :
      CBIT_GDT_Instrument(hwtype) {}
    ~CBIT_SDU3_GDT_Instrument() {}

    void InitializeSpecific();
  };


// State and resource for one slot
  struct bitMaskStruct{
    Cosmos::BitMask state00_15;
    Cosmos::BitMask state16_31;
    
    Cosmos::BitMask rsrc00_15;
    Cosmos::BitMask rsrc16_31;
  };
  typedef std::map<int, bitMaskStruct> SMapBitMask;
}

int CBIT_SDU3_DRIVER::hwType = 0;

// CBIT_SDU_DRIVER class
// driver name is the unique driver directory name
CBIT_SDU3_DRIVER::CBIT_SDU3_DRIVER() :
  UTL_DRIVER("cbit_sdu3", "cbit", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwType = RegisterHardwareType(UTL_PHX_HWTYPE_SDU3CBIT);
}

void CBIT_SDU3_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptor:
    rsrcDesc = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_SDU3CBIT, MAX_CHANNELS_PER_BOARD_SDU3CBIT, 1, 1, EVc_CBitPin, UTL::PINTYPE_CBIT_PIN);

    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwType;
    boardInfo.BoardName    = RSC_GRP_SDU3CBIT;
    boardInfo.PartNumber   = "979-1681";
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    rsrcDesc->AddHardwareType(hwType, boardInfo );

    std::vector< std::string > cbitPrefixes;
    cbitPrefixes.push_back( "CBIT" );
    rsrcDesc->SetPrefixes( cbitPrefixes );

    RegisterResource(rsrcDesc);
  }

  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_SDU3CBIT);

  // Register properties here.
  RegisterProperty(new CBIT_SDU3_PR_OPEN_CLOSE(maxResourcesPerBucket));
  RegisterProperty(new CBIT_SDU3_PR_READ_STATUS(maxResourcesPerBucket));

  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new CBIT_SDU3_GDT_Instrument(hwType));
}

void CBIT_SDU3_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_SDU3);
#ifdef DEBUG_CBIT_SDU
  std::cout << "CBIT_SDU3_DRIVER::SetBoardIDs " << BOARD_NAME_SDU << OkayToUnload;
#endif
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_VBP);
#ifdef DEBUG_CBIT_SDU
  std::cout << " " << BOARD_NAME_VBP << OkayToUnload << std::endl;
#endif
}

void openAllCbitHwRlys(){
  Core::Resource allCbitRsrcs(RSC_GRP_SDU3CBIT); // get all the resources for the cbit SDU

  Core::HWContext cxt;
  for(Core::SegmentRsrcIter rItr(allCbitRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
#ifdef DEBUG_CBIT_SDU
    std::cout<<" Initializing HW SDU3 CBIT Slot: "<<rItr.getSlotId()<<" "<<iInfo<<std::endl;
#endif
    Core::RegisterBus& regBus(rItr.getRegisterBus());
    Core::Register &reg(cxt.getRegister());
    reg.setRegisterBus(regBus);
    reg.write(SEG2::VTMC::CBIT000_OUT, SEG2::VTMC::CBIT000_OUT_DATA_WE); // Open All relays, same register offset for SDU3
    reg.write(SEG2::VTMC::CBIT016_OUT, SEG2::VTMC::CBIT016_OUT_DATA_WE); // Open All relays
  }
}

void CBIT_SDU3_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    // turn off (open) all cbits
    // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
    openAllCbitHwRlys();

    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    // turn off (open) all cbits
    openAllCbitHwRlys();
    // initialize property cache to match the hardware
    GetProperty(CBIT_PR_OPEN_CLOSE)->InitializeCache();
    GetProperty(CBIT_PR_READ_STATUS)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_cbit_sdu3_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new CBIT_SDU3_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
  }
  return driverInstance;
}

// cbit sdu properties
CBIT_SDU3_PR_OPEN_CLOSE::CBIT_SDU3_PR_OPEN_CLOSE(int maxResourcesPerBucket) :
  UTL_PROPERTY_BOOL_PM1D(CBIT_PR_OPEN_CLOSE, // property id
               UTL_PROPERTY_WITHOUT_VALIDATE, // property description
               maxResourcesPerBucket, // number of instances
               false) // initial value: open
{
}

void CBIT_SDU3_PR_OPEN_CLOSE::Write(utl_IPinML const &pins, BoolM1D const &value)
{
#ifdef DEBUG_CBIT_SDU
  std::cout << "Write value=" << value << std::endl;
#endif

  utl_IPinMLIter pinItr;
  utl_IRBoolM1DIter valueItr(value, pinItr);
  bool isAnyValueModified = false;
  
  // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
  for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr)
    isAnyValueModified = !IsRedundant((*pinItr).GetInstance(), *valueItr);

  if (!isAnyValueModified)
    return; // nothing has changed, nothing to do

  SMapBitMask stBM;

  int slot= 0;
  int resourcePin = 0, num = 0;
  std::ostringstream msgRsrc;
  // get signal per pin because signal per pingroup is not available
  // iterate per pin for a site
  for (pinItr = pins.Begin();  !pinItr.End(); ++pinItr){
    int instance = (*pinItr).GetInstance();
    int resourcePin = rsrcDesc->GetResource(instance); // the resource takes an instance of base 0
    rsrcDesc->GetSlotAndChannel(resourcePin, slot, num);
    bool isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP" && ((slot % 32) == 0));
    bitMaskStruct &refBMsk = stBM[slot];
     // UBITS: resource 0 to 127
    if (num >= 32) {
      // cummulate invalid resources for error printout
      if (!msgRsrc.str().empty())
        msgRsrc << ", ";
      
      msgRsrc << num;
    }
    else if (num < 16) {
      refBMsk.rsrc00_15 += num; // set mask bit
      if (*valueItr == 1)
        refBMsk.state00_15 += num; // set enable bit
    }
    else if (num < 32) {
      refBMsk.rsrc16_31 += num-16; // set mask bit
      if (*valueItr == 1)
        refBMsk.state16_31 += num-16; // set enable bit
    }
  }
  
  // loop on all active slots and write to HW.
  for (SMapBitMask::const_iterator it = stBM.begin(); it != stBM.end(); ++it) {

  slot = it->first;
  std::ostringstream slotNum;
  slotNum << "Slot" << slot;
  Core::Resource slotResource(slotNum.str());
  bitMaskStruct &refBMsk = stBM[slot]; // getting a reference to bit mask struct.
  bool isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP" && ((slot % 32) == 0));
  
  // Bill F. says this is the newer, preferred approach.
  // But, the Corelib implementation is not complete yet.
  Core::RegisterBus& regBus =
    slotResource.getInstrument().getRegisterBusByIndex(1); // SDU segment is index 1, VTAP maps its only segment on seg index 1 for compatibility
  Core::HWContext cxt;
  Core::Register  &reg(cxt.getRegister());
  reg.setRegisterBus( regBus );
  //reg.write(regAddr, data);
  
  if (refBMsk.rsrc00_15.extract(0) > 0){
    reg.write(SEG2::VTMC::CBIT000_OUT,  refBMsk.rsrc00_15.extract(0)<<16 | refBMsk.state00_15.extract(0));
  }
  if (refBMsk.rsrc16_31.extract(0) > 0){
    reg.write(SEG2::VTMC::CBIT016_OUT,  refBMsk.rsrc16_31.extract(0)<<16 | refBMsk.state16_31.extract(0));
  }    
  }
  // update the cache AFTER a successful write to the hardware.
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    SetCache((*pinItr).GetInstance(), *valueItr); // cache results in software
  
}

CBIT_SDU3_PR_READ_STATUS::CBIT_SDU3_PR_READ_STATUS(int maxResourcesPerBucket) :
  UTL_PROPERTY_BOOL_PM1D(CBIT_PR_READ_STATUS, // property id
               UTL_PROPERTY_READ_ONLY, // property description
               maxResourcesPerBucket, // number of instances
               false) // initial value
{
}

void CBIT_SDU3_PR_READ_STATUS::Read(utl_IPinML const &pins, BoolM1D &value)
{
  value = false;
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr(value, pinItr);
  bool readReg[] = {true, true, true, true}; // need to read only once per 32
  unsigned int data_00 = 0, data_32 = 0, data_64 = 0, data_96 = 0;
  int slot = 0, firstSlot = -121; // This needs to be set once because this function will be called once per board.
  int num = 0, resourcePin = 0;
  Core::HWContext cxt;
  Core::Register  &reg(cxt.getRegister());

  //Read HW on the pins that are only needed
  for (pinItr = pins.Begin();  !pinItr.End(); ++pinItr){
    int instance= (*pinItr).GetInstance();
    int resourcePin =rsrcDesc->GetResource(instance); // the resource takes an instance of base 0
    rsrcDesc->GetSlotAndChannel(resourcePin, slot, num);
    if(firstSlot!=slot){ // this should be done once per slot.
      firstSlot = slot;
      std::ostringstream slotNum;
      slotNum << "Slot" << slot;
      Core::Resource slotResource(slotNum.str());
      Core::RegisterBus& regBus = slotResource.getInstrument().getRegisterBusByIndex(1);
      reg.setRegisterBus(regBus);
    }

     // UBITS: resource 0 to 31
    try{
      if (num <32) { // covers pins 0-32
        if (readReg[0]){ // read HW once
          readReg[0] = false;
          data_00 = reg.read(SEG2::VTMC::CBIT000_IN); // 0= Rly closed, otherwise Open
        }
        *valueItr = !(data_00 & (0x1 << num));
        SetCache(instance, *valueItr);
      }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, propMgr->GetPropertyName(CBIT_PR_READ_STATUS), value);
  }
#ifdef DEBUG_CBIT_SDU
  std::cout << "Read value=" << value << std::endl;
#endif
}

void CBIT_SDU3_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  RegisterPanel("cbit_sdu", CBIT_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_CBIT_SDU_Link", "cbit.xml", UTL_PHX_HWTYPE_SDU3CBIT, GetHardwareType()));
}
