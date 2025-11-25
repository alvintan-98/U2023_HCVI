///////////////////////////////////////////////////////
// CBIT driver for SDU on Phoenix
///////////////////////////////////////////////////////

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include "UnisonDriver.h"
#include "cbit_sdu.h"
#include "phx_sdu/SDUGlobals.h"
#include "registers/SDU.h"

#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "UTL_CosmosExceptions.h"
#include "target_name.h" // SPR 134936 -- this is in the $CUSTOMER_DIR/include

//#define DEBUG_CBIT_SDU
#ifdef DEBUG_CBIT_SDU
#include <iterator>
#endif

using namespace LTXC;

namespace {
  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_RESOURCE_ANALOG_DESCRIPTOR *rsrcDesc =  NULL;
  char const BOARD_NAME_SDU[] = "PHX_SDU";
  char const BOARD_NAME_SDU2[] = "PHX_SDU2";

  // cbit sdu properties
  class CBIT_SDU_PR_OPEN_CLOSE : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    CBIT_SDU_PR_OPEN_CLOSE(int maxResourcesPerBucket);
    void Write(utl_IPinML const &pins, BoolM1D const &value);
  };

  class CBIT_SDU_PR_READ_STATUS : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    CBIT_SDU_PR_READ_STATUS(int maxResourcesPerBucket);
    void Read(utl_IPinML const &pins, BoolM1D &value);
  };

  // Classes used to create the CBIT GDT panels and enumerations.
  class CBIT_SDU_GDT_Instrument : public CBIT_GDT_Instrument
  {
  public:
    CBIT_SDU_GDT_Instrument(int hwtype) :
      CBIT_GDT_Instrument(hwtype) {}
    ~CBIT_SDU_GDT_Instrument() {}

    void InitializeSpecific();
  };


// State and resource for one slot
  struct bitMaskStruct{
    Cosmos::BitMask state00_15;
    Cosmos::BitMask state16_31;
    Cosmos::BitMask state32_47;
    Cosmos::BitMask state48_63;
    Cosmos::BitMask state64_79;
    Cosmos::BitMask state80_95;
    Cosmos::BitMask state96_111;
    Cosmos::BitMask state112_127;
    
    Cosmos::BitMask rsrc00_15;
    Cosmos::BitMask rsrc16_31;
    Cosmos::BitMask rsrc32_47;
    Cosmos::BitMask rsrc48_63;
    Cosmos::BitMask rsrc64_79;
    Cosmos::BitMask rsrc80_95;
    Cosmos::BitMask rsrc96_111;
    Cosmos::BitMask rsrc112_127;
  };
  typedef std::map<int, bitMaskStruct> SMapBitMask;
}

int CBIT_SDU_DRIVER::hwType = 0;

// CBIT_SDU_DRIVER class
// driver name is the unique driver directory name
CBIT_SDU_DRIVER::CBIT_SDU_DRIVER() :
  UTL_DRIVER("cbit_sdu", "cbit", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwType = RegisterHardwareType(UTL_PHX_HWTYPE_SDUCBIT);
}

void CBIT_SDU_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptor:
    int maxChans = MAX_CHANNELS_PER_BOARD_SDUCBIT; // Default is full SDU resources
    Core::Resource allRsrcs("AllSystemResources");
    for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
      Core::Instrument &instr(rItr.getInstrument());
      if (instr.getName().compare(4,4,"SDU3") == 0)
	maxChans = 32;  // DxV only has 32 CBIT resources
      break;
    }
    rsrcDesc = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_SDUCBIT, maxChans, 1, 1, EVc_CBitPin, UTL::PINTYPE_CBIT_PIN);

    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwType;
    boardInfo.BoardName    = RSC_GRP_SDUCBIT;
    boardInfo.PartNumber   = "974-1300";
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    rsrcDesc->AddHardwareType(hwType, boardInfo );

    boardInfo.PartNumber   = "979-1300";
    rsrcDesc->AddHardwareType(hwType, boardInfo );

    std::vector< std::string > cbitPrefixes;
    cbitPrefixes.push_back( "CBIT" );
    rsrcDesc->SetPrefixes( cbitPrefixes );

    RegisterResource(rsrcDesc);
  }

  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_SDUCBIT);

  // Register properties here.
  RegisterProperty(new CBIT_SDU_PR_OPEN_CLOSE(maxResourcesPerBucket));
  RegisterProperty(new CBIT_SDU_PR_READ_STATUS(maxResourcesPerBucket));

  // This method shall be called after all properties are registered.
  InitializeDeviceSetup();

  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new CBIT_SDU_GDT_Instrument(hwType));
}

void CBIT_SDU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_SDU);
#ifdef DEBUG_CBIT_SDU
  std::cout << "CBIT_SDU_DRIVER::SetBoardIDs " << BOARD_NAME_SDU << OkayToUnload;
