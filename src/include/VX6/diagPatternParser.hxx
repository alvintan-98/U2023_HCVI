//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: DiagPTParseLib.hxx
// Created: Apr 03, 1997
// Description:
// History:
//    02/05/98  -AL-  Added BasePeriod attribute to DiagTimingParser class
//

#ifndef diagPatternParser_hxx
#define diagPatternParser_hxx

#include "diagParser.hxx"
#include "diagSequence.hxx"
#include "pattern_load.h"
#include "MicroInstParser.hxx"
#include <stdio.h>
#include "support_lib/include/xs/XS_MicroInstObj.h"


enum {DiagPTNumMarkers = 8};


enum DiagParseType  {DiagParsePattern, DiagParseTiming};


// A Label +/- an offset (or dot +/- an offset, ".+3, .-2).  Dot is handled separately with
// the boolean.

struct PatLabel {
NewString* name;
boolean    dot;
int        offset;

  PatLabel() {name = 0; dot = FALSE; offset = 0;}
 ~PatLabel() {delete name;}
  };


//=======================================================================================
// Pattern Row Data class
//=======================================================================================

class DiagPatternRow : public Node {

int        maxPins;                             // Determines maximum no of entries in
                                                // VectorData
int        noEntries;                           // Actual no of entries in VectorData
unsigned32* timeSetAddrs;                        // Array of timeset addresses

public:

PatLabel   label;

int        Sync;
int        Period;
int        dproRcd;                             // Dpro Record vector => Dprec | ctccon
int32      Igins;
int32      Igdat;
int16      apgIns;                              // Four apg instructions, 4 bits per inst.

int32      Dpacm;                               // Dpacm contains three instructions, two
PatLabel   dpacmLabel;                          // of which may reference labels (sdp, lda,
                                                // lla).  An offset may be applied to dot
                                                // (i.e. .+2) or a label.

int32      DpacmAddr;

unsigned   dnldInstr;                           // Dnld Instruction bit (type 2 instr)
unsigned   apgppInstr;                          // APGPP Instruction bit (type 2 instr)
unsigned   dproTag;                             // Tags to be distributed to every fourth
                                                // pin.

unsigned   ctccon;                              // instruction for RegSend, RegCapture
boolean    laddr;                               // Laddr instruction used.
boolean    lcntr;                               // Lcntr instruction used.
char*      laddr_pat;                           // name of RegSendData pattern to load
boolean    caddr;                               // caddr instruction used.
boolean    ccntr;                               // ccntr instruction used.

int32      Swc;
boolean    tsInstr;  // true -> data in Igins, Igdat, Swc is already XS bits.

  //-----------------------------------------------------
  // Constructor, num_pins specifies the maximum number of
  // pins that can be in this vector. If you try and set or
  // get a pin larger the num_pins, the program will assert.
  //-------------------------------------------------------

  DiagPatternRow(int num_pins);

 ~DiagPatternRow();

  //-------------------------------------------------------
  // Set, Get the vector data for the specified pin
  //-------------------------------------------------------

  // sets data in timeSetAddrs at 0, 1, ... returns no of entries in table, i.e. no pins.

  int SetPinData(PatternDesc::Type type, int timeSetAddr);

  int  noTimeSetAddrEntries() {return noEntries;}

  unsigned32 GetTimeSetAddr(int pin) const;      // returns 0xff if pin >= noTimeSetAddrEntries()

  unsigned32 GetRegSendData(int pin) const;

  //-------------------------------------------------------
  // Returns Igins register value
  //-------------------------------------------------------

  unsigned32 GetIginsReg () {
//      printf("Igins = %d, genericToVx6InstType1 = 0x%X\n", Igins, XS_MicroInstObj::genericToVx6InstType1(Igins));
//      printf("            genericToVx6InstType2 = 0x%X\n",  XS_MicroInstObj::genericToVx6InstType2(Igins));
//     printf("Igins = %d, VX6GetType1Inst = 0x%X\n", Igins, XS_MicroInstObj::EVm_VX6GetType1Inst(XS_MicroInstObj::genericToVx6InstType1(Igins)));
//      printf("            VX6GetType2Inst = 0x%X\n", XS_MicroInstObj::EVm_VX6GetType2Inst(XS_MicroInstObj::genericToVx6InstType2(Igins)));
return ( XS_MicroInstObj::EVm_VX6GetType1Inst(XS_MicroInstObj::genericToVx6InstType1(Igins)) |
				      XS_MicroInstObj::EVm_VX6GetType2Inst(XS_MicroInstObj::genericToVx6InstType2(Igins)));}

