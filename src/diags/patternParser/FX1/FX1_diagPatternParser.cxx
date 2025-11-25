//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: DiagPTParseLib.cxx
// Created: Apr 03, 1997
// Description: Contains code for parsing the diagnostic pattern and timing
//              data. The main entry points are ParseFile and ParseString.
//              This file also contains the code for the DiagPattern object
//              and the DiagTiming object.
//


#include "diagDspError.hxx"
#include "yy_ast.h"
#include "yy_err.h"
#include "yy_sym.h"
#include "yy_myref.h"
#include "yy_psrsm.h"
#include "yy_lexsm.h"
#include "GenericMicroInstr.h"

#define EV_VX6_CPM_LCR1 0x180
#define EV_VX6_CPM_LCR2 0x280
#define EV_VX6_CPM_LCR3 0x480
#define EV_VX6_CPM_LCR4 0x880



DiagPatternParser* DiagPatternParser::singleton = 0;
DiagTimingParser*  DiagTimingParser ::singleton = 0;



// Local Functions

static DiagPattern* findPattern(NewString* patternName);
static boolean      resolveLabel(PatLabel& label, int currentAddress, int& address, boolean dpacm = FALSE);
static boolean      resolveLaddrLcntr(char* pattern_name, List& patList, boolean laddr, int&resolved_value);
static int          startAddrDpmDvm(int address);
static int          stopAddrDpmDvm(int address);



// Parse pattern file and update forward references.
// Returns the number of errors.


boolean DiagPatternParser::ParseFile(char* file_name) {
int rslt = parsePatternFile(file_name);

  if (rslt) rslt = resolveSequenceTableReferences();

  if (rslt) {resolveCpmNextAddresses(); rslt = ResolvePatternLabels();}

  if (rslt) rslt = resolveDpmSeqCount();

	if ((rslt) == 0)
		cout << __PRETTY_FUNCTION__ << " - parsing failed." << endl;

  return rslt;
  }



//-------------------------------------------------------
// Sets the pattern type, load address and Maximum number pins
// that this object can contain.
//-------------------------------------------------------

DiagPatternParser::DiagPatternParser(List& SeqList) : seqList(&SeqList)
{ hsioSeqList = new List; maxPins = PINS_PER_TPA; NextCpmAddress = -1; NextDpmAddress = -1; NextRegSendAddress = -1; seqAllocated = FALSE;}

DiagPatternParser::DiagPatternParser() {

    maxPins = PINS_PER_TPA; NextCpmAddress = -1; NextDpmAddress = -1; NextRegSendAddress = -1;

    seqList = new List; seqAllocated = true;
    hsioSeqList = new List;
    }


// A sequence table may reference a pattern group.  If it does, then collect the type, start
// address, and stop count from the pattern group information.  Does not include the last
// row in the stop count.

boolean DiagPatternParser::resolveSequenceTableReferences() {
SequenceListIterator  iter(*seqList);
Sequence*             sequence;
int                   attribute;
PatternDesc*          desc;
DiagPattern*          pttrn;
bool                  dpmDvm;
boolean               rslt = TRUE;

  for (sequence = iter.startLoop(); sequence; sequence = iter.nextNode()) {

    rslt &= sequence->fctTrig.resolve(attribute);
    rslt &= sequence->ifMode.resolve(attribute);
    rslt &= sequence->dpsTrig.resolve(attribute);
    rslt &= sequence->stopMode.resolve(attribute);

    PatDescListIterator descIter(sequence->patternDescs);

    for (desc = descIter.startLoop(); desc; desc = descIter.nextNode()) {

      if (desc->patternName) {

        pttrn = findPattern(desc->patternName);

        if (pttrn) {

          desc->type = pttrn->type; desc->startAddress.address = pttrn->loadAddr;

          if (pttrn->flags.dpm_dvm && desc->startAddress.address & 1) {

            printf("\n\n*********** Start address is an odd vector address for a "
                   "Dpm Pattern in Dual Vector Mode  reference: %s **************\n\n",
                   **desc->patternName
                   );

            desc->startAddress.address++;
            }

          desc->stopCount = pttrn->flags.dpm_dvm ? pttrn->getDpmDVMStopCount() :
                            pttrn->type == PatternDesc::DpmType ||
                            pttrn->type == PatternDesc::DpmMSDType ||
                            pttrn->type == PatternDesc::DpmosType ||
                            pttrn->type == PatternDesc::KapType ?
                            pttrn->getDpmStopCount() : pttrn->getCpmStopCount();

          desc->stopAddress.address = pttrn->loadAddr + pttrn->noRows - 1;

          if (pttrn->flags.dpm_dvm) {

            if (desc->stopAddress.address & 1) desc->stopAddress.address--;

            else printf("\n\n*********** Stop address is an even vector address for a "
                        "Dpm Pattern in Dual Vector Mode  reference: %s **************\n\n",
                        **desc->patternName
                        );
            }

          else if (pttrn->flags.cpm_dvm)
                          {desc->startAddress.address /= 2; desc->stopAddress.address /= 2;}
          }

        else {
          printf("\n\n************** Unable to resolve Sequence Table "
                                   "reference: %s **************\n\n", **desc->patternName);
          rslt = FALSE;
          }
        }

      rslt &= desc->startAddress.resolve(attribute);

      dpmDvm = attribute & DiagDpmDualVectorPattern;

      if (dpmDvm) desc->startAddress.address = startAddrDpmDvm(desc->startAddress.address);

      rslt &= desc->stopAddress.resolve(attribute);

      dpmDvm = attribute & DiagDpmDualVectorPattern;

      if (dpmDvm) desc->stopAddress.address = stopAddrDpmDvm(desc->stopAddress.address);

      rslt &= desc->nextStartAddr.resolve(attribute);
      rslt &= desc->nextStopAddr.resolve(attribute);
      }
    }

  return rslt;
  }


// Find Pattern Group node given its name or return zero.
// Parser stores address of pattern group node in symbol table and marks the node as a
// DiagPatternSym (Diag Pattern Symbol).

static DiagPattern* findPattern(NewString* patternName) {
Symbol sym;

  if (!patternName || !**patternName) return 0;

  if (symTbl->find(*patternName, sym) && (sym.attributes & DiagPatternSym))
      return reinterpret_cast<DiagPattern*>(sym.pattern);
  return 0;
  }



void DiagPatternParser::resolveCpmNextAddresses() {
SequenceListIterator  iter(*seqList);
Sequence*             sequence;
PatternDesc*          desc;
PatternDesc*          nextDesc;

  for (sequence = iter.startLoop(); sequence; sequence = iter.nextNode()) {

    PatDescListIterator descIter(sequence->patternDescs);

    for (desc = descIter.startLoop(); desc; desc = nextDesc) {

      nextDesc = descIter.nextNode();

      if (nextDesc) {
        if (desc->type == PatternDesc::CpmType)
          if (nextDesc->type == PatternDesc::KapType) desc->type = PatternDesc::CpmKType;

        if (desc->type == PatternDesc::ApgType)
          if (nextDesc->type == PatternDesc::KapType) desc->type = PatternDesc::ApgKType;
        }
      }

    for (desc = descIter.startLoop(); desc; desc = descIter.nextNode())
      if (desc->type == PatternDesc::CpmType  ||
          desc->type == PatternDesc::CpmKType ||
          desc->type == PatternDesc::ApgType  ||
          desc->type == PatternDesc::ApgKType
          ) resolveCpmNextAddr(desc, descIter);
    }
  }


