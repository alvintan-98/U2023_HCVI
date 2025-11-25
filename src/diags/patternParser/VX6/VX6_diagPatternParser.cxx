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


#include "diagPatternParser.hxx"
#include <diagDspError.hxx>
#include "diagParser.hxx"
#include "VX6_diagPatLex.hxx"
#include <Vx6_MicroInstr.h>



DiagPatternParser* DiagPatternParser::singleton = 0;
DiagTimingParser*  DiagTimingParser ::singleton = 0;



// Local Functions

static DiagPattern* findPattern(NewString* patternName);
static boolean      resolveLabel(PatLabel& label, int currentAddress, int& address, boolean dpacm = FALSE);
static int          startAddrDpmDvm(int address);
static int          stopAddrDpmDvm(int address);
static char*        firstNonWhite(char* p);
static char*        afterComma(char* p);



// Parse pattern file and update forward references.
// Returns the number of errors.


boolean DiagPatternParser::ParseFile(char* file_name) {
int rslt = parsePatternFile(file_name);
    
  if (rslt) rslt = resolveSequenceTableReferences();

  if (rslt) {resolveCpmNextAddresses(); rslt = ResolvePatternLabels();}
  
  if (rslt) rslt = resolveDpmSeqCount();

  return rslt;
  }



//-------------------------------------------------------
// Sets the pattern type, load address and Maximum number pins 
// that this object can contain.
//-------------------------------------------------------

DiagPatternParser::DiagPatternParser(List& SeqList) : seqList(&SeqList)
   {maxPins = PINS_PER_TPA; NextCpmAddress = -1; NextDpmAddress = -1; seqAllocated = FALSE;}

DiagPatternParser::DiagPatternParser() {
    
    maxPins = PINS_PER_TPA; NextCpmAddress = -1; NextDpmAddress = -1; 
    
    seqList = new List; seqAllocated = TRUE;
    }
