/*
    Module:  EVf_Section.cxx
    Author:  Ed McLaughlin
      Date:  March 1, 1993

    5/13/97 - GLT reworte to support file compression
*/

#include "EV_FlexFile.h"
#include <stdlib.h>
#include <assert.h>
#include <primitives.h>
#include <memory>
#include <iostream>

const int MAX_UNUSED_FREE_BLOCK = 50;

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
EVf_Section::
EVf_Section (EVf_Section_ID id,EVf_WriteMode wr_mode):
  write_mode (wr_mode), 
  file_ptr(),
  flexfile(NULL),
  section_id (id),
  disk_data_size(0), 
  value1(0), 
  value2(0), 
  offset(0XFFFFFFFF),
  unused_bytes(0),
  auto_init(FALSE)
{
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
EVf_Section::
EVf_Section (EVf_Section_ID id, std::shared_ptr<std::iostream> fp, EVf_FlexFile* ff, EVf_WriteMode wr_mode):
  write_mode (wr_mode), 
  file_ptr(fp),
  flexfile(ff),
  fileio(NULL),
  section_id (id),
  disk_data_size(0), 
  value1(0), 
  value2(0), 
  offset(0xFFFFFFFF),
  unused_bytes(0),
  auto_init(FALSE)
{
  if (ff)
    {
      fileio = ff->GetFileIOObject();
      fileio->InitBlockSize();
      fileio->SetWriteMode(wr_mode);
    }
}



//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
EVf_Section::
~EVf_Section ()
{
if (auto_init)
  InflateReset();

}


// --------------------------------------------------------------------
// Sets write mode : use with extreme caution
// --------------------------------------------------------------------
void EVf_Section::
SetWriteMode(EVf_WriteMode wr_mode)
{
    write_mode = wr_mode;
    fileio->SetWriteMode(wr_mode);
}


// --------------------------------------------------------------------
// This method is called after all the data in a pin section has been read.
// (pin data is stored contiguously on the disk so seeks do not have to be
// done between pins). This method checks to see if there is extra data on 
// the disk that needs to be read to finish the section (The deflate method 
// will occasionally  write a couple of extra bytes on the disk). This should
// be called with EXTREME caution, it should only be used by methods that read
// pin data directly off the disk durring pattern load. These functions directly
// access the data on the disk using FLRead after calling ReadPinDataHeader.
// --------------------------------------------------------------------
void EVf_Section::
FLFinshSectionRead()
  
{
  // check to see if there is extra data on the disk that needs to be
  // read. (every section contains 8 extra bytes which store the user
  // defined value1 and value2 data.)
  if (write_mode == EVf_WriteCompressed && fileio->GetBlockSize() != disk_data_size)
    {
      int extra_bytes = disk_data_size - fileio->GetBlockSize();
      char* extra_data = new char[extra_bytes];
      int bytes_read = (file_ptr->read(extra_data, extra_bytes).fail() == false) ? file_ptr->gcount() : -1;
      delete[] extra_data;
    }
}


// --------------------------------------------------------------------
// Sets the flexfile data member of the object
// --------------------------------------------------------------------
void  EVf_Section::
SetFlexFileObj(EVf_FlexFile* ff) 
{ 
flexfile = ff; 
fileio = flexfile->GetFileIOObject(); 
fileio->SetWriteMode(write_mode);
}


// --------------------------------------------------------------------
// Returns the revision number of the section
// --------------------------------------------------------------------
int EVf_Section::
GetSectionRevision()
{
    return EVf_FlexFile::GetFileSectionRevision(section_id);
}


//------------------------------------------------------------------------------
// Writes a VIntArray to the flex file. Returns the number of bytes written
//------------------------------------------------------------------------------
int EVf_Section::
FLWriteVIntArray (VIntArray * data)
{
  int bytes_written = 0;
  
  int size = data->LargestDefined () + 1;  // Get number of int`s in the array.
  bytes_written = FLWriteInt32(size);
  if (size == 0) return bytes_written;
  
  int* arr = data->GetArray();
  bytes_written += FLWriteInt32Array (arr, size);
  return bytes_written;
};


//------------------------------------------------------------------------------
// Reads a VIntArray from the flex file. Returns the number of bytes read.
//------------------------------------------------------------------------------
int EVf_Section::
FlReadVIntArray (VIntArray * data)
{

  int bytes_read = 0;
  int size = 0;
  
  if (data == NULL) return 0;
  bytes_read = FLReadInt32 (size);
  if (bytes_read <= 0) return 0;
  if (size == 0) return bytes_read;
  
  data->Zap();
  data->PreSize(size-1);
  int* arr = data->GetArray();
  
  bytes_read += FLReadInt32Array (arr, size);
  return bytes_read;

};


//------------------------------------------------------------------------------
// Writes the size information for the VIntArray to the flex file.
// Returns the number of bytes written.
//------------------------------------------------------------------------------
// 32_to_64_porting
int EVf_Section::
FLWriteVIntArraySizes (VIntPtrArray* data)
{
    int size = data->LargestDefined() +1;
    if (size < 0) size = 0;
    return  FLWriteInt32(size);
};


//------------------------------------------------------------------------------
// Reads the size information for the VIntArray from the flex file and
// initializes the arrays elements to 0. Returns the number of bytes read
//------------------------------------------------------------------------------
// 32_to_64_porting
int EVf_Section::
FlInitVIntArray(VIntPtrArray * data)
{
  int bytes_read = 0;

  int size = 0;
  bytes_read = FLReadInt32 (size);
  if (bytes_read <= 0) return 0;
  if (size <= 0) return bytes_read;
  
  data->Zap(); 
  data->PreSize(size-1);
  for (int ix = 0;ix<size;ix++)           
    (*data)[ix] = 0;


  return bytes_read;

};


//------------------------------------------------------------------------------
// Writes a VInt2dArray that is a block array (i.e., the number of columns is 
// the same for all rows) to the flex file. Returns the number of bytes written
//------------------------------------------------------------------------------
int EVf_Section::
FLWriteVInt2dBlock (VInt2dArray* data)
{
  int row_size = data -> LargestDefined() +1;      
  int col_size = 0;
  int bytes_written = FLWriteInt32 (row_size);
  if (row_size == 0) return bytes_written;

  // LongestRow returns the LargestDefined() index of the longest row.
  col_size = data->LongestRow() +1;

  bytes_written += FLWriteInt32(col_size);
  if (col_size == 0) return bytes_written;
    
  for (int row = 0; row < row_size; row++) 
    {
      int* arr = (*data)[row].GetArray();

      // check for error, all rows must have data
      if (arr == NULL) return 0; 

      bytes_written += FLWriteInt32Array(arr, col_size);
    }
  
  return bytes_written;
}


//------------------------------------------------------------------------------
// Reads a VInt2dArray that is a block (i.e., all colums are the same size)
// from the flex file. Returns the number of bytes read.
//------------------------------------------------------------------------------
int EVf_Section::
FlReadVInt2dBlock (VInt2dArray* data)
{
  int row_size = 0;
  int col_size = 0;
  int bytes_read = 0;

  bytes_read = FLReadInt32 (row_size);
  if (row_size == 0) return bytes_read;

  bytes_read += FLReadInt32 (col_size);
  if (col_size == 0) return bytes_read;
  

  data->PreSize(row_size-1,col_size-1);
  int value = 0;

  for (int row = 0; row < row_size; row++) 
    {
      int* arr = (*data)[row].GetArray();
      bytes_read += FLReadInt32Array (arr, col_size);
    }

  return bytes_read;
}




//------------------------------------------------------------------------------
// Writes the size information for the VIntArray to the flex file.
// Returns the number of bytes written.
//------------------------------------------------------------------------------
// 32_to_64_porting
int EVf_Section::
FLWriteVInt2dBlockSizes (VIntPtr2dArray * data)
{
  int row_size = data -> LargestDefined() + 1;      
  int col_size = 0;
  int bytes_written = 0;

  bytes_written += FLWriteInt32 (row_size);
  if (row_size == 0) return bytes_written;

  // LongestRow returns the LargestDefined() index of the longest row.
  col_size = data->LongestRow() +1;
  bytes_written += FLWriteInt32 (col_size);
  return bytes_written;

}




//------------------------------------------------------------------------------
// Reads the size information for the VIntArray from the flex file and
// initializes the arrays elements to 0. Returns the number of bytes read
//------------------------------------------------------------------------------
// 32_to_64_porting
int EVf_Section::
FlInitVInt2dBlock (VIntPtr2dArray * data)
{
  int row_size = 0, col_size = 0;
  int bytes_read = 0;

  bytes_read = FLReadInt32 (row_size);
  if (row_size == 0) return bytes_read;

  bytes_read += FLReadInt32 (col_size);
  if (col_size == 0) return bytes_read;

  data->PreSize(row_size-1,col_size-1);

  for (int row = 0; row < row_size; row++) {
    for (int col = 0; col < col_size; col++) 
      (*data)[row][col] = 0;
    }

  return bytes_read;

}


// --------------------------------------------------------------------
// Reads a string from the flex file. If the file is an older revision
// (2 or less) the string is padded to a 4 byte boundry. If buffer size
// == -1, the string buffer will be created also. Returns the
// number of bytes read (including the size of string).
// --------------------------------------------------------------------
int EVf_Section::
FlReadString(char*& str, int buffer_size, bool createBuffer)

{
  int str_len = 0;
  int bytes_read = 0;


  bytes_read = FLReadInt32(str_len);
  if (createBuffer && (buffer_size == 0 || buffer_size < str_len))  {
      if (buffer_size > 0)
          // string was already created, delete old str and create a new one
          delete[] str;
     str = new char[str_len+1];
     memset( str, 0, sizeof( char ) * ( str_len + 1 ));
  }
  else
    if (str_len > buffer_size)
      {
	// invalid read, buffer size is not big enough for data, force corrupt file error
	fileio->BlockReadError();
	return 0;
      }

  if (str_len == 0) {
      str[str_len] = '\0';
      return 0;
  }

  bytes_read = FLReadInt8Array((int8*)str, str_len);
  str[str_len] = '\0';

  return bytes_read;
}


// --------------------------------------------------------------------
// Writes the section to the specified file offset, if the offset is -1
// the section will be written at the end of the file. Returns the size
// of the section.
// --------------------------------------------------------------------
int EVf_Section::
WriteSection(int replace, int& file_offset, EVf_UpdateMode update_mode, int force_write)

{
  int orig_file_offset = file_offset;
  int actual_block_size = 0;
  int status = 0;
  if ((update_mode == EVf_Immediate && section_id != EVf_FlexToc_ID && section_id != EVf_FlexVToc_ID) |
      force_write == TRUE)
    {
      if (file_offset == -1)
	// Set the file location to the end of the file, and return the offset
	if (section_id != EVf_FlexToc_ID && section_id != EVf_FlexVToc_ID)
	  file_offset = flexfile->GetFreeDiskBlock(EVf_FreeSeekLast, -1, actual_block_size);
	else
	  file_offset = flexfile->GetFreeDiskBlock(EVf_FreeSeekEnd, -1, actual_block_size);
	
      else
	{
	  if (replace == FALSE)
	    {
	      // check to see if the section can be placed in a disk block that is already
	      // on the free list.
	      int free_list_offset = flexfile->GetFreeDiskBlock(EVf_FreeFind, disk_data_size, actual_block_size, file_offset);
	      if (free_list_offset != -1)
		{
		  // add the old location to the free list (this is the location the section was initially
		  // written to, to determine the size of the section.
		  flexfile->AddBlockToFreeList(file_offset, disk_data_size);

		  // check to see if the free section is larger than the section to write by
		  // at least MAX_UNUSED_FREE_BLOCK bytes. If it is add the remaining block
		  // back on to the free list.
		  if (actual_block_size - disk_data_size > MAX_UNUSED_FREE_BLOCK)
		    {
		      flexfile->AddBlockToFreeList(free_list_offset + disk_data_size, actual_block_size - disk_data_size);
		      // set block size so unused_bytes remains 0
		      actual_block_size = disk_data_size;
		      }

		  file_offset = free_list_offset;
		  UpdateSectionSize(actual_block_size);
		  SetOffset(file_offset);
		}
	      else
		{
		  // can not fit in any free list section, update the SectionHeader
		  // for the location that the section is currently written to (file_offset)
		  SetOffset(file_offset);
		  UpdateSectionHeader(update_mode, force_write);
		  return GetSectionSize();
		}
	    }
	}


      // seek to the location in the file where the section will be written.
      status = file_ptr->seekp(file_offset).fail();
      if (status != 0) return 0;

      if (write_mode == EVf_WriteCompressed ||  EVf_FlexFile::write_compressed)
	InitCompression();

      InitBlockSize();
      int stat = FlexWrite();  

      if (write_mode == EVf_WriteCompressed ||  EVf_FlexFile::write_compressed)
	FlushCompressedData();

      // set the actual file size for this block, if  replace is false the section
      // size will have been set correctly by the UpdateSectionSize method.
      if (!(replace == FALSE && actual_block_size > fileio->GetBlockSize()))
	disk_data_size = fileio->GetBlockSize();
      
      // get the size of the data written to the disk
      return disk_data_size;
    }
  else
    return 0;
}



int EVf_Section ::
FLWriteSection (int section_exists,  EVf_UpdateMode update_mode, int writing_toc)
{

  int new_section = FALSE;
  int orig_sec_offset =0;
  int orig_sec_size = 0;
  int orig_unused_bytes = 0;
  int file_sec_offset = 0;
  int file_sec_size = 0;

  // Get the original size of this section
  orig_sec_size = GetSectionSize();
  
  // Get the orignal location of this section in the file
  orig_sec_offset = GetOffset();

  // Get the number of bytes of disk space that were not used in the block that contains
  // this section. This is used to make sure the total number of unused bytes in the file
  // is correct.
  orig_unused_bytes = GetUnusedBytes();

  // initialize the section size to 0, each call to FLWrite will update the section size
  InitSectionSize();

  // First write the user data to the end of the file. This is done to determine the size
  // of the user data (because of the compression, the size is not known until the data has
  // been written to the file.
      
  file_sec_offset = -1;
  // write the section at the end of the file (file_sec_offset = -1), replace is FALSE
  // but is ignored because file_sec_offset = -1.
  file_sec_size = WriteSection(FALSE, file_sec_offset, update_mode, writing_toc);
  flexfile->UpdateSectionsUsed(section_id);

  // if  the section is already in the flex file check to see if it can be replaced 
  if (section_exists)
    {
      int sec_offset = 0;

      // section already exists in the Toc, now check to see if this section
      // can replace the one that already exists.
      if  (orig_sec_size >= file_sec_size)
        {
	  sec_offset = orig_sec_offset;

	  // initialize the section size to 0, each call to FLWrite will update the section size.
	    InitSectionSize();

	  // write the section of user data to the orig location and remove the
	  // new section that was written to the end of the file. replace is TRUE,
	  // write this section at the sec_offset specified.
	  file_sec_size = WriteSection(TRUE, sec_offset, update_mode, writing_toc);

	  // update section size for non TOC and VTOC objects, also update the
	  // unused bytes part of the free list
	  if (section_id != EVf_FlexToc_ID && section_id != EVf_FlexVToc_ID)
	    UpdateSectionSize(orig_sec_size);


	  // add block at end of file to free list, TRUE any size will fit)
	  flexfile->AddBlockToFreeList(file_sec_offset, file_sec_size);
        }
      else
        {
	  sec_offset = file_sec_offset;

 	  // Write the section to a free location or update the header for the
	  // section written at file_sec_offset. replace is FALSE (try and find
	  // a free block)
	  WriteSection(FALSE, file_sec_offset, update_mode, writing_toc);

	  // Add the old disk block to the free list
	  if (orig_sec_size > 0)
	    flexfile->AddBlockToFreeList(orig_sec_offset, orig_sec_size);
        }

      
      // account for old unused bytes for this section (this section has been added
      // to the free list or modified and replaced (thus the unused bytes changed)
      flexfile->DecUnusedBytes(orig_unused_bytes); 
    }
  else
    {
      new_section = TRUE;
      // Write the section to a free location or update the header for the
      // section written at file_sec_offset. replace is FALSE (try and find
      // a free block)
      WriteSection(FALSE, file_sec_offset, update_mode, writing_toc);
    }

return new_section;
}

// --------------------------------------------------------------------
// Writes the section header info to the offset contained in the section.
// This method is only called if a section will not fit anywhere but the
// location it was written to when determining the file size (the end of
// the file).
// --------------------------------------------------------------------
void EVf_Section::
UpdateSectionHeader(EVf_UpdateMode update_mode, int force_write)
{
  int status = 0;
  if ((update_mode == EVf_Immediate && section_id != EVf_FlexToc_ID && section_id != EVf_FlexVToc_ID) ||
      force_write == TRUE)
    {


      // seek to the location where the section was first written (end of file)
      status = file_ptr->seekp(offset).fail();
      if (status != 0) return;
      // write the section header
      EVf_Section::FlexWrite(); 

      // this data was added to the end of the file, thus the total file size has
      // been increased. Update the total number of bytes in the file.
      flexfile->IncTotalBytes(disk_data_size);
      if (section_id != EVf_FlexToc_ID && section_id != EVf_FlexVToc_ID)
	// don't modifed LastDataByte if this write was from a TOC or VTOC they are
	// not part of the user data.
	flexfile->UpdateLastDataByte();
    }
}

// --------------------------------------------------------------------
// Update the size of this section, also update the unused_bytes section
// of the free list. For example, if the section size was 200 (size of 
// section on disk) and the new size is 300 (size of block available),
// the unused_bytes will be incremented by 100.
// --------------------------------------------------------------------
void EVf_Section::
UpdateSectionSize(int new_size)
  
{
  if (disk_data_size < new_size)
    {
      unused_bytes = new_size - disk_data_size;
      flexfile->IncUnusedBytes(unused_bytes);
    }
  else 
    unused_bytes = 0;
  
  disk_data_size = new_size;
}


// --------------------------------------------------------------------
// Returns the Cpu Architecture this file was created for.
// --------------------------------------------------------------------
EVf_FileArch EVf_Section::GetFileArch() 
{ 
  return flexfile->GetFileArch(); 
}

void EVf_Section::
DebugDump (FILE * df, unsigned int   /*  indent  */ ) const
{

    fprintf (df, "    section_id: %08x = %d <=> %s\n",  section_id, section_id, EV_NS((const char *const) GetSectionName ()));
    fprintf (df, "disk_data_size: %08x = %d\n", disk_data_size, disk_data_size);
    fprintf (df, "        value1: %08x = %d\n", value1,value1);
    fprintf (df, "        value2: %08x = %d\n", value2,value2);
    fprintf (df, "\n        offset: %08x = %d\n", offset, offset);
    fprintf (df, "\n        unused_bytes: %08x = %d\n", offset, offset);
    fprintf (df, "\n");
}

/* -------------------------------------------------------------------------- */
