void DiagPatternParser::resolveCpmNextAddr(PatternDesc* desc,
                                                             PatDescListIterator descIter) {
PatternDesc*      nextDesc;
int               nextStart = desc->nextStartAddr.address;
int               nextStop  = desc->nextStopAddr.address;
PatternDesc::Type nextType;

  if (nextStart >= 0 && nextStop >= 0) return;

  for (nextDesc = descIter.nextNode(); nextDesc; nextDesc = descIter.nextNode()) {

    nextType = nextDesc->type;

    if (nextType == PatternDesc::DpmType || nextType == PatternDesc::KapType
        || nextType == PatternDesc::DpmosType || nextType == PatternDesc::DpmMSDType) {

      if (nextStart < 0) desc->nextStartAddr.address = nextDesc->startAddress.address;
      if (nextStop  < 0) desc->nextStopAddr.address  = nextDesc->stopAddress.address;
      return;
      }
    }
  }



// Compute Dpm/Kal Sequence Count when count not provided in pattern files.

boolean DiagPatternParser::resolveDpmSeqCount() {
SequenceListIterator  iter(*seqList);
Sequence*             sequence;
PatternDesc*          desc;
unsigned              count(0);
unsigned              nextAddr;

  for (sequence = iter.startLoop(); sequence; sequence = iter.nextNode()) {

    PatDescListIterator descIter(sequence->patternDescs);

    for (desc = descIter.startLoop(); desc; desc = descIter.nextNode()) {

       if ((desc->type == PatternDesc::DpmType || desc->type == PatternDesc::KapType
            || desc->type == PatternDesc::DpmosType || desc->type == PatternDesc::DpmMSDType ) && desc->stopCount <= 0) {

        if (desc->startAddress.address == -1 || desc->stopAddress.address == -1)
	  return FALSE;
        dpmDualVectorMode = -1; nextAddr = desc->startAddress.address;

        count = countDpmPattern(nextAddr, desc);

        if (!count) return FALSE;

        desc->stopCount = count;
        }
      }
    }

  return TRUE;
  }


// Count Dpm Patterns from nextAddr to desc->stopAddress.address, counting through as many
// pattern groups as necessary.

unsigned DiagPatternParser::countDpmPattern(unsigned& nextAddr, PatternDesc* desc) {
unsigned            startAddr = nextAddr;
unsigned            stopAddr  = desc->stopAddress.address;
PatternListIterator iter(patList);
DiagPattern*        pat;
unsigned            count(0);

  for (pat = iter.startLoop(); pat; pat = iter.nextNode()) {

    if ((pat->type == PatternDesc::DpmType || pat->type == PatternDesc::KapType
         || pat->type == PatternDesc::DpmosType || pat->type == PatternDesc::DpmMSDType ) &&
                    pat->loadAddr <= startAddr && startAddr < pat->loadAddr + pat->noRows) {

      if (dpmDualVectorMode < 0) {

        dpmDualVectorMode = pat->flags.dpm_dvm;

        if (dpmDualVectorMode) {

          desc->startAddress.address = startAddrDpmDvm(startAddr);

          desc->stopAddress.address  =  stopAddrDpmDvm(stopAddr);
          }
        }

      else if (pat->flags.dpm_dvm != dpmDualVectorMode)
        printf("Dpm pattern %s is not set to the same Vector Mode as previous patterns\n",
                                                              pat->name ? **pat->name : "");
      if (pat->type == PatternDesc::DpmosType)
         count = pat->countDpmosCycles(startAddr +1 , stopAddr, nextAddr);  // Do not count DPMOS pattern select vector
      else
         count = pat->countCycles(startAddr, stopAddr, nextAddr);

      if (!count) {nextAddr = 0; return 0;}

      if (nextAddr < stopAddr) count += countDpmPattern(nextAddr, desc);

      return nextAddr ? count : 0;
      }
    }

  printf("\n\n************** Unable to find Dpm or Kap start address: %u "
                          "while counting Dpm or Kap cycles **************\n\n", startAddr);
  nextAddr = 0; return 0;
  }


// Return a legal Dpm Dual Vector Mode start address given the address and boolean

static int startAddrDpmDvm(int address) {

  if (address & 1) {

    address++;

    printf("************* Adjusting Dpm Dual Vector Mode start address to "
                                                             "%u ***********\n", address);
    }

  return address;
  }


// Return a legal Dpm Dual Vector Mode stop address given the address and boolean

static int stopAddrDpmDvm(int address) {

  if (address & 1) {

    address--;

    printf("************* Adjusting Dpm Dual Vector Mode stop address to "
                                                             "%u ***********\n", address);
    }

  return address;
  }




//DIagPattern Constructor

DiagPattern::DiagPattern(DiagPatternParser& Parser) : parser(Parser) {

  name = 0; type = PatternDesc::NilType; loadAddr = -1; dupPins = FALSE; VD6Sel = 0; eightChMode = FALSE; RegCapIns = FALSE;

  stopCount = -1; noRows = 0; microInstruction = 0;
  memset( &flags, 0, sizeof(flags ));
  flags.msb_orientation = TRUE;
  exec_mode = EVP_ExecuteNormal;
  dspSendRatio = 1;
}

// Count the number of cycles executed from the start address to the stop address
// Returns the count and the next address after the pattern or the stop address

unsigned DiagPattern::countCycles(unsigned startAddr, unsigned stopAddr,
                                                                       unsigned& nextAddr) {
unsigned count(0);

  if (stopAddr < startAddr)
    printf("\n\n************** stop address (%u) is before start address (%u)"
               " while counting Dpm or Kap cycles **************\n\n", stopAddr, startAddr);

  count = flags.dpm_dvm ? countDvmCycles(startAddr, stopAddr, nextAddr) :
                               countSvmCycles(startAddr, stopAddr, nextAddr);

  if (!count) printf("\n\n************** Pattern contains no rows "
                                     "while counting Dpm or Kap cycles **************\n\n");
  return count;
  }


// Count Single Vector Mode cycles executed from the start address to the stop address
// Returns the count and the next address after the pattern or the stop address

unsigned DiagPattern::countSvmCycles(unsigned startAddr, unsigned stopAddr,
                                                                       unsigned& nextAddr) {
unsigned           rowAddr;
PatRowListIterator iter(rowList);
DiagPatternRow*    row;
unsigned           endAddr = stopAddr + 1;
unsigned           count(0);

  for (row = iter.startLoop(), rowAddr = loadAddr, count = 0;
                               row && rowAddr < endAddr; row = iter.nextNode(), rowAddr++) {

    if (rowAddr < startAddr) continue;


    count += ((row->Igins & UTL_GENERIC_REPEAT) && (row->Igdat < 2047)) ? row->Igdat :
             ((row->Igins & UTL_GENERIC_REPEAT) && (row->Igdat == 2047)) ? 0 : 1;      // Do not count DPMOS bg vector
    }

  nextAddr = count ? rowAddr : 0; return count;
  }

// Count Single Vector Mode cycles executed from the start address to the stop address for Dpmos pattern
// Returns the count and the next address after the pattern or the stop address

unsigned DiagPattern::countDpmosCycles(unsigned startAddr, unsigned stopAddr,
                                                                       unsigned& nextAddr) {
unsigned           rowAddr;
PatRowListIterator iter(rowList);
DiagPatternRow*    row;
unsigned           endAddr = stopAddr + 1;
unsigned           count(0);

  for (row = iter.startLoop(), rowAddr = loadAddr, count = 0;
                               row && rowAddr < endAddr; row = iter.nextNode(), rowAddr++) {

    if (rowAddr < startAddr) continue;

    count += (((row->Igins & UTL_GENERIC_REPEAT) && (row->Igdat < 2047)) ||
              ((row->Igins & EVi_VX6_DPM_SHD) && (row->Igdat < 2047))) ? row->Igdat :
       ((row->Igins & UTL_GENERIC_REPEAT) && (row->Igdat == 2047)) ? 0 : 1;      // Do not count DPMOS bg vector

    }

  nextAddr = count ? rowAddr : 0; return count;
  }


// Count Single Vector Mode cycles executed from the start address to the stop address
// Returns the count and the next address after the pattern or the stop address

