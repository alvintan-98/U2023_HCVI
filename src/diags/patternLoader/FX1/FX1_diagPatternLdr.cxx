// Diagnostic Pattern Loader Module
// rrvt 7/17/01


#include <diagPatternLdr.hxx>
#include <diagDspError.hxx>
#include <diagFindFile.hxx>
#include "support_lib/include/xs/XS_Utilities.h"


// Global variables;

DiagPatternLoader* DiagPatternLoader::singleton = 0;


// Maximum Output Bytes is dependent on several structures that are defined in inaccessible
// files:
//   GLOBAL_FIFO_SIZE   -- defined in tpa.h and used in tpa_globals.cxx to create the fifo: 
//                         global_tc_to_tpa_fifo that is used in the load_flat rpc 
//                         interface.
//   ev_fifo_t          -- defined in tpa_lib/common/fifo.cxx and used to control the fifo.
//                         It is deducted from GLOBAL_FIFO_SIZE to establish the data area
//                         of the fifo.  This value is divided by two to establish the 
//                         maximum packet.  It is approximately 88 bytes.
//   load_flat_struct   -- A structure added to the data area of a packet on behalf of the
//                         load_flat call.  It reduces the data area by approximately 36 
//                         bytes.  It is defined in 
//                         Stage3.TRIL.DNT.working/PHASE_BUILD_PREP/tpa_rpc_gen/tpa_rtts.hxx
//                         This file is not available as an include file outside of its 
//                         directory.
//   struct packet_t    -- The combination of the data and load_flat_struct is combined with
//                         the packet_t structure to make up the message (actually this is 4
//                         bytes too large).  This structure is approximately 60 bytes.  It 
//                         is defined in include/packet.h.

enum {MaxOutputBytes = ((GLOBAL_FIFO_SIZE - 100) / 2 - sizeof(struct packet_t) - 50),

      Int32AdrMask   = 0xfffffffc
      };

// Port to transferring data to memory in tester
// This is a base class that does nothing but allow two or more subordinate classes to share
// the same pointer.

struct MemoryPort {

  MemoryPort() {};
  virtual ~MemoryPort() {};

  virtual void RatioLoad(int startadd) {int add = startadd;  if (add) ;}
  virtual void output(int pattern) = 0;
  virtual void nextLine()          = 0;
  };


// Port to the Dpm/Cpm Pattern Memory
// The data is output as a 32 bit word (integer).  The pattern data is organized as rows of
// pin data.  That is all patterns for pin0 are first (in sequential order as they appear in
// the pattern file lines.  Then comes all the patterns for pin1, etc.

// An additional complication occurs with this data since 4 patterns occupy a single 32 bit
// word.  See the destructor comments for additional insight into the reasons for this 
// class.

class PatternPort : public MemoryPort {
int              bufSize;                            // Maximum number allowed
DiagPinInfo&     pinInfo;
int              noVectorsPerPin;
int              noBytesPerPin;
int              i;
int              j;
int              bd;
int              vd6Sel;
boolean          eightChMode;
Byte*            buf;
                 
int              addr;                               // Address of first word
boolean          fillFirst;
boolean          fillLast;
ev_PT_patt_types mem_type;                           // Load Flat memory type
boolean          dualVectorMode;

public:
  PatternPort(int noLinesInGrp, DiagPinInfo& PinInfo, int Addr, 
                                         ev_PT_patt_types Mem_Type, boolean DualVectorMode, int VD6Sel, boolean ChMode, int bdtype);
  

  virtual ~PatternPort();

  virtual void RatioLoad(int startadd) {int add = startadd;  if (add) ;}

  virtual void output(int pattern) 
                                  {if (j < bufSize) {buf[j] = pattern; j += noBytesPerPin;}}

  virtual void nextLine() {i++; j = i;}
  };

class DspSendPort : public MemoryPort {
int              bufSize;                            // Maximum number allowed
DiagPinInfo&     pinInfo;
int              noVectorsPerPin;
int              noBytesPerPin;
int              i;
int              j;
Byte*            buf;
                 
int              dup;
int              vd6Sel;
boolean          eightChMode;
int              bd;
int              addr;                               // Address of first word
int              ratio;                              // Number of strobes issues before DPM allowed increment (DSPSend)
boolean          slambit;                            // Slam bit set to increment DPM (DSPSend)
boolean          fillFirst;
boolean          fillLast;
ev_PT_patt_types mem_type;                           // Load Flat memory type
boolean          dualVectorMode;

public:

  DspSendPort(int noLinesInGrp, DiagPinInfo& PinInfo, int Addr, 
              ev_PT_patt_types Mem_Type, boolean DualVectorMode, boolean Slam, int Ratio, int VD6Sel, boolean ChMode, int bdtype);

  virtual ~DspSendPort();

  virtual void RatioLoad(int startadd);

  virtual void output(int pattern) 
                                  {if (j < bufSize) {buf[j] = pattern; j += noBytesPerPin;}}

  virtual void nextLine() {i++; j = i;}
  };

// MSD vector Alias.  The following is the list of valid alias charactors and their descriptions:
// 0 Drive Low
// 1 Drive high
// L Compare Low
// H Compare High
// M Compare Mid
// V Compare Valid
// X Compare Mask
// - Repeat/hold
// N DSP Send
// Q DSP Send Compare
// W Register Send
// I Register Send Invert
// R Register Send Compare
// C Register Send Compare Invert


class MsdPatternPort : public MemoryPort {
int              bufSize;                            // Maximum number allowed
DiagPinInfo&     pinInfo;
int              noVectorsPerPin;
int              noBytesPerPin;
int              i;
int              j;
int              bd;
Byte*            buf;
                 
int              vd6Sel;
boolean          eightChMode;
int              addr;                               // Address of first word
boolean          fillFirst;
boolean          fillLast;
boolean          enableHold;
ev_PT_patt_types mem_type;                           // Load Flat memory type
boolean          dualVectorMode;

public:

  MsdPatternPort(int noLinesInGrp, DiagPinInfo& PinInfo, int Addr, 
                 ev_PT_patt_types Mem_Type, boolean DualVectorMode, boolean EnableHold, int VD6Sel, boolean ChMode, int bdtype);

  virtual ~MsdPatternPort();

  virtual void RatioLoad(int startadd) {int add = startadd;  if (add) ;}

  virtual void output(int pattern) 
                                  {if (j < bufSize) 
                                     {
                                        switch(pattern){
                                           case '0': { buf[j] = 2; j += noBytesPerPin;} break;
                                           case '1': { buf[j] = 3; j += noBytesPerPin;} break;
                                           case 'L': { buf[j] = 4; j += noBytesPerPin;} break;
                                           case 'l': { buf[j] = 4; j += noBytesPerPin;} break;
                                           case 'H': { buf[j] = 5; j += noBytesPerPin;} break;
                                           case 'h': { buf[j] = 5; j += noBytesPerPin;} break;
                                           case 'M': { buf[j] = 6; j += noBytesPerPin;} break;
                                           case 'm': { buf[j] = 6; j += noBytesPerPin;} break;
                                           case 'V': { buf[j] = 7; j += noBytesPerPin;} break;
                                           case 'v': { buf[j] = 7; j += noBytesPerPin;} break;
                                           case 'X': { buf[j] = 0; j += noBytesPerPin;} break;
                                           case 'x': { buf[j] = 0; j += noBytesPerPin;} break;
                                           case '-': { buf[j] = 1; j += noBytesPerPin;} break;
                                           case 'D': { buf[j] = 0x40; j += noBytesPerPin;} break;
                                           case 'N': { buf[j] = 0x40; j += noBytesPerPin;} break;// Need to load to AGPINS also
                                           case 'Q': { buf[j] = 0x40; j += noBytesPerPin;} break;// to set increment bit for the div value. maybe set by div value low speed.
                                           case 'W': { buf[j] = 0x82; j += noBytesPerPin;} break;
                                           case 'I': { buf[j] = 3; j += noBytesPerPin;} break;
                                           case 'R': { buf[j] = 4; j += noBytesPerPin;} break;
                                           case 'C': { buf[j] = 5; j += noBytesPerPin;} break;
                                           default: break;
                                        }
                                     }
                                  }

