// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#ifndef diagFiveA_hxx
#define diagFiveA_hxx


#include "diagDecompress.hxx"


class DiagFiveA : public DecompressType {

public:

  DiagFiveA() : DecompressType(4095) {}
 ~DiagFiveA() {}

  int             noCompressedBlocks() {return 1;}

  bool            loadLiteralTable(unsigned pin);

  DiagDecompress* startLoop();

  DiagDecompress* nextNode();

  void            readCompare(memDiagArgsTpa* args, MemoryRslts* rslts);
  };


extern DiagFiveA diagFiveA;

#endif
