// *****************************************************************************
// DMD_WFCSupport.cpp
// *****************************************************************************

#include "DMD_WFCSupport.h"
#include "UTLDMDHelpers.h"
#include <iomanip>      // std::setw

// Omni definitions
// constructor/destructor
DMD_FmtMuxData::DMD_FmtMuxData(unsigned int id) : _id(id), _ram0DataWord(0), _ram1DataWord(0), _fset(0), _location(0), _name(""), _type(DMD_FmtDrive), _dataBitUsed(-1) {
}

DMD_FmtMuxData::DMD_FmtMuxData(unsigned int id, int dataBitUsed) : _id(id), _ram0DataWord(0), _ram1DataWord(0), _fset(0), _location(0), _name(""), _type(DMD_FmtDrive), _dataBitUsed(dataBitUsed) {
}

DMD_FmtMuxData::DMD_FmtMuxData(const DMD_FmtMuxData &data) {
  _id = data._id;
  _ram0DataWord = data._ram0DataWord;
  _ram1DataWord = data._ram1DataWord;
  _fset = data._fset;
  _location = data._location;
  _type = data._type;
  _dataBitUsed = data._dataBitUsed;
}

DMD_FmtMuxData::~DMD_FmtMuxData() {
}

// setX()
void DMD_FmtMuxData::SetDrive() {
  // clear strobe enable bit
  _fset &= ~DMD_FSET_STROBE_FIFO_EN;
  // set drive enable bit
  _ram1DataWord |= DMD_FMT_RAM_DRIVE_EN;
  // set type
  _type = DMD_FmtDrive;
}

void DMD_FmtMuxData::SetStrobe() {
  // set strobe enable bit
  _fset |= DMD_FSET_STROBE_FIFO_EN;
  // clear drive enable bit
  _ram1DataWord &= ~DMD_FMT_RAM_DRIVE_EN;
  // set type
  _type = DMD_FmtCompare;
}

void DMD_FmtMuxData::SetDisable() {
  if (!IsStrobe())
    _fset |= DMD_FSET_EDGE_DISABLE;
}

void DMD_FmtMuxData::SetFsetData(csc::UINT08 data) {
  // clear existing data
  _fset &= ~DMD_FSET_RAM_DATA;
  _fset |= data;
}

void DMD_FmtMuxData::SetRamLocation(unsigned int loc) {
  _location = loc;
}

void DMD_FmtMuxData::SetMuxData(DMD_OmniMuxInputSelect input, DMD_OmniMuxFmtLogic logic, bool inverted) {
  // select ram based on logic
  switch (logic) {
  case Fmt_DD:
  case Fmt_MD:
  case Fmt_DZ:
  case Fmt_HC:
    // only ram 0 data
    if (inverted)
       _ram0DataWord = ((_ram0DataWord & ~(DMD_FMT_RAM_FIELD_MASK << logic)) | ((input | DMD_FMT_RAM_INV_FIELD) << logic));
    else
      _ram0DataWord = ((_ram0DataWord & ~(DMD_FMT_RAM_FIELD_MASK << logic)) | (input << logic));
    break;
  case Fmt_LC:
    // treading both ram 0 & ram 1 data
     if (inverted)
       _ram1DataWord |= 0x1; // first bit of ram1
     // ram 0
     _ram0DataWord = ((_ram0DataWord & ~(DMD_FMT_RAM_FIELD_MASK << logic)) | (input << logic));
    break;
  case Fmt_OW:
  case Fmt_CW:
  case Fmt_FF:
  case Fmt_IF:
  case Fmt_CL:
  case Fmt_FL:
  case Fmt_DE:
    // only ram 1 data
    if (inverted)
      _ram1DataWord = ((_ram1DataWord & ~(DMD_FMT_RAM_FIELD_MASK << logic)) | ((input | DMD_FMT_RAM_INV_FIELD)<< logic));
    else
      _ram1DataWord = ((_ram1DataWord & ~(DMD_FMT_RAM_FIELD_MASK << logic)) | (input << logic));
    break;
  default:
    // do sth.
    break;
  }
  // write to ram with proper mask & mux selection
}

void DMD_FmtMuxData::SetName(const std::string &name) {
  _name = name;
}

// getX()
unsigned int DMD_FmtMuxData::GetId() const {
  return _id;
}

unsigned int DMD_FmtMuxData::GetRam0DataWord() const {
  return _ram0DataWord;
}

