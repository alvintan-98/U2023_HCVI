// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#include "diagFiveA.hxx"


DiagFiveA diagFiveA;


static unsigned litData[] = {0x000055aa, 0x00000000};


bool DiagFiveA::loadLiteralTable(unsigned pin)
                       {return DiagDecompress::loadLit(pin, no_elements(litData), litData);}


class DiagFiveAData_0 : public DiagDecompress {

static unsigned decompressLng;                 // Decompress block length in words
static unsigned data[  4];                     // Compressed data

public:

  DiagFiveAData_0() {}
 ~DiagFiveAData_0() {}

  virtual void load(unsigned pin) {DiagDecompress::ld(pin, 4, data, 16384);}
  };


unsigned DiagFiveAData_0::data[4] = {0x02004000, 0x0f100280, 0xe080fe1f, 0x0067442f};


static DiagDecompress* dataArray[1] = {
                       new DiagFiveAData_0
                       };


DiagDecompress* DiagFiveA::startLoop() {i = 0; return dataArray[0];}


DiagDecompress* DiagFiveA::nextNode()
                             {return ++i < end ? dataArray[i % no_elements(dataArray)] : 0;}
