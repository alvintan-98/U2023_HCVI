/* Diagnostic Decompression -- Governs all aspects of decompressing a repetitive pattern in 
                               Dpm memory.  The pattern must be prepared to precise 
                               specifications which are indicated below.

	Copyright (C) Trillium A Division of LTX 1988. Allrights reserved.
*/
     

#ifndef diagDecompress_hxx
#define diagDecompress_hxx


#include "dcvStd.hxx"
#include <hwp.h>
#include <memDiagTpaPort.hxx>


class DiagDecompress {

int             reg_count;                          // keep track of which register to write

static unsigned cmpDataAddr[4];                     // Compressed Data Address as loaded
static unsigned noWordsCmpData;                     // No words in compressed data

static unsigned address;
static unsigned nextDelta;                          // Set by load, used by executed to bump
                                                    // address
       unsigned firstWord;
static bool     dpcastWritten;                      // A flag that allows writing to dpcast
                                                    // only once per execution.
public:

  DiagDecompress() {dpcastWritten = false;}
 ~DiagDecompress() {}

  static  void clearApgins();
               
  static  void set(unsigned startAddress) {address = startAddress; dpcastWritten = false;}

  virtual void load(unsigned pin) = 0;
               
          void reload(unsigned pin) {dpcast(); evReg.Write(DPCMP, pin, firstWord);}

  static  bool loadLit(unsigned pin, unsigned noWords, unsigned* litData);
               
  static  void execute();

protected:

  void ld(unsigned pin, unsigned noWords, unsigned* cmpData, unsigned realLng);
  
  void dpcast() 
              {if (!dpcastWritten) {evReg.Write(DPCAST, 0, address); dpcastWritten = true;}}
  };




class DecompressType {

protected:

unsigned       i;
const unsigned end;

public:

  DecompressType(unsigned End) : end(End) {}
 ~DecompressType() {}

  virtual int             noCompressedBlocks()           = 0;

  virtual bool            loadLiteralTable(unsigned pin) = 0;

  virtual DiagDecompress* startLoop()                    = 0;
  virtual DiagDecompress* nextNode()                     = 0;

  virtual void            readCompare(memDiagArgsTpa* args, MemoryRslts* rslts) = 0;
  };


#endif