void DiagPatternParser::SetPatternInfo(int cpm_load_address, 
                                                       int dpm_load_address, int num_pins) {
  maxPins        = num_pins;
  NextCpmAddress = cpm_load_address;
  NextDpmAddress = dpm_load_address;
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

          if (pttrn->dualVectorMode.dpm && desc->startAddress.address & 1) {

            printf("\n\n*********** Start address is an odd vector address for a "
                   "Dpm Pattern in Dual Vector Mode  reference: %s **************\n\n", 
                   **desc->patternName
                   );

            desc->startAddress.address++;
            }
  
          desc->stopCount = pttrn->dualVectorMode.dpm ? pttrn->getDpmDVMStopCount() : 
                            pttrn->type == PatternDesc::DpmType || 
                            pttrn->type == PatternDesc::DpmosType ||
                            pttrn->type == PatternDesc::KapType ? 
                            pttrn->getDpmStopCount() : pttrn->getCpmStopCount();
  
          desc->stopAddress.address = pttrn->loadAddr + pttrn->noRows - 1;

          if (pttrn->dualVectorMode.dpm) {
            
            if (desc->stopAddress.address & 1) desc->stopAddress.address--;

            else printf("\n\n*********** Stop address is an even vector address for a "
                        "Dpm Pattern in Dual Vector Mode  reference: %s **************\n\n", 
                        **desc->patternName
                        );
            }

          else if (pttrn->dualVectorMode.cpm) 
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
                                                            return (DiagPattern*) sym.value;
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

    if (nextType == PatternDesc::DpmType || nextType == PatternDesc::KapType || nextType == PatternDesc::DpmosType) {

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
unsigned              count;
unsigned              nextAddr;

  for (sequence = iter.startLoop(); sequence; sequence = iter.nextNode()) {
    
    PatDescListIterator descIter(sequence->patternDescs);

    for (desc = descIter.startLoop(); desc; desc = descIter.nextNode()) {
      
       if ((desc->type == PatternDesc::DpmType || desc->type == PatternDesc::KapType
            || desc->type == PatternDesc::DpmosType ) && desc->stopCount <= 0) {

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
unsigned            count;

  for (pat = iter.startLoop(); pat; pat = iter.nextNode()) {
      
    if ((pat->type == PatternDesc::DpmType || pat->type == PatternDesc::KapType || pat->type == PatternDesc::DpmosType ) &&
                    pat->loadAddr <= startAddr && startAddr < pat->loadAddr + pat->noRows) {

      if (dpmDualVectorMode < 0) {
        
        dpmDualVectorMode = pat->dualVectorMode.dpm;
        
        if (dpmDualVectorMode) {

          desc->startAddress.address = startAddrDpmDvm(startAddr);

          desc->stopAddress.address  =  stopAddrDpmDvm(stopAddr);
          }
        }

      else if (pat->dualVectorMode.dpm != dpmDualVectorMode) 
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

  name = 0; type = PatternDesc::NilType; loadAddr = -1; dupPins = FALSE; 
    
  stopCount = -1; noRows = 0; microInstruction = 0;
  memset( &dualVectorMode, 0, sizeof( dualVectorMode ));
  dualVectorMode.cpm = dualVectorMode.dpm = FALSE; exec_mode = EVP_ExecuteNormal;
}

// Count the number of cycles executed from the start address to the stop address
// Returns the count and the next address after the pattern or the stop address

unsigned DiagPattern::countCycles(unsigned startAddr, unsigned stopAddr, 
                                                                       unsigned& nextAddr) {
unsigned count;

  if (stopAddr < startAddr) 
    printf("\n\n************** stop address (%u) is before start address (%u)"
               " while counting Dpm or Kap cycles **************\n\n", stopAddr, startAddr);

  count = dualVectorMode.dpm ? countDvmCycles(startAddr, stopAddr, nextAddr) : 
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
unsigned           count;
  
  for (row = iter.startLoop(), rowAddr = loadAddr, count = 0; 
                               row && rowAddr < endAddr; row = iter.nextNode(), rowAddr++) {

    if (rowAddr < startAddr) continue;

    count += ((row->Igins & EVi_VX6_DPM_RPT) && (row->Igdat < 2047)) ? row->Igdat :
             ((row->Igins & EVi_VX6_DPM_RPT) && (row->Igdat == 2047)) ? 0 : 1;      // Do not count DPMOS bg vector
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
unsigned           count;
  
  for (row = iter.startLoop(), rowAddr = loadAddr, count = 0; 
                               row && rowAddr < endAddr; row = iter.nextNode(), rowAddr++) {

    if (rowAddr < startAddr) continue;

    count += (((row->Igins & EVi_VX6_DPM_RPT) && (row->Igdat < 2047)) ||
              ((row->Igins & EVi_VX6_DPM_SHD) && (row->Igdat < 2047))) ? row->Igdat :
              ((row->Igins & EVi_VX6_DPM_RPT) && (row->Igdat == 2047)) ? 0 : 1;      // Do not count DPMOS bg vector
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
unsigned           count;
  
  for (row = iter.startLoop(), rowAddr = loadAddr, count = 0; 
                                       row && rowAddr < endAddr; row = nextRow, rowAddr++) {
    
    nextRow = iter.nextNode();          if (rowAddr & 1 || rowAddr < startAddr) continue;

    if (rowAddr < stopAddr || nextRow) 
                                     count += row->Igins & EVi_VX6_DPM_RPT ? row->Igdat : 1;
    }

  nextAddr = count ? rowAddr : 0; return count;
  }


int DiagPattern::getDpmDVMStopCount() {
PatRowListIterator iter(rowList);
DiagPatternRow*    row;
DiagPatternRow*    nextRow;
int                count;
int                addr;

  if (stopCount < 0) {

    for (row = iter.startLoop(), count = 0, addr = loadAddr; row; row = nextRow, addr++) {

      nextRow = iter.nextNode();          if (addr & 1) continue;

      if (nextRow) count += row->Igins & EVi_VX6_DPM_RPT ? row->Igdat : 1;
      }
    }
  
  return count;
  }



// Count the number of rows in a pattern group including repetitions.  

int DiagPattern::getCpmStopCount() {
PatRowListIterator iter(rowList);
DiagPatternRow*    row;
int                count;
int                igins;

  if (stopCount < 0) {

    for (row = iter.startLoop(), count = 0; row; row = iter.nextNode()) {
      
      igins = row->Igins;

      count += igins == EVi_VX6_CPM_RPT || igins == EVi_VX6_CPM_RPTP ? row->Igdat : 1;
      }
    }
  
  return count;
  }



// Count the number of rows in a Dpm pattern group including repetitions.  

int DiagPattern::getDpmStopCount() {
PatRowListIterator iter(rowList);
DiagPatternRow*    row;
int                count;

  if (stopCount < 0) {

    for (row = iter.startLoop(), count = 0; row; row = iter.nextNode()) {
      
      count += ((row->Igins & EVi_VX6_DPM_RPT) && (row->Igdat < 2047)) ? row->Igdat :
               ((row->Igins & EVi_VX6_DPM_RPT) && (row->Igdat == 2047)) ? 0 : 1;     // Do not count DPMOS bg vector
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
      }
    }
  
  return rslt;
  }


static boolean resolveLabel(PatLabel& label, int currentAddress, int& address, boolean dpacm) {
Symbol sym;

  if (!label.name && !label.dot && !label.offset) return TRUE;

  if (label.dot) {address = currentAddress + label.offset; return TRUE;}

  if (symTbl->find(*label.name, sym) && (sym.attributes & DiagLabelSym)) {
      
    address = sym.value; 
    
    if ((sym.attributes & DiagCpmDualVectorPattern)&& (!dpacm)) address /= 2;

    return TRUE;
    }

  printf("\n\n************ Unable to resolve pattern label: %s **************\n\n",
                                                                              **label.name); 
  return FALSE;
  }


//-------------------------------------------------------
// Constructor, allocate storage for vector data
//-------------------------------------------------------

DiagPatternRow::DiagPatternRow(int num_pins) {

  Igins = 0; Igdat = 0; Dpacm = 0; DpacmAddr = 0; Swc = 0; Sync = 0; Period = 0; 
  
  dproRcd = 0; apgIns = 0; maxPins = num_pins; noEntries = 0; dnldInstr = 0; dproTag = 0;
  
  timeSetAddrs = new Byte[maxPins]; memset(timeSetAddrs, 0, maxPins * sizeof(Byte));
  }


//-------------------------------------------------------
// Destructor - deallocate storage for vector data.
//-------------------------------------------------------

DiagPatternRow::~DiagPatternRow() {delete[] timeSetAddrs;}
 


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

Byte DiagPatternRow::GetTimeSetAddr(int Pin) const 
                                          {return Pin < noEntries ? timeSetAddrs[Pin] : -1;}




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
  
  Size = 64; Increment = 32;                                  // set the size and increment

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

int DiagTimingParser::nextBlock() {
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

int DiagTimingParser::nextStatement() {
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

MicroInstruction::MicroInstruction(BaseMicroInstr* Parser) {

  parser = Parser;
  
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

  parseDnld(microCode, row);

  if (!parser->Validate(*microCode, inst_type, noLabels, labels)) 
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

  row.Igins     = parser->Instr();
  row.Dpacm     = parser->Instr3();
  row.Swc       = parser->Instr4();

  if (inst_type != EVi_NOP) {
    
    // parse the instruction to set the value for Flag and Mode instr. This is 
    // temporary to test the micro instruction processing using the D50 model.
    // A new version of Parse will be made for the NT which returns the category.

    if (inst_type == EVi_OTHER) {parser->Parse(*microCode); row.Igdat = parser->Value();}
  
    // the instruction is rpt, rpt with other, shd or shd with other the count value is 
    // part of the inst_type.

    else row.Igdat = inst_type & EVi_COUNT_MASK;
    }
  
  FreeRefTable(labels, noLabels); return TRUE;
  }



// parse dnld instruction and remove it from the microcode string (the standard uInstruction
// parser does not recognize dnld).

boolean MicroInstruction::parseDnld(NewString& microCode, DiagPatternRow& row) {
char* p = *microCode;
char* q;
int   i;
char  fragment[40];
char* endptr;

  row.dnldInstr = 0; row.dproTag = 0;

  if (!p) return true;

  for (; *(p = firstNonWhite(p)) != 0; p = afterComma(p)) {

    if (!strncasecmp(p, "dnld", 4)) {

      q = afterComma(p+4);

      for (i = 0; p + i < q && i < sizeof(fragment) - 1; i++) 
                                                           {fragment[i] = p[i]; p[i] = ' ';}
      fragment[i] = 0;

      if (fragment[i-1] == ',') fragment[i-1] = 0;

      p = firstNonWhite(&fragment[4]);

      row.dproTag = strtoul(p, &endptr, 16);            if (*endptr) return false;

      row.dnldInstr = 0x4000; 
      
      for (p = strchr(q, 0) - 1; p >= *microCode; p--) 
                                          {if (*p <= ' ' || *p == ',') continue;     break;}
      *++p = 0; break;
      }
    }

  return true;
  }



static char* firstNonWhite(char* p) {if (p) while (*p && *p <= ' ') p++;   return p;}



static char* afterComma(char* p) {
  
  if (p) {while (*p && *p != ',') p++;           if (*p) p++;}
  
  return p;
  }



// Set Pass 2 -- This initializes the class entities for output of the data to the tester.

void MicroInstruction::setPass2(int NoRows) {
int noElem = NoRows + 1;

  noRows    = NoRows;

  instr     = new int32[    noElem];     memset(instr,      0, noElem * sizeof(int32));
  instrData = new int16[    noElem];     memset(instrData,  0, noElem * sizeof(int16));
  dpacmData = new int32[    noElem];     memset(dpacmData,  0, noElem * sizeof(int32));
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
  
  instr[i] = row->GetIginsReg() | row->dnldInstr; instrData[i] = row->GetIgdatReg();

  dpacmData[i] = row->GetDpacmReg() | (0x0fffffff & row->DpacmAddr);

  swcData[i]   = row->Swc | (row->Period & 0xc0);               // Upper two bits of TsCltsa
  }


// Copy Dpm Instructions from the row nod into the arrays

void DpmMicroInstruction::set(int32 /*addr*/, DiagPatternRow* row) {
  
  if (isOverflow()) return;

  instr[n]     = row->GetIginsReg(); instrData[n] = row->GetIgdatReg(); 
  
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



#if 0

void dsptoken(char* token, int lng) {
char buf[512];

  memcpy(buf, token, lng); buf[lng] = 0; printf("%s\n", buf);
  };


void debug(char* stg) {printf("%s\n", stg);}


static unsigned count = 0;


void startCounter() {count = 0;}


void incLine()      {count++; printf("Line Number = %u\n", count);}

#endif
