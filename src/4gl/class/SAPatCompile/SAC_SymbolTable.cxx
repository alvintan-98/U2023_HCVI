//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_SymbolTable.cxx
// Created: Jan 17, 2000
// Description:
//

#include <SAPatCompile/SAC_SymbolTable.hxx>
#include <stdlib.h>

#define SYMTAB_ALPHABET_SIZE 7

// -----------------------------------------------------------
// Default Constructor for the symbol table object
// -----------------------------------------------------------
SAC_SymbolTable::
SAC_SymbolTable(): 
  LookupTable(SYMTAB_ALPHABET_SIZE, 100), 
  Objects(BASE_SHMINFO, 100, 0)
  
{
}

// -----------------------------------------------------------
// Constructor for symbol table object. input_alphabet_size
// is the max number of characters in the string where there
// will be no duplicates (if size = 2, AAA and AAB go to the
// same bucket in the StageMachine).
// -----------------------------------------------------------
SAC_SymbolTable::
SAC_SymbolTable(int input_alphabet_size, int realloc_size): 
  LookupTable(input_alphabet_size, realloc_size), 
  Objects(BASE_SHMINFO, realloc_size, 0)
  
  
{
}

// -----------------------------------------------------------
// Destructor for the symbol table object.
// -----------------------------------------------------------
SAC_SymbolTable::
~SAC_SymbolTable()
  
{
  // destruct all the objects that are in the symbol table. This will 
  // remove the symbol entry from the symbol table.
  int num_symbols = Objects.LargestDefined() +1;
  for (int sindex = 0; sindex < num_symbols; sindex++)
    {
      SAC_BaseObject* obj = (SAC_BaseObject*)Objects[sindex].dref();
      if (obj != NULL) { 
      obj->Destruct();
    }
}
}
  
// -----------------------------------------------------------
// Insert an object into the symbol table.
// -----------------------------------------------------------
boolean SAC_SymbolTable::
Insert(SAC_BaseObject *symbol)
  
{
  if (symbol == NULL) return FALSE;

  const char* name = symbol->GetName();
  EVD_StateDataId id = LookupTable.Insert(name);
  if (id.Valid())
    {
      int obj_index = (int)id;
      Objects[obj_index] = symbol;
      return TRUE;
    }
  
  return FALSE;
}

// -----------------------------------------------------------
// Find an object of the specified name and type. (if type
// is SAC_NOTHING, only use the name). Returns a pointer to
// the SAC_BaseSymbol for this object. If the object is not
// an SAC_BaseSymbol, NULL will be returned.
// -----------------------------------------------------------
SAC_BaseSymbol* SAC_SymbolTable::
FindBaseSymbol(const char *name, sac_type type)
  
{
  SAC_BaseSymbol* robj = NULL;
  EVD_StateDataId id = LookupTable.Find(name);
  if (id.Valid())
    {
      int index = (int)id;
      SAC_BaseObject* baseobj = (SAC_BaseObject*)Objects[index].dref();
      if (baseobj != NULL && (baseobj->GetType() == type || type == SAC_ANY_TYPE))
	robj = baseobj->CastTo_SAC_BaseSymbol();
    }

return robj;
}

// -----------------------------------------------------------
// Find an object of the specified name and type. (if type
// is SAC_NOTHING, only use the name). Returns a pointer to
// the SAC_BaseObject for this object. 
// -----------------------------------------------------------
SAC_BaseObject* SAC_SymbolTable::
Find(const char *name, sac_type type)
  
{
  SAC_BaseObject* robj = NULL;
  EVD_StateDataId id = LookupTable.Find(name);
  if (id.Valid())
    {
      int index = (int)id;
      SAC_BaseObject* baseobj = (SAC_BaseObject*)Objects[index].dref();
      if (baseobj != NULL && (baseobj->GetType() == type || type == SAC_ANY_TYPE))
	robj = baseobj;
    }

return robj;
}

// -----------------------------------------------------------
// Removes the specified symbol from the table.
// -----------------------------------------------------------
void SAC_SymbolTable::
Delete(SAC_BaseObject *symbol)
  
{
  if (symbol == NULL) return;

  const char* name = symbol->GetName();
  EVD_StateDataId id = LookupTable.Find(name);
  if (id.Valid())
    {
      // remove the object from the symbol table
      int index = (int)id;
      Objects[index] = NULL;

      // delete the name from the symbol table.
      LookupTable.Delete(name);
    }
}

