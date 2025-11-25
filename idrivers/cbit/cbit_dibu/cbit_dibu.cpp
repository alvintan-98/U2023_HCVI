///////////////////////////////////////////////////////
// CBIT driver for DIBU on Diamond
///////////////////////////////////////////////////////

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "cbit_dibu.h"
#include "target_name.h"

//#define DEBUG_CBIT_DIBU
#define WR_USE_PGID_PER_PIN
#define RD_USE_PGID_PER_PIN
#ifdef DEBUG_CBIT_DIBU
#include <iterator>
#endif

namespace {
  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;

  char const TYPE_NAME[] = "DIBUCBIT";
  char const BOARD_NAME[] = "DMD_DIBU";
  csc::teInstrumentType const DMD_TYPE(csc::keInstrumentType_DIBU);

  typedef std::vector<unsigned long long> CbitList;
#ifdef DEBUG_CBIT_DIBU
  std::ostream &operator<<(std::ostream &out, CbitList const &self) {
    out << "0x{";
    std::copy(self.rbegin(), self.rend(), std::ostream_iterator<CbitList::value_type>(out, " "));
    out << "}";
    return out;
  }
#endif

  // cbit dibu properties
  class CBIT_DIBU_PR_OPEN_CLOSE : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    CBIT_DIBU_PR_OPEN_CLOSE(int maxResourcesPerBucket);
    void Write(utl_IPinML const &pins, BoolM1D const &value);
  };

  class CBIT_DIBU_PR_READ_STATUS : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    CBIT_DIBU_PR_READ_STATUS(int maxResourcesPerBucket);
    void Read(utl_IPinML const &pins, BoolM1D &value);
  };

  // Classes used to create the CBIT GDT panels and enumerations.
  class CBIT_DIBU_GDT_Instrument : public CBIT_GDT_Instrument
  {
  public:
    CBIT_DIBU_GDT_Instrument(int hwtype) :
      CBIT_GDT_Instrument(hwtype) {}
    ~CBIT_DIBU_GDT_Instrument() {}

    void InitializeSpecific();
  };
}

int CBIT_DIBU_DRIVER::hwType = 0;

// CBIT_DIBU_DRIVER class
// driver name is the unique driver directory name
CBIT_DIBU_DRIVER::CBIT_DIBU_DRIVER() :
  UTL_DRIVER("cbit_dibu", "cbit", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwType= RegisterHardwareType(UTL_DMD_HWTYPE_DIBUCBIT);
}

void CBIT_DIBU_DRIVER::Initialize(UTL_DRIVER_MODE mode )
{
  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptor:
    UTL_RESOURCE_ANALOG_DESCRIPTOR *rsrcDesc = new UTL_RESOURCE_ANALOG_DESCRIPTOR(TYPE_NAME, MAX_CHANNELS_PER_BOARD_DIBUCBIT, 1, 1, EVc_CBitPin, UTL::PINTYPE_CBIT_PIN);

    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwType;
    boardInfo.BoardName    = "DMD_DIBU";
    boardInfo.PartNumber   = "671-7045";
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    rsrcDesc->AddHardwareType(hwType, boardInfo );

    std::vector< std::string > cbitPrefixes;
    cbitPrefixes.push_back( "CBIT" );
    rsrcDesc->SetPrefixes( cbitPrefixes );

    RegisterResource(rsrcDesc);
  }

  // Register properties here.
  RegisterProperty(new CBIT_DIBU_PR_OPEN_CLOSE(MAX_CHANNELS_PER_BOARD_DIBUCBIT));
  RegisterProperty(new CBIT_DIBU_PR_READ_STATUS(MAX_CHANNELS_PER_BOARD_DIBUCBIT));

  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new CBIT_DIBU_GDT_Instrument(hwType));
}

void CBIT_DIBU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME);
}

void CBIT_DIBU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  // Get DMD DIBU Instrument for all pins (or pin independent)
  CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(DMD_TYPE));
  if (!instrument)
    return;

  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    //instrument->loadInit();
    // turn off (open) all cbits

    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    //instrument->unload();
    // init() is called (see UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD)
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    //instrument->sot();
    // turn off (open) all cbits

    // initialize property cache to match the hardware
    GetProperty(CBIT_PR_OPEN_CLOSE)->InitializeCache();
    GetProperty(CBIT_PR_READ_STATUS)->InitializeCache();
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    //instrument->eot(); // eot() opens all cbits
    // turn off (open) all cbits

    // initialize property cache to match the hardware
    GetProperty(CBIT_PR_OPEN_CLOSE)->InitializeCache();
    GetProperty(CBIT_PR_READ_STATUS)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
    // init() is called:
    // write reset register on board
    // turn off (open) all cbits
    // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_cbit_dibu_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new CBIT_DIBU_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
  }
  return driverInstance;
}

