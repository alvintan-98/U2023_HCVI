//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_SymbolTable.hxx
// Created: Jan 10, 2000
// Description:
//   
//  This file contains the definition the SAC_SymbolTable class. This 
//  class is used as a replacement for the EVO_SymbolTable class for 
//  use in the stand alone pattern compiler. The object performs symbol
//  lookups based on the symbols name or type. When a symbol is inserted
//  into the table the name is sumbited to the EVD_LookupTable. The
//  symbol table then uses the returned id as an index to the object 
//  array and places a pointer to that object in the table.
//
//  Note:  this object does not duplicate all the features of the EVO_SymbolTable
//         object. It only has the features that are required by the objects used
//         for pattern compile.
//

#ifndef SAC_SYMBOLTABLE_HXX
#define SAC_SYMBOLTABLE_HXX

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#ifndef VIRTPTR_HXX
#include <VirtPtr.h>
#include <stdio.h>
#endif

#if !defined(STATE_MACHINE_HXX)
#include <EVD_StateMachine.hxx>
#endif


class SAC_SymbolTable
{
public:

  // -----------------------------------------------------------
  // Default Constructor for the symbol table object
  // -----------------------------------------------------------
  SAC_SymbolTable();

  // -----------------------------------------------------------
  // Constructor for symbol table object. input_alphabet_size
  // is the max number of characters in the string where there
  // will be no duplicates (if size = 2, AAA and AAB go to the
  // same bucket in the StageMachine).
  // -----------------------------------------------------------
  SAC_SymbolTable(int input_alphabet_size, int realloc_size);

  // -----------------------------------------------------------
  // Destructor for the symbol table object.
  // -----------------------------------------------------------
  ~SAC_SymbolTable();
  
  // -----------------------------------------------------------
  // Insert an object into the symbol table.
  // -----------------------------------------------------------
  boolean Insert(SAC_BaseObject *symbol);

  // -----------------------------------------------------------
  // Find an object of the specified name and type. (if type
  // is SAC_NOTHING, only use the name). Returns a pointer to
  // the SAC_BaseSymbol for this object. If the object is not
  // an SAC_BaseSymbol, NULL will be returned.
  // -----------------------------------------------------------
  SAC_BaseSymbol *FindBaseSymbol(const char *name, sac_type type = SAC_ANY_TYPE);

  // -----------------------------------------------------------
  // Find an object of the specified name and type. (if type
  // is SAC_NOTHING, only use the name). Returns a pointer to
  // the SAC_BaseObject for this object. 
  // -----------------------------------------------------------
  SAC_BaseObject *Find(const char *name, sac_type type = SAC_ANY_TYPE);

  // -----------------------------------------------------------
  // Removes the specified symbol from the table.
  // -----------------------------------------------------------
  void Delete(SAC_BaseObject *symbol);

  // -----------------------------------------------------------
  // Returns the number of symblols that macth the type specified
  // -----------------------------------------------------------
  int GetNumOfNames(sac_type type = SAC_ANY_TYPE);

  // -----------------------------------------------------------
  // Returns a list of names for the symbols which match the type
  // of the symbol that is specicied.
  // -----------------------------------------------------------
  int GetNameList(char **names, int list_len, int stringlen, sac_type type = SAC_ANY_TYPE);

  // -----------------------------------------------------------
  // Displays all the objects of the specified type.
  // -----------------------------------------------------------
  void DebugDumpAll(FILE *out, int indent, sac_type type = SAC_ANY_TYPE);

  // -----------------------------------------------------------
  // Displays the contents of the symbol table object.
  // -----------------------------------------------------------
  void DebugDump(FILE *file = stderr, int indent = 0);

private:
  
  EVD_SymbolLookup LookupTable;
  VirtVPtrArray Objects;

}; // end SAC_SymbolTable


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif



