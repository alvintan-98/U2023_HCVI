// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#include "diagNotPrime13.hxx"


DiagNotPrime13 diagNotPrime13;


static unsigned litData[] = {0xaabbeeff, 0x8899ccdd, 0x00336677, 0x00004455};


bool DiagNotPrime13::loadLiteralTable(unsigned pin)
                       {return DiagDecompress::loadLit(pin, no_elements(litData), litData);}


class DiagNotPrime13Data_0 : public DiagDecompress {

static unsigned decompressLng;                 // Decompress block length in words
static unsigned data[  9];                     // Compressed data

public:

  DiagNotPrime13Data_0() {}
 ~DiagNotPrime13Data_0() {}

  virtual void load(unsigned pin) {DiagDecompress::ld(pin, 9, data, 106496);}
  };


unsigned DiagNotPrime13Data_0::data[9] = {0x2000a001, 0x08100280, 0x90002380, 0x80095002,
                                          0x02a00027, 0x2b800a90, 0xc703b000, 0x5f00b5ff,
                                          0x00b3acbc
                                          };


static DiagDecompress* dataArray[1] = {
        new DiagNotPrime13Data_0
        };


DiagDecompress* DiagNotPrime13::startLoop() {i = 0; return dataArray[0];}


DiagDecompress* DiagNotPrime13::nextNode()
                             {return ++i < end ? dataArray[i % no_elements(dataArray)] : 0;}