// cbit dibu properties
CBIT_DIBU_PR_OPEN_CLOSE::CBIT_DIBU_PR_OPEN_CLOSE(int maxResourcesPerBucket) :
  UTL_PROPERTY_BOOL_PM1D(CBIT_PR_OPEN_CLOSE, // property id
                         UTL_PROPERTY_WITHOUT_VALIDATE, // property description
                         maxResourcesPerBucket, // number of instances
                         false) // initial value: open
{
}

void CBIT_DIBU_PR_OPEN_CLOSE::Write(utl_IPinML const &pins, BoolM1D const &value)
{
#ifdef DEBUG_CBIT_DIBU
    std::cout << "Write value=" << value << std::endl;
#endif

  utl_IPinMLIter pinItr;

  if (value.GetDataConfig() == SV_SCALAR_S) {
    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    bool isAnyValueModified = false;
    bool singleValue = value.GetScalarValue();
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr)
      isAnyValueModified = !IsRedundant((*pinItr).GetInstance(), singleValue);

    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

#ifdef DEBUG_CBIT_DIBU
    std::cout << "scalar value=" << ((singleValue) ? 1ULL : 0ULL) << std::endl;
#endif
    // convert PinML to csc::SignalID
    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, CBIT_DIBU_DRIVER::GetHardwareType()));
    CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));
    if (!instrument)
      return;
    try {
      // UTL set 1 = UTL close = DMD set 0 = DMD turn on = ground output = turn on pulled up LEDs on demo loadboard
      if (singleValue)
        instrument->turnOnCBits(sigrefID); // write to hardware
      else
        instrument->turnOffCBits(sigrefID); // write to hardware
      // Need to update the cache AFTER a successful write to the hardware:
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        SetCache((*pinItr).GetInstance(), singleValue);
#ifdef DEBUG_CBIT_DIBU
      std::cout << "  signalID 0x" << std::hex << sigrefID << std::dec << ": " << ((singleValue) ? "turnOnCBits" : "turnOffCBits") << std::endl;
#endif
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(CBIT_PR_OPEN_CLOSE), value)
  }
  else {
    // We do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario above.
    // use SignalID per pin per site as we do not broadcast
#ifdef DEBUG_CBIT_DIBU
    std::cout << "non-scalar value" << std::endl;
#endif
    utl_IRBoolM1DIter valueItr(value, pinItr);
    CSCInstrumentType *instrPtr(UTL_DMDGetInstrumentType(DMD_TYPE));
    if (instrPtr == NULL)
        return;
    UTL_DMDSites sites(instrPtr); // dmd active sites will be restored in ~UTL_DMDSites
#ifdef WR_USE_PGID_PER_PIN // use version with best performance
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        // detect is any value is modified for a site
        if (IsRedundant((*pinItr).GetInstance(), *valueItr))
          continue;

        // UTL set 1 = UTL close = DMD set 0 = DMD turn on = ground output = turn on pulled up LEDs on demo loadboard
        unsigned long long cBitValue = (*valueItr) ? 0ULL : 1ULL;
        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));
        try {
          instrument->setCBits(sigrefID, cBitValue); // write to hardware

          // update the cache AFTER a successful write to the hardware
          SetCache((*pinItr).GetInstance(), *valueItr); // cache results in software
#ifdef DEBUG_CBIT_DIBU
          std::cout << "  site=SITE_" << (*pinItr).GetSite() << " sigrefID=0x" << std::hex << sigrefID << std::dec << " : setCBits " << cBitValue << std::endl;
#endif
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, BoolS(*valueItr))
      }
    }
