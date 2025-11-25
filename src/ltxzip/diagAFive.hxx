// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#ifndef diagAFive_hxx
#define diagAFive_hxx


#include "diagDecompress.hxx"


class DiagAFive : public DecompressType {

public:

  DiagAFive() : DecompressType(4095) {}
 ~DiagAFive() {}

  int             noCompressedBlocks() {return 1;}

  bool            loadLiteralTable(unsigned pin);

  DiagDecompress* startLoop();

  DiagDecompress* nextNode();

  void            readCompare(memDiagArgsTpa* args, MemoryRslts* rslts);
  };


extern DiagAFive diagAFive;

#endif
