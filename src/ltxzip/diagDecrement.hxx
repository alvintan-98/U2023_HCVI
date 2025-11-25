// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#ifndef diagDecrement_hxx
#define diagDecrement_hxx


#include "diagDecompress.hxx"


class DiagDecrement : public DecompressType {

public:

  DiagDecrement() : DecompressType(4095) {}
 ~DiagDecrement() {}

  int             noCompressedBlocks() {return 1;}

  bool            loadLiteralTable(unsigned pin);

  DiagDecompress* startLoop();

  DiagDecompress* nextNode();

  void            readCompare(memDiagArgsTpa* args, MemoryRslts* rslts);
  };


extern DiagDecrement diagDecrement;

#endif