#endif
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_SDU2);
#ifdef DEBUG_CBIT_SDU
  std::cout << " " << BOARD_NAME_SDU2 << OkayToUnload << std::endl;
#endif
}

void openAllCbitHwRlys(){
  Core::Resource allCbitRsrcs(RSC_GRP_SDUCBIT); // get all the resources for the cbit SDU

  Core::HWContext cxt;
  for(Core::SegmentRsrcIter rItr(allCbitRsrcs); !rItr.atEnd(); ++rItr) {
    const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
#ifdef DEBUG_CBIT_SDU
    std::cout<<" Initializing HW SDU CBIT Slot: "<<rItr.getSlotId()<<" "<<iInfo<<std::endl;
#endif
    Core::RegisterBus& regBus(rItr.getRegisterBus());
    Core::Register &reg(cxt.getRegister());
    reg.setRegisterBus(regBus);
    reg.write(SDU::SEG1::SDU::CBIT000_OUT, SDU::SEG1::SDU::CBIT000_OUT_DATA_WE); // Open All relays, same register offset for SDU3
    reg.write(SDU::SEG1::SDU::CBIT016_OUT, SDU::SEG1::SDU::CBIT016_OUT_DATA_WE); // Open All relays
    reg.write(SDU::SEG1::SDU::CBIT032_OUT, SDU::SEG1::SDU::CBIT032_OUT_DATA_WE); // Open All relays
    reg.write(SDU::SEG1::SDU::CBIT048_OUT, SDU::SEG1::SDU::CBIT048_OUT_DATA_WE); // Open All relays
    reg.write(SDU::SEG1::SDU::CBIT064_OUT, SDU::SEG1::SDU::CBIT064_OUT_DATA_WE); // Open All relays
    reg.write(SDU::SEG1::SDU::CBIT080_OUT, SDU::SEG1::SDU::CBIT080_OUT_DATA_WE); // Open All relays
    reg.write(SDU::SEG1::SDU::CBIT096_OUT, SDU::SEG1::SDU::CBIT096_OUT_DATA_WE); // Open All relays
    reg.write(SDU::SEG1::SDU::CBIT112_OUT, SDU::SEG1::SDU::CBIT112_OUT_DATA_WE); // Open All relays
  }
}

void CBIT_SDU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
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
extern "C" UTL_DRIVER *get_cbit_sdu_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new CBIT_SDU_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
  }
  return driverInstance;
}

// cbit sdu properties
CBIT_SDU_PR_OPEN_CLOSE::CBIT_SDU_PR_OPEN_CLOSE(int maxResourcesPerBucket) :
  UTL_PROPERTY_BOOL_PM1D(CBIT_PR_OPEN_CLOSE, // property id
               UTL_PROPERTY_WITHOUT_VALIDATE, // property description
               maxResourcesPerBucket, // number of instances
               false) // initial value: open
{
}

