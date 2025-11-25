//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmTraceRecords.hxx
// Created: Jan 27, 2005
// Description:
//   This file contains the base class and subclasses for the trace records used by
//   the two debug features (as of this writing) that produce trace outputs of shared
//   memory events. These are allocation trace records and free trace records. See
//   AllocTrace.hxx/cxx and  FreeListTrace.hxx/cxx for more information on using
//   these debug features.
//   In addition to the trace record classes themselves, the ShmFlushableBuffer
//   template is used to store a fixed number of trace records during runtime and
//   manages the flushing of this buffer to disk when it is full. The
//   ShmTraceRecordBlock template is used to read in a trace file offline for replay,
//   debug and/or analysis of the trace events.
//

#ifndef SHMTRACERECORDS_HXX
#define SHMTRACERECORDS_HXX

#include "../ShmFreeManager.hxx"

#include <string.h>

// ReadData and FlushBuffer need these
// the first is for the mode defines, the second is for the open flag defines, 
// and the last is where the read function prototype is
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

// GetLogPath needs tr_sp

class ShmTraceRecord
{

public:

  enum RecordType
  { NO_RECORD = 0,
    MALLOC = 1,
    FREE = 2,
    FREE_FOR_SPLIT = 3,
    REALLOC_BEFORE = 4,
    REALLOC_AFTER = 5,
    REALLOC_AFTER_IN_PLACE = 6,
    MERGE_PREV = 7,
    MERGE_NEXT = 8
  };
  
private:
  
  RecordType recordType:8;

  unsigned int blockSize:24;

  static const char *typeStrings[];  // this is defined in AllocTrace.cxx
  
public:
  
  ShmTraceRecord() : recordType(NO_RECORD), blockSize(0) { }
  ShmTraceRecord(RecordType rtype, unsigned32 size)
    : recordType(rtype), blockSize(size) { }
  
  ~ShmTraceRecord() { }
  
  RecordType GetRecordType() const { return recordType; }
  const char* GetRecordTypeString() const { return typeStrings[recordType]; }
  
  bool HasType(RecordType t) const { return t == recordType; }

  unsigned32 GetBlockSize() const { return blockSize; }

  void Set(const ShmTraceRecord &rec)
  { recordType = rec.recordType; blockSize = rec.blockSize; }

  void Print(unsigned32 eventNumber);
};


class AllocTraceRecordBlock;

class AllocTraceRecord : public ShmTraceRecord
{
  
  
public:

    struct _addr_ {
      unsigned int key:8;
      unsigned int offset:24;
    };

  AllocTraceRecord() : ShmTraceRecord(), mallocIndex(0) { }
  AllocTraceRecord(RecordType rtype, unsigned32 size, unsigned32 k, unsigned32 off)
    : ShmTraceRecord(rtype, size) { SetAddr(k, off); }
  
  ~AllocTraceRecord() { }

  bool SameAddress(const AllocTraceRecord &rec) const
  { return mallocIndex == rec.mallocIndex; }
  
  void Set(const AllocTraceRecord &rec)
  { ShmTraceRecord::Set(rec); addr.key = rec.addr.key; addr.offset = rec.addr.offset; }

  void SetIndex(unsigned32 i) { mallocIndex = i; }
  void SetAddr(unsigned32 key, unsigned32 offset)
  { addr.key = key; addr.offset = offset; }
  void SetAddr(const shmptr &p) { *((shmptr*)&addr) = p; }
private:

  union {
    _addr_ addr;
    unsigned32 mallocIndex;
  };
};


class ShmFreeManager;
class FreeListTraceRecord : public ShmTraceRecord
{
  
private:

  unsigned32 numFreeBlocks[ShmFreeList::NUM_BLOCK_SIZES];

public:
  
  FreeListTraceRecord() : ShmTraceRecord()
  { memset(numFreeBlocks, 0, sizeof(unsigned32) * ShmFreeList::NUM_BLOCK_SIZES); }

  FreeListTraceRecord(RecordType rtype, unsigned32 size,
                      const ShmFreeManager *freeManager)
    : ShmTraceRecord(rtype, size) { SetFreeListData(freeManager); }

  ~FreeListTraceRecord() { }

  void SetFreeListData(const ShmFreeManager *freeManager);

  // the flushable buffer uses this
  void Set(const FreeListTraceRecord &rec)
  {
    ShmTraceRecord::Set(rec);
    memcpy(numFreeBlocks, rec.numFreeBlocks,
           sizeof(unsigned32) * ShmFreeList::NUM_BLOCK_SIZES);
  }