  virtual void nextLine() {i++; j = i;}
  };




// Port to DPM LTSA memory.
// There is 8 bit bytes of data for each line in the pattern.  Unfortunately, the memory
// contains 4 Bytes per 32 bit word and is long word addressed.  

class LtsaPort : public MemoryPort {
int              noVectorsPerPin;
boolean          fillFirst;
boolean          fillLast;
int              bufSize;                                   // Maximum number allowed
int              n;                                         
Byte*            buf;                                       
                                                            
int              addr;                                      // Address of first word

ev_PT_patt_types mem_type;                                  // Load Flat memory type
boolean          eightChMode;
boolean          dualVectorMode;

public:

  LtsaPort(int noLinesInGrp, int Addr, ev_PT_patt_types Mem_Type, boolean DualVectorMode, boolean ChMode = FALSE);

  virtual ~LtsaPort();

  virtual void RatioLoad(int startadd) {int add = startadd;  if (add) ;}

  virtual void output(int pattern) {if (n < bufSize) buf[n] = pattern; n++;}

  virtual void nextLine() {};

//virtual void dump(int ) {};
  };


// The class is used to collect data to output to ctccon and dprec, the dpro and send and capture registers.
// If the load address is not on a mod 4 boundary, zeros are used for the values not in the
// pattern.

class DproPort {
  
bool  cpm;
int   dataReg;
int   addrReg;
int   maxEntries;
int   noEntries;
Byte* buf;
int   loadAddress;

public:

      DproPort(bool Cpm, int MaxEntries, int LoadAddress);

      ~DproPort();

      void output(int rcd, int sendcap, int Scopesync) 
      {
         int localrcd = cpm ? rcd : rcd <<4;;
         int localSync = Scopesync ? Scopesync << 3 : 0;
         if (noEntries < maxEntries) { buf[noEntries++] = localrcd | sendcap | localSync; }
      }

};

// The class is used to collect data to output to DPACM for local start address and count for 
// register send pattern embeded in CPM and DPM apttern.
// If the load address is not on a mod 4 boundary, zeros are used for the values not in the
// pattern.

class SendPort {
  
bool  cpm;
bool  regsend;
int   dataReg;
int   addrReg;
int   maxEntries;
int   noEntries;
Byte* buf;
int   loadAddress;

public:

  SendPort(bool Cpm, int MaxEntries, int LoadAddress, bool Regsend = FALSE);

 ~SendPort();

  void RatioLoad(int startadd) {int add = startadd;  if (add) ;}

  void output(int send, int cap ) 
      {
         if (noEntries < maxEntries) buf[noEntries++] = send | cap ;
      }
};


// The ApgPort class is used to collect data to output to apgins and _apgins4.  The data
// for apgins comes from the first column in a cpm/apg pattern.  The data for _apgins4 comes 
// from the dnld instruction (and will only be loaded if the row has a dnld instruction in
// it).

class ApgPort {

int             maxEntries;
int             noApgs;
unsigned short* apgIns;

int             noTags;
boolean*        dnldInstr;
unsigned short* dproTag;
int             loadAddress;
DiagPinInfo*    pinInfo;

public:

  ApgPort(int MaxEntries, int LoadAddress, DiagPinInfo* PinInfo);
 ~ApgPort();

  void outputApg(unsigned short instr) {if (noApgs < maxEntries) apgIns[noApgs++] = instr;}
  
  void outputTag(boolean dnld, unsigned short tag) 
     {if (noTags < maxEntries) {dnldInstr[noTags] = dnld; dproTag[noTags] = tag; noTags++;}}
  };

// The RegSend class is used to collect data for register send memory (RegSendData).  Each column contains data for up to 16pins of data.
// Other parametter of the pattern also includes Mode (either parrallel or serial), Wordsize (size of data word) and orientation ( how the 
// pattern will be fed from LSB or from MSB).

class RegSendPort : public MemoryPort {
int              bufSize;                            // Maximum number allowed
DiagPinInfo&     pinInfo;
int              noVectorsPerPin;
int              noShortPerPin;
int              i;
int              j;
//unsigned16*      buf;
unsigned32*      buf;
int              noPins;                 
int              addr;                               // Address of first word
int              wordsize;                           // Number of bits in the data word which are used (RegSendData)
int              fillFirst;
int              fillLast;
unsigned32       regModeSel;                         // Serial or parrallel (RegSendData) default to parrallel
unsigned32       regModeCntrl;                       // Serial or parrallel (RegSendData) Mode default to parrallel
unsigned32       msbOrient;                          // Bits orientation to use when sending data in serial mode ( RegSendData) default to MSB
ev_PT_patt_types mem_type;                           // Load Flat memory type
boolean          eightChMode;
boolean          useRegCapIns;
int              bd;

public:
  RegSendPort(int noLinesInGrp, DiagPinInfo& PinInfo, int Addr, 
              ev_PT_patt_types Mem_Type, int size, boolean parallel, boolean serial1, boolean serial2, boolean orient, boolean chMode, boolean RegCapIns, int bdtype);

  virtual ~RegSendPort();


  virtual void output(int pattern) 
      { 
         if (j < bufSize) 
         {buf[j] = pattern;j += noShortPerPin;}
      }

  virtual void nextLine() {i++; j = i;}
  };


// this little class is used to set three registers: a "something on address", a "something
// on count" and a "something mode field" in CTPAM1.  Three static constant instances are
// created with the appropriate parameters to allow the values to be set correctly.

class DiagAddressCount {
const reg_names addrReg;
const reg_names countReg;
const int       shift;

public:

  DiagAddressCount(reg_names AddrReg, reg_names CountReg, int Shift) :
                                       addrReg(AddrReg), countReg(CountReg), shift(Shift) {}
 ~DiagAddressCount() {}

  void set(CntPosition& cntPos);
  };


static DiagAddressCount stopModeAddrCount(  CPASOA, CPASOC,  0);
static DiagAddressCount ignoreFailAddrCount(CPAIFA, CPAIFC,  4);
static DiagAddressCount fctTrigAddrCount(   CPAFTA, CPAFTC, 12);


// Local Functions

static void loadCpmDesc(PatternDesc::Type type, PatternDesc& desc, PatternDesc* nextDesc, int32 PatSel);
static void loadDpmDesc(PatternDesc::Type type, PatternDesc& desc, PatternDesc* nextDesc);
static void loadiLdaDesc(PatternDesc& desc, PatternDesc* nextDesc);



// Debugging Functions

//static void dspWrite(char* name, int v);
//static void dspRead(int32 r, char* name);
//static void delay(int f);




DiagPatternLoader::DiagPatternLoader() : parser(0) {seqList = 0; success = FALSE;}



// Load pattern
//  FileName    - Name of file from which pattern is loaded or zero.  If zero or zero length
//                then pattern is assumed to be already loaded.
//  PinGroupId  - 

