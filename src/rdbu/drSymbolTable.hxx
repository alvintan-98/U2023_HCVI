// Write and Read from a memory mapped extensible hashed symbol table
// rrvt 2/11/02



#ifndef drSymbolTable_hxx
#define drSymbolTable_hxx




enum {SymbolNameLng    = 23,                      // Constraint on rdbu symbol length
      QualifiedNameLng = SymbolNameLng*2 + 5      // Constraint on qualified symbol reg:fld
      };


enum WrtAttr {NilWrtAttr, ReadWrite, ReadOnly, WriteOnly};



enum RegFormat {Format_0,    Format_1,  Format_2,   Format_4,   Format_8,   Format_16,
                Format_32,   Format_64, Format_128, Format_256, Format_512, Format_1024,
                Format_2048, NilRegFormat
                };


char* cpLower(const char* src, char* dst);      // Returns pointer to end of string


struct ScaleX {
double        val;
char          unit;
};



struct DrRegAttr {
unsigned  address;                                  // Hardware address of register
int       noDataFields;                             // Number of Data Fields (not write
                                                    // protect bits)
RegFormat regFormat;                                // Register Format
bool      allPinWrite;                              // if true all Pin operates on this reg
bool      autoIncrement;                            // Auto increment works reg when true.
int       increment;                                // Increment value

int       noAddressFld;                             // Number of address fields for a data
char      addressFld[5][2*SymbolNameLng];           // Address Field for a data register

int       noAltDataReg;                             // Simple list of alternative data reg
char      altDataReg[5][SymbolNameLng];             // associated with register
};



struct DrFldAttr {
char      regStg[SymbolNameLng];                    // Name of register in which field 
                                                    // resides.
WrtAttr   wrtAttr;                                  // Field's Read/Write attribute

int       left;                                     // Left bit number of field (31 is far
                                                    // left bit number)
int       right;                                    // Right bit number of field
unsigned  writeProtected;                           // when non-zero this is a mask that
                                                    // will set the write protect bit 
                                                    // associated with the field
unsigned  protectMask;                              // When writeProtected not zero this is
                                                    // the mask of the protected bits.
int       noScales;                                 // Number of scales
ScaleX    scale[3];                                 // Least significant bit of field when
};                                                  // the field represents a floating pt
                                                    // value.

// Symbol used by dr

class DrSymbol {

char     nameStg[SymbolNameLng];

public:

enum Type {RegSymbol = 0, FldSymbol = 1, NilSymbol};

char     type;

char     nextFieldStg[SymbolNameLng];               // name of next field in register or
                                                    // Register name for which this register
                                                    // is a duplicate
union {
  DrRegAttr reg;
  DrFldAttr fld;
  } u;
  
  DrSymbol();
  DrSymbol(Type typ);

  void        name(const char* Name)    {cpLower(Name, nameStg);}
  const char* name() const              {return nameStg;}

  void        firstField(const char* p) {cpLower(p, nextFieldStg);}
  const char* firstField() const        {return nextFieldStg;}

  void        nextField(const char* p)  {cpLower(p, nextFieldStg);}
  const char* nextField() const         {return nextFieldStg;}
                                        
  void        reg(const char* p)        {cpLower(p, u.fld.regStg);}
  const char* reg() const               {return u.fld.regStg;}

  unsigned    pinIncrement() const {
                unsigned t = type != RegSymbol ? NilRegFormat : 
                                       u.reg.regFormat > 0 ? u.reg.regFormat : NilRegFormat;
                return 1 << (t - 1);
                }

  unsigned    mask() const;                       // Returns field or register mask

  unsigned    regMask() const;                    // Returns a mask or all fields

  unsigned    shift() const {return type == FldSymbol ? u.fld.right : 0;}

  unsigned    prot() const  {return type == FldSymbol ? u.fld.writeProtected : 0;}

  unsigned    protMask() const {return type == FldSymbol ? u.fld.protectMask : 0;}
private:

  friend class DrSymbolTable;
  friend class DrSymbolTableIterator;
  };


struct DrDescriptor;


class DrSymbolTable {

static DrSymbolTable* drSymbols;

char          fileName[128];
int           lu;

char*         base;                                 // Base address of mapped area
unsigned      mapLng;                               // Map length

DrDescriptor* desc;                                 // Descriptor of the hash table in the
                                                    // file.
unsigned      maxEntries;                           // Maximum Number of entries in hash 
                                                    // table -- a prime number
DrSymbol*     table;                                // Pointer to hash table of DrSymbols

int           iterator;                             // Used by findFirst and findNext only

  DrSymbolTable() {lu = 0; base = 0;}

public:

  static DrSymbolTable* create() 
                          {if (!drSymbols) drSymbols = new DrSymbolTable; return drSymbols;}
  static void kill()      {if ( drSymbols) delete drSymbols; drSymbols = 0;}

 ~DrSymbolTable();

  bool    create(const char* name);                       // Create new hash table
  void    write(DrSymbol& sym);                     // Writes symbol to file
  
  // Find symbol with name and optional qualifier (register name in which field appears) and 
  // returns true with ptr to symbol.  Will not return an ambiguous name.
  
  bool find(const char* fldName, const char* qualifier, const DrSymbol*& sym);

private:

  void     expandTable();
  void     moveEntry(unsigned x);
  unsigned hash(char* name);

  friend class DrSymbolTableIterator;
  };



class DrSymbolTableIterator {
DrSymbolTable* drSymbols;
int            i;

public:

  DrSymbolTableIterator() {i = 0; drSymbols = DrSymbolTable::create();}
 ~DrSymbolTableIterator() {}
  };



#endif