#else
    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, CBIT_DIBU_DRIVER::GetHardwareType()));
    CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));
    if (!instrument)
      return;
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      bool isAnyValueModified = false;

      // convert data format from UTL to DMD
      // UTL set 1 = UTL close = DMD set 0 = DMD turn on = ground output = turn on pulled up LEDs on demo loadboard
      CbitList cBitValue(pins.GetNumPins() / sizeof(CbitList::value_type), 1ULL);
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        // detect is any value is modified for a site
        if (!isAnyValueModified)
          isAnyValueModified = !IsRedundant((*pinItr).GetInstance(), *valueItr);

        if (!*valueItr)
          continue;
        int pinIdx = pins.GetNumPins() - 1 - (*pinItr).GetPinIndex();
        int idx = pinIdx / sizeof(CbitList::value_type);
        cBitValue[idx] ^= 1ULL << (pinIdx % sizeof(CbitList::value_type));
      }

      if (!isAnyValueModified)
        continue; // nothing has changed, nothing to do

      try {
        instrument->setCBits(sigrefID, cBitValue); // write to hardware

        // update the cache AFTER a successful write to the hardware
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr)
          SetCache((*pinItr).GetInstance(), *valueItr); // cache results in software
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
        propMgr->GetPropertyName(CBIT_PR_OPEN_CLOSE), value)
    }
#endif
  } // active sites restored in ~UTL_DMDSites
}

CBIT_DIBU_PR_READ_STATUS::CBIT_DIBU_PR_READ_STATUS(int maxResourcesPerBucket) :
  UTL_PROPERTY_BOOL_PM1D(CBIT_PR_READ_STATUS, // property id
                         UTL_PROPERTY_READ_ONLY, // property description
                         maxResourcesPerBucket, // number of instances
                         false) // initial value
{
}

void CBIT_DIBU_PR_READ_STATUS::Read(utl_IPinML const &pins, BoolM1D &value)
{
  value = false;

  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr(value, pinItr);
  CSCInstrumentType *instrPtr(UTL_DMDGetInstrumentType(DMD_TYPE));
  if (!instrPtr) {
      value = GetInitValue();
      return;
  }

  UTL_DMDSites sites(instrPtr); // dmd active sites will be restored in ~UTL_DMDSites
#ifdef RD_USE_PGID_PER_PIN // use version with best performance
  // use SignalID per pin per site as we do not broadcast
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // get signal per pin because signal per pingroup is not available
    // iterate per pin for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));
      try {
          unsigned long long cBitValue = instrument->readCBits(sigrefID); // read hardware

        // convert data format from DMD to UTL
        // UTL set 1 = UTL close = DMD set 0 = DMD turn on = ground output = turn on pulled up LEDs on demo loadboard
        if (!cBitValue)
          *valueItr = true;

          // Put the value into the cache so the debug tools can get a quick
          // access to it. The Property Manager will do that only if a
          // simulated value is used and this method is not called.
          SetCache((*pinItr).GetInstance(), *valueItr);
#ifdef DEBUG_CBIT_DIBU
	  std::cout << "  site=SITE_" << site << " pinIndex=" << (*pinItr).GetPinIndex() << ": read cBitValue=" << cBitValue << " value=" << (*valueItr) << std::endl;
#endif
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, BoolS(*valueItr))
    }
  }
#else
  // get signal per pingroup (for this instrument only) for broadcasting
  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, CBIT_DIBU_DRIVER::GetHardwareType()));
  CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    try {
      CbitList cBitValue;
      instrument->readCBits(sigrefID, cBitValue); // read hardware

      // convert data format from DMD to UTL
      // no need to spend time to optimize to set value as scalar
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int pinIdx = pins.GetNumPins() - 1 - (*pinItr).GetPinIndex();
        int idx = pinIdx / sizeof(CbitList::value_type);
        unsigned long long cBitMask = 1ULL << (pinIdx % sizeof(CbitList::value_type));
        // UTL set 1 = UTL close = DMD set 0 = DMD turn on = ground output = turn on pulled up LEDs on demo loadboard
        if (!cBitValue.empty() && cBitValue[idx] ^ cBitMask)
          *valueItr = true;

        // Put the value into the cache so the debug tools can get a quick
        // access to it. The Property Manager will do that only if a
        // simulated value is used and this method is not called.
        SetCache((*pinItr).GetInstance(), *valueItr);
#ifdef DEBUG_CBIT_DIBU
	std::cout << "  site=SITE_" << site << " pinIndex=" << pinIdx << ": read cBitValue=" << cBitValue << " value=" << (*valueItr) << std::endl;
#endif
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
      propMgr->GetPropertyName(CBIT_PR_READ_STATUS), value)
  }
#endif
#ifdef DEBUG_CBIT_DIBU
  std::cout << "Read value=" << value << std::endl;
#endif
} // active sites restored in ~UTL_DMDSites

void CBIT_DIBU_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  RegisterPanel("cbit_dibu", CBIT_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_CBIT_DIBU_Link", "cbit.xml", UTL_DMD_HWTYPE_DIBUCBIT, GetHardwareType()));
}