boolean DiagPatternLoader::load(const char* FileName, DiagPinInfo* PinInfo, int Bd) {
NewString filePath;
boolean   filePresent;
                                
  if (fileName == FileName) return success;
  
  delete seqList; seqList = new List;

  FileName = removeLeadingWhiteSpace(FileName);

  success = TRUE; fileName = FileName; filePresent = FileName && *FileName; BdType = Bd;
  
  if (filePresent) DiagPatternParser::kill();  parser = DiagPatternParser::create(*seqList);
  
  if (filePresent && (!diagFindFile(fileName, filePath) || !parser->ParseFile(filePath)))
                   {success = FALSE; DiagPatternParser::kill(); parser = 0; return success;}

  pinInfo = PinInfo; loadData(); return success;
  }
  



// Load the first sequence table and all the pattern groups using data that has been parsed
// into data structures.  <Open issue:  Load just first sequence table or search for named
// sequence table>

void DiagPatternLoader::loadData() {
Sequence*           seq;
PatternListIterator plIter(parser->patList);
DiagPattern*        pattern;

  if (!pinInfo->noEntries) 
                     fprintf(stdout, "*** Warning -- No Pecvx boards are INSTALLED! ***\n");

  if (parser->seqList) {                                                    // Safety only!

    SequenceListIterator iter(*parser->seqList);

    for (seq = iter.startLoop(); seq; seq = iter.nextNode()) loadSequenceTable(*seq);

    seq = iter.startLoop();   
    
    if (seq) loadSequenceGlobals(*seq);
    
    else {
      
      fprintf(stdout, "*** No sequence tables were found in pattern, load aborted\n"); 
      
      success = FALSE;
      }
    }

  for (pattern = plIter.startLoop(); pattern; pattern = plIter.nextNode()) 
     loadPatternGroup(*pattern);
  }


// One Sequence Table into DPM memory and setup sequence registers
// The stop mode is enhanced by writing the stop count from the first pattern descriptor
// into the CPASOC (Stop Count) register and modifying the mode to include the stop count.

void DiagPatternLoader::loadSequenceTable(Sequence& seq) {
PatDescListIterator iter(seq.patternDescs);
PatternDesc*        desc;
PatternDesc*        nextDesc;
int                 address;
int32               patSelMode;

PatternDesc::Type   type;
  
  // Write pattern descriptors to dpm memory

  for (desc = iter.startLoop(), address = seq.loadAddress; desc; 
                                                            desc = nextDesc, address += 4) {
    tr_write_int(WFCPSYNC, ~0, 0x900, 0);// to get around 8 channel mode issue in the BIBB
    tr_write_int(DPASTR, ~0, address, 0);
    tr_write_int(WFCPSYNC, ~0, 0x800, 0);// to get around 8 channel mode issue in the BIBB

    nextDesc =  iter.nextNode(); type = desc->type;

    switch (type) {
      case PatternDesc::CpmKType:
      case PatternDesc::CpmType : 
      {
         switch (seq.diagPatSelMode){
            case Sequence::DiagSeqNormal: patSelMode = 0x00000000; break;
            case Sequence::DiagSeqDSPandReg: patSelMode = 0x40000000; break;
            case Sequence::DiagSeqRegAndDPM: patSelMode = 0x80000000; break;
            default: patSelMode = 0; break;
         }
         loadCpmDesc(type, *desc, nextDesc, patSelMode);
      }
      break;

      case PatternDesc::DpmType :
      case PatternDesc::DpmosType :
      case PatternDesc::KapType : loadDpmDesc(type, *desc, nextDesc); break;

      case PatternDesc::iLdaType: loadiLdaDesc(*desc, nextDesc);      break;

      }
    }
  }


// Set sequence table to run given name -- returns true if name found

boolean DiagPatternLoader::setSequence(const char* name) {
SequenceListIterator iter(*seqList);
Sequence*            seq;

  if (!seqList) return FALSE;

  for (seq = iter.startLoop(); seq; seq = iter.nextNode())

              if (seq->name && *seq->name == name) {loadSequenceGlobals(*seq); return TRUE;}

  return FALSE;
  }



  
void DiagPatternLoader::loadSequenceGlobals(Sequence& seq) {

  tr_write_int(SQST, ~0, seq.loadAddress, 0); 

  stopModeAddrCount.set(seq.stopMode);  ignoreFailAddrCount.set(seq.ifMode); 
  
  fctTrigAddrCount.set(seq.fctTrig);      /*dpsTrigAddrCount.set(seq.dpsTrig);*/
  }



// Load Cpm and CpmK pattern descriptors only

static void loadCpmDesc(PatternDesc::Type type, PatternDesc& desc, PatternDesc* nextDesc, int32 PatSel) {
int start     = desc.startAddress.address;
int stop      = desc.stopAddress.address;
int nextStart = desc.nextStartAddr.address;
int nextStop  = desc.nextStopAddr.address;

  if (start < 0) start = 0; if (stop < 0) stop = 0xffff; 

  if (nextStart < 0) nextStart = 0;

  if (nextStop < 0) nextStop = 128;

  start = (start & 0x3fff) | ((stop & 0x3fff) << 16) | PatSel;

  nextStop &= 0x0fffffff;                               // Clear pattern type field

  // determine pattern type
  
  nextStop |= (type == PatternDesc::CpmType || type == PatternDesc::ApgType 
                                            || type == PatternDesc::CpmMSDType) ? 0 : 0x20000000;

  nextStart &= 0x0fffffff;                              // Clear end bit field

  if (!nextDesc) nextStart |= 0x80000000;               // Set end bit when next desc does
                                                        // not exist (i.e. == 0)
  tr_write_int(SQCN, ~0, start,     0);
  tr_write_int(SQSA, ~0, nextStart, 0);
  tr_write_int(SQSO, ~0, nextStop,  0);
  }


// Set fields in hardware related to sequence table entry type Dpm and KAP.

static void loadDpmDesc(PatternDesc::Type type, PatternDesc& desc, PatternDesc* nextDesc) {
int start = desc.startAddress.address;
int stop  = desc.stopAddress.address;
int count = desc.stopCount;

  if (start < 0) start = 0;
  if (stop  < 0) stop = 0x0fffffff;
  if (count < 0) count = 0;

  stop &= 0x0fffffff;                                   // Clear pattern type field

  stop |= (type == PatternDesc::DpmType || type == PatternDesc::DpmMSDType 
                                        || type == PatternDesc::DSPSendDataType)  ? 0x40000000 :
          (type == PatternDesc::DpmosType) ? 0xA0000000 :
                                            0x60000000; // determine pattern type
  start &= 0x0fffffff;                                  // Clear end bit field

  // Set end bit when next desc does not exist (i.e. == 0) unless descriptor is 
  // for keep alive
  if (!nextDesc && type != PatternDesc::KapType) start |= 0x80000000;

  tr_write_int(SQCN, ~0, count, 0);
  tr_write_int(SQSA, ~0, start, 0);
  tr_write_int(SQSO, ~0, stop,  0);
  }





// Set fields in hardware related to sequence table entry type iLda.

