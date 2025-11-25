// Write and Read from a memory mapped extensible hashed symbol table
// rrvt 2/11/02



#include "drSymbolTable.hxx"
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


enum {CurrentVersion = 2};


static const char* formatNames[14] = {   "0",    "1",   "2",    "4",
                                   "8",   "16",  "32",   "64",
                                 "128",  "256", "512", "1024",
                                "2048", "NilRegFormat"
                                };



struct DrDescriptor {
unsigned version;
unsigned index;
unsigned noEntries;
unsigned threshold;
unsigned maxEntries;
unsigned maxSymbolLng;
unsigned hashTable;
};


struct Characteristic {
unsigned maxEntries;
unsigned threshold;
};


static Characteristic characteristics[] = {
                              {   3,    2}, {   7,    3}, {  13,    7}, { 31,    18}, 
                              {  61,   36}, { 127,   76}, { 251,  150}, {509,   305},
                              {1021,  612}, {2039, 1223}, {4093, 2455}, {8191, 4914}
                              };


DrSymbolTable* DrSymbolTable::drSymbols = 0;





bool DrSymbolTable::create(const char* name) {
int initialCharacteristicsIndex = 11;
int i;

  strncpy(fileName, name, sizeof(fileName));

  lu = ::open(fileName, O_CREAT | O_RDWR);          if (lu < 0) {lu = 0; return false;}
    
  fchmod(lu, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH);

  mapLng = sizeof(DrDescriptor) + 
                 sizeof(DrSymbol) * characteristics[initialCharacteristicsIndex].maxEntries;

  lseek(lu, mapLng - 1, SEEK_SET); ::write(lu, "", 1);

  base = (char*) mmap(0, mapLng, PROT_READ | PROT_WRITE, MAP_SHARED, lu, 0);

  if (base == MAP_FAILED) {close(lu); lu = 0; return false;}

  desc = (DrDescriptor*) base; desc->noEntries = 0; 
  
  desc->version = CurrentVersion; desc->index = initialCharacteristicsIndex; 
  
  desc->maxEntries = maxEntries = characteristics[desc->index].maxEntries; 
  
  desc->threshold  = characteristics[desc->index].threshold; desc->maxSymbolLng = 0;
  
  desc->hashTable = sizeof(DrDescriptor); table = (DrSymbol*) (desc->hashTable + base);

  for (i = 0; i < maxEntries; i++) *table[i].nameStg = 0;

  return true;
  }



DrSymbolTable::~DrSymbolTable() {

  if (base) munmap(base, mapLng);
  
  if (lu) close(lu);
  }


// Writes symbol to file

void DrSymbolTable::write(DrSymbol& sym) {
unsigned i;
unsigned lng = strlen(sym.nameStg);

  if (desc->noEntries > desc->threshold) expandTable();

  for (i = hash(sym.nameStg); *table[i].nameStg; i = (i + 1) % maxEntries) continue;

  table[i] = sym; desc->noEntries++;

  if (lng > desc->maxSymbolLng) desc->maxSymbolLng = lng;
  }

  
// Find symbol with name and optional qualifier (register name in which field appears) and 
// returns true with reference to symbol.  Will not return an ambiguous name.

bool DrSymbolTable::find(const char* fldName, const char* qualifier, const DrSymbol*& sym) {
int  i;
char nm[SymbolNameLng];
char qual[SymbolNameLng];
bool rslt = true;

  cpLower(fldName, nm);       if (qualifier) cpLower(qualifier, qual);

  for (i = hash(nm); *table[i].nameStg; i = (i + 1) % maxEntries) {

    DrSymbol* p = &table[i];

    if (!strcmp(p->nameStg, nm)) {
      
      if (p->type == DrSymbol::RegSymbol) {if (!qualifier) {sym = p; return true;}}

      else if (p->type == DrSymbol::FldSymbol) {
      
        if (qualifier) {if (!strcmp(p->u.fld.regStg, qual)) {sym = p; return true;}}

        else {

          for (i++; *table[i].nameStg; i = (i + 1) % maxEntries) {
  
            DrSymbol* r = &table[i];

            if (!strcmp(r->nameStg, nm)) {

              if      (r->type == DrSymbol::RegSymbol) {sym = r; return true;}
              
              else if (p->type == DrSymbol::FldSymbol) rslt = false;
              }
            }

          if (rslt) sym = p; 
          return rslt;
          }
        }
      }
    }

  return false;
  }



void DrSymbolTable::expandTable() {
unsigned i;
unsigned newMaxEntries = characteristics[desc->index + 1].maxEntries;
unsigned midPoint = maxEntries;

  ::close(lu); lu = ::open(fileName, O_RDWR);         
  
  if (lu < 0) {printf("Unexpected open error\n"); exit(1);}

  mapLng = sizeof(DrDescriptor) + sizeof(DrSymbol) * newMaxEntries;

  lseek(lu, mapLng - 1, SEEK_SET); ::write(lu, "", 1);

  base = (char*) mmap(0, mapLng, PROT_READ | PROT_WRITE, MAP_SHARED, lu, 0);

  if (base == MAP_FAILED) {printf("Unexpected mapping error\n"); exit(1);}
    
  desc = (DrDescriptor*) base; desc->index++;
  
  desc->maxEntries = maxEntries = characteristics[desc->index].maxEntries; 
  
  desc->threshold  = characteristics[desc->index].threshold; 
  
  table = (DrSymbol*) (desc->hashTable + base);

  for (i = midPoint; i < maxEntries; i++) *table[i].nameStg = 0;

  for (i = 0; i < midPoint; i++) moveEntry(i);

  for(; *table[i].nameStg; i = (i + 1) % maxEntries) moveEntry(i);
  }

  
void DrSymbolTable::moveEntry(unsigned x) 
            {DrSymbol sym = table[x]; *table[x].nameStg = 0; desc->noEntries--; write(sym);}



unsigned DrSymbolTable::hash(char* name) {
unsigned h = 0;
unsigned k;
char     ch;

  while ((ch = *name++) != 0) {
    
    h = (h << 4) + ch;

    if (h & 0xf0000000) {k = h >> 28; h = (h ^ k) & 0x0fffffff;}
    }

  return h % maxEntries;
  }


static const char* formatStgs[] = {"0",  "1",   "2",   "4",   "8",    "16", "32", 
                             "64", "128", "256", "512", "1024", "2048"
                             };

static const char* writeAttrStg[] = {"", "RW", "R ", " W"};


DrSymbol::DrSymbol() {memset(this, 0, sizeof(DrSymbol));}


DrSymbol::DrSymbol(Type typ) {memset(this, 0, sizeof(DrSymbol)); type = typ;}



static unsigned masks[] = {0x00000001, 0x00000003, 0x00000007, 0x0000000f,
                  0x0000001f, 0x0000003f, 0x0000007f, 0x000000ff,
                  0x000001ff, 0x000003ff, 0x000007ff, 0x00000fff,
                  0x00001fff, 0x00003fff, 0x00007fff, 0x0000ffff,
                  0x0001ffff, 0x0003ffff, 0x0007ffff, 0x000fffff,
                  0x001fffff, 0x003fffff, 0x007fffff, 0x00ffffff,
                  0x01ffffff, 0x03ffffff, 0x07ffffff, 0x0fffffff,
                  0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
                  };


// Returns a field or register mask

unsigned DrSymbol::mask() const 
                   {return type == FldSymbol ? masks[u.fld.left - u.fld.right] : regMask();}


// Returns a mask or all fields

unsigned DrSymbol::regMask() const {
const char*     reg;
const char*     fld;
DrSymbolTable*  tbl;
const DrSymbol* f;
unsigned        msk;

  if (type == FldSymbol) return mask();

  if (type != RegSymbol) return 0xFFFFFFFF; //-1;

  reg = name();
  tbl = DrSymbolTable::create();

  for (fld = firstField(), msk = 0; fld && *fld; fld = f->nextField()) {

    if (tbl->find(fld, reg, f) || tbl->find(fld,  0, f)) {
      if      (f->type == FldSymbol) msk |= f->mask() << f->shift();

      else if (f->type == RegSymbol) reg = f->name();
      }

    else {printf("Unable to find field during mask creation for %s:%s\n", reg, fld); break;}
    }

  return msk;
  }



char* cpLower(const char* src, char* dst) {
char  ch;
int   i;

  for (i = 0; *src && i < SymbolNameLng - 1; i++) 
                    {ch = *src++; if ('A' <= ch && ch <= 'Z') ch += 'a' - 'A'; *dst++ = ch;}
  
  *dst = 0; return dst;
  }





static unsigned mask[] = {0x00ff8004, 0x00ff8008, 0x00ff8010, 0x00ff8020, 0x00ff8040,
                          0x00ff8080, 0x00ff8100, 0x00ff8200, 0x00ff8400, 0x00ff8800,
                          0x00ff9000, 0x00ffa000, 0x00ffc000
                          };

static unsigned pinMask[] = {
                          0x00001ff8, 0x00003ff0, 0x00007fe0, 0x00007fc0, 0x00007f80,
                          0x00007f00, 0x00007e00, 0x00007c00, 0x00007800, 0x00007000,
                          0x00006000, 0x00004000, 0x00000000
                          };