unsigned DiagPattern::countDvmCycles(unsigned startAddr, unsigned stopAddr,
                                                                       unsigned& nextAddr) {
unsigned           rowAddr;
PatRowListIterator iter(rowList);
DiagPatternRow*    row;
DiagPatternRow*    nextRow;
unsigned           endAddr = stopAddr + 1;
unsigned           count(0);

  for (row = iter.startLoop(), rowAddr = loadAddr, count = 0;
                                       row && rowAddr < endAddr; row = nextRow, rowAddr++) {

    nextRow = iter.nextNode();          if (rowAddr & 1 || rowAddr < startAddr) continue;

    if (rowAddr < stopAddr || nextRow)
                                     count += row->Igins & UTL_GENERIC_REPEAT ? row->Igdat : 1;
    }

  nextAddr = count ? rowAddr : 0; return count;
  }


int DiagPattern::getDpmDVMStopCount() {
PatRowListIterator iter(rowList);
DiagPatternRow*    row;
DiagPatternRow*    nextRow;
int                count(0);
int                addr;

  if (stopCount < 0) {

    for (row = iter.startLoop(), count = 0, addr = loadAddr; row; row = nextRow, addr++) {

      nextRow = iter.nextNode();          if (addr & 1) continue;

      if (nextRow) count += row->Igins & UTL_GENERIC_REPEAT ? row->Igdat : 1;
      }
    }

    return count;
  }



// Count the number of rows in a pattern group including repetitions.

int DiagPattern::getCpmStopCount() {
PatRowListIterator iter(rowList);
DiagPatternRow*    row;
int                count(0);
int                igins;

  if (stopCount < 0) {

    for (row = iter.startLoop(), count = 0; row; row = iter.nextNode()) {

      igins = row->Igins;

      count += igins == UTL_GENERIC_REPEAT || igins == EVi_VX6_CPM_RPTP ? row->Igdat : 1;
      }
    }

  return count;
  }



// Count the number of rows in a Dpm pattern group including repetitions.

int DiagPattern::getDpmStopCount() {
PatRowListIterator iter(rowList);
DiagPatternRow*    row;
int                count(0);

  if (stopCount < 0) {

    for (row = iter.startLoop(), count = 0; row; row = iter.nextNode()) {

      count += ((row->Igins & UTL_GENERIC_REPEAT) && (row->Igdat < 2047)) ? row->Igdat :
               ((row->Igins & UTL_GENERIC_REPEAT) && (row->Igdat == 2047)) ? 0 : 1;     // Do not count DPMOS bg vector
      }
    }

    return count;
  }


//-------------------------------------------------------
// Resolves the values for the pattern labels used in micro
// instructions contained in this pattern.
//-------------------------------------------------------

NewString* DpacmLabel;
int        dpaOffset;
int32      DpacmAddr;


boolean DiagPatternParser::ResolvePatternLabels() {
PatternListIterator iter(patList);
DiagPattern*         pat;
DiagPatternRow*      row;
int                  curAdr;                                    // current index into row list
boolean              rslt = TRUE;

  for (pat = iter.startLoop(); pat; pat = iter.nextNode()) {

    PatRowListIterator rowIter(pat->rowList);

    for (row = rowIter.startLoop(), curAdr = pat->loadAddr; row;
                                                       row = rowIter.nextNode(), curAdr++) {

      rslt &= resolveLabel(row->label,      curAdr, row->Igdat);
      rslt &= resolveLabel(row->dpacmLabel, curAdr, row->DpacmAddr, TRUE);
      rslt &= resolveLaddrLcntr(row->laddr_pat, patList, row->laddr, row->DpacmAddr);
      }
    }

  return rslt;
  }


static boolean resolveLabel(PatLabel& label, int currentAddress, int& address, boolean dpacm) {
Symbol sym;

  if (!label.name && !label.dot && !label.offset) return TRUE;

  if (label.dot) {address = currentAddress + label.offset; return TRUE;}

  if (symTbl->find(*label.name, sym) && (sym.attributes & DiagLabelSym)) {

    address = sym.labelLoc;

    if ((sym.attributes & DiagCpmDualVectorPattern)&& (!dpacm)) address /= 2;

    return TRUE;
    }

  printf("\n\n************ Unable to resolve pattern label: %s **************\n\n",
                                                                              **label.name);
  return FALSE;
  }

// resolves values for laddr and lcntr instructionss
static boolean resolveLaddrLcntr(char* pattern_name, List& patList, boolean laddr, int&resolved_value)
{
  boolean result = TRUE;
  if (pattern_name == NULL) return result;

  // find the pattern, then get its address or count values.
  PatternListIterator iter(patList);
  DiagPattern*         pat;
  boolean found = FALSE;
  for (pat = iter.startLoop(); pat && found == FALSE; pat = iter.nextNode())
    {
      if (pat->name  != NULL && strcmp(*pat->name, pattern_name) == 0)
	{
	  // found the pattern, now make sure the pattern type is correct.
	  if (pat->type != PatternDesc::RegSendDataType)
	    continue;

	  if (laddr)
	    resolved_value = pat->loadAddr;
	  else
	    resolved_value = pat->noRows - 1;
	  found = TRUE;
	  result = TRUE;
	}
    }

    if (result == FALSE)
      printf("\n\n************ Unable to resolve %s %s value \n\n", (laddr) ? "Laddr" : "Lcntr", pattern_name);

    return result;

}


//-------------------------------------------------------
// Constructor, allocate storage for vector data
//-------------------------------------------------------

DiagPatternRow::DiagPatternRow(int num_pins):
  maxPins(num_pins),                             // Determines maximum no of entries in
  noEntries(0),                                  // Actual no of entries in VectorData
  timeSetAddrs(NULL),                            // Array of timeset addresses
  label(),
  Sync(0),
  Period(0),
  dproRcd(0),                                   // Dpro Record vector => Dprec | ctccon
  Igins(0),
  Igdat(0),
  apgIns(0),                                    // Four apg instructions, 4 bits per inst.

  Dpacm(0),                                     // Dpacm contains three instructions, two
                                                // of which may reference labels (sdp, lda, lla).
                                                // (i.e. .+2) or a label.

  dpacmLabel(),                                 // An offset may be applied to dot

  DpacmAddr(0),

  dnldInstr(0),                                 // Dnld Instruction bit (type 2 instr)
  apgppInstr(0),                                // APGPP Instruction bit (type 2 instr)
  dproTag(0),                                   // Tags to be distributed to every fourth
                                                // pin.

  ctccon(0),                                    // instruction for RegSend, RegCapture
  laddr(FALSE),                                 // Laddr instruction used.
  lcntr(FALSE),                                 // Lcntr instruction used.
  caddr(FALSE),                                 // Caddr instruction used.
  ccntr(FALSE),                                 // Ccntr instruction used.
  laddr_pat(NULL),                              // name of RegSendData pattern to load

  Swc(0),
  tsInstr(false)


 {
  timeSetAddrs = new unsigned32[maxPins]; memset(timeSetAddrs, 0, maxPins * sizeof(unsigned32));
 }


//-------------------------------------------------------
// Destructor - deallocate storage for vector data.
//-------------------------------------------------------

DiagPatternRow::~DiagPatternRow() {delete[] timeSetAddrs; if (laddr_pat!= NULL) delete[] laddr_pat;}



//-------------------------------------------------------
// Set the vector data for the specified pin
//-------------------------------------------------------

int DiagPatternRow::SetPinData(PatternDesc::Type type, int timeSetAddr) {

  if (!noEntries && type == PatternDesc::ApgType) apgIns = timeSetAddr >> 8;

  if (noEntries < maxPins) timeSetAddrs[noEntries++] = timeSetAddr;

  return noEntries;
  }


//-------------------------------------------------------
// Return the vector data for the specified pin.
//-------------------------------------------------------

unsigned32 DiagPatternRow::GetTimeSetAddr(int Pin) const
                                          {return Pin < noEntries ? timeSetAddrs[Pin] : 0;}



