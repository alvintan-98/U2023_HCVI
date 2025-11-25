//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_BaseSymbol.hxx
// Created: Jan 10, 2000
// Description:
// 
//   This file defines the SAC_BaseObject and SAC_BaseSymbol classes.
//   These classes are used for the stand alone pattern compiler. They
//   provide similar functionality to the BaseSymbol object.
//

#ifndef SAC_BASESYMBOL_HXX
#define SAC_BASESYMBOL_HXX

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(BASEVIRTOBJECT_HXX)
#include <BaseVirtObject.hxx>
#endif

#if !defined(_STDIO_H)
#include <stdio.h>
#endif

#if !defined(EV_BUFF_HXX)
#include <EV_Buf.hxx>
#endif

#if !defined(SAC_TYPES_H)
#include <SAPatCompile/sac_types.h>
#endif

class SAC_BaseSymbol;

//================================================================================
// This class is used by the stand alone pattern compiler. All name based
// objects that are used in the pattern compile process are derived from this
// object.
//================================================================================
class SAC_BaseObject  : public BaseVirtObject {
public:
  //----------------------------------------------------
  // Constructor for SAC_BaseObject. Creates the object
  // an puts in into the symbol table. 
  //----------------------------------------------------
  SAC_BaseObject ( const char* oname, sac_type otype);

  //----------------------------------------------------
  // Destructor for SAC_BaseObject. Removes the object from
  // the symbol table.
  //----------------------------------------------------
  virtual ~SAC_BaseObject();


  //----------------------------------------------------
  // Returns the name of the object.
  //----------------------------------------------------
  const char* GetName() const  { return bo_name; }
  
  //----------------------------------------------------
  // Returns the name of the object.
  //----------------------------------------------------
  
  inline const char *GetDisplayName() const
  {
      return GetDisplayName__vtl();
  }
  
  //-----------------------------------------------------
  virtual const char *GetDisplayName__vtl() const { return GetName(); }
  //----------------------------------------------------
  // Returns the type of the object.
  //----------------------------------------------------
  sac_type    GetType() const  { return bo_type; }

  //----------------------------------------------------
  // Checks and makes sure that the ev_type given for an
  // object is a valid one to live in the symbol table 
  //----------------------------------------------------
  static boolean CheckType(sac_type ctype) 
  {
    return ( (ctype > SAC_BEGIN_TYPES && ctype < SAC_END_TYPES) ? TRUE : FALSE); 
  }

  //----------------------------------------------------
  // Checks and makes sure that the ev_type given for an
  // object is a valid one to live in the symbol table 
  //----------------------------------------------------
  boolean CheckType()
  {
	  return ( (bo_type > SAC_BEGIN_TYPES && bo_type < SAC_END_TYPES) ? TRUE: FALSE); 
  }

  void Destruct() { delete this; }

  //----------------------------------------------------
  // Display the contents of the object.
  //----------------------------------------------------
  virtual void DebugDump(FILE *, unsigned int) const {}

protected:

  //----------------------------------------------------
  // Safe downcasting to BaseSymbol object
  //----------------------------------------------------
  virtual SAC_BaseSymbol* CastTo_SAC_BaseSymbol();


private:
  sac_type bo_type;
  char* bo_name;

  friend class SAC_SymbolTable;


};


//================================================================================
// This class defines the base class for enVision objects used in the
// StandAlone pattern compiler. This class replaces the BaseSymbol object
// for the stand alone pattern compiler.
//================================================================================
class SAC_BaseSymbol : public SAC_BaseObject
{
public:
  
  //----------------------------------------------------
  // Create a SAC_BaseSymbol object.
  //----------------------------------------------------
  SAC_BaseSymbol(const char *oname, sac_type otype);


  //----------------------------------------------------
  // Sets the file name of the ASCII file associated 
  // with this object.
  //----------------------------------------------------
  void PutAioFileName(const char *file);

  //----------------------------------------------------
  // Sets the path name for the cache (.epf) file associated
  // with this object.
  //----------------------------------------------------
  void PutAioPathEvc(const char *path);

  //----------------------------------------------------
  // Returns the path name for the Cache (.epf) file associated
  // with this object.
  //----------------------------------------------------
  const char *GetAioPathEvc() const;

    
  //----------------------------------------------------
  // Sets the comment text for the ojbect.
  //----------------------------------------------------
  void PutComment(char *comment);

  //----------------------------------------------------
  // Returns the comment text for the object.
  //----------------------------------------------------
  const char *GetComment();


  //----------------------------------------------------
  // Display the contents of the object.
  //----------------------------------------------------
  virtual void DebugDump(FILE *, unsigned int, const char*) const;

protected:

   
  //----------------------------------------------------
  // Destruct the SAC_BaseSymbol object
  //----------------------------------------------------
  virtual ~SAC_BaseSymbol();

  //----------------------------------------------------
  // Safe downcasting to BaseSymbol object
  //----------------------------------------------------
  virtual SAC_BaseSymbol* CastTo_SAC_BaseSymbol();


private:
  friend class SAC_SymbolTable;

  //----------------------------------------------------
  // To be used in cloning. (not defined)
  //----------------------------------------------------
  SAC_BaseSymbol(const SAC_BaseSymbol&);

  void DebugDump(FILE *, unsigned int) const {}

  char* Comment;	// Something to describe the contents of this object
   
  char* AioFileName;	// file name string found in external reference of object 
  char* AioPathName;	// path name string found in external reference of object 
  char* AioPathEvc;     // path used in posiible cache representation of object 
  char* AioCacheFile;   // cache file name used in external ref
  char* AioSpecialInfo;
  

}; // end BaseSymbol




// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