unsigned int DMD_FmtMuxData::GetRam1DataWord() const {
  return _ram1DataWord;
}

bool DMD_FmtMuxData::IsDrive() const {
  return (!IsStrobe());
}

bool DMD_FmtMuxData::IsStrobe() const {
  return (_fset & DMD_FSET_STROBE_FIFO_EN);
}

bool DMD_FmtMuxData::IsNoOp() const {
  return (_fset & DMD_FSET_EDGE_DISABLE);
}

bool DMD_FmtMuxData::IsOpenWindow() const {
  return (_ram1DataWord & (Mux_H << Fmt_OW));
}

csc::UINT08 DMD_FmtMuxData::GetFset() const {
  return _fset;
}

unsigned int DMD_FmtMuxData::GetRamLocation() const {
  return _location;
}

const std::string & DMD_FmtMuxData::GetName() const {
  return _name;
}

DMD_FmtType DMD_FmtMuxData::GetFmtType() const {
  return _type;
}

// DMD_FmtLogicRamManager
DMD_FmtLogicRamManager * DMD_FmtLogicRamManager::_instance = 0;
DMD_FmtLogicRamManager::DMD_FmtLogicRamManager() : _driveCount(0), _compareCount(30), _loadedCount(0) {
  _indexedMuxDataList.resize(DMD_FMT_LOGIC_RAM_SIZE, NULL);
}

DMD_FmtLogicRamManager::~DMD_FmtLogicRamManager() {
  for (DMD_FmtMuxDataMap::iterator dItr = _muxDataMap.begin(); dItr != _muxDataMap.end(); ++dItr) {
    if (dItr->second)
      delete (dItr->second);
  }
  // clear data list
  _muxDataMap.clear();
  _indexedMuxDataList.clear();
}

DMD_FmtLogicRamManager * DMD_FmtLogicRamManager::Instance() {
  if (_instance == NULL) {
    _instance = new DMD_FmtLogicRamManager();
  }
  return _instance;
}

void DMD_FmtLogicRamManager::AddMuxData(DMD_FmtMuxData * data, int &loc) {
  // check if previously created
  DMD_FmtMuxDataMap::iterator found(_muxDataMap.find(data->GetId()));
  if (found == _muxDataMap.end()) { // not found
    _muxDataMap.insert(std::make_pair(data->GetId(), data));
    // set physical ram index
    data->SetRamLocation(GetCurrentLocation((UTL_StateType) data->GetId()));
    // keep track of event usage
    if (data->IsDrive()) {
      // increment
      ++_driveCount;
    }
    else {
      // increment
      ++_compareCount;
    }
  } // !found
  else {
    // entry already exists - delete this entry
    delete data;
    data = found->second;
  }
  loc = data->GetRamLocation();
}


DMD_FmtMuxData * DMD_FmtLogicRamManager::GetMuxData(UTL_StateType type) const {
  // using state type as key - may be optimized later
  DMD_FmtMuxDataMap::const_iterator found(_muxDataMap.find((unsigned int) type));
  if (found != _muxDataMap.end())
    return found->second;
  else
    return NULL;
}