  //-------------------------------------------------------
  // Returns Igdat register value
  //-------------------------------------------------------
    unsigned32 GetIgdatReg() {
	unsigned32 retVal = XS_MicroInstObj::VX6GetType1Data(XS_MicroInstObj::genericToVx6InstType1(Igins));
	unsigned32 type2 = XS_MicroInstObj::genericToVx6InstType2(Igins);

	switch (type2) {
	case EVi_VX6_FAIL_ENABLED:
	    retVal |= 0x200;
	    break;
	case EVi_VX6_FAIL_DISABLED:
	    retVal |= 0x300;
	    break;
	case EVi_VX6_TEST_COUNT_ENABLE:
	    retVal |= 0x20;
	    break;
	case EVi_VX6_TEST_COUNT_DISABLE:
	    retVal |= 0x30;
	    break;
	}

	retVal |= Igdat;

	return retVal;
}

  //-------------------------------------------------------
  // Returns Dpacm register value
  //-------------------------------------------------------
  unsigned32 GetDpacmReg() { return XS_MicroInstObj::EVm_VX6GetType3Data(Dpacm); }

  //-------------------------------------------------------
  // Returns Ctccon register value
  //-------------------------------------------------------
  unsigned32 GetCtcconReg() { return ctccon; }

  Node* clone() {return 0;}
  };



// MicroInstruction Base class -- deals with all aspects of MicroInstructions in a pattern
// The derived classes provide the specialize functionality for Cpm, Dpm and Dual Vector
// Mode.  The parser decides which derived class to invoke for each pattern group.

class MicroInstruction {

MicroInstParser*   parser;

protected:

int               noRows;
int               n;
int32*            instr;
int16*            instrData;
int32*            dpacmData;
int16*            swcData;
unsigned8*        scopeSync;
int32*            ctcconData;

public:

  MicroInstruction(MicroInstParser* Parser);
  virtual ~MicroInstruction();

          boolean parse(NewString& microCode, DiagPatternRow& row);
          boolean parseDiagOnlyInstrs(NewString& microCode, DiagPatternRow& row);

          void    setPass2(int NoRows);

  virtual void    set(int32 addr, DiagPatternRow* row);

  virtual void    send(int loadAddr) = 0;

protected:

  boolean isOverflow();

  void    setCpmInst(DiagPatternRow* row, int i);

  void    setSync(DiagPatternRow* row) {scopeSync[n] = row->Sync;}
  };


// Cpm Micro Instructions

class CpmMicroInstruction : public MicroInstruction {

MicroInstParser parser;


public:

  CpmMicroInstruction() :
    MicroInstruction(&parser),
    parser(0 /*id*/, FALSE, EV_PatternType(UTL_LOGIC_PAT, EVP_DigitalId(0), EVP_ExecuteNormal/*data ratio 1*/), FALSE) {}

  virtual void set(int32 addr, DiagPatternRow* row) {MicroInstruction::set(addr, row);}
  void DiagnosticLoad(
          int32* Igins, int16* Igdat,  int32* Dpacm, int16* Swc,  unsigned8* scopeSync, 
          int noVecs,   int    Pid,    int Offset,   EVP_ExecutionMode exec_mode);

  // Send arrays of data to tpa server (and on to the hardware).

  virtual void send(int loadAddr) {
    DiagnosticLoad(instr, instrData, dpacmData, swcData, scopeSync, noRows,
                                               EVr_PT_NO_PMID, loadAddr, EVP_ExecuteNormal);
    }
  };


// Cpm Dual Vector Mode Micro Instructions

class CpmDvmMicroInstruction : public MicroInstruction {

MicroInstParser parser;

public:

  CpmDvmMicroInstruction() :
      MicroInstruction(&parser),
      parser(0 /*id*/, FALSE, EV_PatternType(UTL_LOGIC_PAT, EVP_DigitalId(0), EVP_ExecuteNormal/*data ratio 1*/), FALSE) {}

  CpmMicroInstruction cpmMI;

  virtual void set(int32 addr, DiagPatternRow* row);

  // Send arrays of data to tpa server (and on to the hardware).  Note Dual Vector Mode.

