//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: DebugInfo.cxx
// Created: Dec 16, 2004
// Description:
//    The DebugInfo feature adds a ShmDebugInfoStorage record to the footer of all
//    allocated shared memory blocks. This information tells us exactly where the
//    respective block was allocated from. In addition, setting the DebugInfo "mark"
//    increments the global debug counter which is used to set the DebugCounter in
//    newly allocated blocks. Setting the mark (from either shmem or cex) can be used
//    to determine what new blocks were allocated for a specific Envision event, such
//    as for a single run. The main purpose of the DebugInfo feature is to use it to
//    help find memory leaks. 
//

#include "DebugInfo.hxx"
#include "DbgManagers.hxx"



////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                         class ShmDebugInfoStorage
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

ShmDebugInfoStorage::ShmDebugInfoStorage(const ShmDebugInfoStorage &info)
{
  *this = info;
  InitializeDebugCounter();
}


ShmDebugInfoStorage::ShmDebugInfoStorage(const ev_ShmDebugInfo &info)
{
  *this = info;
  InitializeDebugCounter();
}


void ShmDebugInfoStorage::InitializeDebugCounter()
{
  DebugCounter = DbgManagerData::Instance()->DebugInfoCounter();
}


ShmDebugInfoStorage&
ShmDebugInfoStorage::operator=(const ShmDebugInfoStorage &info)
{
  Line = info.Line;
  DebugCounter = info.DebugCounter;
  ObjectType = info.ObjectType;
  FileNameIndex =  info.FileNameIndex;

  ObjectName = info.ObjectName;   // op= copies the pointer, that's what we want

  return *this;
}


ShmDebugInfoStorage&
ShmDebugInfoStorage::operator=(const ev_ShmDebugInfo &info)
{
  Line = info.GetLineNumber();
  
  InitializeDebugCounter();
  
  ObjectType = info.GetObjectType();

  const char *name = info.GetFileName();
  if (name) {
    int total_len = strlen(name);

    // we want the whole file name + 1 directory above the file name, so we can
    // distinguish the file in ???_motif
    char* file_name = (char*)strrchr(name, '/');
    if (file_name) {
      int len = strlen(file_name);
      if (len < MaxFileName && len < total_len) {
        char*    temp_name =  file_name;
        bool     found     = false;
        unsigned ii        = 1;
        for ( ; ii <= (total_len - len) && !found; ii++)
          if (*(temp_name - ii) == '/')
            found = true;
        if (found)
          file_name = temp_name - ii + 2;
        else file_name = (char*)name;
      }
    }
    else
      file_name = (char*)name;

    // cut off the file_name at 50
    total_len = strlen(file_name);
    if (file_name  &&  total_len > MaxFileName)
      file_name += total_len - MaxFileName + 1;
    
    FileNameIndex = DbgManagerData::Instance()->AddFileName(file_name);
  }
  else
    FileNameIndex = -1;

  // find the name pointer in shared memory
  // note that this could be made a little more efficient by doing the pointer
  // arithmetic to get to the ShmHeader, get the key out of there and call Locate
  // directly with the key - among other things this would require access to the
  // ShmSegmentManager and I don't really have that in this function - I could get
  // the instance from the BaseSegmentManager but then I'd have to cast that to the
  // ShmSegmentManager and I'd rather not do that
  name = info.GetObjectName();
  shmptr namePtr((void*)name);

  // first construct a sm_chrptr from the shmptr and then call sm_chrptr::op=
  // these two functions copy the pointer and not the string which is what we want
  ObjectName = sm_chrptr(namePtr);
  
  return *this;
}


const char* ShmDebugInfoStorage::GetFileName() const
{
  return DbgManagerData::Instance()->GetFileName(FileNameIndex);
}


////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                            class DebugInfoList
//
//            This class is used by the DebugInfo::Report function.
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
class AllocatedDebugInfo {
private:
  const ShmDebugInfoStorage *debugInfo;
  int count;
  int blockSize;
public:
  AllocatedDebugInfo(const ShmDebugInfoStorage &info, int size)
    : debugInfo(&info), count(1), blockSize(size) {}

  bool FileMatches(const ShmDebugInfoStorage &info) const;
  
  bool Matches(const ShmDebugInfoStorage &info, int size) const;
  void Increment() { count++; }

