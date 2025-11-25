// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#include "diagPrime13.hxx"


DiagPrime13 diagPrime13;


static unsigned litData[] = {0x55441100, 0x77663322, 0x00cc9988, 0x0000bbaa};


bool DiagPrime13::loadLiteralTable(unsigned pin)
                       {return DiagDecompress::loadLit(pin, no_elements(litData), litData);}


class DiagPrime13Data_0 : public DiagDecompress {

static unsigned decompressLng;                 // Decompress block length in words
static unsigned data[  9];                     // Compressed data

public:

  DiagPrime13Data_0() {}
 ~DiagPrime13Data_0() {}

  virtual void load(unsigned pin) {DiagDecompress::ld(pin, 9, data, 106496);}
  };


unsigned DiagPrime13Data_0::data[9] = {0x2000a001, 0x08100280, 0x90002380, 0x80095002,
                                       0x02a00027, 0x2b800a90, 0xc703b000, 0x5f00b5ff,
                                       0x00b3acbc
                                       };


static DiagDecompress* dataArray[1] = {
                 new DiagPrime13Data_0
                 };


DiagDecompress* DiagPrime13::startLoop() {i = 0; return dataArray[0];}


DiagDecompress* DiagPrime13::nextNode()
                             {return ++i < end ? dataArray[i % no_elements(dataArray)] : 0;}