  virtual void send(int loadAddr) {
     noRows /=2;  // In DVM only the micro instruction from even vector is counted.
                  // Number of vector is considered haft of number of row.
     // TODO:  Need to replace this with a call to a local DiagnosticLoad
     // member function.  The Unison parser class no longer has a
     // DiagnosticLoad function.
     cpmMI.DiagnosticLoad(instr, instrData, dpacmData, swcData, scopeSync, noRows,
                                                  EVr_PT_NO_PMID, loadAddr, EVP_ExecuteDVM);
    }

  };


// Dpm Micro Instructions

class DpmMicroInstruction : public MicroInstruction {

MicroInstParser parser;

public:

  DpmMicroInstruction() : MicroInstruction(&parser), parser(0 /*id*/, FALSE, EV_PatternType(UTL_LOGIC_PAT, EVP_DigitalId(0), EVP_ExecuteNormal/*data ratio 1*/), FALSE) {}

  virtual void set(int32 addr, DiagPatternRow* row);

  // Send arrays of data to tpa server (and on to the hardware).
  void DiagnosticLoad(int32* Dpaim, int16* RptCount, 
    unsigned8* scopeSync, int NumVecs, int Pid, int Offset);
  void diagLoadOneBlock(int32* Dpaim, int16* RptCount, 
   unsigned8* scopeSync, int NumVecs, int Pid, int Offset);

  virtual void send(int loadAddr)
     {DiagnosticLoad(instr, instrData, scopeSync, noRows, EVr_PT_NO_PMID, loadAddr);}
  };


// This object contains a linked list of pattern groups.

class DiagPatternParser;                        // Declare name


// Describes one pattern group, including all pattern rows in the group.

struct DiagPattern : public Node {
DiagPatternParser& parser;
NewString*         name;
PatternDesc::Type  type;
int                loadAddr;
int                dupPins;
int                dspSendRatio;
int                sendWordSize;
int                VD6Sel;
boolean            eightChMode;
boolean            RegCapIns;
struct {
unsigned int cpm_dvm : 1;
unsigned int dpm_dvm : 1;
unsigned int dsp_send_dvm : 1;
unsigned int reg_send_dvm : 1;
unsigned int slam_bit : 1;
unsigned int enable_hold : 1;
unsigned int msb_orientation : 1;
unsigned int send_mode_parallel :1;
unsigned int send_mode_serial1 :1;
unsigned int send_mode_serial2 :1;
} flags;                                     // pattern executes in dual vector mode when
                                                // true.
EVP_ExecutionMode  exec_mode;                   // Parameter needed to implement dual vector
                                                // mode.
MicroInstruction*  microInstruction;            // Processes all Micro Instructions

int                noRows;                      // Number of rows in rowList
List               rowList;

int                stopCount;                   // This value is computed from the row
                                                // count and the repeat instructions and
                                                // not include the last row.

  DiagPattern(DiagPatternParser& Parser);
//    dualVectorMode.cpm = dualVectorMode.dpm = FALSE; exec_mode = EVP_ExecuteNormal;
 ~DiagPattern() {delete name; delete microInstruction;}

  int getCpmStopCount();
  int getDpmStopCount();

  int getDpmDVMStopCount();

  Node* clone() {return 0;}

  unsigned countCycles(   unsigned nextaddr,  unsigned stopAddr, unsigned& nextAddr);
  unsigned countSvmCycles(unsigned startAddr, unsigned stopAddr, unsigned& nextAddr);
  unsigned countDpmosCycles(unsigned startAddr, unsigned stopAddr, unsigned& nextAddr);
  unsigned countDvmCycles(unsigned startAddr, unsigned stopAddr, unsigned& nextAddr);
  };



class PatRowListIterator : public ListIterator {
public:

  PatRowListIterator(List& l) : ListIterator(l) {}

  DiagPatternRow* startLoop()     {return (DiagPatternRow*) ListIterator::startLoop();}

  DiagPatternRow* nextNode()      {return (DiagPatternRow*) ListIterator::nextNode();}

  DiagPatternRow* removeCurNode() {return (DiagPatternRow*) ListIterator::removeCurNode();}
  };



//=======================================================================================
// Pattern Parse Data. This object provides access to the pattern data
// Obtained from parsing the file or string.
//=======================================================================================

class DiagPatternParser {

static DiagPatternParser*  singleton;

int                        dpmDualVectorMode;

  // Private constructor to require singleton status

  DiagPatternParser(List& SeqList);