static void loadiLdaDesc(PatternDesc& desc, PatternDesc* nextDesc) {
int start = desc.startAddress.address;
int stop  = desc.stopAddress.address;
int count = desc.stopCount;

  if (start < 0) start = 0;   if (stop < 0) stop = 0;   if (count < 0) count = 0;

  stop &= 0x0fffffff;                                   // Clear pattern type field

  stop |= 0x80000000;                                   // determine pattern type

  start &= 0x0fffffff;                                  // Clear end bit field

  if (!nextDesc) start |= 0x80000000;                   // Set end bit when next desc does
                                                        // not exist (i.e. == 0)
  tr_write_int(SQCN, ~0, count, 0);
  tr_write_int(SQSA, ~0, start, 0);
  tr_write_int(SQSO, ~0, stop,  0);
  }


void DiagAddressCount::set(CntPosition& cntPos) {
int       mode    = 0;
int       count   = cntPos.count;
Position& pos     = cntPos.p;
int       address = pos.address;

  if (address >= 0) {mode =  1; tr_write_int(addrReg,  ~0, address, 0);}
  if (count   >= 0) {mode += 2; tr_write_int(countReg, ~0, count,   0);}

  mode = (mode | 8) << shift;

  tr_write_int(CPATM1, ~0, mode, 0);
  }

// Load one pattern group (which is defined as DiagPattern by the parser)

void DiagPatternLoader::loadPatternGroup(DiagPattern& pattern) {
PatternDesc::Type   type         = pattern.type;
int32               loadAddress  = pattern.loadAddr;
int                 dupPins      = pattern.dupPins;
int                 noRows       = pattern.noRows;
int                 dspSendRatio = pattern.dspSendRatio;
int                 vd6sel       = pattern.VD6Sel;
int                 ChMode       = pattern.eightChMode;
int                 regCapIns    = pattern.RegCapIns;
int                 sendWordSize = pattern.sendWordSize;
bool                cpmDvm       = pattern.flags.cpm_dvm;
bool                dpmDvm       = pattern.flags.dpm_dvm;
bool                dspsendDvm   = pattern.flags.dsp_send_dvm;
//bool                regsendDvm   = pattern.flags.reg_send_dvm;
bool                slamBit      = pattern.flags.slam_bit;
bool                enableHold   = pattern.flags.enable_hold;
bool                msbOrient    = pattern.flags.msb_orientation;
bool                sendParallel = pattern.flags.send_mode_parallel;
bool                sendSerial1  = pattern.flags.send_mode_serial1;
bool                sendSerial2  = pattern.flags.send_mode_serial2;

PatRowListIterator  iter(pattern.rowList);
DiagPatternRow*     row;
MemoryPort*         patternPort = 0;
MemoryPort*         ltsaPort    = 0;
int                 i, n, pin, regpin;
int                 noTimeSetAddrEntries;
int                 pinIncrement = (type == PatternDesc::RegSendDataType) ? PINS_PER_PE : 1;
int                 noEntries = pinInfo->noEntries;
int32*              availPins = pinInfo->availPins;         // pin array for loading
int32*              pinPgids  = pinInfo->pinPgids;            // pin pgid array for loading
int32               addr;
ApgPort*            apgPort     = 0;
DproPort*           dproPort(0);

// Deal with different pincard type here
   switch (BdType)
   {
      case 0: 
      {
        noEntries   = pinInfo->noEntries; 
        availPins   = pinInfo->availPins;
        pinPgids    = pinInfo->pinPgids;  
      }
      break;
      case 1:
      {
        noEntries   = pinInfo->noFXEntries; 
        availPins   = pinInfo->availFXPins;
        pinPgids    = pinInfo->pinFXPgids;
      }
      break;
      case 2:
      {
        noEntries   = pinInfo->noHVEntries; 
        availPins   = pinInfo->availHVPins;
        pinPgids    = pinInfo->pinHVPgids;
      }
      break;
      case 3:
      {
        noEntries   = pinInfo->noHSEntries; 
        availPins   = pinInfo->availHSPins;
        pinPgids    = pinInfo->pinHSPgids;
      }
      break;
      case 4:
      {
        noEntries   = pinInfo->noFX2Entries; 
        availPins   = pinInfo->availFX2Pins;
        pinPgids    = pinInfo->pinFX2Pgids;
      }
      break;
      case 8:
      {
        noEntries   = pinInfo->noPEC16Entries; 
        availPins   = pinInfo->availPEC16Pins;
        pinPgids    = pinInfo->pinPEC16Pgids;
      }
      break;
      default:
      {
        noEntries   = pinInfo->noEntries; 
        availPins   = pinInfo->availPins;
        pinPgids    = pinInfo->pinPgids;
      }
      break;
   }

  disableAddrIncr();   
  if ((type != PatternDesc::RegSendDataType) && (type != PatternDesc::DSPSendDataType))
     pattern.microInstruction->setPass2(noRows);
    
  switch (type) {
    
    case PatternDesc::KapType:
    case PatternDesc::DpmosType:
    case PatternDesc::DpmType:  patternPort = new PatternPort(noRows, *pinInfo, 
                                                              loadAddress, EVr_DPM, dpmDvm, vd6sel, ChMode, BdType);
                                ltsaPort    = new LtsaPort(noRows, 
                                                          loadAddress, EVr_DPM_WID, dpmDvm, ChMode);
                                dproPort    = new DproPort(false, noRows, loadAddress);
                                break;
    case PatternDesc::DpmMSDType:  patternPort = new MsdPatternPort(noRows, *pinInfo, 
                                                              loadAddress, EVr_DPM, dpmDvm, enableHold, vd6sel, ChMode, BdType);
                                   ltsaPort    = new LtsaPort(noRows, 
                                                              loadAddress, EVr_DPM_WID, dpmDvm, ChMode); // might need to pass in enableHold here to put into PTSA.
                                   dproPort    = new DproPort(false, noRows, loadAddress);
                                   break;
    case PatternDesc::CpmMSDType:  patternPort = new MsdPatternPort(noRows, *pinInfo, 
                                                                    loadAddress, EVr_CPM, dpmDvm, enableHold, vd6sel, ChMode, BdType);
                                   ltsaPort    = new LtsaPort(noRows, 
                                                              loadAddress, EVr_CPM_WID, dpmDvm); // might need to pass in enableHold here to put into PTSA.
                                   dproPort    = new DproPort(true, noRows, loadAddress);
                                   break;
    case PatternDesc::DSPSendDataType: patternPort = new DspSendPort(noRows, *pinInfo, 
                                                                     loadAddress, EVr_DPM, dspsendDvm, slamBit, dspSendRatio, vd6sel, ChMode, BdType);
                                       ltsaPort    = new LtsaPort(noRows, 
                                                              loadAddress + 4, EVr_DPM_WID, dpmDvm, ChMode); // might need to pass in enableHold here to put into PTSA.
                                       dproPort    = new DproPort(false, noRows, loadAddress);
                                       break;
    case PatternDesc::RegSendDataType: patternPort = new RegSendPort(noRows, *pinInfo, 
                                                                     loadAddress, EVr_DIAG_REGSEND, sendWordSize, sendParallel, sendSerial1, sendSerial2, msbOrient, ChMode, regCapIns, BdType);
                                       break;
    case PatternDesc::ApgType :
    case PatternDesc::ApgKType: 
    case PatternDesc::CpmKType:
    case PatternDesc::CpmType : patternPort = new PatternPort(noRows, *pinInfo, 
                                                              loadAddress, EVr_CPM, cpmDvm, vd6sel, ChMode, BdType);
                                ltsaPort    = new LtsaPort(noRows, 
                                                          loadAddress, EVr_CPM_WID, cpmDvm);
                                
                                apgPort     = new ApgPort(noRows, loadAddress, pinInfo); 
                                dproPort    = new DproPort(true, noRows, loadAddress);
                                break;

    default                   : break;
    }

  // parse each line (i.e. Vector) and Create an array containing patterns for each pin:
  // pin0,line0; pin0,line1; pin0,line2, ...
  // pin1,line0; pin1,line1; pin1,line2, ...

  for (row = iter.startLoop(), n = 0, addr = pattern.loadAddr; row; 
                              row = iter.nextNode(), n++, addr++, patternPort->nextLine()) {

    if (tr_sp->reset_flag != EVs_RUN_MODE) break;

    noTimeSetAddrEntries = (row->noTimeSetAddrEntries());

    //only load the valid pins configuration

    for (i = 0; i < noEntries; i++) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;
      
      pin = availPins[i];
    
      if ((pin % pinIncrement) != 0) continue;

      regpin = pin/pinIncrement;

      if (dupPins) { pin %= noTimeSetAddrEntries; regpin %= noTimeSetAddrEntries;}

      else if (pin >= noTimeSetAddrEntries) {

        dspError(ERR_EVERROR, __FILE__, __LINE__, 
                     "Unable to load pattern '%s', pin number, %i, greater than or equal "
                     "to the number of entries, %i, in pattern.\n"
                     "'DuplicatePins' or other remedy needed.", 
                     pattern.name ? **pattern.name : "Unknown", pin, noTimeSetAddrEntries
                     );
        break;
        }
      if (type == PatternDesc::DSPSendDataType) patternPort->RatioLoad(addr);

      if (type == PatternDesc::RegSendDataType) patternPort->output(row->GetRegSendData(regpin));
      else patternPort->output(row->GetTimeSetAddr(pin));
    }
    if ((type != PatternDesc::RegSendDataType ) && (type != PatternDesc::DSPSendDataType))
    {
       ltsaPort->output(row->Period);                      // Bottom six bits TsCltsa/TsDltsa
       
       if (dproPort)
          dproPort->output(row->dproRcd, row->ctccon, row->Sync);
       
       pattern.microInstruction->set(addr, row);  
       
       if (apgPort) {
          apgPort->outputApg(row->apgIns); 
          
          apgPort->outputTag(row->dnldInstr, row->dproTag);
       }
    }
    if (type == PatternDesc::DSPSendDataType)
    {
       ltsaPort->output(0);                      // Bottom six bits TsCltsa/TsDltsa
       
       if (dproPort)
          dproPort->output(0, 0, 0);
    }
  }

  // Write pattern data to hardware

  if ((type != PatternDesc::RegSendDataType)&&(type != PatternDesc::DSPSendDataType))
     pattern.microInstruction->send(loadAddress);
  
  if ((type != PatternDesc::RegSendDataType)&&(type != PatternDesc::DSPSendDataType))
     if (apgPort) delete apgPort;

  delete patternPort;                                     

  ev_PT_pins(FALSE, pinPgids, noEntries, ev_AllSites);

  if (type != PatternDesc::RegSendDataType)
  {
     if (ltsaPort) delete ltsaPort; 
     if (dproPort) delete dproPort;
  }
  }


