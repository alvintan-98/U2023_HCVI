#ifndef DMD_WFCMARKER_H
#define DMD_WFCMARKER_H

// *****************************************************************************
// DMD_WFCSupport.h
// *****************************************************************************

#include <set>
#include "dev/UTLPatSetupSupport.h"
#include "CSCBasicTypes.h"

// Omni specific definitions
enum DMD_OmniMuxInputSelect {
  Mux_BEGIN = 0,
  Mux_L = Mux_BEGIN, // 0
  Mux_H, // 1
  Mux_ADDR_M, // 2
  Mux_ADDR_N, // 3
  Mux_DG_M, // 4
  Mux_DG_N, // 5
  Mux_DG_O, // 6
  Mux_DG_P, // 7
  Mux_LVM_M, // 8
  Mux_LVM_N, // 9
  Mux_LVM_O, // 10
  Mux_LVM_P, // 11
  Mux_SRC_1, // 12
  Mux_SRC_2, // 13
  Mux_FL, // 14
  Mux_PREV, // 15
  Mux_END = Mux_PREV
};

enum DMD_OmniMuxFmtLogic {
  Fmt_BEGIN = 0,
  Fmt_DD = Fmt_BEGIN,  // 0
  Fmt_MD = Fmt_DD + 5, // 5
  Fmt_DZ = Fmt_MD + 5, // 10
  Fmt_HC = Fmt_DZ + 5, // 15
  Fmt_LC = Fmt_HC + 5, // 20
  Fmt_OW = 1,          // 1
  Fmt_CW = Fmt_OW + 5, // 6
  Fmt_FF = Fmt_CW + 5, // 11
  Fmt_IF = Fmt_FF + 5, // 16
  Fmt_CL = Fmt_IF + 5, // 21
  Fmt_FL = Fmt_CL + 5, // 26
  Fmt_DE = Fmt_FL + 5, // 31
  Fmt_END = Fmt_DE
};

enum DMD_OmniFmtLogicEvent {
  FLR_DL = 0,        // 0x0
  FLR_DH = 1,        // 0x1
  FLR_DADDR_M = 2,   // 0x2
  FLR_DADDR_N = 3,   // 0x3
  FLR_DDG_M = 4,     // 0x4
  FLR_DDG_N = 5,     // 0x5
  FLR_DDG_O = 6,     // 0x6
  FLR_DDG_P = 7,     // 0x7
  FLR_DLV_M = 8,     // 0x8
  FLR_DLV_N = 9,     // 0x9
  FLR_DLV_O = 10,    // 0xA
  FLR_DLV_P = 11,    // 0xB
  FLR_DSRC1 = 12,    // 0xC
  FLR_DSRC2 = 13,    // 0xD
  FLR_DZ = 14,       // 0xE
  FLR_DDF = 15,      // 0xF
  FLR_DVHH = 16,     // 0x10
  FLR_DLV_N_PRE_Z = 17, // 0x11
  FLR_DLV_N__PRE_Z = 18, // 0x12
  FLR_DDG_M_ = 19,   // 0x13
  FLR_DDG_N_ = 20,   // 0x14
  FLR_DDG_O_ = 21,   // 0x15
  FLR_DDG_P_ = 22,   // 0x16
  FLR_DLV_M_ = 23,   // 0X17
  FLR_DLV_N_ = 24,   // 0X18
  FLR_DLV_O_ = 25,   // 0X19
  FLR_DLV_P_ = 26,   // 0X1A
  FLR_DSRC1_ = 27,   // 0x1B
  FLR_DSRC2_ = 28,   // 0x1C
  FLR_LVM_HIZ = 29,  // 0X1D
  FLR_EL = 30,       // 0x1E
  FLR_EH = 31,       // 0x1F
  FLR_EADDR_M = 32,  // 0x20
  FLR_EADDR_N = 33,  // 0x21
  FLR_EDG_M = 34,    // 0x22
  FLR_EDG_N = 35,    // 0x23
  FLR_EDG_O = 36,    // 0x24
  FLR_EDG_P = 37,    // 0x25
  FLR_ELV_M = 38,    // 0x26
  FLR_ELV_N = 39,    // 0x27
  FLR_ELV_O = 40,    // 0x28
  FLR_ELV_P = 41,    // 0x29
  FLR_ESRC1 = 42,    // 0x2A
  FLR_ESRC2 = 43,    // 0x2B
  FLR_OW = 44,       // 0x2C
  FLR_DC = 45,       // 0x2D
  FLR_EM = 46,       // 0x2E
  FLR_EADDR_M_ = 47, // 0x2F
  FLR_EADDR_N_ = 48, // 0x30
  FLR_EDG_M_ = 49,   // 0x31
  FLR_EDG_N_ = 50,   // 0x32
  FLR_EDG_O_ = 51,   // 0x33
  FLR_EDG_P_ = 52,   // 0x34
  FLR_ELV_M_ = 53,   // 0x35
  FLR_ELV_N_ = 54,   // 0x36
  FLR_ELV_O_ = 55,   // 0x37
  FLR_ELV_P_ = 56,   // 0x38
  FLR_ESRC1_ = 57,   // 0x39
  FLR_ESRC2_ = 58,   // 0x3A
  FLR_ELVN_MLO = 59, // 0x3B
  FLR_EDMDUT = 60,   // 0x3C
  FLR_MASK_M = 61,   // 0x3D
  FLR_MASK_N = 62,   // 0x3E
  FLR_EV = 63        // 0x3F
};

