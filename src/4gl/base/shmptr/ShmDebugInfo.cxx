//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmDebugInfo.hxx
// Created: Nov 24, 2004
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
//   TYPE OF THE OBJECT WHICH IS DOING THE ALLOCATION.
//
//   This debug information is always passed in to the functions which allocate
//   shared memory, but is only actually used if ShmDebugInfo (an envdebug feature)
//   is turned on -- that feature sets the enabled flag which is used by the macros
//   described above to determine if actual debug info should be constructed.
//

#include <symtab.hxx>

#include "ShmDebug/ShmDebugInfoTable.hxx"


/*
 *  Declare static member variables
 */
bool ev_ShmDebugInfo::Enabled = false;

const ev_ShmDebugInfo ev_ShmDebugInfo::NIL;

ev_ShmDebugInfo ev_ShmDebugInfo::InfoInstance;


/*
 *  MakeInfo functions
 */
inline
const ev_ShmDebugInfo& ev_ShmDebugInfo::MakeInfo(const char *fileName, int lineNumber,
                                                 ev_type type, const char *name)
{
  InfoInstance.Set(fileName, lineNumber, type, name);
  return InfoInstance;
}

const ev_ShmDebugInfo& ev_ShmDebugInfo::MakeInfo(const char *fileName, int lineNumber)
{
  return MakeInfo(fileName, lineNumber, EV_NOTHING, NULL);
}

const ev_ShmDebugInfo& ev_ShmDebugInfo::MakeInfo(const char *fileName, int lineNumber,
                                                 const BaseTypedObject *bTypeObj)
{
  return MakeInfo(fileName, lineNumber,
                  bTypeObj ? bTypeObj->GetType() : EV_NOTHING, NULL);
}

const ev_ShmDebugInfo& ev_ShmDebugInfo::MakeInfo(const char *fileName, int lineNumber,
                                                 const BaseTypedObject *bTypeObj,
                                                 const sm_chrptr &name)
{
  return MakeInfo(fileName, lineNumber,
                  bTypeObj ? bTypeObj->GetType() : EV_NOTHING, name.GetString());
}



/*
 * This is called by the DebugInfo ShmDebugFeature
 */
void ev_ShmDebugInfo::SetEnabled()
{
  Enabled = true;
}



/*
 * Used to store and retrieve the debug info for shared memory arrays
 */
void ev_ShmDebugInfo::InternalStoreInfo(const shmptr &s, const ev_ShmDebugInfo &d)
{
  ShmDebugInfoTable::Instance()->AddDebugInfo(s, d);
}

const ev_ShmDebugInfo& ev_ShmDebugInfo::InternalFindInfo(const shmptr &s, bool remove)
{
  // this function gets called from the array destructors to remove their info from
  // the table - that can happen for static arrays after shared memory is already gone
  //
  // so tell the instance function not to make the table if it doesn't already exist 
  // this is generally sound since we can't have any info if there's no table 
  ShmDebugInfoTable *infoTable = ShmDebugInfoTable::Instance(false);
  
  if (infoTable) 
    return infoTable->FindDebugInfo(s, remove);
  else
    return ev_ShmDebugInfo::NIL;
}