  int GetCount() { return count; }
  
  void Print(EV_RefString&) const;

};


bool AllocatedDebugInfo::FileMatches(const ShmDebugInfoStorage &info) const
{
  // diana - add code to handle NULL filenames
  const char *fileName = info.GetFileName();
  const char *myFileName = debugInfo->GetFileName();

  // if both are null, might as well call that a match
  if (fileName == NULL  &&  myFileName == NULL)
    return true;
  else if (fileName == NULL  ||  myFileName == NULL)
    return false;
  else
    return (strcmp(fileName, myFileName) == 0);
}


bool AllocatedDebugInfo::Matches(const ShmDebugInfoStorage &info, int size) const
{
  if (debugInfo->GetLineNumber() == info.GetLineNumber() &&
      FileMatches(info) &&
      blockSize == size)
    return true;

  return false;
}


void AllocatedDebugInfo::Print(EV_RefString &output) const
{
  const char *fname = debugInfo->GetFileName();
  const char *oname = debugInfo->GetObjectName();
  int line = debugInfo->GetLineNumber();
  ev_type type = debugInfo->GetObjectType();
  const char *typeStr = ev_GetTypeStr(type);

  output.concatSprintf("%d allocation%s of %d bytes ",
                       count, count > 1 ? "s" : "", blockSize);
  if (count > 1)
    output.concatSprintf("(%d bytes) ", count * blockSize);
  output.concatSprintf("from:\n\tFile: %s, Line: %d",
                       fname == NULL || fname[0] == '\0' ? "NO Filename" : fname, line);

  if (typeStr != NULL)
    output.concatSprintf(", Type: %s", typeStr);
  if (oname && oname[0] != '\0')
    output.concatSprintf(", Name: %s", oname);
  output.concatSprintf("\n");
}


//------------------------------------------------------------------------------
// Linked list of AllocatedDebugInfo pointer.
class DebugInfoList
{
public:
  DebugInfoList(const ShmDebugInfoStorage& info, int size)
    : debugInfo(new AllocatedDebugInfo(info, size)),
      next(NULL) {}
  ~DebugInfoList();

  // This will increment the counter if the info already existed in the
  // list.  If it doesn't, we add the info into the list.
  void IncrementORAddInfo(const ShmDebugInfoStorage& info, int size);
  unsigned Print(EV_RefString&) const; // return no. of block allocated

private:
  AllocatedDebugInfo* debugInfo; // the node
  DebugInfoList*      next;
};


DebugInfoList::~DebugInfoList()
{
  DebugInfoList* ptr = next;
  while (ptr) {
    DebugInfoList* temp = ptr->next;
    if (ptr->debugInfo) delete ptr->debugInfo;
    ptr->next = NULL;
    delete ptr;
    ptr = temp;
  }
  if (debugInfo) delete debugInfo;
}


void DebugInfoList::IncrementORAddInfo(const ShmDebugInfoStorage& info, int size)
{
  DebugInfoList* prv = NULL;
  DebugInfoList* ptr = this;
  while (ptr) {
    if (ptr->debugInfo->Matches(info, size)) {
      ptr->debugInfo->Increment();
      return;
    }
    prv = ptr;
    ptr = prv->next;
  }

  prv->next = new DebugInfoList(info, size);
}

unsigned DebugInfoList::Print(EV_RefString &output) const
{
  unsigned num_blk_alloc = 0;
  DebugInfoList* ptr = (DebugInfoList*)this;
  while (ptr) {
    ptr->debugInfo->Print(output);
    num_blk_alloc += ptr->debugInfo->GetCount();
    ptr = ptr->next;
  }
  
  return num_blk_alloc;
}

//------------------------------------------------------------------------------
// a hash table for the DebugInfoList pointer
// Index is gotten from adding all characters from the file name and mod that with
// max which is 10000
class DebugInfoHashTable
{
public:
  DebugInfoHashTable();
  ~DebugInfoHashTable();

  // add the info into the hash table
  void Add(const ShmDebugInfoStorage& info, int size);
  void Print(EV_RefString&);

private:
  int GetIndex(const char* name) const;

  DebugInfoList** table;
  int             max;
};


DebugInfoHashTable::DebugInfoHashTable()
  : table(), max(10000)
{
  table = new DebugInfoList*[max];
  for (int ii = 0; ii < max; ii++)
    table[ii] = NULL;
}


DebugInfoHashTable::~DebugInfoHashTable()
{
  for (int ii = 0; ii < max; ii++)
    if (table[ii]) delete table[ii];
  delete[] table;
  table = NULL;
}


void DebugInfoHashTable::Add(const ShmDebugInfoStorage& info, int size)
{
  int index = GetIndex(info.GetFileName());
  if (index < 0) return;
  if (table[index])
    table[index]->IncrementORAddInfo(info, size);
  else
    table[index] = new DebugInfoList(info, size);
}


void DebugInfoHashTable::Print(EV_RefString &output)
{
  unsigned num_blk_alloc = 0;
  for (int ii = 0; ii < max; ii++)
    if (table[ii])
      num_blk_alloc += table[ii]->Print(output);
  
  output.concatSprintf("\nTotal number of blocks allocated in this mark: %d\n",
                       num_blk_alloc);
}


int DebugInfoHashTable::GetIndex(const char* name) const
{
  // we need to allow for NULL filenames so that we get output
  // 1. for arrays that don't have any info
  //    -- remember that for arrays, if the array itself is not in shared memory,
  //    then we won't have a key for storing its debug info, and when we try to find
  //    it we'll get NIL debug info
  //    -- arrays not in shared memory e.g. there are some Expr local variables
  // 2. for anything that explicitly passes in ShmDebugInfo::NIL
  //    -- some of the arrays that are themselves part of debug features do this
  // so I changed this to return 0 for null names
  if (name == NULL) return 0;
  
  int len = strlen(name);
  unsigned int sum = 0;
  for (int ii = 0; ii < len; ii++)
    sum += (unsigned)name[ii];
  return sum % max;
}



////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                              class DebugInfo
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
const char* DebugInfo::commandName = "ShmDebugInfo";


ENVDebugOptionCallback DebugInfoCallback(DebugInfo::CommandName(),
                                         DebugInfo::MakeFeature,
                                         DebugInfo::Parse,
                                         DebugInfo::Report,
                                         DebugInfo::HelpOptions,
                                         DebugInfo::HelpDescription,
                                         DebugInfo::HelpDetails,
                                         DebugInfo::Status,
                                         DebugInfo::Shutdown,
                                         NULL,
                                         true
                                         );


static DebugInfo *FeatureInstance = NULL;
bool DebugInfo::MakeFeature(ENVDebugOptionData &args)
{
  if (FeatureInstance == NULL)
    FeatureInstance = new DebugInfo();

  return FeatureInstance->Parse(args, OptionStartup);
}

void DebugInfo::Shutdown()
{
  if (FeatureInstance) {
    delete FeatureInstance;
    FeatureInstance = NULL;
  }
}



EV_RefString DebugInfo::HelpOptions()
{
  return "[cacheSize <size> | mark | all | <mark-number> | blocksize | fullsize ]";
}


EV_RefString DebugInfo::HelpDescription()
{
  return "Tracks allocator location for all Shared Memory allocations";
}


EV_RefString DebugInfo::HelpDetails()
{
  EV_RefString cmdName(CommandName());

  EV_RefString defCacheSize;
  defCacheSize.sprintf("%d", ShmDebugInfoTable::ComputeMaxCacheSize());
  
  return ("When this feature is enabled, information is added to all the allocated "
          "shared memory blocks that tracks where the allocation originated "
          "from. This includes file and line number, plus the type and name of the "
          "allocating object when available. Each block also contains an allocation "
          "counter -- this counter begins at one but can be incremented with the "
          "'mark' option described below.\n"
          "Executing the " + cmdName + " command generates a report of all the "
          "current shared memory allocations and where they were allocated from. "
          "This feature can be used to help isolate shared memory leaks. If a leak "
          "is occuring say in a specific test, then the mark can be incremented, the "
          "test can be executed and then the report can be used to find all the "
          "allocations that occured during that test execution.\n" +
          ENVDebugOptionCallback::OptLine +
          ENVDebugOptionCallback::TabChar +
          "cacheSize Use this argument in the setup file to increase or decrease the "
          "size of the DebugInfoTable cache which holds the array info (defaults to "
          + defCacheSize + ")." +
          ENVDebugOptionCallback::OptLine +
          ENVDebugOptionCallback::TabChar +
          "mark The allocation information tracked with each block includes an "
          "allocation counter. Specifying this option increments the counter." +
          ENVDebugOptionCallback::OptLine +
          ENVDebugOptionCallback::TabChar +
          "all By default, only the allocations with the current allocation "
          "counter are included in the allocation report. "
          "Use this option to force the report to include all the allocations." +
          ENVDebugOptionCallback::OptLine +
          ENVDebugOptionCallback::TabChar +
          "<mark-number> If a specific number is given, then the report will include "
          "only those blocks with the specified allocation counter. " +
          ENVDebugOptionCallback::OptLine +
          ENVDebugOptionCallback::TabChar +
          "blocksize Segregate the report by the block size, which excludes the size "
          "of the header and footer." +
          ENVDebugOptionCallback::OptLine +
          ENVDebugOptionCallback::TabChar +
          "fullsize Segregate the report by the full size of the allocated block "
          "including the space occupied by the header and footer."
         );
}


bool DebugInfo::Status( EV_RefString& t_status )
{
  if (FeatureInstance != NULL) {
    t_status.sprintf("on, array info cache size = %d, report by %s", 
                     ShmDebugInfoTable::Instance()->CacheSize(),
                     FeatureInstance->sortByBlockSize ? "block size" : "full size");
    return true;
  }
  else
    return false;
}


DebugInfo::DebugInfo() : incrMark(false), markToReport(1), sortByBlockSize(false)
{
  RegisterFooter(DBG_FT_DBGINFO);
  ev_ShmDebugInfo::SetEnabled();
}


unsigned32 DebugInfo::FooterSize() const
{
  return sizeof(ShmDebugInfoStorage);
}


::byte* DebugInfo::FooterInit(::byte *footerEnd, ShmHeader *hdr,
                            const ev_ShmDebugInfo &dbgInfo)
{
  ::byte *newFooterEnd = FooterLocate(hdr, footerEnd);

  ShmDebugInfoStorage *storage = (ShmDebugInfoStorage*)newFooterEnd;

  *storage = dbgInfo;
  
  return newFooterEnd;
}


::byte* DebugInfo::FooterLocate(const ShmHeader *, ::byte *prevEnd) const
{
  return prevEnd - FooterSize();
}



bool DebugInfo::Parse(ENVDebugOptionData &optionData,
                      ENVDebugOptionParseMode parseMode)
{
  bool status = true;

  bool haveCacheSize = false;
  signed int cSize = -1;
  
  bool haveMark = false;
  bool haveCount = false;
  signed int count = -1;
  
  const char *arg = optionData.GetArg();
  if (arg) {
    if (strcmp(arg, "cacheSize") == 0) {
      arg = optionData.NextArg();
      cSize = strtol(arg, NULL, 10);
      if (cSize > 0)
        haveCacheSize = true;
    }
    else if (strcmp(arg, "mark") == 0)
      haveMark = true;
    else if (strcmp(arg, "all") == 0)
      // leave count at -1 to tell report to mark them all
      haveCount = true;
    else if (strcmp(arg, "blocksize") == 0) {
      if (FeatureInstance)
        FeatureInstance->sortByBlockSize = true;
    }
    else if (strcmp(arg, "fullsize") == 0) {
      if (FeatureInstance)
        FeatureInstance->sortByBlockSize = false;
    }
    else {
      count = strtol(arg, NULL, 10);
      if (count > 0)
        haveCount = true;
    }
  }
  if (haveMark || haveCount || haveCacheSize) {
    if (parseMode == OptionExecute) {
      if (FeatureInstance) {
        if (haveCacheSize)
          optionData.AppendError("'cacheSize' can only be given in the Setup file.");
        else if (haveMark)
          FeatureInstance->incrMark = true;
        else
          FeatureInstance->markToReport = count;
      }
      else {
        optionData.AppendError("Cannot process debug info argument, ");
        optionData.AppendError(" cannot locate the DebugInfo Instance");
        status = false;
      }
    }
    else if (parseMode == OptionStartup) {
      if (haveCacheSize)
        ShmDebugInfoTable::Instance()->CacheSize((unsigned32)cSize);
      else if (haveMark)
        optionData.AppendError("'mark' ");
      else
        optionData.AppendError("an integer ");
      optionData.AppendError("is not a valid Startup option to ");
      optionData.AppendError(CommandName());
      status = false;
    }
    // else OptionSyntaxCheck ok
    
    optionData.IncArg();
  }
  
  return status;
}


bool DebugInfo::Report(ENVDebugOptionData &optionData)
{
  EV_RefString output;

  // if the feature is not enabled, this prints the error message for us
  bool enabled =
    ShmDebugFeature::IsEnabled(CommandName(), &output, "debug info");
  if (!enabled) {
    optionData.AppendError(output);
    return false;
  }
  if (FeatureInstance == NULL) {
    optionData.AppendError("Cannot locate the DebugInfo Instance");
    return false;
  }

  // set this to the current counter before we parse
  // if it was passed as an argument, Parse will update it
  FeatureInstance->markToReport = DbgManagerData::Instance()->DebugInfoCounter();
  
  Parse(optionData, OptionExecute);

  if (FeatureInstance->incrMark) {
    output.sprintf("\nCurrent Counter : %d\n",
                   DbgManagerData::Instance()->IncrementDebugInfoCounter());
    optionData.AppendReport(output);
    FeatureInstance->incrMark = false;
    return true;
  }
  

  // traverse shared memory and collect all the allocations for the requested counter
  int curCounter = FeatureInstance->markToReport;

  DebugInfoHashTable infoHashTable;
  int allocatedBytes = 0;

  ShmBlockIterator iter(SegmentManager(), ShmBlockIterator::AllocatedBlocks);
  for (ShmHeader *hdr = iter.Block(); hdr != NULL; ++iter, hdr = iter.Block()) {

    ShmDebugInfoStorage *debugInfo =
      (ShmDebugInfoStorage *)ShmDebugFeature::FooterLocate(hdr, DBG_FT_DBGINFO);

    // if counter is -1, that means report all allocations
    if (curCounter == -1  ||  debugInfo->GetDebugCounter() == curCounter) {
      int bsize = hdr->GetFullSize();
      if (FeatureInstance->sortByBlockSize)
        bsize = hdr->GetBlockSize();
      allocatedBytes += bsize;
      infoHashTable.Add( *debugInfo, bsize );
    }
  }

  // now print the report
  if (curCounter == -1)
    output.concatSprintf("\n\nMark : All Marks\n");
  else
    output.concatSprintf("\n\nMark : %d\n", curCounter);
  
  infoHashTable.Print(output);
  output.concatSprintf("\nTotal number of bytes allocated in this mark: %d\n",
                       allocatedBytes);

  unsigned32 debugNodeCacheSize = ShmDebugInfoTable::Instance()->CacheSize();
  output.concatSprintf("\nInfo Table Cache Size: %d\n",
                       debugNodeCacheSize);

  unsigned32 totalRequests = ShmDebugInfoTable::Instance()->TotalInsertsRequested();
  output.concatSprintf("Total number of arrays created (in the entire session): %d\n",
                       totalRequests);

  unsigned32 totalNotInShmem = ShmDebugInfoTable::Instance()->TotalNotInShmem();
  output.concatSprintf("Of those %d could not be stored (not in shmem)\n",
                       totalNotInShmem);

  unsigned32 totalStored = ShmDebugInfoTable::Instance()->TotalInfoPresentlyStored();
  output.concatSprintf("Total info presently stored: %d\n", totalStored);

  unsigned32 emptySlots = ShmDebugInfoTable::Instance()->NumEmptySlots();
  output.concatSprintf("Number of empty slots: %d\n", emptySlots);

  unsigned32 debugNodeCacheOverflow = ShmDebugInfoTable::Instance()->CacheOverflow();
  if (debugNodeCacheOverflow > 0)
    output.concatSprintf
      ("\nThe DebugInfo cache was not big enough, %d more slots were needed\n",
       debugNodeCacheOverflow);

  unsigned32 fileCollisions = DbgManagerData::Instance()->NumFileNameCollisions();
  output.concatSprintf("There were %u collisions in the file name hash table\n",
                       fileCollisions);

  optionData.AppendReport(output);
  
  return true;
}