//-------------------------------------------------------
// Return the RegSendData for the specified pin.
//-------------------------------------------------------
unsigned32 DiagPatternRow::GetRegSendData(int Pin) const
                                         {return Pin < noEntries ? timeSetAddrs[Pin] : 0;}

//===============================================================================================
//          BaseDiagPTDataObj
//
// Base Class for ParseData Container. This object contains the
// parsing methods, and methods to create and destruct itself.
// All parse Data Containers will be derived from this object.
//   Note:  The following Base Class is only used in the Timing Parser.
//================================================================================================

//-------------------------------------------------------
// Constructor
//-------------------------------------------------------

BaseDiagPTDataObj::BaseDiagPTDataObj(DiagParseType obj_type) {

  ObjectType = obj_type;

  NumObjects = NumElements = 0; StartIndex = 0;

  Size = 128; Increment = 32;                                  // set the size and increment

  // create an array of pointers to BaseDiagPTRowObjs

  Row = new DiagPTTimingRowObj*[Size];  memset(Row, 0, sizeof(DiagPTTimingRowObj*) * Size);
  }


//-------------------------------------------------------
// Destructor
//-------------------------------------------------------

BaseDiagPTDataObj::~BaseDiagPTDataObj() {

  if (Row) {

    for (int index = 0; index < NumElements; index++) {

      if (Row[index]) delete Row[index]; Row[index] = NULL;
      }

    delete [] Row;
    }

  Row = NULL;

  delete [] StartIndex;      StartIndex = NULL;
  }



//-------------------------------------------------------
// Check to see of the row array needs to grow, if it does
// the number of rows is increased by Increment. if not the
// method will immediately return.
//-------------------------------------------------------

void BaseDiagPTDataObj::AllocateRow() {

  if (NumElements >= Size)
    {
      // need to expand the array
      DiagPTTimingRowObj** temp = new DiagPTTimingRowObj*[Size + Increment];

      // copy the old pointers to the new array
      if (Size > 0)
	memcpy (temp, Row, Size * sizeof (DiagPTTimingRowObj*));

      // delete the old pointers
      delete[] Row;

      // Initialize the new pointers
      for (int index = Size; index < Size + Increment; index++)
	temp[index] = NULL;

      Size += Increment;
      Row = temp;
    }
}


//-------------------------------------------------------
// Sets the pointer for the current row to the point to
// obj.
//-------------------------------------------------------

void BaseDiagPTDataObj::AddRowObject(DiagPTTimingRowObj* obj) {

  if (NumElements >= Size) AllocateRow();

  Row[NumElements] = obj; NumElements++;
  }


//-------------------------------------------------------
// Return a pointer to the BaseDiagPTRowObj
//-------------------------------------------------------

DiagPTTimingRowObj* BaseDiagPTDataObj::GetRow(int index) const
                                      {return index >= 0 && index <= Size ? Row[index] : 0;}


//-------------------------------------------------------
// Check to see of the row array needs to grow, if it does
// the number of rows is increased by Increment. if not the
// method will immediately return.
//-------------------------------------------------------

void BaseDiagPTDataObj::AddOneObject() {

  NumObjects++;

  int* temp = new int[NumObjects];

  // copy the old StartIndex list

  if (NumObjects > 1) memcpy(temp, StartIndex, (NumObjects - 1) * sizeof(int));

  delete[] StartIndex; StartIndex = temp;

  // Set the StartIndex for this object to point to the first element in the new object;

  StartIndex[NumObjects - 1] = NumElements;
  }


//-------------------------------------------------------
// Returns the index of the begining of the specified object.
//-------------------------------------------------------

int BaseDiagPTDataObj::GetObjectIndex(int obj_num)
                          {return obj_num < NumObjects ? StartIndex[obj_num] : NumElements;}


//-------------------------------------------------------
// Check to see of the row array needs to grow, if it does
// the number of rows is increased by Increment. if not the
// method will immediately return. Also adds an element to
// the BasePeriod for this timing object.
//-------------------------------------------------------

void DiagTimingParser::AddObject() {

  // call the method on the base class to add an object

  AddOneObject();

  // add a new element to the BasePeriod list

  double* temp_base_period = new double[NumObjects];

  // copy the old load addr list

  if (NumObjects > 1)
                    memcpy (temp_base_period, BasePeriod, (NumObjects -1)* sizeof (double));

  delete[] BasePeriod;

  BasePeriod = temp_base_period; BasePeriod[NumObjects-1] = CurrentBasePeriod;
  }



//-------------------------------------------------------
// Returns value if the Period field was included in
// the Timing Object for the specified object, otherwise
// it returns default value 0.0
//-------------------------------------------------------

double DiagTimingParser::GetBasePeriod(int obj_num) const
                                    {return obj_num < NumObjects ? BasePeriod[obj_num] : 0;}


//-------------------------------------------------------
// Moves the iterator pointer to the next Object. Returns
// TRUE if the Object exists, FALSE if the iterator is at
// the end of the Object list.
//
// This works by looking up the index of the current row in an array of starting points for
// blocks.  The value is the index of the block in another array.  While the block is less
// than the last index the end of the block is given by the index of the start of the next
// block.
//-------------------------------------------------------

boolean DiagTimingParser::nextBlock() {
int n = GetNumObjects();

  if (obj_index >= n) return FALSE;

  stmtIndex = GetObjectIndex(obj_index);

  endStmt   = GetObjectIndex(obj_index + 1); obj_index++; return TRUE;
  }


//-------------------------------------------------------
// Moves the iterator pointer to the next statement. Returns
// TRUE if the statement exists, FALSE if the iterator is at
// the end of the statements for the current object.
//-------------------------------------------------------

boolean DiagTimingParser::nextStatement() {
DiagPTTimingRowObj* row;

  if (stmtIndex >= endStmt) return FALSE;

  row = GetRow(stmtIndex);             if (!row) return FALSE;

  CurrentRow = row; stmtIndex++; return TRUE;
  }



//===============================================================================================
//          DiagPTTimingRowbj
//
// This object holds the data that was parsed from the DiagTiming.
//================================================================================================

DiagPTTimingRowObj::DiagPTTimingRowObj(int ts, char* mode, char* dest, double period,
                                       double t1, double t2, double t3, double t4,
                                       int    e1, int    e2, int    e3, int    e4,
                                       double sync) {

   Ltsa = ts;  Dest = dest;  Period = period;  SyncClock = sync; LoadMode = 0;
   if( strcmp(EV_NS(mode), "DRV") == 0 ){
      LoadMode = 1; //drive
      Time[0]  = t1;   Time[1]  = t2;
      Time[2]  = t3;   Time[3]  = t4;
      Event[0] = e1;   Event[1] = e2;
      Event[2] = e3;   Event[3] = e4;
   }else if( strcmp(EV_NS(mode), "RSP") == 0 ){
      LoadMode = 2; //compare
      Time[0]  = t1;   Time[1]  = t2;
      Time[2]  = t3;   Time[3]  = t4;
      Event[0] = e1;   Event[1] = e2;
      Event[2] = e3;   Event[3] = e4;
   }else{
      Time[0]  = t1;   Time[1]  = t2;
      Time[2]  = t3;   Time[3]  = t4;
      Event[0] = e1;   Event[1] = e2;
      Event[2] = e3;   Event[3] = e4;
   }
}

// DiagPTTimingRowObj::DiagPTTimingRowObj(int ts, char* dest, double period,
//                                        double t1, double t2, double t3, double t4,
//                                        int    e1, int    e2, int    e3, int    e4,
//                                        double sync) {

//    Ltsa = ts;  Dest = dest;  Period = period;  SyncClock = sync; CompatibilityMode = TRUE;
//    Time[0]  = t1;   Time[1] = t2; Time[2]  = t3;  Time[3]  = t4;
//    Event[0] = e1;  Event[1] = e2; Event[2] = e3;  Event[3] = e4;
// }


// The following functions process micro instructions in a pattern using resources in other
// modules.