void CBIT_SDU_PR_OPEN_CLOSE::Write(utl_IPinML const &pins, BoolM1D const &value)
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
    bitMaskStruct &refBMsk = stBM[slot];
     // UBITS: resource 0 to 127
    if (num > 127) {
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
    else if (num < 48) {
      refBMsk.rsrc32_47 += num - 32; // set mask bit
      if (*valueItr == 1)
        refBMsk.state32_47 += num - 32; // set enable bit
    }
    else if (num < 64) {
      refBMsk.rsrc48_63 += num - 48; // set mask bit
      if (*valueItr == 1)
        refBMsk.state48_63 += num - 48; // set enable bit
    }
    else if (num < 80) {
      refBMsk.rsrc64_79 += num - 64; // set mask bit
      if (*valueItr == 1)
        refBMsk.state64_79 += num - 64; // set enable bit
    }
    else if (num < 96) {
      refBMsk.rsrc80_95 += num - 80; // set mask bit
      if (*valueItr == 1)
        refBMsk.state80_95 += num - 80; // set enable bit
    }
    else if (num < 112) {
      refBMsk.rsrc96_111 += num - 96; // set mask bit
      if (*valueItr == 1)
        refBMsk.state96_111 += num - 96; // set enable bit
    }
    else if (num < 128) {
      refBMsk.rsrc112_127 += num - 112; // set mask bit
      if (*valueItr == 1)
        refBMsk.state112_127 += num - 112; // set enable bit
    }
  }
  
  // loop on all active slots and write to HW.
  for (SMapBitMask::const_iterator it = stBM.begin(); it != stBM.end(); ++it) {

  slot = it->first;
  std::ostringstream slotNum;
  slotNum << "Slot" << slot;
  Core::Resource slotResource(slotNum.str());
  bitMaskStruct &refBMsk = stBM[slot]; // getting a reference to bit mask struct.
  
  // Bill F. says this is the newer, preferred approach.
  // But, the Corelib implementation is not complete yet.
  Core::RegisterBus& regBus =
    slotResource.getInstrument().getRegisterBusByIndex(1);
  Core::HWContext cxt;
  Core::Register  &reg(cxt.getRegister());
  reg.setRegisterBus( regBus );
  //reg.write(regAddr, data);
  
  if (refBMsk.rsrc00_15.extract(0) > 0){
    reg.write(SDU::SEG1::SDU::CBIT000_OUT,  refBMsk.rsrc00_15.extract(0)<<16 | refBMsk.state00_15.extract(0));
  }
  if (refBMsk.rsrc16_31.extract(0) > 0){
    reg.write(SDU::SEG1::SDU::CBIT016_OUT,  refBMsk.rsrc16_31.extract(0)<<16 | refBMsk.state16_31.extract(0));
  }    
  if (refBMsk.rsrc32_47.extract(0) > 0){
    reg.write(SDU::SEG1::SDU::CBIT032_OUT,  refBMsk.rsrc32_47.extract(0)<<16 | refBMsk.state32_47.extract(0));
  }   
  
  if (refBMsk.rsrc48_63.extract(0) > 0){
    reg.write(SDU::SEG1::SDU::CBIT048_OUT,  refBMsk.rsrc48_63.extract(0)<<16 | refBMsk.state48_63.extract(0));
  }    
  if (refBMsk.rsrc64_79.extract(0) > 0){
    reg.write(SDU::SEG1::SDU::CBIT064_OUT,  refBMsk.rsrc64_79.extract(0)<<16 | refBMsk.state64_79.extract(0));
  }    
  
  if (refBMsk.rsrc80_95.extract(0) > 0){
    reg.write(SDU::SEG1::SDU::CBIT080_OUT,  refBMsk.rsrc80_95.extract(0)<<16 | refBMsk.state80_95.extract(0));
  }    
  if (refBMsk.rsrc96_111.extract(0) > 0){
    reg.write(SDU::SEG1::SDU::CBIT096_OUT,  refBMsk.rsrc96_111.extract(0)<<16 | refBMsk.state96_111.extract(0));
  }    
  if (refBMsk.rsrc112_127.extract(0) > 0){
    reg.write(SDU::SEG1::SDU::CBIT112_OUT,  refBMsk.rsrc112_127.extract(0)<<16 | refBMsk.state112_127.extract(0));
  }    
  }
  // update the cache AFTER a successful write to the hardware.
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    SetCache((*pinItr).GetInstance(), *valueItr); // cache results in software
  
}

CBIT_SDU_PR_READ_STATUS::CBIT_SDU_PR_READ_STATUS(int maxResourcesPerBucket) :
  UTL_PROPERTY_BOOL_PM1D(CBIT_PR_READ_STATUS, // property id
               UTL_PROPERTY_READ_ONLY, // property description
               maxResourcesPerBucket, // number of instances
               false) // initial value
{
}

void CBIT_SDU_PR_READ_STATUS::Read(utl_IPinML const &pins, BoolM1D &value)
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

     // UBITS: resource 0 to 127
    try{
      if (num <32) { // covers pins 0-32
        if (readReg[0]){ // read HW once
          readReg[0] = false;
          data_00 = reg.read(SDU::SEG1::SDU::CBIT000_IN); // 0= Rly closed, otherwise Open
        }
        *valueItr = !(data_00 & (0x1 << num));
        SetCache(instance, *valueItr);
      }
      else if (num <64) { // covers pins 32-47
	if (readReg[1]){ // read HW once for each 16 pins
	  readReg[1] = false;
	  data_32 = reg.read(SDU::SEG1::SDU::CBIT032_IN); // 0= Rly closed, otherwise Open
	}
	*valueItr = !(data_32 & (0x1  << (num - 32)));
	SetCache(instance, *valueItr);
      }
      else if (num <96) {
	if (readReg[2]){ // read HW once for each 16 pins
	  readReg[2] = false;
	  data_64 = reg.read(SDU::SEG1::SDU::CBIT064_IN); // 0= Rly closed, otherwise Open
	}
	*valueItr = !(data_64 & (0x1 << (num - 64)));
	SetCache(instance, *valueItr);
      }
      else if (num <128) {
	if (readReg[3]){ // read HW once for each 16 pins
	  readReg[3] = false;
	  data_96 = reg.read(SDU::SEG1::SDU::CBIT096_IN);
	}
	*valueItr = !(data_96 & (0x1 << (num - 96))); // 0= Rly closed, otherwise Open
	SetCache(instance, *valueItr);
      }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, propMgr->GetPropertyName(CBIT_PR_READ_STATUS), value);
  }
#ifdef DEBUG_CBIT_SDU
  std::cout << "Read value=" << value << std::endl;
#endif
}

void CBIT_SDU_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  RegisterPanel("cbit_sdu", CBIT_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_CBIT_SDU_Link", "cbit.xml", UTL_PHX_HWTYPE_SDUCBIT, GetHardwareType()));
}