unsigned int DMD_FmtLogicRamManager::GetCurrentLocation(UTL_StateType evType) {
  unsigned int location(0);
  // formats are pre-allocated to match those of Timing calibrations
  switch (evType) {
  case UTL_DR_H:
    location = (unsigned int) FLR_DH;
    break;
  case UTL_DR_L:
    location = (unsigned int) FLR_DL;
    break;
  case UTL_D96_DR_H_PRE_Z:
    location = (unsigned int) FLR_DDG_M;
    break;
  case UTL_D96_DR_L_PRE_Z:
    location = (unsigned int) FLR_DDG_M_;
    break;
  case UTL_DR_D:
    location = (unsigned int) FLR_DLV_M;
    break;
  case UTL_DR_D2:
    location = (unsigned int) FLR_DLV_N;
    break;
  case UTL_DR_D3:
    location = (unsigned int) FLR_DLV_O;
    break;
  case UTL_DR_D_IFON: // used in mode 1 wf compile
    location = (unsigned int) FLR_DLV_N_PRE_Z;
    break;
  case UTL_DR_DNOT:
    location = (unsigned int) FLR_DLV_M_;
    break;
  case UTL_DR_D2_NOT:
    location = (unsigned int) FLR_DLV_N_;
    break;
  case UTL_DR_D3_NOT:
    location = (unsigned int) FLR_DLV_O_;
    break;
  case UTL_DR_DNOT_IFON: // used in mode 1 wf compile
    location = (unsigned int) FLR_DLV_N__PRE_Z;
    break;
  case UTL_DR_P:
    location = (unsigned int) FLR_DSRC1;
    break;
  case UTL_DR_OFF:
    location = (unsigned int) FLR_DSRC2; // the only other HiZ
    break;
  case UTL_D96_DR_D_OFF_LVM_M: // DriveData/DriveOff event for mode 1 wf compile
    location = (unsigned int) FLR_DLV_P;
    break;
  case UTL_D96_DR_DNOT_OFF_LVM_M: // DriveDataNot/DriveOff event for mode 1 wf compile
    location = (unsigned int) FLR_DLV_P_;
    break;
  case UTL_D96_DR_IO: // Data controlled HiZ event for mode 1 wf compile
    location = (unsigned int) FLR_LVM_HIZ;  // 29
    break;
  case UTL_D96_CP_D_IGF_LVM_O: // CompareData/CloseData event for mode 1 wf compile
    location = (unsigned int) FLR_ELVN_MLO;  // 59
    break;
  case UTL_D96_CP_DNOT_IGF_LVM_O: // CompareDataNot/CloseData event for mode 1 wf compile
    location = (unsigned int) FLR_ELV_P;  // 41
    break;
  case UTL_D96_CP_F_IGF_LVM_O: // CompareFloat/CloseFloat event for mode 1 wf compile
    location = (unsigned int) FLR_ESRC1;  // 42
    break;
  case UTL_D96_CP_FNOT_IGF_LVM_O: // CompareValid/CloseValid event for mode 1 wf compile
    location = (unsigned int) FLR_ESRC2;  //43
    break;
  case UTL_D96_CP_H_IGF_LVM_O: // CompareHigh/CloseHigh event for mode 1 wf compile
    location = (unsigned int) FLR_EDG_N;  // 35
    break;
  case UTL_D96_CP_L_IGF_LVM_O: // CompareLow/CloseLow event for mode 1 wf compile
    location = (unsigned int) FLR_EDG_O;  // 36
    break;
  case UTL_D96_CP_D_FV_LVM_M: // CompareFloat/CompareValid event for mode 1 wf compile controlled by LVM_M bit
    location = (unsigned int) FLR_ESRC1_;  // 57
    break;
  case UTL_D96_CP_D2_FV_LVM_N: // CompareFloat/CompareValid event for mode 1 wf compile controlled by LVM_N bit
    location = (unsigned int) FLR_ESRC2_;  // 58
    break;
  case UTL_CP_D:
  case UTL_CP_CLOSE_D:
    location = (unsigned int) FLR_ELV_M;  // 38
    break;
  case UTL_CP_DNOT:
    location = (unsigned int) FLR_ELV_M_; // 53
    break;
  case UTL_CP_D2:
    location = (unsigned int) FLR_ELV_N;  // 39
    break;
  case UTL_CP_D2_NOT:
    location = (unsigned int) FLR_ELV_N_;  // 54
    break;
  case UTL_CP_H:
  case UTL_CP_CLOSE_H:
    location = (unsigned int) FLR_EH;  //31
    break;
  case UTL_CP_L:
  case UTL_CP_CLOSE_L:
    location = (unsigned int) FLR_EL;  // 30
    break;
  case UTL_CP_F:
  case UTL_CP_CLOSE_F:
    location = (unsigned int) FLR_EM;  // 46
    break;
  case UTL_CP_FNOT:
  case UTL_CP_CLOSE_FNOT:
    location = (unsigned int) FLR_EV;  // 63
    break;
  case UTL_CP_H_IF1:
    location = (unsigned int) FLR_EDG_M;  // 34
    break;
  case UTL_CP_L_IF0:
    location = (unsigned int) FLR_EDG_M_; // 49
    break;
  case UTL_CP_OPEN_H:
      location = (unsigned int) FLR_EADDR_M_; // 47
      break;
  case UTL_CP_OPEN_L:
      location = (unsigned int) FLR_EADDR_N_; // 48
      break;
  case UTL_CP_OPEN_D:
      location = (unsigned int) FLR_OW;  // 44
      break;
  case UTL_CP_OPEN_D2:
      location = (unsigned int) FLR_EDG_N_;  // 50
      break;
  case UTL_CP_OPEN_F:
      location = (unsigned int) FLR_EDG_O_;  // 51
      break;
  case UTL_CP_OPEN_FNOT:
    location = (unsigned int) FLR_EDG_P_;  // 52
    break;
  case UTL_XCARE:
    location = (unsigned int) FLR_DC;
    break;
  default:
    location = (unsigned int) FLR_DC;
    // do nothing
    break;

  }
  // return
  return location;
}