// Construct arrays for holding data to be loaded into apgins.
// The arrays shall be a multiple of two in size and the load address is adjusted so 
// that it is also a multiple of two.  The implication is that the first entry is not always
// data from the pattern.

ApgPort::ApgPort(int MaxEntries, int LoadAddress, DiagPinInfo* PinInfo) {
int i;

  noApgs = noTags = LoadAddress % 2; pinInfo = PinInfo;
  
  maxEntries = (MaxEntries + noApgs + 1) / 2; maxEntries *= 2;
  
  apgIns    = new unsigned short[maxEntries]; 
  dnldInstr = new boolean[maxEntries]; 
  dproTag   = new unsigned short[maxEntries];
  
  loadAddress = LoadAddress / 2; loadAddress *= 2;

  for (i = 0; i < noApgs; i++) apgIns[i] = 0;
  }


// Write the data collected to the tester.
// apgIns    -- contains the apg instructions, loaded first
// dnldInstr -- contains a boolean affirming that a dnld uInstruction was present in that 
//              pattern row.
// dproTag   -- contains four nibbles of tag information, i.e. 0xtuvw where t, u, v and w
//              are four bits each.
//              If a dnld instruction appeared in the row, the tag information is stored in
//              _apgins4 for every fourth pin such that:
//
//                  w is sent to _apgins4:apgdx when (pin % 16) ==  0
//                  v is sent to _apgins4:apgdx when (pin % 16) ==  4
//                  u is sent to _apgins4:apgdx when (pin % 16) ==  8
//                  t is sent to _apgins4:apgdx when (pin % 16) == 12

ApgPort::~ApgPort() {
int       i, pin;
unsigned* p = (unsigned*) apgIns;
int       noWords = maxEntries / 2;
unsigned  addr;
int       endPin = pinInfo->endPin();
boolean   dnld0, dnld1;
unsigned  shift;
unsigned  tag0, tag1;
unsigned  nibble0, nibble1;
unsigned  w;

  for (i = noApgs; i < maxEntries; i++) apgIns[i] = 0;

  SWAP_2_SHORTS_ARRAY(p,noWords);

  for (i = 0, addr = loadAddress; i < noWords; i++, addr += 2) 
                   {tr_write_int(CPMPTR_APG, ~0, addr, 0); tr_write_int(APGINS, ~0, p[i], 0);}

  for (i = noTags; i < maxEntries; i++) dnldInstr[i] = 0;
  
  for (i = 0; i < maxEntries; i += 2) {

    dnld0 = dnldInstr[i]; dnld1 = dnldInstr[i+1];

    if (!dnld0 && !dnld1) continue;

    tag0 = dnldInstr[i]   ? dproTag[i]   : 0; 
    tag1 = dnldInstr[i+1] ? dproTag[i+1] : 0;

    for (pin = 0; pin < endPin; pin += 4) {

      if (!pinInfo->isAvailable(pin)) continue;

      shift = pin % 16; nibble0 = (tag0 >> shift) & 0xf; nibble1 = (tag1 >> shift) & 0xf;
      
      tr_write_int(CPMPTR_APG, ~0, loadAddress + i, 0);

      w = tr_read_int(TPA_0, APGINS, 0, 0);

      if (dnld0) w = (w & ~0xf0000) | (nibble0 << 16);
      if (dnld1) w = (w & ~0x0000f) |  nibble1;

      tr_write_int(_APGINS4, ~pin, w, 0);
      }
    }

  delete [] apgIns; delete [] dnldInstr; delete [] dproTag;
  }



// Prepare a buffer for sending Byte patterns to the TPA
// The buffer must satisfy the following constraints:
//    1.  The buffer must start on a integer address (address be a multiple of 4).
//    2.  The pattern for each pin must be contained in a multiple of four bytes even if 
//        the number of patterns is not a multiple of 4 bytes.
//    3.  The first pattern for each pin must start in the index given by the Addr modulo 4
//    4.  The patterns (bytes) before the first pattern in the buffer and the patterns after
//        the last pattern in the buffer for a pin are ignored.