  unsigned32 GetNumBlocks(int i)
  {
    return (i < ShmFreeList::NUM_BLOCK_SIZES ? numFreeBlocks[i] : 0);
  }
 
  
};


// I expect T to be a subclass of ShmTraceRecord
template <class T> class ShmTraceRecordBlock
{
private:
  T *records;
  unsigned32 numRecords;

  T emptyRecord;
  
  unsigned32 numAlloc;
  unsigned32 numBeforeRealloc;
  unsigned32 numAfterRealloc;
  unsigned32 numAfterReallocInPlace;
  unsigned32 numFree;
  unsigned32 numFreeForSplit;
  unsigned32 numMergePrev;
  unsigned32 numMergeNext;


public:
  ShmTraceRecordBlock(const T& emptyRec)
    : records(NULL), numRecords(0), emptyRecord(emptyRec) { ResetCounts(); }

  void ResetCounts()
  {
    numAlloc = 0;
    numBeforeRealloc = 0;
    numAfterRealloc = 0;
    numAfterReallocInPlace = 0;
    numFree = 0;
    numFreeForSplit = 0;
    numMergePrev = 0;
    numMergeNext = 0;
  }

  bool IncrementCount(ShmTraceRecord::RecordType);

  unsigned32 NumRecords() const { return numRecords; }
  unsigned32 NumAlloc() const { return numAlloc; }
  unsigned32 NumBeforeRealloc() const { return numBeforeRealloc; }
  unsigned32 NumAfterRealloc() const { return numAfterRealloc; }
  unsigned32 NumAfterReallocInPlace() const { return numAfterReallocInPlace; }
  unsigned32 NumFree() const { return numFree; }
  unsigned32 NumFreeForSplit() const { return numFreeForSplit; }
  unsigned32 NumMergePrev() const { return numMergePrev; }
  unsigned32 NumMergeNext() const { return numMergeNext; }

  T& GetRecord(int i)
  { return ( i < numRecords ? records[i] : emptyRecord ); }
  
  T& operator[](int i)
  { return GetRecord(i); }

  
  bool ReadData(const char *fname);

  // returns false if it finds any record types that it does not recognize
  bool CountRecordTypes();
};


template <class T> class ShmFlushableBuffer
{

private:
  // it would be nice if this were configurable on a per instance basis, but I
  // need this to be a fixed size array, i.e. I do not want to allocate it dynamically
  enum BufferSize { BUFFER_SIZE = 250000, MAX_FILENAME = 200 };

  T buffer[BUFFER_SIZE];
  unsigned32 numEntries;

  char fileName[MAX_FILENAME+1];
  
public:
  // pass in file name without the path
  // it will be put in the synchro_sim log directory
  ShmFlushableBuffer(const char *fname);
  ~ShmFlushableBuffer() { }

  void AddEntry(const T&);

  // returns filename that contents were flushed into
  const char* FlushBuffer();
  
  static const char* GetLogPath();
};

/////////////////////////////////////////////////////////////////////////////
// Moved code from ShmTraceTemplates.hxx

template <class T>
bool ShmTraceRecordBlock<T>::ReadData(const char *fname)
{
  bool status = false;

  printf("\nShmTraceRecordBlock::ReadData: reading in the data...\n");

  int fileDesc = open(fname, O_RDONLY);
  if (fileDesc == -1) {
    printf("\nShmTraceRecordBlock::ReadData: cannot open file named: %s", fname);
    return status;
  }

  // get the file size by seeking to the end - then seek back to the beginning
  // note that lseek returns a off_t but read wants a size_t so just use that here too
  size_t fileSize = lseek(fileDesc, 0, SEEK_END);
  lseek(fileDesc, 0, SEEK_SET);

  if ((fileSize % sizeof(T)) != 0) {
    printf("ERROR: File size is not an even multiple of the size \n");
    printf("of our allocation record - aborting the read!!\n");
  }
  else {
    numRecords = fileSize/sizeof(T);
    records = new T[numRecords];
  
    ssize_t bytesRead = read(fileDesc, records, fileSize);

    if (bytesRead == -1  ||  bytesRead != fileSize) {
      printf("Error occured trying to read from file\n");

      // set this to 0 so that we don't even try to process any data
      numRecords = 0;
    }
    else
      status = true;
  }
  close(fileDesc);

  printf("\nShmTraceRecordBlock::ReadData: done reading in the data.\n");

  return status;
}


