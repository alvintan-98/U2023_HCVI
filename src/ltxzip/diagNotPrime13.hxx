// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#ifndef diagNotPrime13_hxx
#define diagNotPrime13_hxx


#include "diagDecompress.hxx"


class DiagNotPrime13 : public DecompressType {

public:

  DiagNotPrime13() : DecompressType(629) {}
 ~DiagNotPrime13() {}

  int             noCompressedBlocks() {return 1;}

  bool            loadLiteralTable(unsigned pin);

  DiagDecompress* startLoop();

  DiagDecompress* nextNode();

  void            readCompare(memDiagArgsTpa* args, MemoryRslts* rslts);
  };


extern DiagNotPrime13 diagNotPrime13;

#endif
