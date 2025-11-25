/*
    Module:  EVf_FlexFile.cxx
    Author:  Ed McLaughlin
      Date:  Feb. 25, 1993
   Purpose:
             This is the front end of the Flexfile utility.

	     5/14/97 GLT removed unused code and modified to support file compession
*/



#include <stdlib.h>
#include <ShmDebugInfo.hxx>
#include <EV_FlexFile.h>
#include <unistd.h>
#include <assert.h>
#include <string.h>
#include <memory.h>
#include <fcntl.h>
#include <signal.h>
#include <tr_error_handler.h>
#include <math.h>

#include "encryption/EncryptionInterface.h"

/* The EVf_OpenMode enum and OpenModes[] must be ordered identically.  */
static const char *OpenModes[] = {"err", "w+", "r+", "r"};

static const char *open_modes[4] =
{ "EVf_NotOpened", "EVf_Create", "EVf_Update", "EVf_ReadOnly" };

static const char *update_modes[4] =
{ "EVf_NoUpdate", "EVf_Immediate", "EVf_Buffered", "EVf_OnClose" };
const char* GetUpdateModeName(EVf_UpdateMode mode) { return update_modes[mode]; };

static const char *write_modes[2] =
{ "EVf_NormalWrite", "EVf_CompressWrite"};


int EVf_FlexFile::write_compressed = FALSE;
int EVf_FlexFile::override_lock = FALSE;
std::vector<int> EVf_FlexFile::fileSectionRevs;
std::vector<int> EVf_FlexFile::releaseSectionRevs;
std::vector<minorRevisionChangeData> EVf_FlexFile::minorRevChangeData;


// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
EVf_FlexFile::EVf_FlexFile (EVf_FileArch arch):
  open_mode (EVf_NotOpened),
  update_mode(EVf_Immediate),
  fp (),
  users_path(),
  file_header(NULL),
  fileio(NULL),
  MainToc(NULL),
  zbuffer(NULL),
  ibuffer(NULL),
  obuffer(NULL),
#if defined(STAND_ALONE)
  free_block_offsets(BASE_SHMINFO),
  free_block_sizes(BASE_SHMINFO),
#else
  free_block_offsets(),
  free_block_sizes(),
#endif // defined(STAND_ALONE)
  total_bytes(0),
  unused_bytes(0),
  last_data_byte(0),
  compression_mode(EVf_InitialMode),
  file_arch(arch),
  releaseMajorRev(0),
  releaseMinorRev(0)
{
  if (arch == EVf_Native)
    {
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN      
      file_arch = EVf_BigEndian;
#else
      file_arch = EVf_LittleEndian;
#endif
    }
  
}

// -----------------------------------------------------------------------------
//    Destructor.  Close the Flexfile if necessary. Delete all new'ed memory.
// -----------------------------------------------------------------------------
EVf_FlexFile::~EVf_FlexFile ()
{
  if (fp)
    CloseFile ();

  if (GetCompressionMode() == EVf_CompressData)
    // cleanup memory from the previous deflate (compress)
    deflateEnd(zbuffer);

    // cleanup memory from the previous inflate (uncompress)
  if (GetCompressionMode() == EVf_DecompressData)
    inflateEnd(zbuffer);

  if(MainToc != NULL)
  {
      delete MainToc;
      MainToc = NULL;
  }
  if(file_header != NULL) 
  {
      delete file_header;
      file_header = NULL;
  }
   if(fileio != NULL)
  {
      delete fileio;
      fileio = NULL;
  }
  if(ibuffer != NULL)
  {
      delete[] ibuffer;
      ibuffer = NULL;
  }
  if(obuffer != NULL)
  {
      delete[] obuffer;
      obuffer = NULL;
  }
  if(zbuffer != NULL)
  {
      delete zbuffer;
      zbuffer = NULL;
  }

  fileSectionRevs.clear();
  releaseSectionRevs.clear();
  minorRevChangeData.clear();
  sectionIdUsed.clear();
}

// ----------------------------------------------------------
// This method is used to override the file locking mechanism
// so a file can be opened for read and write at the same time.
// This should be used with extreme caution.
// ----------------------------------------------------------
void EVf_FlexFile::
OverrideFileLock()
  