  DiagPatternParser();

public:

boolean         seqAllocated;

List*           seqList;                    // List of Sequence Tables

List            patList;                    // List of Pattern Groups

List*           hsioSeqList;                    // List of HSIO Sequence Tables
List            hsioPatList;                    // List of Pattern Groups

List 						hsioLanes;

int             maxPins;                    // Maximum number of pins that can be stored in
                                            // a row.
int             NextDpmAddress;
int             NextCpmAddress;
int             NextRegSendAddress;
int             address;                    // Current address (cpm or dpm) used while
                                            // parsing a pattern

  static DiagPatternParser* create(List& SeqList)
         {if (!singleton) singleton = new DiagPatternParser(SeqList);     return singleton;}

  static DiagPatternParser* create() {
    if (!singleton) {

      printf("************ Pattern Parser not already created **********\n"
             "************ See class DiagLoaders in diagLoaders.hxx ****\n\n"
             );

      singleton = new DiagPatternParser;
      }

    return singleton;
    }


  // Delete singleton.

  static void kill() {if (singleton) {delete singleton; singleton = 0;}}

  //-------------------------------------------------------
  // Destructor
  //-------------------------------------------------------

  virtual ~DiagPatternParser() {if (seqAllocated) delete seqList;  delete hsioSeqList;}


  // Parse pattern file and update forward references and returns the number of errors.

  boolean ParseFile(char* file_name);

private:

  // Resolve Sequence Table forward references

  boolean resolveSequenceTableReferences();


  // Resolve Cpm/CpmK next Dpm/KAP start/stop addresses

  void    resolveCpmNextAddresses();


  // fill in Next Addresses in desc entry from next Dpm/Kap pattern in the list

  void    resolveCpmNextAddr(PatternDesc* desc, PatDescListIterator descIter);

  //-------------------------------------------------------
  // Resolves the values for the pattern labels used in micro
  // instructions contained in this pattern.
  //-------------------------------------------------------

  boolean ResolvePatternLabels();

  // Compute Dpm/Kal Sequence Count when count not provided in pattern files.

  boolean resolveDpmSeqCount();

  unsigned countDpmPattern(unsigned& nextAddr, PatternDesc* desc);
  };


class SequenceListIterator : public ListIterator {
public:

  SequenceListIterator(List& l) : ListIterator(l) {}

  Sequence* startLoop()     {return (Sequence*) ListIterator::startLoop();}

  Sequence* nextNode()      {return (Sequence*) ListIterator::nextNode();}

  Sequence* removeCurNode() {return (Sequence*) ListIterator::removeCurNode();}
  };



class PatternListIterator : public ListIterator {
public:

  PatternListIterator(List& l) : ListIterator(l) {}

  DiagPattern* startLoop()     {return (DiagPattern*) ListIterator::startLoop();}

  DiagPattern* nextNode()      {return (DiagPattern*) ListIterator::nextNode();}

  DiagPattern* removeCurNode() {return (DiagPattern*) ListIterator::removeCurNode();}
  };



// Declarations of class names

class DiagPTTimingRowObj;


//=======================================================================================
// Base Class for ParseData Container. This object contains the parsing
// methods, and methods to create and destruct itself. All parse Data
// Containers will be derived from this object.
//=======================================================================================

class BaseDiagPTDataObj {

protected:

DiagParseType            ObjectType;
int                      Size;
int                      Increment;
int                      NumObjects;
int                      NumElements;
int*                     StartIndex;
DiagPTTimingRowObj**     Row;

public:

  //-------------------------------------------------------
  // Constructor
  //-------------------------------------------------------

  BaseDiagPTDataObj(DiagParseType obj_type);

  //-------------------------------------------------------
  // Destructor
  //-------------------------------------------------------
  virtual ~BaseDiagPTDataObj();

  //-------------------------------------------------------
  // Returns the Number of elements that are contained in
  // this object. To cycle through the elements in the object
  // use the iterators instead of getting the number of items and loop through them.
  //-------------------------------------------------------

  int GetNumElements() const { return NumElements; }

  //-------------------------------------------------------
  // Sets the pointer for the current row to the point to
  // obj.
  //-------------------------------------------------------

  void AddRowObject(DiagPTTimingRowObj* obj);

  //-------------------------------------------------------
  // Returns pointer to the DiagPTTimingRowObj for the specified
  // row. To cycle through the elements in the object
  // use the iterators instead of getting the number of items and loop through them.
  //-------------------------------------------------------
  DiagPTTimingRowObj* GetRow(int row_num) const;

  //-------------------------------------------------------
  // Adds a new index to the start index list, this is used to
  // differentiate objects. (all objects are stored in one big
  // array and the StartIndex points to the begining of each
  // object.
  //-------------------------------------------------------

