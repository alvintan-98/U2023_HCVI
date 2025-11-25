// Memory Diagnostic generation


#ifndef memDiag_hxx
#define memDiag_hxx


#include <dcvStd.hxx>
#include <newString.hxx>
#include <stdio.h>


class MemDiag {

NewString name;
FILE*     lu;

public:

  MemDiag() {lu = 0;}

  void open(const char* fileName);

  void addBlock(unsigned realLng, Byte* buf, unsigned bufLng, unsigned crc);

  void close();

private:

  bool loadGwidfile(const char* fileName);
  void outputGwid();
  void outputHeaderFile();
  void outputBodyFile();
  void outputRingOfClasses();

  #define outputSeq(a) outputSeqf(a, no_elements(a))
  void outputSeqf(const char** seq, int n);
  bool createFile(const char* ext);
  };


#endif

