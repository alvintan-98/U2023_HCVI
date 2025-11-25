// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: RR Van Tuyl
// Module: diagSequence
// Created: October 2001
// Description: Provides an interface between the Yacc++ parser and the diagnostic pattern
//              loader for the Vx4 sequence table information.


#ifndef diagSequence_hxx
#define diagSequence_hxx


#include "EV_Attr.hxx"
#include "list.hxx"
#include "include/strm.hxx"
#include "newString.hxx"
#include <stddef.h>



// Position specified by either an absolute address or a label name (which may be undefined
// at time of parsing.

struct Position {
NewString label;
int       address;

  Position() {address = -1;}
 ~Position() {}

  void init() {address = -1; label.Init();}

  boolean resolve(int& attributes);                 // Returns attributes of symbol, if any
  };


// Count and optional position
// count default value is negative meaning it has not been set by parser.
// p's default values as defined above as the address is negative which means that parser 
// has not set the values.

struct CntPosition {

int      count;
Position p;

  CntPosition() {count = -1;}
 ~CntPosition() {}

  void init() {count = -1; p.init();}

  boolean resolve(int& attributes) {return p.resolve(attributes);}        // Forward call
  };


struct PatternDesc : public Node {

  enum Type {NilType, CpmType, CpmKType, DpmType, DpmosType, KapType, ApgType, ApgKType, iLdaType,
             CpmMSDType, DpmMSDType, DSPSendDataType, RegSendDataType };

NewString* patternName;                                         // Pattern Name if not empty

Type       type;
Position   startAddress;
Position   stopAddress;
int        stopCount;
Position   nextStartAddr;
Position   nextStopAddr;

  PatternDesc();
  ~PatternDesc() {delete patternName;}

  Node* clone() {return 0;}
  };





struct Sequence : public Node {

// Stop Mode values correspond to enum position value --- Do Not Change Order --- Please!!!

enum StopMode {NilStopMode, StopOnAddressMode, StopOnCountMode, StopOnAddrPlusCntMode};
enum SeqPatSelectMode { DiagSeqNormal, DiagSeqDSPandReg, DiagSeqRegAndDPM };

NewString*       name;
int              loadAddress;
SeqPatSelectMode diagPatSelMode;
CntPosition      stopMode;
CntPosition      fctTrig;
CntPosition      ifMode;
CntPosition      dpsTrig;

List             patternDescs;

  Sequence();
  ~Sequence();
  
  Node* clone() {return 0;}
  };


class PatDescListIterator : public ListIterator {
public:

  PatDescListIterator(List& l) : ListIterator(l) {}

  PatternDesc* startLoop()     {return (PatternDesc*) ListIterator::startLoop();}
                          
  PatternDesc* nextNode()      {return (PatternDesc*) ListIterator::nextNode();}

  PatternDesc* removeCurNode() {return (PatternDesc*) ListIterator::removeCurNode();}
  };

#endif