  void AddOneObject();

  //-------------------------------------------------------
  // Returns the Number of Objects that are contained in
  // this object. To cycle through the elements in the object
  // use the iterators instead of getting the number of items and loop through them.
  //-------------------------------------------------------

  int GetNumObjects() {return NumObjects;}

  // Return Current Object Number (value after Add One Object is called (or AddObject))

  int GetCurObject() {return NumObjects - 1;}

  //-------------------------------------------------------
  // Returns the start index of the specified object.
  //-------------------------------------------------------

  int GetObjectIndex(int obj_num);

private:

  //-------------------------------------------------------
  // Check to see of the row array needs to grow, if it does
  // the number of rows is increased by Increment. if not the
  // method will immediately return.
  //-------------------------------------------------------

  void AllocateRow();
  };



//=======================================================================================
// Timing Parse Data. This object provides access to the  Timing data
// Obtained from parsing the file or string.
//=======================================================================================

class DiagPTTimingRowObj;                                   // necessary forward reference


class DiagTimingParser : public BaseDiagPTDataObj {

static DiagTimingParser*  singleton;
double*                   BasePeriod;
double                    CurrentBasePeriod;
int                       MSDMode;
int                       MSDMask;
int                       DnRn;

  //-------------------------------------------------------
  // Constructor
  //-------------------------------------------------------

  DiagTimingParser() :
    BaseDiagPTDataObj(DiagParseTiming), BasePeriod(NULL), CurrentBasePeriod(0), MSDMode(FALSE), MSDMask(-1), DnRn(-1) {}

public:

  static DiagTimingParser* create()
                  {if (!singleton) singleton = new DiagTimingParser;      return singleton;}

  // Delete singleton

  static void kill() {if (singleton) {delete singleton; singleton = 0;}}

  //-------------------------------------------------------
  // Destructor
  //-------------------------------------------------------

  virtual ~DiagTimingParser() {delete [] BasePeriod;}


  // Parse timing file and returns the true if successful

  boolean ParseFile(char* file_name) {return parsePatternFile(file_name);}


  //-------------------------------------------------------
  // Adds a new index to the start index list, this is used to
  // differentiate objects. (all objects are stored in one big
  // array and the StartIndex points to the begining of each
  // object. Also adds an element to the BasePeriod array for the timing object.
  //-------------------------------------------------------
  void AddObject();

  //-------------------------------------------------------
  // Returns value if the Period field was included in
  // the Timing Object for the specified object, otherwise
  // it returns default value 0.0
  //-------------------------------------------------------
  double GetBasePeriod(int obj_num) const;

  //-------------------------------------------------------
  //  Sets the Base Period data member to value. This
  //  is called by DiagParse.yxx if the Period field is
  //  included in the timing object.
  //-------------------------------------------------------
  void SetBasePeriod(double Per) { CurrentBasePeriod = Per; }

  //-------------------------------------------------------
  // Reets the base period for this timing object.
  //-------------------------------------------------------
  void ResetBasePeriod() {CurrentBasePeriod =  0.0; }


  // Iterator logic -- two loops must be used as follows:
  //
  //   for (parser->startLoop(); parser->nextBlock(); ) while (parser->nextStatement()) {
  //
  //     printf("Pin Group: %s\n", parser->GetDest());
  //     ...
  //     }

  //-------------------------------------------------------
  // Set the MSDMode flag to TRUE
  //-------------------------------------------------------
  void SetMSDMode() { MSDMode = TRUE; }

  //-------------------------------------------------------
  // Return the value of the MSDMode flag
  //-------------------------------------------------------
  int GetMSDMode() { return MSDMode; }

  //-------------------------------------------------------
  // Sets the MSDMask Value
  //-------------------------------------------------------
  void SetMSDMask(int mask) { MSDMask = mask; }

  //-------------------------------------------------------
  // Returns the current MSDMask Value
  //-------------------------------------------------------
  int GetMSDMask() { return MSDMask; }

  //-------------------------------------------------------
  // Sets the DnRn Value
  //-------------------------------------------------------
  void SetDnRn(int dnrn) { DnRn = dnrn; }

  //-------------------------------------------------------
  // Returns the current DnRn Value
  //-------------------------------------------------------
  int GetDnRn() { return DnRn; }

private:

int                 obj_index;
int                 stmtIndex;
int                 endStmt;
DiagPTTimingRowObj* CurrentRow;

public:

  void    startLoop() {obj_index = stmtIndex = 0; CurrentRow = 0;}

  boolean nextBlock();                    // Set next timing block, must be followed by
                                          // a nextStatement call before any of the Gets
                                          // below may be called.

  boolean nextStatement();                // Set Current Row with next statement

  //-------------------------------------------------------
  // Returns the Destination data member for the current row
  //-------------------------------------------------------

  char*  GetDest();

  //-------------------------------------------------------
  // Returns the Local Timeset Address for the current row.
  //-------------------------------------------------------

  int    GetLTSA();

  //-------------------------------------------------------
  // Returns the period for the current row.
  //-------------------------------------------------------

  double GetPeriod();

  // Get current sync clock

  double GetSyncClock();

  //-------------------------------------------------------
  // Returns the time for the specified marker for the current row.
  //-------------------------------------------------------

  double GetTime(int marker);

  //-------------------------------------------------------
  // Returns the Event for the specified marker for the current row.
  //-------------------------------------------------------

  int    GetEvent(int marker);

  //-------------------------------------------------------
  // Returns the Mode for this row
  //-------------------------------------------------------

  int    GetLoadMode();
  };


//=======================================================================================
// Timing Row Data class
//=======================================================================================

class DiagPTTimingRowObj {

int       Ltsa;
NewString Dest;
double    Period;
double    SyncClock;
double    Time[ DiagPTNumMarkers];
int       Event[DiagPTNumMarkers];
int       LoadMode; //1=drive, 2=response, 0=old pattern format

public:

  //-------------------------------------------------------
  // Constructor, fills in all the data members for the
  // DiagPTTimingRowObj.
  //-------------------------------------------------------
  DiagPTTimingRowObj(int ts, char* mode, char* dest, double period, double t1, double t2, double t3,
                     double t4, int e1, int e2, int e3, int e4, double sync = 0
                     );
  // DiagPTTimingRowObj(int ts, char* dest, double period, double t1, double t2, double t3,
//                      double t4, int e1, int e2, int e3, int e4, double sync = 0
//                      );

  //-------------------------------------------------------
  // Destructor
  //-------------------------------------------------------
  virtual ~DiagPTTimingRowObj() {}

  //-------------------------------------------------------
  // Safe down casting, cast this object into a DiagPTTimingRowObj.
  //-------------------------------------------------------

  //DiagPTTimingRowObj*  GetTimingPtr()   { return this; };

  //-------------------------------------------------------
  // Returns the Local Time Set Address (LTSA) for this timing row
  //-------------------------------------------------------
  int GetLTSA() const               { return Ltsa; };

  //-------------------------------------------------------
  // Returns the Destination for this timing row
  //-------------------------------------------------------
  char* GetDest()                   { return Dest; }

  //-------------------------------------------------------
  // Returns the Period for this timing row
  //-------------------------------------------------------
  double GetPeriod() const          { return Period; }

  //-------------------------------------------------------
  // Returns the Period for this timing row
  //-------------------------------------------------------
  double GetSyncClock() const       { return SyncClock; }

  //-------------------------------------------------------
  // Returns the Timing for the specified marker
  //-------------------------------------------------------
  double GetTime(int marker) const  { return Time[marker-1]; }

  //-------------------------------------------------------
  // returns the Event for the specified marker
  //-------------------------------------------------------
  int    GetEvent(int marker) const { return Event[marker -1]; }

  //-------------------------------------------------------
  // returns the Mode for this timing row
  //-------------------------------------------------------
  int    GetLoadMode() const { return LoadMode; }
  };


inline char*   DiagTimingParser::GetDest()             {return CurrentRow->GetDest();}
inline int     DiagTimingParser::GetLTSA()             {return CurrentRow->GetLTSA();}
inline double  DiagTimingParser::GetPeriod()           {return CurrentRow->GetPeriod();}
inline double  DiagTimingParser::GetSyncClock()        {return CurrentRow->GetSyncClock();}

inline double  DiagTimingParser::GetTime(int marker)   {return CurrentRow->GetTime(marker);}
inline int     DiagTimingParser::GetEvent(int marker)  {return CurrentRow->GetEvent(marker);}
inline int     DiagTimingParser::GetLoadMode()         {return CurrentRow->GetLoadMode();}


#if 0
void dsptoken(char* token, int lng);
void debug(char* stg);
void startCounter();
void incLine();
#else

#define dsptoken(a, b)
#define debug(a)
#define startCounter()
#define incLine()

#endif

#endif