PatternPort::PatternPort(int noLinesInGrp, DiagPinInfo& PinInfo, int Addr,
                         ev_PT_patt_types Mem_Type, boolean DualVectorMode, int VD6Sel, boolean ChMode, int bdtype) : pinInfo(PinInfo) {
int     baseAddr;
int     endAddr = 0;

  mem_type = Mem_Type; fillFirst = Addr % 4; fillLast  = (Addr + noLinesInGrp) % 4;

  addr = Addr; baseAddr = addr / 4;     endAddr = (addr + noLinesInGrp + 3) / 4; eightChMode = ChMode;

  noBytesPerPin = (endAddr - baseAddr) * 4; noVectorsPerPin = eightChMode ? noBytesPerPin : noLinesInGrp;

  bufSize = noBytesPerPin * Entries(pinInfo, bdtype); i = fillFirst; j = i;

  buf = (Byte*) new int32[bufSize / 4];           if (!buf) bufSize = 0;

  dualVectorMode = DualVectorMode;
  bd = bdtype;
  vd6Sel = ( (VD6Sel << 23) | 0x2000000);

}

// Write the Byte (8 bit) pattern data to the TPA
// There are several constaints on this process.
//    1.  The buffer must start on a 32 bit boundary.
//    2.  The buffer must contain a multiple of 4 bytes
//    3.  A integral number of pins must be sent to the TPA in a single message.
//    4.  The maximum number of bytes in a message is limited by the message queue (and is
//        not well defined, but approximated by the computation for MaxOutputBytes, see 
//        above).
//    5.  The number of bytes for each pin must be an even multiple of four and be just 
//        large enough to contain all the bytes for a pin.
//    6.  The first byte must start in the buffer at the byte index given by the address 
//        (offset) of modulo 4.  The bytes that precede the first byte are ignored by 
//        load_flat.
//    7.  The arguments of ev_PT_load_flat for this call are defined to be:
//          ev_PT_load_flat(int32 super, int32 pid, int32 mem_type, int32 offset, 
//                            int32 vec_count, void* vectors, int32 v_size, int32 exec_mode)
//
//          super     -- unknown parameter, but false
//          pid       -- Pin Identifier, EVr_PT_NO_PMID
//          mem_type  -- Specifies which subfunction to perform, in this case flat_vecs
//          offset    -- Offset in designated memory at which load will be performed.  If
//                       the offset is not a multiple of 4, the the first pattern byte in
//                       the buffer must start at the byte index given by offset modulo 4.
//          vec_count -- Number of lines in the pattern or number of vectors per pin or 
//                       number of bytes per pin.
//          vectors   -- Pointer to first long word in buffer and it must be a multiple of 4
//          v_size    -- Number of bytes in buffer and it must be a multiple of 4
//          exec_mode -- 0 when mode is 125 (X1 mode) and 1 when mode is 250 (X2 mode).
//
//    8.  load_flat does not contain information about the pins that are being loaded.  This
//        information is sent to the TPA with another call:
//          ev_PT_pins (int32 super_pat, tr_int_array pins, int32 size, int32 site)
//
//          super_pat -- unknown parameter, but false
//          pins      -- an array of pin identifiers
//          size      -- number of identifiers in the array.  In this case the specific 
//                       number of pins that will be sent in the next load_flat call.
//          site      -- an enum that specifies the sites to consider, in this case all 
//                       sites.
//    9.  load_flat merges the patterns from the buffer at the boundaries with data that is
//        already in memory.

PatternPort::~PatternPort() {
int    noEntries;
int32* pinPgids;   
Byte* p;
Byte* q;
Byte* end;
int   k, n, m, maxBuf;
int   adjust = 0;
EV_Pgid pinGroup;

 noEntries   = Entries(pinInfo, bd);
 pinPgids    = PinPgid(pinInfo, bd);
 pinGroup    = getValidPins(pinInfo, bd);
 
   XS_VerifyPinGroup(pinGroup);
   write_int(SETUP, pinGroup, vd6Sel);  // need to setup for the CT PATGEN ?
   if (noBytesPerPin) {

    k = (MaxOutputBytes - 9) / noBytesPerPin;       if (k > noEntries) k = noEntries;

    maxBuf = k * noBytesPerPin - fillFirst; end = buf + bufSize;

    for (p = buf + fillFirst, i = 0; p < end && i < noEntries; p += n, i += k) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;

      n = end - p;     if (n > maxBuf) n = maxBuf;
      
      ev_PT_pins(FALSE, &pinPgids[i], (n + fillFirst) / noBytesPerPin, ev_AllSites);

      q = p - (i ? adjust : fillFirst); 
      
      m = (n + fillFirst + fillLast + 3) & Int32AdrMask; if (m > bufSize) m = bufSize;

      ev_PT_load_flat(FALSE, EVr_PT_NO_PMID, mem_type, addr, noVectorsPerPin, q, m, 
		      dualVectorMode ? EVP_ExecuteDVM : EVP_ExecuteNormal, eightChMode);
      adjust = (p + n - buf) % 4;
      }
    }

  delete [] buf;
  }


MsdPatternPort::MsdPatternPort(int noLinesInGrp, DiagPinInfo& PinInfo, int Addr,
                               ev_PT_patt_types Mem_Type, boolean DualVectorMode, boolean EnableHold, int VD6Sel, boolean ChMode, int bdtype) : pinInfo(PinInfo) {
int     baseAddr;
int     endAddr = 0;

  mem_type = Mem_Type; fillFirst = Addr % 4; fillLast  = (Addr + noLinesInGrp) % 4;

  addr = Addr; baseAddr = addr / 4;     endAddr = (addr + noLinesInGrp + 3) / 4; eightChMode = ChMode;

  noBytesPerPin = (endAddr - baseAddr) * 4; noVectorsPerPin = eightChMode ? noBytesPerPin : noLinesInGrp;

  bufSize = noBytesPerPin * Entries(pinInfo, bdtype); i = fillFirst; j = i;

  buf = (Byte*) new int32[bufSize / 4];           if (!buf) bufSize = 0;

  dualVectorMode = DualVectorMode;
  enableHold = EnableHold;
  bd = bdtype;
  vd6Sel = ( (VD6Sel << 23) | 0x2000000);
}

MsdPatternPort::~MsdPatternPort() {
int    noEntries;
int32* pinPgids;   
Byte* p;
Byte* q;
Byte* end;
int   k, n, m, maxBuf;
int   adjust = 0;
EV_Pgid pinGroup;

 noEntries   = Entries(pinInfo, bd);
 pinPgids    = PinPgid(pinInfo, bd);
 pinGroup    = getValidPins(pinInfo, bd);
   
  XS_VerifyPinGroup(pinGroup);
  write_int(SETUP, pinGroup, vd6Sel);  // need to setup for the CT PATGEN ?
 
  if (noBytesPerPin) {

    k = (MaxOutputBytes - 9) / noBytesPerPin;       if (k > noEntries) k = noEntries;

    maxBuf = k * noBytesPerPin - fillFirst; end = buf + bufSize;

    for (p = buf + fillFirst, i = 0; p < end && i < noEntries; p += n, i += k) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;

      n = end - p;     if (n > maxBuf) n = maxBuf;

      ev_PT_pins(FALSE, &pinPgids[i], (n + fillFirst) / noBytesPerPin, ev_AllSites);

      q = p - (i ? adjust : fillFirst); 
      
      m = (n + fillFirst + fillLast + 3) & Int32AdrMask; if (m > bufSize) m = bufSize;

      ev_PT_load_flat(FALSE, EVr_PT_NO_PMID, mem_type, addr, noVectorsPerPin, q, m, 
		      dualVectorMode ? EVP_ExecuteDVM : EVP_ExecuteNormal, eightChMode);
      adjust = (p + n - buf) % 4;
      }
    }

  delete [] buf;
  }

