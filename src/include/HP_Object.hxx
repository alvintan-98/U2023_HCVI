////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Lance Serrao
// Module:      HP_Object.hxx
// Created:     Jun 01, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/01/00  ls   Initial implementation by serrao
//              06/01/00  rst  I copy from /vobs/src/4gl_tools/ObjectProcessor,
//                             HandParser.cxx -- need to be in library
//              04/29/08  rst  I need to split into 2 section (one without
//                             BaseSymbol and one with BaseSymbol to be used by
//                             ObjectProcessor/SyntaxCheck)
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/object_load/HP_Object.cxx
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <mtplib/ev_iostream.hxx>

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <string.h>
#include <string>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "mtplib/ev_type.h"
#include "program_data/BaseObject.h"
#include <memory>
// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

// --------------------------
// --------- Object.h  ------
// --------------------------
class HP_ObjectNode {

public:
  HP_ObjectNode();
  virtual ~HP_ObjectNode();

  HP_ObjectNode *GetPrevious() { return Prev;}
  const HP_ObjectNode *GetPrevious() const { return Prev;}
  HP_ObjectNode *GetNext() { return Next;}
  const HP_ObjectNode *GetNext() const { return Next;}

  void SetPrevious(HP_ObjectNode *NewPrev) { Prev = NewPrev;}
  void SetNext(HP_ObjectNode *NewNext) { Next = NewNext;}
  void SetPtr( HP_ObjectNode* the_prev, HP_ObjectNode* the_next )
  {
    Prev = the_prev;
    Next = the_next;
  }

  int GetKeywordIndex() const { return keywordIndex; }
  bool TypeExist() const { return !type.empty();}
  bool StringExist() const { return !body.empty();}

  const std::string& GetFullSyntaxString() const { return fullSyntaxString; }
  void StoreFullSyntaxString(const char* start, int length)
     { fullSyntaxString = std::string(start, length); }

  const std::string& GetNames() const { return names; }
  int GetNumNames() const { return numNames; }
  void StoreNames(const std::string name)
     { names = name; numNames = 1; }

  const std::string& GetType() const { return type; }
  void StoreType(const std::string& typeString, int kwIndex, ev_type the_type)
     { type = typeString; keywordIndex = kwIndex; my_ev_type = the_type; }

  const std::string& GetComment() const { return comment; }
  void StoreComment(const std::string& commentString) { comment = commentString; }

  const std::string& GetBody() const { return body; }
  void StoreBody(const std::string& bodyString) { body = bodyString; }

    const std::string& GetFilename() const { return filename; }
    void               StoreFilename(const std::string& filenameArg) { filename = filenameArg; }

  void SetHasInternalComments() { hasInternalComments = true; }
  bool HasInternalComments() const { return hasInternalComments; }

  std::string GetFullObjectStringWithoutComments() const;

  int GetLineNumber() const { return lineNumber; }
  void SetLineNumber(int line) { lineNumber = line; }

  ev_type GetEvType() const { return my_ev_type; }

  void SetCacheLoaded( bool the_cache ) { my_cache = the_cache; }
  bool IsCacheLoaded( void ) const { return my_cache; }
  const char* LoadType( void ) const { return( my_cache ? "Cache" : "Ascii" ); }

  void CopyInternalStrings();

  void SetProgramDataObject(std::shared_ptr<stgcore::ProgramData::BaseObject> object) { programDataObject.swap(object); }
  const std::shared_ptr<stgcore::ProgramData::BaseObject>& GetProgramDataObject() { return programDataObject; }

protected:

  HP_ObjectNode *Prev;
  HP_ObjectNode *Next;

  std::string type;
  int keywordIndex;   // so I can get the min and max name
  ev_type my_ev_type;

  std::string names;
  int numNames;

  std::string comment;
  std::string body;
  std::string fullSyntaxString; // full string includeing type, name and body
  std::string filename;         // filename this object came from

  int lineNumber;

  std::shared_ptr<stgcore::ProgramData::BaseObject> programDataObject;
  bool hasInternalComments;

      bool     my_cache;
};

// --- Object List class where all the object pointers are stored ---
class HP_ObjectList {

public:
  HP_ObjectList() : LstHead(0), LstTail(0) {}
  ~HP_ObjectList();

  void AddToTail(HP_ObjectNode *node);
  void PrintToAFile(const char *fileName);

      HP_ObjectList* prepend( HP_ObjectList* the_list );  // the list + this
      HP_ObjectList* append( HP_ObjectList* the_list );   // this + the list
      HP_ObjectList* insert( HP_ObjectNode* the_where, HP_ObjectList* the_list );
      HP_ObjectNode* pop( void );               // take out the first element
      HP_ObjectNode* pop_tail( void );          // take out the last element
      HP_ObjectNode* take_out( HP_ObjectNode* the_where );

      bool is_empty( void ) const { return( LstHead == NULL ); }
      void destroy( void );
      int  total_objects( void ) const;
//       const BaseSymbol* find( const char* the_name, ev_type the_type ) const;

  HP_ObjectNode* GetHead() { return LstHead; }
  const HP_ObjectNode* GetHead() const { return LstHead; }


  void SetFirstLine(const std::string& line) { FirstLine = line; }
  const std::string& GetFirstLine() const { return FirstLine; }

  void SetRevision(double revision) { Revision = revision; }
  double GetRevision() const { return Revision; }

  void DisplayCurrentStage( std::ofstream&   os, const char* the_path,
			    const char* the_name,
			    int         the_close = 1,
			    const char* the_ext   = "HPout" ) const;

private:
  HP_ObjectNode *LstHead;
  HP_ObjectNode *LstTail;

      std::string FirstLine;
      double Revision;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const HP_ObjectNode& the_node );
std::ostream& operator<<( std::ostream& os, const HP_ObjectNode* the_node );
std::ostream& operator<<( std::ostream& os, const HP_ObjectList& the_list );
std::ostream& operator<<( std::ostream& os, const HP_ObjectList* the_list );

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

