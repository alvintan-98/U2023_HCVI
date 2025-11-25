// Memory Diagnostic generation
  
  

#include "memDiag.hxx"
#include "blkHashTable.hxx"
#include "lzp.hxx"
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>


enum {DpmMemorySize = 0x04000000};


static BlkHashTable hashTable;

static unsigned     noGwid;                               // No of Gwid Data Words
static unsigned*    gwid;                                 // Array of qwid data

static unsigned     expansionLng    = 0;                  // No of bytes in each expanded
                                                          // block (aka realLng)
static unsigned     noBlocks        = 0;
static unsigned     noRingTable     = 0;
static unsigned     rover           = 0;
static bool         bounded         = false;
static HashNode*    ringTable[1024];


// Local functions

void outputHexData(unsigned* p, unsigned noWords, unsigned offset, FILE* lu);




void MemDiag::open(const char* fileName) {
char  s[256];
char* p;

  strcpy(s, fileName);

  p = strrchr(s, '.');      if (p) *p = 0;    name = s;     name[0] = toupper(name[0]);

  strcat(s, ".gwid"); loadGwidfile(s);

  noBlocks = 0; noRingTable = 0; rover = 0; bounded = false;
  }


bool MemDiag::loadGwidfile(const char* fileName) {
struct stat s;
unsigned    i;

  if (stat(fileName, &s)) return false;

  noGwid = (s.st_size + 3) / 4; gwid = new unsigned[noGwid];

  lu = fopen(fileName, "r");       if (!lu) return false;

  fread(gwid, s.st_size, 1, lu);

  for (i = s.st_size; i < noGwid*4; i++) gwid[i] = 0;                    // Fill with zeros

  fclose(lu); lu = 0;
  return true;
  }



void MemDiag::close() {outputHeaderFile(); outputBodyFile();}

      
void MemDiag::addBlock(unsigned realLng, Byte* buf, unsigned bufLng, unsigned crc) {
HashNode  target;
Block*    blk = &target.blk;
unsigned  noWords = (bufLng + 3) / 4;
unsigned  i;
HashNode* node;
unsigned* p;

  if      (!expansionLng) expansionLng = realLng;
  else if (realLng != expansionLng) 
                       {printf("Blocks are of unequal size -- algorithm fails\n"); exit(1);}

  blk->realLng = realLng; blk->noWords = noWords; blk->p = (unsigned*) buf; blk->crc = crc;

  for (i = 0; i < 3; i++) buf[bufLng+i] = 0;

  if (hashTable.find(target, node)) {

    rover = rover % noRingTable;

    if (!(*node == *ringTable[rover])) 
                         {printf("add Block algorithm fails for this pattern!\n"); exit(1);}
    
    noBlocks++; bounded = true;
    }

  else if (!bounded) {
    
    node = new HashNode;
    
    blk = &node->blk; blk->realLng = realLng; blk->noWords = noWords; blk->crc = crc;

    blk->p = p = new unsigned[noWords]; memcpy(p, buf, noWords * sizeof(unsigned));

    hashTable.insert(node); ringTable[rover] = node; noRingTable++; noBlocks++;
    }

  else {printf("addBlock algorithm fails on bounded flag\n"); exit(1);}

  rover++;
  }



const char* headerSeq0[] = {
  "// Prime13 Memory Diagnostic Data",
  "// This file was produced by the program lzp in the ltxzip directory",
  "",
  "// Copyright (C) LTX Corporation 2002",
  "",
  ""
  };

const char* headerSeq1[] = {
  "",
  "public:",
  "",
  };


const char* headerSeq2[] = {
  "",
  "  bool            loadLiteralTable(unsigned pin);",
  "",
  "  DiagDecompress* startLoop();",
  "",
  "  DiagDecompress* nextNode();",
  "",
  "  void            readCompare(MemoryDiagArgsTpa* args, MemoryRslts* rslts);",
  "  };"
  };


const char* headerSeq3[] = {
  "",
  "  bool            loadLiteralTable(unsigned pin);",
  "",
  "  DiagDecompress* startLoop();",
  "",
  "  DiagDecompress* nextNode();",
  "",
  "  void            readCompare(memDiagArgsTpa* args, MemoryRslts* rslts);",
  "  };"
  };


void MemDiag::outputHeaderFile() {
char  s[256];

  if (!createFile(".hxx")) return;

  outputSeq(headerSeq0);

  strcpy(s, name); *s = tolower(*s); 

  fprintf(lu, "#ifndef %s_hxx\n#define %s_hxx\n\n\n", s, s);
  fprintf(lu, "#include \"diagDecompress.hxx\"\n\n\n");

  fprintf(lu, "class %s : public DecompressType {\n", *name);

  outputSeq(headerSeq1);

  fprintf(lu, "  %s() : DecompressType(%u) {}\n", *name, DpmMemorySize / expansionLng - 1);
  fprintf(lu, " ~%s() {}\n",           *name);
  
  fprintf(lu, "\n  int             noCompressedBlocks() {return %i;}\n", noRingTable);
  outputSeq(headerSeq3);
  fprintf(lu, "\n\nextern %s %s;\n", *name, s);
  
  fprintf(lu, "\n#endif\n");

  if(lu) fclose(lu);
  lu = 0;
  }