{
  override_lock = TRUE;
}



// ---------------------------------------------------------------------------
// Returns a pointer to the main toc if the flex file has been opened.
// ---------------------------------------------------------------------------
EVf_FlexToc* EVf_FlexFile::
GetMainToc()
{
  return MainToc;
}

// -----------------------------------------------------------------------------
//  Open the flex file, modes is (update, create, or readonly), wr_mode specifies
//  whether the file should be written normal or compressed. The method returns 
//  a pointer to the main toc of the file.
// -----------------------------------------------------------------------------
EVf_FlexToc *EVf_FlexFile::
OpenFile (EVf_OpenMode mode,
	  const char * file_name,
	  const char * file_extension)
{
  int stat = 0;      // general status 

  if (file_name == NULL || file_extension == NULL || fp != NULL) return NULL;
  open_mode = mode;
  
  //  Use the "Lock File" mechanism for files to be written. 
  if ((open_mode == EVf_Create || open_mode == EVf_Update) && override_lock == FALSE)
    users_path.SetLockFileMode ();
  else
    users_path.ClearLockFileMode();
  
  //  Open the Flexfile.  It should be in the users path. 
  fp = users_path.OpenFile(mode, file_name, file_extension);

  InitializeRevisionData();
  fileMajorRev = releaseMajorRev;
  fileMinorRev = releaseMinorRev;

  if (fp == NULL)
    return NULL;

  if (mode == EVf_ReadOnly || mode == EVf_Update)
    {
      // create the fileio object, initially create it for Big-Endian CPU. If the
      // file that is being read is not Big-Endian update this object after the
      // type is determined.
      fileio = new EVf_FlexFileIO_BE(fp, this);
    }
  else
    {
      // create the file for the CPU archetecture that was specified in the
      // constructor.
      if (file_arch == EVf_BigEndian)
	fileio = new EVf_FlexFileIO_BE(fp, this);
      else
	fileio = new EVf_FlexFileIO_LE(fp, this);
    }

  // create the file_header object, do not check the revision until we know the
  // file architecture is correct.
  file_header = new EVf_FlexHeader(EVf_WriteNormal, fp, this, file_arch, FALSE, releaseMajorRev, releaseMinorRev);
  int file_header_stat = 0;

  switch (mode) {

  case EVf_ReadOnly:
    {
      SetUpdateMode (EVf_NoUpdate);
      stat = file_header->FlexRead();      // Read the header to determine file type
      if (stat < 0) return NULL;

      file_arch = file_header->GetFileArch();
      if (file_arch == EVf_LittleEndian)
	{
	  // file contains Little-Endian data, recreate the file io object
	  // to read the Little-Endian data.
	  delete fileio;
	  fileio = new EVf_FlexFileIO_LE(fp, this);
	  
	  // reset the fileio object in the file header
	  file_header->SetFlexFileObj(this);
	}
      
      // enable checking the file rev
      file_header->EnableRevCheck();
      // reread the file header now that the file architecture is correct.
      file_header_stat = file_header->FlexRead();      // Read and check header, first time just determine file type
      
      // create input buffer for decompression
      ibuffer = new char[compression_buffer_size];
    }
    break;
    
  case EVf_Update:
    SetUpdateMode (EVf_Immediate);
    stat = file_header->FlexRead();      // Read the header to determine file type
    if (stat < 0) return NULL;

    file_arch = file_header->GetFileArch();
    if (file_arch == EVf_LittleEndian)
      {
	// file contains Little-Endian data, recreate the file io object
	// to read the Little-Endian data.
	delete fileio;
	fileio = new EVf_FlexFileIO_LE(fp, this);

	// reset the fileio object in the file header
	file_header->SetFlexFileObj(this);

      }
    
    // enable checking the file rev
    file_header->EnableRevCheck();
    // reread the file header now that the file architecture is correct.
    file_header_stat = file_header->FlexRead();      // Read and check header, first time just determine file type

    // create input and output buffer for decompression
    ibuffer = new char[compression_buffer_size];
    obuffer = new char[compression_buffer_size];
    break;
    
  case EVf_Create:
    SetUpdateMode (EVf_Immediate);
    
    file_header->InitSectionSize();
    file_header->InitBlockSize();
    stat = file_header->FlexWrite();      // first write is header
    file_header->SetSectionSize(file_header->GetBlockSize());
    IncTotalBytes(file_header->GetSectionSize());      // add header size to total file size
    UpdateLastDataByte();

   // create input and output buffer for decompression
    ibuffer = new char[compression_buffer_size];
    obuffer = new char[compression_buffer_size];
    
    if (stat == FALSE) return NULL;      // If bad header, exit now.
    break;

  default:
  case EVf_NotOpened:
    return NULL;  // error exit
  }

  // create the compression object
  zbuffer = new z_stream;
  memset( zbuffer, 0, sizeof( z_stream ));

  // setup the compression objects in the EVf_FlexFileIO object.
  fileio->InitializeCompressionObjs(GetCompressionObj(), GetIBuffer(), GetOBuffer(), compression_buffer_size);  

  if (MainToc == NULL) 
    MainToc = new EVf_FlexToc(update_mode, fp, this);
  
  
  //    If opening an existing Flexfile, then load the files toc.
  if (open_mode == EVf_ReadOnly || open_mode == EVf_Update) 
    {

    fileMajorRev = file_header->GetMajorRevision();
    fileMinorRev = file_header->GetMinorRevision();

      int offset = file_header->GetTocOffset();
      if (offset == 0) return NULL;

      int free_list_offset = file_header->GetFreeOffset();
      
      // Read the Toc from the file
      stat = MainToc->RetrieveToc(offset);
      if (stat == 0) return NULL;  // error no bytes read

      // Read the free list
      stat = ReadFreeList(free_list_offset);
      if (stat != 0) return NULL;

      if (file_header_stat == FALSE || CheckRevision () == FALSE) {
          delete MainToc;
          MainToc = NULL;
          return NULL;     // If bad header, exit now.
      }
      
      if (open_mode == EVf_Update)
	{

	  // Read all Tocs into memory
	  stat = MainToc->RetrieveAllTocs();
	  if (stat == 0) 
	    {
	      delete MainToc;
              MainToc = NULL;
	      return NULL;  // error no bytes read
	    }

	  // Add the disk location of the free list to the free list.
	  // This data is at the end of the file, therefore the size is not
	  // important. The minimum size if 4 ints (to zero lenght arrays + total
	  // bytes + unused bytes.
	  AddBlockToFreeList(free_list_offset, 4* sizeof(int));
	}
    }

    
  return MainToc;
}