MicroInstruction::MicroInstruction(MicroInstParser* Parser): parser(Parser) {

  n = noRows = 0; instr = 0; instrData = 0; dpacmData = 0; swcData = 0; scopeSync = 0;
  }


// Parse the string containing the Micro Instruction and store data in row node (there is
// one row node per pattern vector row).

boolean MicroInstruction::parse(NewString& microCode, DiagPatternRow& row) {
EVi_RefTable* labels    = 0;
EVi_RefTable* label;
char*         lbl;
int           noLabels;
int           inst_type;
int           i;

  if (!parseDiagOnlyInstrs(microCode, row)) return FALSE;
  int microCodeLen = strlen(microCode) +10;
  char* microStr = (char*)alloca(microCodeLen);
  strcpy(microStr, microCode);
  if (!parser->ParseAndUpdateMicoStr(microStr, inst_type, noLabels, labels))
                                             {FreeRefTable(labels, noLabels); return FALSE;}
  for (i = 0; i < noLabels; i++) {

    label = &labels[i]; lbl = label->label;

    if (label->instr_type == EVi_TYPE1) {

      if (lbl)
         {if (row.label.name) delete row.label.name;   row.label.name = new NewString(lbl);}

      else row.label.dot = TRUE;

      row.label.offset = label->offset;
      }

    else if (label->instr_type == EVi_TYPE3) {

      if (lbl) {

        if (row.dpacmLabel.name) delete row.dpacmLabel.name;

        row.dpacmLabel.name = new NewString(lbl);
        }

      else row.dpacmLabel.dot = TRUE;

      row.dpacmLabel.offset = label->offset;
      }
    }

  row.Igins    |= (parser->Instr() | row.apgppInstr);
  row.Igdat    |= parser->Value();
  row.Dpacm    |= parser->Instr3();

  if (inst_type != EVi_NOP) 
      FreeRefTable(labels, noLabels); return TRUE;
  }

boolean  MicroInstruction::parseDiagOnlyInstrs(NewString& microCode, DiagPatternRow& row)
{
  static char laddr_send_pat[256];
  int send_inst_used = FALSE;
  int send_addr_used = FALSE;
  int send_count_used = FALSE;
  int capture_inst_used = FALSE;
  int capture_addr_used = FALSE;
  int capture_count_used = FALSE;
  int diag_only_inst = FALSE;

  char* micro = *microCode;
  int len = (micro != NULL) ? strlen(micro) : 0;
  if (len > 0)
    {
      int index = 0;
      int endloc = 0;

      // the loop is to handle the case where there are more than one diag instructions
      // in the micro instruction string
      while (index < len)
	{
	  diag_only_inst = FALSE;
	  // skip spaces
	  for (; index < len && isspace(micro[index]); index++);
	  if (index < len)
	    {
	      // parse dnld instruction
	      if (strncasecmp(&micro[index], "dnld", 4) == 0)
		{
		  endloc = index+4;
		  for (; index < endloc; index++) micro[index] = ' ';
		  row.dnldInstr = 0x4000;
		  diag_only_inst = TRUE;
		}

	      // parse apgpp instruction
	      else if (strncasecmp(&micro[index], "apgpp", 5) == 0)
		{
		  endloc = index+5;
		  for (; index < endloc; index++) micro[index] = ' ';
		  row.apgppInstr = 0x8000;
		  diag_only_inst = TRUE;
		}

	      // parse start_send and start_cap instructions
	      else if (strncasecmp(&micro[index], "start_", 6) == 0)
		{
		  endloc = index +6;
		  // remove start_ part of the instruction from micro code string
		  for (; index < endloc; index++) micro[index] = ' ';
		  if (strncasecmp(&micro[index],"send", 4) == 0)
		    {
		      // can only have one send type micro-instruction per vector.
		      if (send_inst_used) return FALSE;
		      send_inst_used = TRUE;
		      endloc = index +4;
		      // remove send part of the instruction from micro code string
		      for (/*index*/; index < endloc; index++) micro[index] = ' ';
		      row.ctccon |=  0x20;
		      diag_only_inst = TRUE;
		    }
		  else if (strncasecmp(&micro[index],"cap", 3) == 0)
		    {
		      // can only have one capture type micro-instruction per vector.
		      if (capture_inst_used) return FALSE;
		      capture_inst_used = TRUE;

		      endloc = index +3;
		      // remove send part of the instruction from micro code string
		      for (; index < endloc; index++) micro[index] = ' ';
		      row.ctccon |= 0x2;
		      diag_only_inst = TRUE;
		    }
		  else return FALSE;
		}

	      // parse next_send and next_cap instructions
	      else if (strncasecmp(&micro[index], "next_", 5) == 0)
		{
		  endloc = index +5;
		  for (; index < endloc; index++) micro[index] = ' ';
		  if (strncasecmp(&micro[index],"send", 4) == 0)
		    {
		      // can only have one send type micro-instruction per vector.
		      if (send_inst_used) return FALSE;
		      send_inst_used = TRUE;

		      endloc = index +4;
		      // remove send part of the instruction from micro code string
		      for (; index < endloc; index++) micro[index] = ' ';
		      row.ctccon |= 0x10;
		      diag_only_inst = TRUE;
		    }
		  else if (strncasecmp(&micro[index],"cap", 3) == 0)
		    {
		      // can only have one capture type micro-instruction per vector.
		      if (capture_inst_used) return FALSE;
		      capture_inst_used = TRUE;

		      endloc = index +3;
		      // remove send part of the instruction from micro code string
		      for (; index < endloc; index++) micro[index] = ' ';
		      row.ctccon |= 0x1;
		      diag_only_inst = TRUE;
		    }
		  else return FALSE;
		}

	      // parse laddr instruction the format of the instruction is laddr <regsendpat_name>
	      else if (strncasecmp(&micro[index], "laddr", 5) == 0)
		{

		  if (send_addr_used) return FALSE;
		  send_addr_used = TRUE;
		  // remove laddr instruction from micro code string
		  endloc = index+5;
		  for (; index < endloc; index++) micro[index] = ' ';
		  for (; index < len && isspace(micro[index]); index++);

		  // get the name of the regsenddata pattern to load
		  int pat_index_start = index;
		  for (; index < len && isspace(micro[index]) == FALSE; index++);
		  int resend_pat_name_len = index - pat_index_start;
		  row.laddr_pat = new char[resend_pat_name_len+1];
		  row.laddr = TRUE;
		  row.Dpacm = EVi_VX6_LADDR;
		  strncpy (row.laddr_pat, &micro[pat_index_start], resend_pat_name_len);
		  row.laddr_pat[resend_pat_name_len] = '\0';
		  // save the laddr pattern name in a static so it can be compared with
		  // the lcntr pattern name to make sure they are the same
		  strcpy (laddr_send_pat, row.laddr_pat);
		  if (index < len)
		    micro[index] = ' ';

		  // remove the regsenddata pattern name from the micro instruction
		  endloc = index;
		  for (index = pat_index_start; index < endloc; index++) micro[index] = ' ';

		  diag_only_inst = TRUE;

		}

	      // parse lcntr instruction
	      else if (strncasecmp(&micro[index], "lcntr", 5) == 0)
              {

                  char* local_label;
		  if (send_count_used) return FALSE;
		  send_count_used = TRUE;

		  // remove lcntr instruction from micro code string
		  endloc = index+5;
		  for (; index < endloc; index++) micro[index] = ' ';
		  for (; index < len && isspace(micro[index]); index++);

		  // get the name of the regsenddata pattern to load
		  int pat_index_start = index;
		  for (; index < len && isspace(micro[index]) == FALSE; index++);
                  int resend_pat_name_len = index - pat_index_start;
		  local_label = new char[resend_pat_name_len+1];
                  strncpy (local_label, &micro[pat_index_start], resend_pat_name_len);
                  local_label[resend_pat_name_len] = '\0';
		  // check to make sure the same pattern is used for the lcntr as was for the laddr
		  if (strcmp (laddr_send_pat, local_label) == 0)
                  {
                     row.laddr_pat = new char[resend_pat_name_len+1];
                     strncpy (row.laddr_pat, &micro[pat_index_start], resend_pat_name_len);
                     row.laddr_pat[resend_pat_name_len] = '\0';
                     row.lcntr = TRUE;
                     row.Dpacm = EVi_VX6_LCNTR;
                  }
		  else
                  {
                     delete [] local_label;
                     return FALSE;
                  }

                  delete [] local_label;
		  // remove the regsenddata pattern name from the micro instruction
		  endloc = index;
		  for (index = pat_index_start; index < endloc; index++) micro[index] = ' ';

		  diag_only_inst = TRUE;

		}

	      // parse laddr instruction the format of the instruction is laddr <regsendpat_name>
	      else if (strncasecmp(&micro[index], "caddr", 5) == 0)
		{

		  if (capture_addr_used) return FALSE;
		  capture_addr_used = TRUE;

		  // remove caddr instruction from micro code string
		  endloc = index+5;
		  for (; index < endloc; index++) micro[index] = ' ';
		  for (; index < len && isspace(micro[index]); index++);
		  // find end location of address string
		  int addr_index_start = index;
		  for (; index < len && isspace(micro[index]) == FALSE; index++);
		  int addr_index_len = index - addr_index_start;

                  row.laddr_pat = new char[addr_index_len+1];
                  strncpy (row.laddr_pat, &micro[addr_index_start],addr_index_len);
                  row.laddr_pat[addr_index_len] = '\0';
		  row.DpacmAddr = strtol(row.laddr_pat, (char **)NULL, 10);
		  row.caddr = TRUE;
		  row.Dpacm = EVi_VX6_CADDR;

		  // remove the regcapturedata address from the micro instruction
		  endloc = index;
		  for (index = addr_index_start; index < endloc; index++) micro[index] = ' ';

		  diag_only_inst = TRUE;

		}

	      // parse lcntr instruction
	      else if (strncasecmp(&micro[index], "ccntr", 5) == 0)
		{

 		  if (capture_count_used) return FALSE;
		  capture_count_used = TRUE;

                  // remove ccntr instruction from micro code string
		  endloc = index+5;
		  for (; index < endloc; index++) micro[index] = ' ';
		  for (; index < len && isspace(micro[index]); index++);
		  // find the end of count value string
		  int count_index_start = index;
		  for (; index < len && isspace(micro[index]) == FALSE; index++);
		  int count_index_len = index - count_index_start;

                  row.laddr_pat = new char[count_index_len+1];
                  strncpy (row.laddr_pat, &micro[count_index_start],count_index_len);
                  row.laddr_pat[count_index_len] = '\0';
		  row.DpacmAddr = strtol(row.laddr_pat, (char **)NULL, 10);
                  row.ccntr = TRUE;
                  row.Dpacm = EVi_VX6_CCNTR;

		  // remove the regcapdata count from the micro instruction
		  endloc = index;
		  for (index = count_index_start; index < endloc; index++) micro[index] = ' ';

		  diag_only_inst = TRUE;

		}
	      else if (strncasecmp(&micro[index], "sdp", 3) == 0)
		{
		  endloc = index+3;
		  for (; index < endloc; index++) micro[index] = ' ';
		  row.Dpacm |= EVi_VX6_SDP;
		}
	      else if (strncasecmp(&micro[index], "swccpm", 6) == 0)
		{
		  endloc = index+6;
		  for (; index < endloc; index++) micro[index] = ' ';
		  row.Swc       = EVi_VX6_SWCCPM;
		  diag_only_inst = TRUE;
		}
	      else if (strncasecmp(&micro[index], "swcdpm", 6) == 0)
		{
		  endloc = index+6;
		  for (; index < endloc; index++) micro[index] = ' ';
		  row.Swc       = EVi_VX6_SWCDPM;
		  diag_only_inst = TRUE;
		}
	      else if (strncasecmp(&micro[index], "lda", 3) == 0 || strncasecmp(&micro[index], "lla", 3) == 0)
		{

    	          bool ldaInstr = false;
		  if (strncasecmp(&micro[index], "lda", 3) == 0)
		      ldaInstr = true;

		  // remove lda instruction from micro code string
		  endloc = index+3;
		  for (; index < endloc; index++) micro[index] = ' ';
		  for (; index < len && isspace(micro[index]); index++);
		  // find end location of address string
		  int addr_index_start = index;
		  for (; index < len && isspace(micro[index]) == FALSE; index++);
		  int addr_index_len = index - addr_index_start;

                  char* ldalabel = new char[addr_index_len+1];
                  strncpy (ldalabel, &micro[addr_index_start],addr_index_len);
                  ldalabel[addr_index_len] = '\0';
		  row.dpacmLabel.name = new NewString(ldalabel);
		  delete[] ldalabel;
		  if (ldaInstr)
		      row.Dpacm |= EVi_VX6_LDA;
		  else
		      row.Dpacm |= EVi_VX6_LLA;

		  // remove the lda label from the micro instruction
		  endloc = index;
		  for (index = addr_index_start; index < endloc; index++) micro[index] = ' ';
		  diag_only_inst = TRUE;

		}
	      else if (strncasecmp(&micro[index], "cond", 4) == 0) {
		  int start_index = index;
		  index += 4;
		  endloc = index;
		  for (; (index < len) && (isspace(micro[index]) != 0); index++);
		  bool found = false;
		  if (strncasecmp(&micro[index], "true", 4) == 0) {
		      found = true;
		      row.Igdat = EVi_VX6_COND_TRUE;
		      endloc = index+4;
		  }
		  else if (strncasecmp(&micro[index], "false", 5) == 0) {
		      row.Igdat = EVi_VX6_COND_FALSE;
		      found = true;
		      endloc = index+5;
		  }
		  else if (strncasecmp(&micro[index], "cont", 4) == 0) {
		      row.Igdat = EVi_VX6_COND_CONT;
		      found = true;
		      endloc = index+4;
		  }
		  if (found) {
		      row.tsInstr = true;
		      row.Igins = XS_MicroInstObj::EVm_VX6GetType1Inst(EVi_VX6_CPM_COND);
		      for (index = start_index; index < endloc; index++) micro[index] = ' ';
		      diag_only_inst = TRUE;
		  }
	      }
	      else if ((strncasecmp(&micro[index], "setflag", 7) == 0) ||
		  (strncasecmp(&micro[index], "resetflag", 9) == 0)) {
		  int startloc = index;
		  endloc = index;
		  bool setflag_found(false);
		  bool resetflag_found(false);
		  if (strncasecmp(&micro[index], "setflag", 7) == 0) {
		      setflag_found = true;
		      index += 7;
		  }
		  else { //(strncasecmp(&micro[index], "resetflag", 9) == 0)
		      resetflag_found = true;
		      index += 9;
		  }

		  for (; ((index < len) && (isspace(micro[index]) != 0)); index++); //globble spaces

		  if (strncasecmp(&micro[index], "(", 1) == 0)
		  {
		      index++;  //step past (
		      for (; (index < len) && (isspace(micro[index]) != 0); index++); //globble spaces
		      bool cont_found = (strncasecmp(&micro[index], "CONT", 4) == 0);
		      if (cont_found) {
			  row.tsInstr = true;
			  row.Igins = XS_MicroInstObj::EVm_VX6GetType1Inst(EVi_VX6_CPM_FLAG);

			  if (setflag_found) {
			      row.Igdat = EVi_VX6_FLAG_CONT | 0x200;
			  }
			  else if (resetflag_found) {
			      row.Igdat = 0x200;
			  }

//			  for (; ((index < len) && (strncasecmp(&micro[index], ")", 1) != 0)); index++); //find )
			  // remove the micro instruction
			  for (index = startloc; index < len; index++) micro[index] = ' ';
		      diag_only_inst = TRUE;
		      }  //CONT found
		  }  //if found (
	      }  //if SETFLAG/RESETFLAG
	      else 
		{

                  bool rptp_found = (strncasecmp(&micro[index], "rptp", 4) == 0);
		  bool lcr1_found = (strncasecmp(&micro[index], "lcr1", 4) == 0);
		  bool lcr2_found = (strncasecmp(&micro[index], "lcr2", 4) == 0);
		  bool lcr3_found = (strncasecmp(&micro[index], "lcr3", 4) == 0);
		  bool lcr4_found = (strncasecmp(&micro[index], "lcr4", 4) == 0);
		  bool shd_found = (strncasecmp(&micro[index], "shd", 3) == 0);

		  if (rptp_found || lcr1_found || lcr2_found || lcr3_found || lcr4_found || shd_found) {
		      // remove ccntr instruction from micro code string
		      if (rptp_found || lcr1_found || lcr2_found || lcr3_found || lcr4_found)
			  endloc = index+4;
		      else
			  endloc = index+3;
		      
		      for (; index < endloc; index++) micro[index] = ' ';
		      for (; index < len && isspace(micro[index]); index++);
		      // find the end of count value string
		      int count_index_start = index;
		      for (; index < len && isspace(micro[index]) == FALSE; index++);
		      int count_index_len = index - count_index_start;
		      
		      char* value = new char[count_index_len+1];
		      strncpy (value, &micro[count_index_start],count_index_len);
		      value[count_index_len] = '\0';
		      int ivalue = atoi(value);
		      row.Igdat = ivalue;
		      if (rptp_found)
			  row.Igins = EVi_VX6_CPM_RPTP_INST;
		      else if (lcr1_found)
			  row.Igins = EV_VX6_CPM_LCR1;  // LCR1 same bits as lc1 need to setup low speed IGTSMD
		      else if (lcr2_found)
			  row.Igins = EV_VX6_CPM_LCR2;  // LCR2 same bits as lc2 need to setup low speed IGTSMD
		      else if (lcr3_found)
			  row.Igins = EV_VX6_CPM_LCR3;  // LCR3 same bits as lc3 need to setup low speed IGTSMD
		      else if (lcr4_found)
			  row.Igins = EV_VX6_CPM_LCR4;  // LCR4 same bits as lc4 need to setup low speed IGTSMD
		      else
			  row.Igins = EVi_VX6_DPM_SHD;  // SHD instruction
		      row.tsInstr = true;
		      
		      // remove the regcapdata count from the micro instruction
		      endloc = index;
		      for (index = count_index_start; index < endloc; index++) micro[index] = ' ';

		      diag_only_inst = TRUE;
		  }

		  else
		      {
			  // the micro instruction is not a diag only instruction, skip over
			  // it and check the next ist for a diag only instruction.
			  for (; index < len && micro[index] != ','; index++);
			  if (micro[index] == ',') index++;
			  
		      }
		}
	    }

	  // skip spaces
	  for (; index < len && isspace(micro[index]); index++);
	  if (diag_only_inst && index < len && micro[index] == ',') micro[index] = ' ';
	}
    }

  return TRUE;
}




// Set Pass 2 -- This initializes the class entities for output of the data to the tester.

void MicroInstruction::setPass2(int NoRows) {
int noElem = NoRows + 1;

  noRows    = NoRows;

  instr     = new int32[    noElem];     memset(instr,      0, noElem * sizeof(int32));
  instrData = new int16[    noElem];     memset(instrData,  0, noElem * sizeof(int16));
  dpacmData = new int32[    noElem];     memset(dpacmData,  0, noElem * sizeof(int32));
  ctcconData= new int32[    noElem];     memset(ctcconData,  0, noElem * sizeof(int32));
  swcData   = new int16[    noElem];     memset(swcData,    0, noElem * sizeof(int16));
  scopeSync = new unsigned8[noElem];

  }


// Copy data from row node into the arrays in preparation for sending to the tpa server

void MicroInstruction::set(int32 /*addr*/, DiagPatternRow* row) {

  if (isOverflow()) return;

  setCpmInst(row, n); setSync(row); n++;
  }


// Copy data from row node into the arrays in preparation for sending to the tpa server.
// Note:  This is the Dual Vector Mode copy.

void CpmDvmMicroInstruction::set(int32 addr, DiagPatternRow* row) {

  if (isOverflow()) return;

  if (!(addr % 2)) setCpmInst(row, n/2);

  setSync(row); n++;
  }


// Copy Cpm Instructions from the row node into the arrays

void MicroInstruction::setCpmInst(DiagPatternRow* row, int i) {

    if (row->tsInstr == false) {
	instr[i] = row->GetIginsReg() | row->dnldInstr | row->apgppInstr;
	instrData[i] = row->GetIgdatReg();
    }
    else {
	instr[i] = row->Igins | row->dnldInstr | row->apgppInstr;
	instrData[i] = row->Igdat;
    }

    dpacmData[i] = row->GetDpacmReg() | (0x0fffffff & row->DpacmAddr);
    ctcconData[i] = row->GetCtcconReg();
    
    swcData[i]   = row->Swc | (row->Period & 0xc0);               // Upper two bits of TsCltsa

    //    printf ("vector %3d, inst = 0x%x, instData = 0x%x, dpacm = 0x%x, swc = 0x%x, ctccon = 0x%x \n", i, instr[i], instrData[i], dpacmData[i], swcData[i], ctcconData[i]);


  }


// Copy Dpm Instructions from the row nod into the arrays

void DpmMicroInstruction::set(int32 /*addr*/, DiagPatternRow* row) {

  if (isOverflow()) return;

  if (row->tsInstr == false) {
      instr[n]     = row->GetIginsReg(); 
      instrData[n] = row->GetIgdatReg();
  }
  else {
      instr[n]     = row->Igins; 
      instrData[n] = row->Igdat;
  }

  //  printf ("vector %3d, inst = 0x%x, instData = 0x%x \n", n, instr[n], instrData[n]);
  setSync(row); n++;
  }


// Check for overflow of arrays, should overflow occur a fatal error is output and the
// function returns true.

boolean MicroInstruction::isOverflow() {

  if (n < noRows) return false;

  dspError(ERR_EVERROR, __FILE__, __LINE__,
           "Exceeded Micro Instruction cache:  %i greater than or equal "
           "to the number of entries, %i, in cache.\n", n, noRows
           );

  return true;
  }


// Delete all allocated memory in class

MicroInstruction::~MicroInstruction() {

  delete [] instr; delete [] instrData; delete [] dpacmData; delete [] swcData;

  delete [] scopeSync;
  }


// TODO:  Create a separate .cpp file for the remaining functions, so the
// above code (e.g. #defines) can be restored to its original state.

#include "tpa.h"