// *****************************************************************************
// DMD OMNI
// NOTE:  no range checking provided as the service layer should really do it.
static inline csc::UINT32 DMD_TG_PICOSECOND(double raw) { return (csc::UINT32) (raw * 1e12); }
enum DMD_OMNI_TG_MARKER { OMNI_TG1 = 0, OMNI_TG2 = 1, OMNI_TG3 = 2, OMNI_TG4 = 3 };
/* maximum value to program as timing value to an edge
the timing value register is 22bit =  0x3fffff
take away 0x1ff for period residue
take away 0xfff for maximum cal value
take away 0xff  for maximum value for TG Offset register
anything greater than this is at risk of misprogramming.
*/
static const unsigned int DMD_TG_MIN_TIM_IVAL = 0x0;
static const unsigned int DMD_TG_MAX_TIM_IVAL = 0x3FED02; // ~81.825us - see note above
static const unsigned int DMD_TG_MIN_EXP_PER_IVAL = 0x20000; // ~10nS
static const unsigned int DMD_TG_MAX_EXP_PER_IVAL = 0x61A80000; // ~125uS (ERT144625)
static const double       DMD_TG_TIM_LSB      = ((2.5e-9)/128); // 19.53125ps

// Format Logic constants
static const unsigned int DMD_FMT_LOGIC_RAM_SIZE  = 64;
static const unsigned int DMD_FMT_RAM_INV_FIELD   = 16; // 0x10
static const unsigned int DMD_FMT_RAM_INPUT_FIELD = Mux_END; // 0xF
static const unsigned int DMD_FMT_RAM_FIELD_MASK  = (DMD_FMT_RAM_INV_FIELD | DMD_FMT_RAM_INPUT_FIELD); // 0x1F
static const unsigned int DMD_FMT_RAM_DRIVE_EN    = (0x1 << Fmt_DE);
// FSET constants
static const unsigned int DMD_FSET_RAM_SIZE       = 256;
static const unsigned int DMD_FSET_STROBE_FIFO_EN = 0x80;
static const unsigned int DMD_FSET_EDGE_DISABLE   = 0x40;
static const unsigned int DMD_FSET_RAM_DATA       = 0x3F;
static const unsigned int DMD_FSET_RAM_MASK       = (DMD_FSET_STROBE_FIFO_EN | DMD_FSET_EDGE_DISABLE | DMD_FSET_RAM_DATA); // 0xFF
static const unsigned int DMD_FSET_RAM_FIELD      = 8;
// TSET constants
static const unsigned int DMD_TSET_RAM_SIZE       = DMD_FSET_RAM_SIZE;
// Unison formats used in wf-compression
static const UTL_StateType UTL_D96_DR_IO               = (UTL_StateType) (UTL_DR_P      | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_CP_D_IGF_LVM_O      = (UTL_StateType) (UTL_CP_D      | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_CP_DNOT_IGF_LVM_O   = (UTL_StateType) (UTL_CP_DNOT   | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_CP_F_IGF_LVM_O      = (UTL_StateType) (UTL_CP_F      | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_CP_FNOT_IGF_LVM_O   = (UTL_StateType) (UTL_CP_FNOT   | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_DR_D_OFF_LVM_M      = (UTL_StateType) (UTL_DR_D      | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_DR_DNOT_OFF_LVM_M   = (UTL_StateType) (UTL_DR_DNOT   | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_CP_D_FV_LVM_M       = (UTL_StateType) (UTL_CP_L      | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_CP_D2_FV_LVM_N      = (UTL_StateType) (UTL_CP_H      | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_DR_H_PRE_Z          = (UTL_StateType) (UTL_DR_H      | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_DR_L_PRE_Z          = (UTL_StateType) (UTL_DR_L      | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_CP_H_IGF_LVM_O      = (UTL_StateType) (UTL_CP_OPEN_H | UTL_EDGE_MARK); // offset by edge marker
static const UTL_StateType UTL_D96_CP_L_IGF_LVM_O      = (UTL_StateType) (UTL_CP_OPEN_L | UTL_EDGE_MARK); // offset by edge marker

enum DMD_FmtType {
  DMD_FmtDrive = 0,
  DMD_FmtCompare = 1
};

class DMD_FmtMuxData {
 private:
  unsigned int _id;
  unsigned int _ram0DataWord;
  unsigned int _ram1DataWord;
  unsigned int _location;
  csc::UINT08 _fset;
  std::string _name;
  DMD_FmtType _type;
  int _dataBitUsed;

 public:
  // constructor/destructor
  DMD_FmtMuxData(unsigned int id);
  DMD_FmtMuxData(unsigned int id, int dataBitUsed);
  DMD_FmtMuxData(const DMD_FmtMuxData &data);
  ~DMD_FmtMuxData();

  // setX()
  void SetMuxData(DMD_OmniMuxInputSelect input, DMD_OmniMuxFmtLogic logic, bool inverted = false);
  void SetDrive();
  void SetStrobe();
  void SetDisable();
  void SetFsetData(csc::UINT08 data);
  void SetRamLocation(unsigned int loc);
  void SetName(const std::string &name);

  // getX()
  unsigned int GetId() const;
  unsigned int GetRam0DataWord() const;
  unsigned int GetRam1DataWord() const;
  bool IsDrive() const;
  bool IsStrobe() const;
  bool IsNoOp() const;
  bool IsOpenWindow() const;
  csc::UINT08 GetFset() const;
  unsigned int GetRamLocation() const;
  const std::string & GetName() const;
  DMD_FmtType GetFmtType() const;
};

typedef std::vector<const DMD_FmtMuxData *> DMD_FmtMuxDataList;
typedef std::map<unsigned int, DMD_FmtMuxData *> DMD_FmtMuxDataMap;

class DMD_FmtLogicRamManager {
 private:
  DMD_FmtMuxDataMap _muxDataMap;
  DMD_FmtMuxDataList _indexedMuxDataList;
  static DMD_FmtLogicRamManager * _instance;
  UTL::PinML _loadedPins;
  unsigned int _driveCount;
  unsigned int _compareCount;
  unsigned int _loadedCount;

  // private routine
  unsigned int GetCurrentLocation(UTL_StateType evType);
  bool NeedsReload() const;

 protected:
  // constructor
  DMD_FmtLogicRamManager();

 public:
  // destructor
  ~DMD_FmtLogicRamManager();
  static DMD_FmtLogicRamManager * Instance();
  void AddMuxData(DMD_FmtMuxData * data, int &loc);
  DMD_FmtMuxData * GetMuxData(UTL_StateType type) const;
  void PrepareRamData(std::vector<csc::UINT32> &ram0, std::vector<csc::UINT32> &ram1);
  const DMD_FmtMuxDataList & GetFmtMuxDataList() const;
  bool NeedsReload(const UTL::PinML &setupPins) const;
  void SetLoaded(const UTL::PinML &setupPins);
};
// End Omni defs.

typedef std::set<int> DMD_MarkerList;

// DMD Marker Sets
class DMD_WFCMarkerManager {
 private:
  static DMD_WFCMarkerManager * _instance;
  UTLMarkerSetArray _markerArray;
  DMD_MarkerList _uniqueMarkerId;

 protected:
  DMD_WFCMarkerManager(); // constructor

 public:
  ~DMD_WFCMarkerManager(); // desctructor
  static DMD_WFCMarkerManager * Instance();
  const UTLMarkerFixedSet & GetMarkers(int id) const;
  int Submit(const UTLMarkerFixedSet &ms);
  void Print();
};

#endif // DMD_WFMARKER_H