int EVf_FlexFile::
CheckRevision () const
{

    // read the rev number change data from the file
    std::map <int, std::vector<sectionChangeData>> UPFRevNumLookup;
    if (MainToc == NULL) return false;;

    EVf_RevisionChageData* revChangeData = new EVf_RevisionChageData(&UPFRevNumLookup);
    int bytesRead = MainToc->RetrieveSection(revChangeData, 0);
    delete revChangeData;

    bool incompatibleRev = false;
    std::map <int, std::vector<sectionChangeData>>::iterator revIter;
    int numRecs = UPFRevNumLookup.size();
    if (numRecs == 0 && fileMinorRev == 0) {
        // this file is the original version all section revs are 0
        int osize = fileSectionRevs.size();
        fileSectionRevs.clear();
        fileSectionRevs.resize(osize, 0);
    }
    else {
        for (revIter = UPFRevNumLookup.begin(); revIter != UPFRevNumLookup.end(); revIter++) {
            int minorRev = revIter->first;
            std::vector<sectionChangeData> revSecData = revIter->second;
            std::vector<sectionChangeData>::iterator secIter;
            for (secIter = revSecData.begin(); secIter != revSecData.end(); secIter++) {
                if (secIter->GetSectionId() < fileSectionRevs.size()) {
                    if (fileSectionRevs[secIter->GetSectionId()] != secIter->GetSectionRev()) {
                        fileSectionRevs[secIter->GetSectionId()] = secIter->GetSectionRev();
                        incompatibleRev = true;
                    }
                }
            }
        }
    }

    bool status = false;
    // check for major rev number being different between file and release
    if (fileMajorRev != releaseMajorRev) {
#if !defined(STAND_ALONE)
        // error file needs to be recompiled.
        tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NEEDS_RECOMPILE", 0, __FILE__, __LINE__,
                           EV_NS(GetDirName()), EV_NS(GetFileName()));
#endif // !defined(STAND_ALONE)
    }
    else {
        if ((fileMinorRev > releaseMinorRev) && incompatibleRev) {
#if !defined(STAND_ALONE)
            // error file is incompatible with current revsion
            tr_error_handler ( ERR_EVERROR, FLEX_FILE, ERR_TR, "PATLV_HIGHER_REVISION_FLEX_FILE", 0, __FILE__, __LINE__,
                               EV_NS(GetDirAndFileName()));
#endif // !defined(STAND_ALONE)
        }
        else
            status = true;
        
    }
    
    return status;
}


// -----------------------------------------------------------------------------
//  Write all the sections that have been modified since the last write to the
//  flex file, and update the header record for the flexfile.
// -----------------------------------------------------------------------------
void EVf_FlexFile::Update ()
{
  signed int free_list_seek = 0;
  int status = 0;

  if (update_mode == EVf_NoUpdate || open_mode == EVf_ReadOnly)
    return;

  if (MainToc != NULL) 
    {
      fileMinorRev = GetMinorRevNumber();
      file_header->UpdateMinorRevision(fileMinorRev);

      // truncate the file after the user data.
      status = (fp->seekp(last_data_byte).fail());
      if (status != 0) return;

      int file_len = fp->tellp();
      if (file_len == -1) return;

      status = (fp->flush().fail());
      if (status != 0) return;  // cannot trucate the file

      status = stgcore::Encryption::TruncateFile(users_path.GetFullPathName(), file_len);
      if (status != 0) return;  // cannot trucate the file

      // now write all the tocs to the file.
      last_data_byte = total_bytes;
      int offset = MainToc->UpdateFile ();  
      if (offset) 
	{
	  file_header->SetTocOffset((int)offset);

	  int actual_block_size = 0;
	  free_list_seek = GetFreeDiskBlock(EVf_FreeSeekEnd, -1, actual_block_size);
          status = (fp->seekp(free_list_seek).fail());
	  if (status != 0) return;
	  
	  // write the free list
	  WriteFreeList();

	  file_header->SetFreeOffset(free_list_seek);
          fp->seekp(0, std::fstream::beg);
	  file_header->FlexWrite();     
	}
    }
}

// -----------------------------------------------------------------------------
// Write all pending sections and then Close the flex file.
// -----------------------------------------------------------------------------
int EVf_FlexFile::CloseFile (int update_flag)
{
  signed int stat = 1;
  if (!fp) return EOF;
  if (open_mode != EVf_ReadOnly) 
    {
      if (update_flag) 
	Update();

      stat = (fp->seekp(0,std::fstream::end).fail());
      if (stat != 0) return 0;

      stat = fp->tellp();
    }
  
  users_path.CloseFile();
  fp.reset();
  return stat;
}


// ----------------------------------------------------------------------------
// Write the Free list to the flex file and trucates the file. The free list
// is the last data written to the file.
// ----------------------------------------------------------------------------
void EVf_FlexFile::
WriteFreeList()
{
  int bytes_written = 0;

  // write the free block offsets
  int size = free_block_offsets.LargestDefined() +1;  // Get number of int`s in the array.

  // only need to write the size of one of the arrays
  // both arrays are gaurented to be the same size
  bytes_written = fileio->FLWriteNInt32(size);
  if (size > 0)
    {
      // write the offsets
      int* arr = free_block_offsets.GetArray();
      bytes_written += fileio->FLWriteNInt32Array(arr, size);

      // write the sizes
      arr = free_block_sizes.GetArray();
      bytes_written += fileio->FLWriteNInt32Array (arr, size);
    }

  bytes_written += fileio->FLWriteNInt32(total_bytes);
  bytes_written += fileio->FLWriteNInt32(unused_bytes);
  bytes_written += fileio->FLWriteNInt32(last_data_byte);

}


// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int EVf_FlexFile::
ReadFreeList(int free_list_offset)
{
  int bytes_read = 0;
  int size = 0;

  // get the size of the file, this is used to check to see if the size
  // read from the file is corrupt. if the file is not closed properly
  // the free list seek key could be invalid, this would cause the
  // data read from the free list to be corrupt.

  fp->seekp(0,std::fstream::end);
  int file_size  = fp->tellp();

  // read the free list into the flex file object
  // seek to absolute location in file, offset bytes from begining of file
  fp->seekg(free_list_offset);
  
  // read the free block offsets from the file
  bytes_read = fileio->FLReadNInt32(size);
  if (bytes_read <0 || free_list_offset + size*2*sizeof(int) > file_size) return -1;  // error

  free_block_offsets.Zap();
  free_block_sizes.Zap();
  if (size > 0)
    {
    
      free_block_offsets.PreSize(size-1);
      int* arr = free_block_offsets.GetArray();
      bytes_read += fileio->FLReadNInt32Array (arr, size);

      free_block_sizes.PreSize(size-1);
      arr = free_block_sizes.GetArray();
      bytes_read += fileio->FLReadNInt32Array (arr, size);

    }


  bytes_read += fileio->FLReadNInt32(total_bytes);
  bytes_read += fileio->FLReadNInt32(unused_bytes);
  bytes_read += fileio->FLReadNInt32(last_data_byte);

  // check for corrupt file (total bytes is the number that was written in the
  // file, file_size is the actual physical size of the file, it total_bytes
  // is greater than the file size, the file is corrput.
  if (total_bytes > file_size) return -1;

  return 0;
}


// ----------------------------------------------------------------------------
// Adds an entry to the free list for the file location pointed to by offset
// that is of the specified size. This block can be reused by other sections
// that need to be written to the file. 
// ----------------------------------------------------------------------------
void EVf_FlexFile::
AddBlockToFreeList(int offset, int size)

{
  // only add items to the free list if they are part of the user data section
  // of the file. all other sections beyond the end will be reused or truncated
  // because of how GetFreeDiskBlock gets the space to write to.
  if (offset == -1 || offset >= last_data_byte) return;

  int num_items = free_block_offsets.LargestDefined() +1;

  free_block_offsets[num_items] = offset;
  free_block_sizes[num_items] = size;
  num_items++;

  // search the free list to see any blocks can be combined with others


  int combined = TRUE;
  while (num_items > 1 && combined == TRUE)
    {
      combined = FALSE;
      for (int target_index = 0; target_index < num_items; target_index++)
	for (int index = target_index+1; index < num_items; index++)
	  if ((free_block_offsets[target_index] == free_block_offsets[index]+ free_block_sizes[index] ||
	       free_block_offsets[index] == free_block_offsets[target_index] + free_block_sizes[target_index])
	      )

	    {
	      combined = TRUE;
	      int delete_row = 0;
	      if (free_block_offsets[index] == free_block_offsets[target_index] + free_block_sizes[target_index])
		{
		  free_block_sizes[target_index] += free_block_sizes[index];
		  delete_row = index;
		}
	      else
		{
		  free_block_sizes[index] += free_block_sizes[target_index];
		  delete_row = target_index;
		}

               
	      // remove the row that was combined
	      free_block_offsets.Squeeze(delete_row);
	      free_block_sizes.Squeeze(delete_row);
	      num_items = free_block_offsets.LargestDefined() +1;
	    }
    }
		

  IncUnusedBytes(size);

  // check to see if any block on the list is positioned at the end of the
  // user data. If so, remove the block, update the total_bytes and unused bytes.

  num_items = free_block_offsets.LargestDefined() +1;
  for (int index = 0; index < num_items; index++)
    {
      // check to see if this block is located at the end of the file (this is
      // the last user block in the file, tocs and free list do not count)
      if (last_data_byte > 0 && free_block_offsets[index] < last_data_byte
	  && free_block_offsets[index] + free_block_sizes[index] >= last_data_byte)
	{
	  // modify total_bytes so if more space is required the WriteSection
	  // will seek to this location to do the write (new end of file)
	  total_bytes = free_block_offsets[index];
	  last_data_byte = total_bytes;

	  // update the unused bytes, these bytes are no longer unused
	  DecUnusedBytes(free_block_sizes[index]);
	  
	  // remove the row it is not part of the free list any more
	  free_block_offsets.Squeeze(index);
	  free_block_sizes.Squeeze(index);

	  // all blocks have already been combined into contiguous blocks,
	  // thus there will only be one block at the end of the file.
	  break;
	}
    }
  
}

// ----------------------------------------------------------------------------
// Returns offset (seek key) to a file location that is not used and can store 
// the specified data size. Also removes the entry from the free list and returns 
// the actual block size (this is needed if this block has to be placed back on
// the free list.
// ----------------------------------------------------------------------------
int EVf_FlexFile::
GetFreeDiskBlock(EVf_FreeSpaceOp mode, int block_size, int& actual_size, int orig_loc)

{ 
  int new_offset = 0;
  int found = FALSE;
  int status = 0;

  switch (mode) {
  case EVf_FreeSeekLast:
    {
      // seek to location just beyond the user data byte
        status = (fp->seekp(last_data_byte).fail());
      if (status != 0) return -1;
      actual_size = block_size;
      return last_data_byte;
    }

  case EVf_FreeSeekEnd:
    {
      // seek to the end of the file
        status = (fp->seekp(0, std::fstream::end).fail());
      if (status != 0) return -1;

      new_offset = fp->tellp();
      actual_size = block_size;
      return new_offset;
    }

  case EVf_FreeFind:
    {
  
      // mode is EVf_FreeFind, search the free list for a free block that is big enough to 
      // store the user data. 

      // search the free list to see if there is a free block that is large enough to fit the
      // user data
      int num_elements = free_block_offsets.LargestDefined() +1;
      for (int index = 0; index < num_elements && found == FALSE; index++)
	
	// orig_loc will have a valid location only for the condition where a block is being 
	// written that did not fit in the existing location. The orig_loc value will be the
	// location the block was wrtten to get its size. If a block is found that is the propper
	// size but is beyond the orig_loc, use the orig_loc (this will occur if a block was removed 
	// from the free list (at the end of the file) and the new block size was smaller. The remainder
	// will be put back on the free list.
	if (free_block_sizes[index] >= block_size  && (orig_loc != -1 && orig_loc > free_block_offsets[index]))
	  {
	    new_offset = free_block_offsets[index];
	    actual_size = free_block_sizes[index];
	    found = TRUE;
	    
	    // this space is now used
	    DecUnusedBytes(actual_size);
	    
	    // remove this entry from the free list
	    free_block_offsets.Squeeze(index);
	    free_block_sizes.Squeeze(index);
	    
	  }
      
      if (found)
	return new_offset;
      else
	return -1;
    }
  }
  return -1;
}


// -----------------------------------------------------------------------------
// Dumps the contents of the FlexFile Object
// -----------------------------------------------------------------------------
void EVf_FlexFile::
DebugDump (FILE* file, unsigned int indent) const
{

  fprintf (file, "\nEVf_FlexFile::DebugDump() of %s\n", EV_NS(Id()));
  
  fprintf (file, "\n");
  fprintf (file, "    file: %0*tx\n", int(sizeof(uintptr_t)<<1), (uintptr_t)file); // 32_to_64_porting
  fprintf (file, "    update_mode: %d <=> %s\n", update_mode,
	   EV_NS(update_modes[update_mode]));


  fprintf (file, "\n  users_path:\n");
  users_path. DebugDump(file, indent + 1);

  fprintf (file, "\n  file_header:\n"); 
  file_header->DebugDump(file, indent + 1);
  fprintf (file, "\n  MainToc:\n");
  MainToc->DebugDump(file, indent + 1);
  fprintf (file, "    total_bytes: %d bytes\n", total_bytes);
  fprintf (file, "    unused_bytes: %d bytes\n", unused_bytes);
  fprintf (file, "\n");
}

