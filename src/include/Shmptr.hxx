//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: Shmptr.hxx
// Created: May 10, 2004
// Description:
//   The shmptr class is the EnVision pointer to objects in shared memory. It
//   provides the API for dref, malloc, realloc and free. 
//
//   The SharedMemory class provides a set of static functions that constitute the
//   public API for mapping and removing shared memory and for accessing shared
//   memory statistics. 
//

#ifndef SHMPTR_HXX
#define SHMPTR_HXX

#include <ShmDebugInfo.hxx>
#include <string_typedefs.hxx>

#if !defined(PHASE_BUILD_PREP) && !defined(STAND_ALONE)

#include <stdio.h>
#include <limits.h>
#include <mtplib/evx_typedefs.hxx>

#endif /* !PHASE_BUILD_PREP */


class ShmHeader;
class BaseSharedObject;

    struct _addr_{
      unsigned int key:8;
      unsigned int offset:24;
    } ;

class shmptr
{
  
private:
  union {
    _addr_ addr;
    unsigned32 address;
  };

  
#if !defined(PHASE_BUILD_PREP) && !defined(STAND_ALONE)

  // I want these shared memory classes to be able to call the Set method
  friend class BaseFreeManager;
  friend class ShmFreeNode;
  friend class ShmFreeNodeList;
  friend class ShmptrHashTableNode;
  friend class ShmValidate;

  void Set(unsigned32 k, unsigned32 off) {  addr.key = k & 0xFF; addr.offset = off & 0xFFFFFF; }
  void Set(const char*);

  void* internal_dref() const; // no checking for key equals 0

  // I don't want any knowledge about the header to be public, 
  // would rather make the ART helpers who need access friends.
  // These 2 are in ShmFreeManager.as_tool.  Both of them need to call Header().
  friend void TestShmFreeManager( int, int );
  friend void TestSplitting( int, int );
      
  static unsigned32 HeaderSize();
  const ShmHeader* ConstHeader() const;
  ShmHeader* Header();
  
  // this function does not assume that this shmptr points to the beginning of the block
  ShmHeader* FindHeader();

  
public:

  // inline the simple ones
  // note that this did cause some things downstream to no longer inline but that
  // was felt to be a better tradeoff
  shmptr() : address(0) { }
  shmptr(const shmptr &p) : address(0) { *this = p; }
  shmptr(const shmptr *p) : address(0) { if (p != NULL) *this = *p; }

  shmptr(int size, const ev_ShmDebugInfo&); // construct the shmptr and allocate it
                                            // with the given size
  
  shmptr(const char *cmd_line_arg); // constructs a shmptr from a cmd line arg
  shmptr(const BaseSharedObject &); // construct a shmptr from a BaseSharedObject

  shmptr(void *v_ptr); // Convert a pointer into a shmptr (SHMNULL if it does not
                       // point into shared memory).

  // Allow creating the shmptr from an unsigned
  // which is what the shmptr uses for storing the key/offset
  explicit shmptr(unsigned32 addr) { address = addr; }

  ~shmptr () { /* if we ever add address counting this needs to decrement it */ }

  // Get the unsigned address value, which can be used in the above constructor
  unsigned32 get_address() const { return address; }


  char *to_cmd_line () const;
  char *to_cmd_line (const char* userPrefix) const;

  void malloc(int size, const ev_ShmDebugInfo&);
  void free();
  void realloc(int size, const ev_ShmDebugInfo&);

  void* dref() const;  // inlined below

  int get_size() const;

  shmptr& operator=(const shmptr &ptr) { address = ptr.address; return *this; }
  
  void operator=(const BaseSharedObject &bb) { *this = shmptr(bb); }
  bool operator==(const shmptr &ptr) const { return address == ptr.address; }
  bool operator!=(const shmptr &ptr) const { return !(*this == ptr); }

  bool IsNull() const;  // inlined below
  
  void SetNull() { address = 0; }
  void Zap() { SetNull(); }
  
  void DebugDump(FILE* fout = stderr, unsigned indent = 0) const;

  // dump this shmptr's ShmHeader but do not assume that this shmptr points 
  // to the beginning of the block
  // return the block size (of the entire block, not just the part after this pointer)
  // and the offset of this shmptr into the block
  void DumpHeader(unsigned32 &blockSize, unsigned32 &blockOffset,
                  EV_RefString *output = NULL);

  // Return the largest shmptr size that can be allocated.
  static int largest_size();

  // Return true if size is less than largest_size().
  static bool mallocable (int size)   { return size < largest_size(); }

  // This is a general hook so I can write ART tests that can access the private data
  void Test();
#endif // !PHASE_BUILD_PREP
};



#if !defined(PHASE_BUILD_PREP) && !defined(STAND_ALONE)


// we want to avoid the overhead of calling the real dref for null shmptrs
// but when running in virtual memory we must always call dref
// these externs are a little ugly, but allowed us to inline the calls below
extern int tr_sw_test_vmemory;
extern const char* VMEMORY;

inline void* shmptr::dref() const
{
  // an address key of zero is sufficient to constitute a null pointer 
  // so long as we are not running in virtual memory
  return( !( VMEMORY || tr_sw_test_vmemory ) && ( addr.key == 0 )
          ? NULL : internal_dref() );
}

inline bool shmptr::IsNull() const
{
  return ( VMEMORY || tr_sw_test_vmemory ? dref() == NULL : addr.key == 0);
}



/*
 * This class provides a set of static functions for mapping and removing shared
 * memory and for accessing shared memory statistics.
 */
class EV_SharedMemory
{
public:

  // Map the segments for this process. 
  // Segments already mapped will not be remapped unless force is true.
  // If shared memory doesn't exist yet this will initialize the managers.
  static void MapAll(bool force = false);

  // Destroy all the shared memory segments
  // Note that this destroys all the segments managed by the ShmSegmentManager, as
  // well as all the segments in the range
  //    SHMEM_BASE(tcid) through (SHMEM_BASE(tcid) + EVX_MAX_KEYS_PER_TCID)
  // If there are segments in this range the caller does not want destroyed, they can
  // be excluded by passing their offsets in this range in exc_array
  static void Destroy(int tcid, int num_exc = 0, int* exc_array = NULL);

  // Return the size of allocated memory.
  static unsigned32 AllocatedMemorySize();

  // Return the shared memory segment size
  static unsigned32 SegmentSize();
  
  // Print the total size of shared memory, the allocated memory and the free memory.
  // The stats are printed to the output string if it is provided, otherwise to stdout
  static void PrintMemoryUsed(EV_RefString *output = NULL);
  
  // In addition to memory usage, print free list stats plus various counters
  // The stats are printed to the output string if it is provided, otherwise to stdout
  static void PrintStats(EV_RefString *output = NULL);
  // Setup/Stop the shared memory allocation stack trace
  static void AllocDumpStack(bool t_exit, bool t_firstRun = false);


  static bool IsMapped();

private:
  static bool memoryIsMapped;
};

#endif // !PHASE_BUILD_PREP

#endif

