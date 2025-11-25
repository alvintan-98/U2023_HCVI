// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#ifndef diagPrime13_hxx
#define diagPrime13_hxx


#include "diagDecompress.hxx"


class DiagPrime13 : public DecompressType {

public:

  DiagPrime13() : DecompressType(629) {}
 ~DiagPrime13() {}

  int             noCompressedBlocks() {return 1;}

  bool            loadLiteralTable(unsigned pin);

  DiagDecompress* startLoop();

  DiagDecompress* nextNode();

  void            readCompare(memDiagArgsTpa* args, MemoryRslts* rslts);
  };


extern DiagPrime13 diagPrime13;

#endif
