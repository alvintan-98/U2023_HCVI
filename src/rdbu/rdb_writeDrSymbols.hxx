// Write dr Symbol Table File
// rrvt 2/11/02



#ifndef rdb_writeDrSymbols_hxx
#define rdb_writeDrSymbols_hxx


#include "rdb_parseReg.hxx"
#include "include/dcvStd.hxx"



class DrSymbols {

DrSymbolTable& table;

public:
  DrSymbols() : table(*DrSymbolTable::create()) {}
 ~DrSymbols() {        DrSymbolTable::kill();}

  void write();

private:

  void     writeOneSymbol(dir_entry* p);

  void     outputFlds(DrSymbol& sym, DataPos* data, int noData);
  void     fnFld(DrSymbol& fld, DrSymbol& sym);
  void     fixName(const char* name, const char* reg, char* nm);
  };


inline void writeDrSymbols() {DrSymbols drSymbols; drSymbols.write();}


#endif


