// Prime13 Memory Diagnostic Data
// This file was produced by the program lzp in the ltxzip directory

// Copyright (C) LTX Corporation 2002


#include "diagAFive.hxx"


DiagAFive diagAFive;


static unsigned litData[] = {0x0000aa55, 0x00000000};


bool DiagAFive::loadLiteralTable(unsigned pin)
                       {return DiagDecompress::loadLit(pin, no_elements(litData), litData);}


class DiagAFiveData_0 : public DiagDecompress {

static unsigned decompressLng;                 // Decompress block length in words
static unsigned data[  4];                     // Compressed data

public:

  DiagAFiveData_0() {}
 ~DiagAFiveData_0() {}

  virtual void load(unsigned pin) {DiagDecompress::ld(pin, 4, data, 16384);}
  };


unsigned DiagAFiveData_0::data[4] = {0x02004000, 0x0f100280, 0xe080fe1f, 0x0067442f};


static DiagDecompress* dataArray[1] = {
                       new DiagAFiveData_0
                       };


DiagDecompress* DiagAFive::startLoop() {i = 0; return dataArray[0];}


DiagDecompress* DiagAFive::nextNode()
                             {return ++i < end ? dataArray[i % no_elements(dataArray)] : 0;}
