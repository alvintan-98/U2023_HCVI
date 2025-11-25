//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_BaseSymbol.cxx
// Created: Jan 12, 2000
// Description:
//
//   This file contains the SAC_BaseObject and SAC_BaseSymbol classes.
//   These classes are used for the stand alone pattern compiler. They
//   provide similar functionality to the BaseSymbol object.

#include <SAPatCompile/SAC_TestProg.hxx>

//==========================================================================================
// SAC_BaseObject
//==========================================================================================


//----------------------------------------------------
//----------------------------------------------------
SAC_BaseObject::
SAC_BaseObject (const char* oname, sac_type otype): bo_type(otype)
  
{
  bo_name = new char[strlen(oname)+1];
  strcpy (bo_name, oname);

  // sumbit the name to the symbol table object.
  SAC_SymbolTable* symbol_table = SAC_TestProg::GetSymbolTable();
  boolean status = symbol_table->Insert(this);
  if (status == FALSE)
    {
      delete[] bo_name;
      bo_name = NULL;
      otype = SAC_NOTHING;
    }
}

//----------------------------------------------------
//----------------------------------------------------
SAC_BaseObject::
~SAC_BaseObject()
  
{
  
  // remove from the symbol table
  SAC_SymbolTable* symbol_table = SAC_TestProg::GetSymbolTable();
  symbol_table->Delete(this);
  delete[] bo_name;
  bo_name = NULL;
}

//----------------------------------------------------
// Create a SAC_BaseSymbol object.
//----------------------------------------------------
SAC_BaseSymbol* SAC_BaseObject::
CastTo_SAC_BaseSymbol()
{
  return NULL;
}


//==========================================================================================
// SAC_BaseSymbol object
//==========================================================================================



//----------------------------------------------------
// Create a SAC_BaseSymbol object.
//----------------------------------------------------
SAC_BaseSymbol::
SAC_BaseSymbol(const char *oname, sac_type otype): 
  SAC_BaseObject(oname, otype),
  AioFileName(NULL),
  AioPathName(NULL),
  AioPathEvc(NULL),
  AioCacheFile(NULL),
  AioSpecialInfo(NULL),
  Comment(NULL)
  
  
{
}

   
//----------------------------------------------------
// Destruct the SAC_BaseSymbol object
//----------------------------------------------------
SAC_BaseSymbol::
~SAC_BaseSymbol()
  
{
  delete[] AioFileName;
  delete[] AioPathName;
  delete[] AioPathEvc;
  delete[] AioCacheFile;
  delete[] AioSpecialInfo;
  delete[] Comment;

}
  

//----------------------------------------------------
// Create a SAC_BaseSymbol object.
//----------------------------------------------------
SAC_BaseSymbol* SAC_BaseSymbol::
CastTo_SAC_BaseSymbol()
{
  return this;
}


  //----------------------------------------------------
// Sets the file name of the ASCII file associated 
// with this object.
//----------------------------------------------------
void SAC_BaseSymbol::
PutAioFileName(const char *file)
  
{
  if (file == NULL)
    {
      delete[] AioFileName;
      AioFileName = NULL;
      return;
    }

  AioFileName = new char[strlen(file)+1];
  strcpy (AioFileName, file);
}

  //----------------------------------------------------
// Sets the path name for the cache (.epf) file associated
// with this object.
//----------------------------------------------------
void SAC_BaseSymbol::
PutAioPathEvc(const char *path)
  
{
  if (path == NULL)
    {
      delete[] AioPathEvc;
      AioPathEvc = NULL;
      return;
    }

  AioPathEvc = new char[strlen(path)+1];
  strcpy (AioPathEvc, path);
}

  //----------------------------------------------------
// Returns the path name for the Cache (.epf) file associated
// with this object.
//----------------------------------------------------
const char* SAC_BaseSymbol::
GetAioPathEvc() const
  
{
  return AioPathEvc;
}
    
//----------------------------------------------------
// Sets the comment text for the ojbect.
//----------------------------------------------------
void SAC_BaseSymbol::
PutComment(char *comment)
  
{
  delete[] Comment;
  Comment = NULL;
  if (comment == NULL)
    {
      return;
    }
  Comment = new char[strlen(comment)+1];
  strcpy (Comment, comment);
}

//----------------------------------------------------
// Returns the comment text for the object.
//----------------------------------------------------
const char* SAC_BaseSymbol::
GetComment()
  
{
  return Comment;
}

void SAC_BaseSymbol::
DebugDump(FILE *, unsigned int, const char*) const
{
}
  



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:






