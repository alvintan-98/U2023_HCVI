// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#ifndef diagIncrement_hxx
#define diagIncrement_hxx


#include "diagDecompress.hxx"


class DiagIncrement : public DecompressType {

public:

  DiagIncrement() : DecompressType(4095) {}
 ~DiagIncrement() {}

  int             noCompressedBlocks() {return 1;}

  bool            loadLiteralTable(unsigned pin);

  DiagDecompress* startLoop();

  DiagDecompress* nextNode();

  void            readCompare(memDiagArgsTpa* args, MemoryRslts* rslts);
  };


extern DiagIncrement diagIncrement;

#endif