// Adapted from R15.8.X:  /vobs/src/4gl/class/TIPattern/FX1/FX1_MicroInstr.cxx
void CpmMicroInstruction::DiagnosticLoad(
  int32* Igins, int16* Igdat,  int32* Dpacm, int16* Swc,  unsigned8* scopeSync, 
  int noVecs,   int    Pid,    int Offset,   EVP_ExecutionMode exec_mode)
{
char                          TrigBuff[EV_VECTOR_BLOCK_SIZE*4];
char                            T4Buff[EV_VECTOR_BLOCK_SIZE*4];
int                           IBuffSize     = noVecs * sizeof(int32);
int                           DBuffSize     = noVecs * sizeof(int16);
int                           pad           = 0;
int                           pad2          = 0;
int                           Type3BuffSize = noVecs * sizeof(unsigned32);
int                           TrigBuffSize  = noVecs * sizeof(char);
int                           Type4BuffSize = noVecs * sizeof(char);
int                           trans;
struct ev_pattern_levels_rpc* Rpc;
const int                     structSize    = sizeof(struct ev_pattern_levels_rpc);
int                           dataSize;
char*                         p;

  if (noVecs <= 0 || !Igins || !Igdat || !Dpacm || !Swc || !scopeSync) return;
    
  memset(TrigBuff, 0, sizeof(TrigBuff)); memset(T4Buff, 0, sizeof(T4Buff));
  
  for (int vec = 0; vec < noVecs; vec++) {

    // Check id repeat count == 1. In which case if micro-instruction code is "RPT" or 
    // "RPTP", make it effective "NOP" by masking-off the instruction code.

    if (Igdat[vec] == 1) {

      // Check for EVi_VX6_CPM_RPTP_INST should be before EVi_VX6_CPM_RPT_INST,
      // as bit-wise instruction code of RPT is subset of instruction code of RPRP.

      if ((Igins[vec] & EVi_VX6_CPM_RPTP_INST) == EVi_VX6_CPM_RPTP_INST) 
                                                       Igins[vec] &= ~EVi_VX6_CPM_RPTP_INST;

      else if ((Igins[vec] & EVi_VX6_CPM_RPT_INST) == EVi_VX6_CPM_RPT_INST) 
                                                        Igins[vec] &= ~EVi_VX6_CPM_RPT_INST;

      if (TR_DEBUG (PATTERN_LV, BIT_28, 0)) {
        
        if ((Igins[vec] == EV_VX6_CPM_LCR1) || (Igins[vec] == EV_VX6_CPM_LCR2) || 
            (Igins[vec] == EV_VX6_CPM_LCR3) || (Igins[vec] == EV_VX6_CPM_LCR4)) {
	    int counter = 4;
	    if (Igins[vec] == EV_VX6_CPM_LCR1)
		counter = 1;
	    else if (Igins[vec] == EV_VX6_CPM_LCR2)
		counter = 2;
	    else if (Igins[vec] == EV_VX6_CPM_LCR3)
		counter = 3;

          EV_WARNING2 (FALSE, 
                       "LCR instructions used. Counter %d will be reloaded with "
                       "original value of %d on terminal count.",
                       counter, Igdat[vec]
                       );
          }
        }
      }

    TrigBuff[vec] = scopeSync[vec] | ((Dpacm[vec] & EVi_VX6_CPMTRIG_uCode) ? 1 : 0);

    Dpacm[vec] &= 0xeFFFFFFF;

    T4Buff[vec] = Swc[vec] & EVi_VX6_CPM_TYPE4_MASK;
    }
  
  if ((DBuffSize % 4) != 0) pad = sizeof(int16);
  if (((TrigBuffSize + Type4BuffSize) % 4) != 0) pad2 = sizeof(int16);
  
  dataSize   = IBuffSize + DBuffSize + pad + Type3BuffSize + TrigBuffSize + Type4BuffSize + pad2 + sizeof(int);


  Rpc = (struct ev_pattern_levels_rpc*) alloca(structSize + dataSize);

  Rpc->data_type = evP_UINST_DATA_PACKET;	/* stuff RPC header */
  Rpc->pid       = Pid;
  Rpc->offset    = Offset;
  Rpc->num_vecs  = noVecs;
  Rpc->size      = dataSize;
  Rpc->num_pins  = 0;
  Rpc->flags 	 = 0;
  Rpc->p_type    = EVr_CPM;
  Rpc->exec_mode = exec_mode;
  Rpc->x_Pgid    = Rpc -> y_Pgid = Rpc -> d_Pgid = Rpc -> e_Pgid = EV_Pgid::NIL;	
  Rpc -> tr_resource = -1;
  
  /* generate RPC */
  
  p = ((char*) Rpc) + structSize;

  memcpy(p, Igins,    IBuffSize);               p += IBuffSize;
  memcpy(p, Igdat,    DBuffSize);               p += DBuffSize + pad;
  memcpy(p, Dpacm,    Type3BuffSize);           p += Type3BuffSize;
  memcpy(p, TrigBuff, TrigBuffSize);            p += TrigBuffSize;
  memcpy(p, T4Buff,   Type4BuffSize);           p += Type4BuffSize + pad2;
  int partial_load = TRUE;
  memcpy(p, (char*) &partial_load, sizeof(int));

  ev_PT_load_vectors(Rpc, NULL);

}

// Adapted from R15.8.X:  /vobs/src/4gl/class/TIPattern/FX1/FX1_MicroInstr.cxx
void DpmMicroInstruction::DiagnosticLoad(int32* Dpaim, int16* RptCount, 
                                   unsigned8* scopeSync, int NumVecs, int Pid, int Offset)
{
int n;

  if (!Dpaim || !RptCount || !scopeSync) return;

  for (; NumVecs > 0; NumVecs -= n) {
    
    n = NumVecs > EV_VECTOR_BLOCK_SIZE ? EV_VECTOR_BLOCK_SIZE : NumVecs;

    diagLoadOneBlock(Dpaim, RptCount, scopeSync, n, Pid, Offset);

    Dpaim += n; RptCount += n; scopeSync += n; Offset += n;
    }
}

// Send one block thru rpc to tpa server.  All arguments must already have been checked
// for validity!
void DpmMicroInstruction::diagLoadOneBlock(int32* Dpaim, int16* RptCount, 
   unsigned8* scopeSync, int NumVecs, int Pid, int Offset)
{
int16                         InstBuff[EV_VECTOR_BLOCK_SIZE];
char                          TrigBuff[EV_VECTOR_BLOCK_SIZE];
int                           IBuffSize;   
int                           TBuffSize;
int                           trans_num;
struct packet_t*              packet_ptr;
struct ev_pattern_levels_rpc* Rpc;
char*                         p;

  memset(InstBuff, 0, sizeof(InstBuff));

  int32 local_flags = 0;
  for (int vec = 0; vec < NumVecs; vec++) {

    /* RPT micro instruction */

     if ((Dpaim[vec] & EVi_VX6_CPM_RPT_INST) && (RptCount[vec] > 1)) {
                             if(RptCount[vec] == 2047)          // Diagnostics use rpt 2047 for DPMOS bg flag.
                                InstBuff[vec]= 2047;        
                             else
                                InstBuff[vec] = XS_DpmMicroInstObj::GetRandomRepeat(RptCount[vec] - 1);
     }
    /* SHD micro instruction 
       This bit position in recognized by file ev_pt_load.cxx in function 
       ev_pt_load_uinst (). Changing the position of this bit requires a similar update 
       down there. */

    else if (Dpaim[vec] & EVi_VX6_DPM_SHD){
                              local_flags |= evP_ScanBlock;
			      InstBuff[vec] = XS_DpmMicroInstObj::GetRandomRepeat(RptCount[vec] - 1) | 0x8000; 
    }
    TrigBuff[vec] = scopeSync[vec] | ((Dpaim[vec] & EVi_VX6_DPMTRIG) ? 1 : 0);
    }

  IBuffSize = NumVecs * sizeof(int16);
  TBuffSize = NumVecs * sizeof(char);

  Rpc             = (struct ev_pattern_levels_rpc*)alloca(sizeof(struct ev_pattern_levels_rpc) + IBuffSize + TBuffSize);
  Rpc->data_type  = evP_UINST_DATA_PACKET;	                      /* stuff RPC header */
  Rpc->pid        = Pid;
  Rpc->offset     = Offset;
  Rpc->num_vecs   = NumVecs;
  Rpc->size       = IBuffSize + TBuffSize;
  Rpc->num_pins   = 0;
  Rpc->flags 	  = local_flags;
  Rpc->p_type     = EVr_DPM;
  Rpc->exec_mode  = Rpc->x_Pgid = Rpc->y_Pgid = Rpc->d_Pgid = Rpc->e_Pgid = EV_Pgid::NIL;
  Rpc -> tr_resource = -1;

  p = (char*) Rpc + sizeof(struct ev_pattern_levels_rpc);

  memcpy(p, InstBuff, IBuffSize); p += IBuffSize; memcpy(p, TrigBuff, TBuffSize);

  ev_PT_load_vectors(Rpc, NULL);
}