DspSendPort::DspSendPort(int noLinesInGrp, DiagPinInfo& PinInfo, int Addr,
                         ev_PT_patt_types Mem_Type, boolean DualVectorMode, boolean Slam, int Ratio, int VD6Sel,  boolean ChMode, int bdtype) : pinInfo(PinInfo) {
int     baseAddr;
int     endAddr = 0;

  mem_type = Mem_Type; fillFirst = Addr % 4; fillLast  = (Addr + noLinesInGrp + 4) % 4;

  addr = Addr; baseAddr = addr / 4;     endAddr = ((addr + noLinesInGrp + 3) + 4) / 4; eightChMode = ChMode;

  noBytesPerPin = (endAddr - baseAddr) * 4; noVectorsPerPin = eightChMode ? noBytesPerPin : (noLinesInGrp + 4);

  bufSize = noBytesPerPin * Entries(pinInfo, bdtype); i = fillFirst + 4; j = i;

  buf = (Byte*) new int32[bufSize / 4];           if (!buf) bufSize = 0;
 
  dualVectorMode = DualVectorMode;
  slambit = Slam;
  ratio = Ratio;
  bd = bdtype;
  vd6Sel = ( (VD6Sel << 23) | 0x2000000);

}
void DspSendPort::RatioLoad(int startadd) {

    int ra = 0;
    if(startadd == addr) 
        for (ra = 4; ra > 0; ra--)
           buf[j - ra] = (Byte) ((ratio >> 8*(ra-4))&0xff);
}

DspSendPort::~DspSendPort() {
int   noEntries = Entries(pinInfo, bd);
Byte* p;
Byte* q;
Byte* end;
int   k, n, m, maxBuf;
int   adjust = 0;

  if (noBytesPerPin) {

    k = (MaxOutputBytes - 9) / noBytesPerPin;       if (k > noEntries) k = noEntries;

    maxBuf = k * noBytesPerPin - fillFirst; end = buf + bufSize;

    for (p = buf + fillFirst, i = 0; p < end && i < noEntries; p += n, i += k) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;

      n = end - p;     if (n > maxBuf) n = maxBuf;

      ev_PT_pins(FALSE, &pinInfo.pinPgids[i], (n + fillFirst) / noBytesPerPin, ev_AllSites);

      q = p - (i ? adjust : fillFirst); 
      
      m = (n + fillFirst + fillLast + 3) & Int32AdrMask; if (m > bufSize) m = bufSize;

      ev_PT_load_flat(FALSE, EVr_PT_NO_PMID, mem_type, addr, noVectorsPerPin, q, m, 
		      dualVectorMode ? EVP_ExecuteDVM : EVP_ExecuteNormal, FALSE);
      adjust = (p + n - buf) % 4;
      }
    }

  delete [] buf;
  }

// Prepare a buffer for sending Byte patterns to the TPA
// The buffer must satisfy the following constraints:
//    1.  The buffer start on any integer address.
//    2.  The pattern for each board must be contained 16 bits data (unsigned16) 
//        the number of patterns is not a multiple of 4 bytes.
//    3.  The patterns (bytes) before the first pattern in the buffer and the patterns after
//        the last pattern in the buffer for a pin are ignored.

RegSendPort::RegSendPort(int noLinesInGrp, DiagPinInfo& PinInfo, int Addr,
                         ev_PT_patt_types Mem_Type, int size, boolean parallel, boolean serial1, boolean serial2, boolean orient, boolean chMode, boolean RegCapIns, int bdtype ) : pinInfo(PinInfo) {
int     baseAddr;
int     endAddr=0;
int     numPins, n;
  mem_type = Mem_Type; fillFirst = Addr; fillLast  = (Addr + noLinesInGrp);

  addr = Addr; baseAddr = addr;     endAddr = (addr + noLinesInGrp);

  noShortPerPin = (endAddr - baseAddr); noVectorsPerPin = noLinesInGrp; bd = bdtype;

  for (n = 0, numPins = 0; n < Entries(pinInfo, bd); n++)
     if ((pinAvailable(pinInfo, n, bd)%PINS_PER_PE) == 0) numPins++;

  bufSize = (noShortPerPin + fillFirst) * numPins; i = fillFirst; j = i;

  buf = new unsigned32[bufSize];           if (!buf) bufSize = 0;

  msbOrient = orient ? 0x20 : 0x30;  wordsize = size; eightChMode = chMode; useRegCapIns = RegCapIns;

  regModeSel = parallel ? 0xFFFFFFFF : (serial1 ? 0x55555555 : (serial2 ? 0xAAAAAAAA : 0x0));
  
  regModeCntrl = msbOrient | (eightChMode ? 0xc000 : 0x8000) | ( serial2 ? 0x3c0 : ( serial1 ? 0x300 : 0x200));
 }

// Write the Byte (8 bit) pattern data to the TPA
// There are several constaints on this process.
//    1.  The buffer must start on a 32 bit boundary.
//    2.  The buffer must contain a multiple of 16 bytes
//    3.  A integral number of pins must be sent to the TPA in a single message.
//    4.  The maximum number of bytes in a message is limited by the message queue (and is
//        not well defined, but approximated by the computation for MaxOutputBytes, see 
//        above).
//    5.  The number of bytes for each pin must be an even multiple of two and be just 
//        large enough to contain all the bytes for a pin.
//    6.  The first byte must start in the buffer at the byte index given by the address 
//        (offset) of modulo 2.  The bytes that precede the first byte are ignored by 
//        load_flat.
//    7.  The arguments of ev_PT_load_flat for this call are defined to be:
//          ev_PT_load_flat(int32 super, int32 pid, int32 mem_type, int32 offset, 
//                            int32 vec_count, void* vectors, int32 v_size, int32 exec_mode)
//
//          super     -- unknown parameter, but false
//          pid       -- Pin Identifier, EVr_PT_NO_PMID
//          mem_type  -- Specifies which subfunction to perform, in this case flat_vecs
//          offset    -- Offset in designated memory at which load will be performed.  If
//                       the offset is not a multiple of 4, the the first pattern byte in
//                       the buffer must start at the byte index given by offset modulo 4.
//          vec_count -- Number of lines in the pattern or number of vectors per pin or 
//                       number of bytes per pin.
//          vectors   -- Pointer to first long word in buffer and it must be a multiple of 2
//          v_size    -- Number of bytes in buffer and it must be a multiple of 4
//          exec_mode -- 0 when mode is 125 (X1 mode) and 1 when mode is 250 (X2 mode).
//
//    8.  load_flat does not contain information about the pins that are being loaded.  This
//        information is sent to the TPA with another call:
//          ev_PT_pins (int32 super_pat, tr_int_array pins, int32 size, int32 site)
//
//          super_pat -- unknown parameter, but false
//          pins      -- an array of pin identifiers
//          size      -- number of identifiers in the array.  In this case the specific 
//                       number of pins that will be sent in the next load_flat call.
//          site      -- an enum that specifies the sites to consider, in this case all 
//                       sites.
//    9.  load_flat merges the patterns from the buffer at the boundaries with data that is
//        already in memory.

RegSendPort::~RegSendPort() {
int   noEntries = Entries(pinInfo, bd);
unsigned32* p;
unsigned32* q;
unsigned32* end;
unsigned16 word;
int   k, n, m, ptr, maxBuf;
int   adjust = 0;
 if (noShortPerPin) {
     if(0){

     k = (MaxOutputBytes - 9) / noShortPerPin;       if (k > (noEntries/PINS_PER_PE)) k = noEntries/PINS_PER_PE;
     
     maxBuf = k * noShortPerPin - fillFirst; end = buf + bufSize;

     for (p = buf + fillFirst, i = 0; p < end && i < noEntries; p += n, i += k) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;

      n = end - p;     if (n > maxBuf) n = maxBuf;

      ev_PT_pins(FALSE, &pinInfo.pinPgids[i], 1, ev_AllSites);              //load one pin worth of data at the time

      q = p - (i ? adjust : fillFirst); 
      
      m = (n + fillFirst + fillLast + 3) & Int32AdrMask; if (m > bufSize) m = bufSize;

      ev_PT_load_flat(FALSE, EVr_PT_NO_PMID, mem_type, addr, noVectorsPerPin, q, m, 
		      EVP_ExecuteNormal, FALSE);
      adjust = (p + n - buf) % 4;
      }
    }

// Hack for now until finding the way to load per board.  A new pingroup of installed board need to be founded.
   p             = buf;
   int Pin       = 0;
   int shift     = eightChMode ? 16 : 0;
   int lowmask   = eightChMode ? 0xffff0000 : 0xffff;
   int uppermask = 0xffff;
   unsigned16 Bitmask = 0xffff;
   int noBdL, noBdH;

   for( i = 0, q = p, noBdL = 0, noBdH = 0; i < noEntries; i++)
    {   
       Pin =   pinAvailable(pinInfo, i, bd);
       if ( (Pin%PINS_PER_PE) == 0)
       {
          if ( Pin < 512)
          {
             if (!useRegCapIns)
             {
                tr_write_int(REGNEXTADD, ~Pin, addr, 0);
                tr_write_int(REGNEXTVEC, ~Pin, noVectorsPerPin - 1, 0);
             }
             tr_write_int(REGDATSIZ, ~Pin, wordsize - 1, 0);
             tr_write_int(REGTRGCNL, ~Pin, 0x000B, 0); // Trigger and start the serial register send data and wait for "next" micro-code.
             tr_write_int(REGSERSEL, ~Pin, regModeSel, 0);
             tr_write_int(REGCNL, ~Pin, regModeCntrl, 0);
             noBdL++;
             for (ptr = addr; ptr < (noVectorsPerPin + addr); ptr++ ) {
                if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                word = ((q[ptr + (noVectorsPerPin*(noBdL - 1))] & lowmask) >> shift) & Bitmask;
                tr_write_int(REGADDR, ~Pin, ptr, 0);
                tr_write_int(REGDATA, ~Pin, word, 0);
                
             }
          }
          if ( Pin >= 512)
          {
             if (!useRegCapIns)
             {
                tr_write_int(REGNEXTADD, ~Pin, addr, 0);
                tr_write_int(REGNEXTVEC, ~Pin, noVectorsPerPin - 1, 0);
             }
             tr_write_int(REGDATSIZ, ~Pin, wordsize - 1, 0);
             tr_write_int(REGTRGCNL, ~Pin, 0x000B, 0);//Trigger and start the serial register send data and wait for "next" micro-code.
             tr_write_int(REGSERSEL, ~Pin, regModeSel, 0);
             tr_write_int(REGCNL, ~Pin, regModeCntrl, 0);
             noBdH++;
             for (ptr = addr; ptr < (noVectorsPerPin + addr); ptr++ ) {
                if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                word = (q[ptr + (noVectorsPerPin*(noBdH - 1))] & uppermask) & Bitmask;
                tr_write_int(REGADDR, ~Pin, ptr, 0);
                tr_write_int(REGDATA, ~Pin, word, 0);
                
             }
          }
          
       }
    }
 }
  delete [] buf;
}


LtsaPort::LtsaPort(int noLinesInGrp, int Addr, 
                                        ev_PT_patt_types Mem_Type, boolean DualVectorMode, boolean ChMode) {
int     baseAddr;
int     endAddr;

  noVectorsPerPin = noLinesInGrp; mem_type = Mem_Type; eightChMode = ChMode;

  fillFirst = Addr % 4; fillLast  = (Addr + noLinesInGrp) % 4;

  addr = Addr; baseAddr = addr / 4; endAddr = (addr + noLinesInGrp + 3) / 4;

  bufSize = (endAddr - baseAddr) * 4;       n = fillFirst;

  buf = (Byte*) new unsigned32[bufSize/4];

  if (buf) memset(buf, 0, sizeof(unsigned32) * (bufSize/4));           // Strictly for purify
  else     bufSize = 0;

  dualVectorMode = DualVectorMode;
  }


LtsaPort::~LtsaPort() {
int   m;

  if (n && tr_sp->reset_flag == EVs_RUN_MODE) {

    m = (n + fillFirst + fillLast + 3) & Int32AdrMask;        if (m > bufSize) m = bufSize;

    ev_PT_load_flat(FALSE, EVr_PT_NO_PMID, mem_type, addr, noVectorsPerPin, buf, m,
		    dualVectorMode ? EVP_ExecuteDVM : EVP_ExecuteNormal, FALSE);
    }

  delete [] buf;
  }



// Initialize port buffer such that the load address is on a modulo 4 boundary.
// This is done easiest when the buffer holds entites on a modulo 4 boundary.  Fill in the 
// beginning and end of the buffer with zeros (if required)

DproPort::DproPort(bool Cpm, int MaxEntries, int LoadAddress) {

   cpm = Cpm; noEntries = LoadAddress % 4; 
  
  maxEntries = (MaxEntries + noEntries + 3) / 4; maxEntries *= 4;
  
  buf = (Byte*) new int32[maxEntries]; 
  
  addrReg = cpm ? CPMPTR : DPASTR; dataReg = cpm ? CTCCON : DPREC; 
  
  loadAddress = LoadAddress / 4; loadAddress *= 4;
  
  for (int i = 0; i < noEntries; i++) buf[i] = 0;
  }



// Write buffer to ctccon or dprec (cpm or dpm).

DproPort::~DproPort() {
int       i;
unsigned* p = (unsigned*) buf;
unsigned  word;
int       noWords = maxEntries / 4;

  for (i = noEntries; i < maxEntries; i++) buf[i] = 0;

  SWAP_4_BYTES_ARRAY(p,noWords);
  
  allPinWrite();

  for (i = 0; i < noWords; i++, loadAddress += 4) {
    
    tr_write_int(addrReg, ~0, loadAddress, 0); 
    
    word = p[i];
    
    tr_write_int(dataReg, ~0, word, 0);
    }

  allPinWriteOff(); delete [] buf;
  }


#if 0
     The following demonstrates how vfprintf() could be  used  to
     write an error routine:

     #include <stdio.h>
     #include <stdarg.h>
     . . .
     /*
      *   error should be called like
      *         error(function_name, format, arg1, ...);
      */
     void error(char *function_name, char *format, ...)
     {
             va_list ap;
             va_start(ap, format);
             /* print out name of function causing error */
             (void) fprintf(stderr, "ERR in %s: ", function_name);
             /* print out remainder of message */
             (void) vfprintf(stderr, format, ap);
             va_end(ap);
             (void) abort;
     }
#endif

#if 0
static int junk;

static void delay(int f) {junk = f;}


static void dspWrite(char* name, int v) {printf("w %12s, %11i (0x%08x)\n", name, v,  v);}

static void dspRead(int32 r, char* name) {
int v, e;

  v = tr_read_int(TPA_0, r, ~0, &e); 
  
  printf("r %12s, %11i (0x%08x) Err: %i\n", name, v, v, e); 
  }
#endif
