/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.
class ev_ShmDebugInfo;
class BaseVirtObject;
#include <stdlib.h>
#include <string.h>

class VirtPtr
{
protected:
  void* pointer;

public:

  // Create VirtPtr pointing to NULL
  VirtPtr (): pointer(NULL) {};

  // Create a VirtPtr pointing to v_ptr;
  VirtPtr (void *v_ptr): pointer(v_ptr) {};
  VirtPtr (size_t size, const ev_ShmDebugInfo&): pointer(NULL) { if (size > 0) pointer = ::malloc(size); } // 32_to_64_porting
  VirtPtr (const BaseVirtObject& obj) { pointer = (void*) &obj; }
  constexpr VirtPtr (const VirtPtr &obj) { pointer = obj.pointer; }
  ~VirtPtr () { pointer = NULL; }

  void malloc (size_t size, const ev_ShmDebugInfo&)  { pointer = ::malloc(size); } // 32_to_64_porting
  void free () { ::free (pointer); pointer = NULL; };
  void realloc (size_t size, const ev_ShmDebugInfo& ) { pointer = ::realloc (pointer, size); } // 32_to_64_porting
  void* dref() const { return pointer;} ;
  bool IsNull () const { return (bool)(pointer == NULL); };

  const VirtPtr& operator = (const VirtPtr & ptr) { pointer = ptr.pointer; return *this; }
  void operator = (void* bb) { pointer = bb; }
  int operator == (const VirtPtr & ptr) const { return (pointer == ptr.pointer);}
  int operator != (const VirtPtr & ptr) const { return (pointer != ptr.pointer);}
  int operator == (void* ptr) const { return (pointer == ptr);}
  int operator != (void* ptr) const { return (pointer != ptr);}

  operator void *() { return pointer; };
  operator char *() { return (char*) pointer; }
  void SetNull() { pointer = NULL; }
  void Zap() { pointer = NULL; }
}; // class VirtPtr

extern VirtPtr VPTRNULL;

class VirtChPtr : public VirtPtr {
public:
  char *dref() const			{ return (char*)VirtPtr::dref(); };
  
  VirtChPtr() : VirtPtr(NULL)		{};

  VirtChPtr(size_t sz, const ev_ShmDebugInfo& db) : VirtPtr(sz, db) 	{  if ( sz ) *(dref()) = '\0'; } // 32_to_64_porting
  VirtChPtr( const char *p, const ev_ShmDebugInfo& db);
  
  ~VirtChPtr()				{};
  
  operator char*() const		{ return dref(); }
  const char* GetString() const 	{ return dref(); }
  const char* GetStringSafe() const 	{ return (dref() == NULL) ? "" : dref(); }
  
  void strcpy(const char *p, const ev_ShmDebugInfo& db )
    {
      if (p != pointer)
	{
	  free();
	  if (p != NULL) { malloc((size_t)strlen(p) +1, db); ::strcpy (dref(), p); }//32_to_64_porting
	}
    }
  
  void operator=(const VirtChPtr &p)	{ VirtPtr::operator=((VirtPtr)p); };
  
};