template <class T>
bool ShmTraceRecordBlock<T>::IncrementCount(ShmTraceRecord::RecordType recType)
{
  switch (recType) {
    case ShmTraceRecord::MALLOC:         numAlloc++; break;

    case ShmTraceRecord::FREE:           numFree++; break;

    case ShmTraceRecord::FREE_FOR_SPLIT: numFreeForSplit++; break;

    case ShmTraceRecord::REALLOC_BEFORE: numBeforeRealloc++; break;

    case ShmTraceRecord::REALLOC_AFTER_IN_PLACE:
      // intentionally do not break so we increment the afterRealloc for these too
      numAfterReallocInPlace++;

    case ShmTraceRecord::REALLOC_AFTER:  numAfterRealloc++; break;

    case ShmTraceRecord::MERGE_PREV: numMergePrev++; break;

    case ShmTraceRecord::MERGE_NEXT: numMergeNext++; break;

    default:
      return false;
  }
  
  return true;
}


template <class T>
bool ShmTraceRecordBlock<T>::CountRecordTypes()
{
  bool goodRecords = true;
  
  ResetCounts();
  for (int i = 0; i < numRecords; i++)
    // returns false if we find any unrecognized record type
    if (!IncrementCount(records[i].GetRecordType()))  goodRecords = false;

  return goodRecords;
}


////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                         template ShmFlushableBuffer
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////


template <class T>
ShmFlushableBuffer<T>::ShmFlushableBuffer(const char *fname)
  : numEntries(0)
{
  // if the filename is null, use this default
  if (fname == NULL  ||  *fname == '\0')
    strcpy(fileName, "ShmTrace.log");
  else {
    // if the filename is too big, just truncate it
    int len = strlen(fname);
    if (len > MAX_FILENAME) len = MAX_FILENAME;
    for (int i = 0; i < len; i++)
      fileName[i] = fname[i];
    fileName[len] = '\0';
  }
}


template <class T>
void ShmFlushableBuffer<T>::AddEntry(const T &t)
{
  if (numEntries == BUFFER_SIZE) {
    FlushBuffer();
    numEntries = 0;
  }
  
  buffer[numEntries++].Set(t);
}


template <class T>
const char* ShmFlushableBuffer<T>::FlushBuffer()
{
  static char* fullFileName = NULL;

  if (numEntries > 0) {
  
    if (fullFileName == NULL) {
      const char *path = GetLogPath();
      fullFileName = new char[strlen(path) + strlen(fileName) + 2];
      strcpy(fullFileName, path);
      strcat(fullFileName, "/");
      strcat(fullFileName, fileName);
    }
  
    int fileDesc = open(fullFileName, O_WRONLY | O_APPEND | O_CREAT,
                        S_IRWXU | S_IRWXG | S_IRWXO); // this is 777
    if (fileDesc == -1)
      printf("ShmFlushableBuffer::FlushBuffer cannot open file named: %s",
             fullFileName);
    else {
      write(fileDesc, &buffer, sizeof(T) * numEntries);
      close(fileDesc);
      numEntries = 0;
    }
    
  }
  
  return fullFileName;
}


// got this from ObjectProcess::get_log_path
template <class T>
const char* ShmFlushableBuffer<T>::GetLogPath()
{
  static char log_pathname[PATH_MAX] = "";
  if (log_pathname && log_pathname[0]) return log_pathname;

  const char* ltxhome                  = getenv( "LTXHOME" );
  const char* tester_dir               = "/testers/";
  const char* tester_name              = tr_sp->tester_name;
  const char* log_directory            = "/log";

  if (ltxhome == 0 || ltxhome[0] == 0) {  // no LTXHOME
    ltxhome    = getenv( "HOME" );
    tester_dir = "/synchro_sim/";
  }

  if (ltxhome == 0 || ltxhome[0] == 0) {  // no HOME
    ltxhome       = "";
    tester_dir    = "";
    tester_name   = "";
    log_directory = "/tmp";
  }
  
  snprintf(log_pathname, PATH_MAX, "%s%s%s%s", ltxhome, tester_dir, tester_name, log_directory);

  if (access(log_pathname, R_OK) == 0) return log_pathname;
  
  sprintf(log_pathname, "/tmp");
  
  return log_pathname;  
}

/////////////////////////////////////////////////////////////////////////////

#endif