// -----------------------------------------------------------
// Returns the number of symblols that macth the type specified
// -----------------------------------------------------------
int SAC_SymbolTable::
GetNumOfNames(sac_type type)
  
{
  int num_objs = 0;
  
  // search through all the entries to find objects of the
  // specified type.
  int num_symbols = Objects.LargestDefined() +1;
  for (int sindex = 0; sindex < num_symbols; sindex++)
    {
      SAC_BaseObject* obj = (SAC_BaseObject*)Objects[sindex].dref();
      if (obj != NULL && (obj->GetType() == type || type == SAC_ANY_TYPE))
	num_objs++;
    }

return num_objs;
}

#ifdef NEED_C_LINKAGE
extern "C"
{
#endif
  int SAC_CharSort (const void *d1, const void *d2)
  {
     const char *a1 = (const char*) d1;
     const char *a2 = (const char*) d2;
     const char *s1 = (a1 != NULL ? a1 : "");
     const char *s2 = (a2 != NULL ? a2 : "");
     return strcmp (s1, s2);
  } // end CharSort ... 
#ifdef NEED_C_LINKAGE
}
#endif

// -----------------------------------------------------------
// Returns a list of names for the symbols which match the type
// of the symbol that is specicied.
// -----------------------------------------------------------
int SAC_SymbolTable::
GetNameList(char **names, int list_len, int stringlen, sac_type type)
  
{
  int num_objs = 0;
  
  // search through all the entries to find objects of the
  // specified type.
  int num_symbols = Objects.LargestDefined() +1;
  for (int sindex = 0; sindex < num_symbols; sindex++)
    {
      SAC_BaseObject* obj = (SAC_BaseObject*)Objects[sindex].dref();
      if (obj != NULL && (obj->GetType() == type || type == SAC_ANY_TYPE))
	{
	if (num_objs < list_len)
	  {
	    const char* obj_name = obj->GetName();
	    strncpy ( names[num_objs++], obj_name, stringlen);
	  }
	else
	  break;
	}
    }

  if (num_objs > 1)
    qsort ((void *) names, num_objs, sizeof (char*), SAC_CharSort);

return num_objs;
}

// -----------------------------------------------------------
// Displays all the objects of the specified type.
// -----------------------------------------------------------
void SAC_SymbolTable::
DebugDumpAll(FILE *out, int indent, sac_type type)
    
{
  fprintf (out, "%sStart Dump of SAC_SymbolTable type == %d\n", BaseVirtObject::Indent(indent), type);

  int num_objs = 0;
  
  // search through all the entries to find objects of the
  // specified type.
  int num_symbols = Objects.LargestDefined() +1;
  for (int sindex = 0; sindex < num_symbols; sindex++)
    {
      SAC_BaseObject* obj = (SAC_BaseObject*)Objects[sindex].dref();
      if (obj != NULL && (obj->GetType() == type || type == SAC_ANY_TYPE))
	{
	  fprintf (out, "%sSymobl[%d] = \n", BaseVirtObject::Indent(indent), sindex);
	  obj->DebugDump(out, indent+1);
	}
    }
  
  fprintf (out, "%sEnd Dump of SAC_SymbolTable type == %d\n", BaseVirtObject::Indent(indent), type);
  fprintf (out, "\n");
}

// -----------------------------------------------------------
// Displays the contents of the symbol table object.
// -----------------------------------------------------------
void SAC_SymbolTable::
DebugDump(FILE *file, int indent)

{
  fprintf (file, "%sStart Dump of SAC_SymbolTable All Objects\n", BaseVirtObject::Indent(indent));

  int num_objs = 0;
  
  // search through all the entries to find objects of the
  // specified type.
  int num_symbols = Objects.LargestDefined() +1;
  for (int sindex = 0; sindex < num_symbols; sindex++)
    {
      SAC_BaseObject* obj = (SAC_BaseObject*)Objects[sindex].dref();
      fprintf (file, "%sSymobl[%d] = \n", BaseVirtObject::Indent(indent), sindex);
      obj->DebugDump(file, indent+1);
    }
  
  fprintf (file, "%sEnd Dump of SAC_SymbolTable All Objects\n", BaseVirtObject::Indent(indent));
  fprintf (file, "\n");
}
  


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:






