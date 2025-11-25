//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmDebugInfo.hxx
// Created: Apr 04, 2000 (was split out of Shmptr.hxx by Gary Telgren)
// Description:
//   The ev_ShmDebugInfo class provides the information necessary to track the
//   location of all shared memory allocations. It is required as an argument to all
//   functions which allocate shared memory and contains the file name, line number
//   and optionally the object type and name of the allocator of a block of shared
//   memory.  
//
//   The following macros are provided to facilitate the API -- one of these macros
//   should be used whenever an ev_ShmDebugInfo argument is required
//     BASE_SHMINFO         -- use this version of the macro if the allocating object
//                             is not itself in shared memory
//     BASE_SHARED_SHMINFO  -- use this version of the macro if the allocating object
//                             is a BaseSharedObject
//     BASE_TYPED_SHMINFO   -- use this version of the macro if the allocating object
//                             is a BaseTypedObject
//     BASE_SYMBOL_SHMINFO  -- use this version of the macro if the allocating object
//                             is a BaseSymbol
//
//   It it important to note that the choice of which of the above macros to use in a
//   given context is NOT based on the type of the object being allocated, but on the
//   type of the object WHICH IS DOING THE ALLOCATION.
//
//   This debug information is always passed in to the functions which allocate
//   shared memory, but is only actually used if ShmDebugInfo (an envdebug feature)
//   is turned on -- that feature sets the enabled flag which is used by the macros
//   described above to determine if actual debug info should be constructed.
//

#ifndef SHMDEBUGINFO_HXX
#define SHMDEBUGINFO_HXX

#include <stdlib.h>
#include <mtplib/ev_type.h>

class BaseTypedObject;
class BaseSymbol;
class shmptr;
class sm_chrptr;

/*************************************************************************
  			class ev_ShmDebugInfo
 *************************************************************************/
class ev_ShmDebugInfo
{
private:
  const char *FileName;
  int Line;
  ev_type ObjectType;
  const char *ObjectName;
  
  static bool Enabled;
  static ev_ShmDebugInfo InfoInstance;

  static const ev_ShmDebugInfo& MakeInfo(const char *fileName, int lineNumber);
  static const ev_ShmDebugInfo& MakeInfo(const char *fileName, int lineNumber,
                                         const BaseTypedObject *bTypeObj);
  static const ev_ShmDebugInfo& MakeInfo(const char *fileName, int lineNumber,
                                         const BaseTypedObject *bTypeObj,
                                         const sm_chrptr &bSymName);
  static const ev_ShmDebugInfo& MakeInfo(const char *fileName, int lineNumber,
                                         ev_type type, const char *name);
  

  static void InternalStoreInfo(const shmptr&, const ev_ShmDebugInfo&);
  static const ev_ShmDebugInfo& InternalFindInfo(const shmptr&, bool remove);
  
public:
  ~ev_ShmDebugInfo() {};

  ev_ShmDebugInfo(const char *fileName, int lineNumber)
    : FileName(fileName), Line(lineNumber), ObjectType(EV_NOTHING), ObjectName(NULL) {}
  ev_ShmDebugInfo(const char *fileName, int lineNumber, ev_type type)
    : FileName(fileName), Line(lineNumber), ObjectType(type), ObjectName(NULL) {}
  ev_ShmDebugInfo(const char *fileName, int lineNumber, ev_type type,
		  const char *name)
    : FileName(fileName), Line(lineNumber), ObjectType(type), ObjectName(name) {}
  ev_ShmDebugInfo(const ev_ShmDebugInfo &debugInfo)
    : FileName(debugInfo.FileName), Line(debugInfo.Line),
      ObjectType(debugInfo.ObjectType), ObjectName(debugInfo.ObjectName) {}

  ev_ShmDebugInfo()
    : FileName(NULL), Line(-1), ObjectType(EV_NOTHING), ObjectName(NULL) {}
  
  static const ev_ShmDebugInfo NIL;

  const char* GetFileName() const { return FileName; }
  int GetLineNumber() const { return Line; }
  const char* GetObjectName() const { return ObjectName; }
  ev_type GetObjectType() const { return ObjectType; }

  void Set(const char *fileName, int lineNumber, ev_type type = EV_NOTHING,
	   const char *name = NULL)
  { FileName = fileName; Line = lineNumber; ObjectType = type; ObjectName = name; }

  static const ev_ShmDebugInfo& GetInfo(const char *fileName, int lineNumber);
  static const ev_ShmDebugInfo& GetInfo(const char *fileName, int lineNumber,
					const BaseTypedObject *bTypeObj);
  static const ev_ShmDebugInfo& GetInfo(const char *fileName, int lineNumber,
					const BaseTypedObject *bTypeObj,
					const sm_chrptr &bSymName);

  static void SetEnabled();

  static void StoreInfo(const shmptr &s, const ev_ShmDebugInfo &d)
  { if (Enabled) InternalStoreInfo(s,d); }
  
  static const ev_ShmDebugInfo& FindInfo(const shmptr &s, bool remove = false)
  { return Enabled ? InternalFindInfo(s, remove) : ev_ShmDebugInfo::NIL; }
};


// Even though there could be one version of this function with more default args,
// by making two versions, some cases that only have two args will inline -- diana
inline
const ev_ShmDebugInfo& ev_ShmDebugInfo::GetInfo(const char *fileName, int lineNumber)
{
  return (Enabled ? MakeInfo(fileName, lineNumber) : ev_ShmDebugInfo::NIL);
}

inline
const ev_ShmDebugInfo& ev_ShmDebugInfo::GetInfo(const char *fileName, int lineNumber,
						const BaseTypedObject *bTypeObj)
{
  return (Enabled ? MakeInfo(fileName, lineNumber, bTypeObj) : ev_ShmDebugInfo::NIL);
}

inline
const ev_ShmDebugInfo& ev_ShmDebugInfo::GetInfo(const char *fileName, int lineNumber,
                                                const BaseTypedObject *bTypeObj,
                                                const sm_chrptr &bSymName)
{
  return (Enabled ? MakeInfo(fileName, lineNumber, bTypeObj, bSymName) : ev_ShmDebugInfo::NIL);
}



// Macros for the shared memory allocators to use to initialize the new info arg
// Diana,11/04 - SA_PAT_COMPILE does not have all of the BaseTypedObject and
// BaseSymbol API in its virtual counterparts - in particular the calls to GetType
// and GetFullName don't compile... so we have to define the macros as NIL there
#if !defined(STAND_ALONE) && !defined(TPA)

#define BASE_SHMINFO ev_ShmDebugInfo::GetInfo(__FILE__, __LINE__)
#define BASE_SHARED_SHMINFO ev_ShmDebugInfo::GetInfo(__FILE__, __LINE__)
#define BASE_TYPED_SHMINFO ev_ShmDebugInfo::GetInfo(__FILE__, __LINE__, this)
#define BASE_SYMBOL_SHMINFO ev_ShmDebugInfo::GetInfo(__FILE__, __LINE__, this, Name)

#else

#define BASE_SHMINFO ev_ShmDebugInfo::NIL
#define BASE_SHARED_SHMINFO ev_ShmDebugInfo::NIL
#define BASE_TYPED_SHMINFO ev_ShmDebugInfo::NIL
#define BASE_SYMBOL_SHMINFO ev_ShmDebugInfo::NIL

#endif



#endif