bool DMD_FmtLogicRamManager::NeedsReload() const {
  return ((_driveCount + _compareCount) != _loadedCount);
}


void DMD_FmtLogicRamManager::PrepareRamData(std::vector<csc::UINT32> &ram0, std::vector<csc::UINT32> &ram1) {
  // check current state
  if (NeedsReload()) {
    // clear current setup
    _indexedMuxDataList.clear();
    // rebuild ram data
    for (DMD_FmtMuxDataMap::const_iterator mItr = _muxDataMap.begin(); mItr != _muxDataMap.end(); ++mItr) {
      if (mItr->second) {
	// add to list
	_indexedMuxDataList[mItr->second->GetRamLocation()] = mItr->second;
      }
    }
  } // NeedsReload

  // initialize
  ram0.resize(DMD_FMT_LOGIC_RAM_SIZE, 0); // DMD service throws exception on 64 deep ram size
  ram1.resize(DMD_FMT_LOGIC_RAM_SIZE, 0);
  // rebuild ram data
  for (int ramIdx = 0; ramIdx < DMD_FMT_LOGIC_RAM_SIZE; ++ramIdx) {
    if (_indexedMuxDataList[ramIdx] != NULL) {
      // add to list
      ram0[ramIdx] = _indexedMuxDataList[ramIdx]->GetRam0DataWord();
      ram1[ramIdx] = _indexedMuxDataList[ramIdx]->GetRam1DataWord();
    }
  } // all flr (usable) locations
}

const DMD_FmtMuxDataList & DMD_FmtLogicRamManager::GetFmtMuxDataList() const {
  return _indexedMuxDataList;
}

bool DMD_FmtLogicRamManager::NeedsReload(const UTL::PinML &setupPins) const {
  return (NeedsReload() || !(_loadedPins >= setupPins));
}

void DMD_FmtLogicRamManager::SetLoaded(const UTL::PinML &setupPins) {
  _loadedCount = _driveCount + _compareCount;
  _loadedPins += setupPins;
}
// End Omni defs

// DMD Marker Sets
DMD_WFCMarkerManager * DMD_WFCMarkerManager::_instance = 0;
DMD_WFCMarkerManager::DMD_WFCMarkerManager() { // constructor
  _markerArray.Config(256);
  _uniqueMarkerId.clear();
}

DMD_WFCMarkerManager::~DMD_WFCMarkerManager() { // destructor
}

DMD_WFCMarkerManager * DMD_WFCMarkerManager::Instance() {
  if (_instance ==  NULL) { // create an instance
    _instance = new DMD_WFCMarkerManager();
  }
  // return
  return _instance;
}

const UTLMarkerFixedSet & DMD_WFCMarkerManager::GetMarkers(int id) const {
  return _markerArray[id];
}

int DMD_WFCMarkerManager::Submit(const UTLMarkerFixedSet &ms) {
    int markerId = _markerArray.Submit(ms);
    // Add the marker ID to the set
    _uniqueMarkerId.insert(markerId);
    return markerId;
}

void DMD_WFCMarkerManager::Print() {
    std::cout << "DMD_WFCMarkerManager Unique submitted markers and values ..." << std::endl;
    std::cout << std::right;
    for (DMD_MarkerList::iterator mItr = _uniqueMarkerId.begin(); mItr != _uniqueMarkerId.end(); ++mItr) {
        int uniqueId = (*mItr);
        std::cout << "  MarkerId " << std::setw(4) << uniqueId << " (" << std::hex << std::showbase << std::setw(10) << uniqueId << std::dec << ")" << " = [";
        const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(uniqueId);
        int num_ms(0);
        int *msList = ms.GetList(num_ms);
        for (int count = 0; count < num_ms; ++count) {
            if (count > 0) {
                std::cout << ", ";
            }
            std::cout << msList[count];
        }
        std::cout << "]" << std::endl;
    }
}