const char* bodySeq0[] = {
  "// Prime13 Memory Diagnostic Data",
  "// This file was produced by the program lzp in the ltxzip directory",
  "",
  "// Copyright (C) LTX Corporation 2002"
  };


void MemDiag::outputBodyFile() {
char  s[256];
unsigned i;
  
  if (!createFile(".cxx")) return;

  outputSeq(bodySeq0);

  strcpy(s, name); *s = tolower(*s); 

  fprintf(lu, "\n\n#include \"%s.hxx\"\n", s);

  fprintf(lu, "\n\n%s %s;\n", *name, s);

  outputGwid();

  for (i = 0; i < noRingTable; i++) ringTable[i]->blk.outputClassDecl(name, i, lu);

  for (i = 0; i < noRingTable; i++) ringTable[i]->blk.outputDataDecl(name, i, lu);

  outputRingOfClasses();

  if(lu) fclose(lu);
  lu = 0;
  }


void MemDiag::outputGwid() {
int offset = 29;

  fprintf(lu, "\n\nstatic unsigned litData[] = {");
  
  outputHexData(gwid, noGwid, offset, lu);

  fprintf(lu, "\n\nbool %s::loadLiteralTable(unsigned pin)\n", *name);
  fprintf(lu, "%*s{return DiagDecompress::loadLit(pin, no_elements(litData), litData);}\n", 
                                                                                    23, "");
  }


void Block::outputClassDecl(const char* name, int i, FILE* lu) {

  fprintf(lu, "\n\nclass %sData_%i : public DiagDecompress {\n\n", name, i);
  fprintf(lu, "static unsigned decompressLng;                 "
                                                   "// Decompress block length in words\n");
  fprintf(lu, "static unsigned data[%3i];                     "
                                                   "// Compressed data\n\n", noWords);
  fprintf(lu, "public:\n\n");
  fprintf(lu, "  %sData_%i() {}\n",   name, i);
  fprintf(lu, " ~%sData_%i() {}\n\n", name, i);
  fprintf(lu, "  virtual void load(unsigned pin) "
                            "{DiagDecompress::ld(pin, %i, data, %i);}\n", noWords, realLng);
  fprintf(lu, "  };\n");
  }


void Block::outputDataDecl( const char* name, int i, FILE* lu) {
int offset = 26 + strlen(name) + width(i) + width(noWords);

  fprintf(lu, "\n\nunsigned %sData_%i::data[%i] = {", name, i, noWords);
  
  outputHexData(p, noWords, offset, lu);
  }


void outputHexData(unsigned* p, unsigned noWords, unsigned offset, FILE* lu) {
unsigned j;

  for (j = 0; j < noWords; j++) {

    if (j) {
      fprintf(lu, ",");   
      if (j % 4 == 0) fprintf(lu, "\n%*s", offset, "");
      else            fprintf(lu, " ");
      }
    
    fprintf(lu, "0x%08x", p[j]);
    }

  if (j <= 4) fprintf(lu, "};\n");
  else        fprintf(lu, "\n%*s};\n", offset, "");
  }



void MemDiag::outputRingOfClasses() {
unsigned j;
int offset = 50 - 3 * strlen(name);

  fprintf(lu, "\n\nstatic DiagDecompress* dataArray[%i] = {", noRingTable);

  for (j = 0; j < noRingTable; j++) {

    if (j) fprintf(lu, ","); 

    if (j % 3 == 0) fprintf(lu, "\n%*s", offset, "");
    else            fprintf(lu, "%*s", 4-width(j-1), "");
    
    fprintf(lu, "new %sData_%i", *name, j);
    }

  fprintf(lu, "\n%*s};\n", offset, "");

  fprintf(lu, "\n\nDiagDecompress* %s::startLoop() {i = 0; return dataArray[0];}\n", *name);
  fprintf(lu, "\n\nDiagDecompress* %s::nextNode()\n", *name);
  fprintf(lu, "%*s{return ++i < end ? dataArray[i %% no_elements(dataArray)] : 0;}\n", 
                                                                                    29, "");
  fprintf(lu, "%s", "\0");
  fprintf(lu, "%s", "\0");
  fprintf(lu, "%s", "\0");
  fprintf(lu, "%s", "\0");
  fprintf(lu, "%s", "\0");

  }


  
void MemDiag::outputSeqf(const char** seq, int n) {
int i;  
  
  for (i = 0; i < n; i++) fprintf(lu, "%s\n", seq[i]);
  }



bool MemDiag::createFile(const char* ext) {
char  s[256];

  strcpy(s, name); *s = tolower(*s); strcat(s, ext); lu = fopen(s, "w");

  return lu != 0;
  }
