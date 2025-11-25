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

#include <VirtArray.h>
#include <stdio.h>
#include <set>
#include <fstream>

class EVf_FlexHeader;
class EVf_FlexToc;
class EVf_FlexVToc;
class EVf_FlexFile;

enum EVf_FreeSpaceOp{ EVf_FreeSeekEnd, EVf_FreeFind, EVf_FreeSeekLast };
enum EVf_CompressionMode { EVf_InitialMode, EVf_CompressData, EVf_DecompressData };

// size of the buffers used for compression and decompression
const int compression_buffer_size = 20480;


#include <EV_FlexFileApps.h>
#include <EV_FlexHeader.h>
#include <EV_FlexSection.h>
#include <EV_FlexToc.h>
#include <EV_FlexVToc.h>
#include <EV_FlexPath.h>
#include "../4gl/class/flexfile/EV_FlexRevision.h"

/* ------------------------------------------------------------------------- */
class EVf_FlexFile
{
public:
  
  // ----------------------------------------------------------
  // Constructor to create a flex file object
  // ----------------------------------------------------------
  EVf_FlexFile(EVf_FileArch arch = EVf_Native);

  // ----------------------------------------------------------
  // Destructor for the Flex File object
  // ----------------------------------------------------------
  ~EVf_FlexFile();
  

  // ----------------------------------------------------------
  // Sets the path name where the flex file will be create/read.
  // ----------------------------------------------------------
  void SetDirName(const char* const dir_path_name);
  
  // ----------------------------------------------------------
  // Open the flex file in the specifed mode.
  // ----------------------------------------------------------
  EVf_FlexToc *OpenFile(EVf_OpenMode mode,
			const char* file_name,
			const char* extension = "");

  
  // ----------------------------------------------------------
  // Close the file. If update is true any changes that were made
  // will be written to the file.
  // ----------------------------------------------------------
  int CloseFile(int update = true);

  /*          Inline and development support methods                     */
  
  // --------------------------------------------------------------
  // Returns a pointer to the fstream object. This should not be used
  // unless you know that the contents of the file does not contain
  // any compressed data. (USE AT YOUR OWN RISK !!!)
  // --------------------------------------------------------------
  // stgcore::EncryptedStream* GetFilePnt() const;

  // ----------------------------------------------------------
  // Returns a string with the pathname that the flex file will
  // be (read from/written to).
  // ----------------------------------------------------------
  char* GetDirName() const;         

  // ----------------------------------------------------------
  // Returns the name of the the FlexFile file.
  // ----------------------------------------------------------
  char* GetFileName() const;       

  // ----------------------------------------------------------
  // Returns the full pathname to the FlexFile.
  // ----------------------------------------------------------
  char* GetDirAndFileName() const;

  // ----------------------------------------------------------
  // Returns the name of the object, used for DebugDump.
  // ----------------------------------------------------------
  const char* Id() const;
  
  // ----------------------------------------------------------
  // Displays the contents of the FlexFile object.
  // ----------------------------------------------------------
  void DebugDump(FILE* fp = stderr,unsigned int indent = 0) const;
  
  int GetFileMajorRevision() const;

  int GetFileMinorRevision() const;

  // ----------------------------------------------------------
  // Returns 0 if file revision is too high to recognize.
  // ----------------------------------------------------------
  int CheckRevision () const;

  // ----------------------------------------------------------------------------
  // Adds an entry to the free list for the file location pointed to by offset
  // that is of the specified size. This block can be reused by other sections
  // that need to be written to the file. 
  // ----------------------------------------------------------------------------
  void AddBlockToFreeList(int offset, int size);

  // ----------------------------------------------------------------------------
  // Returns offset (seek key) to a file location that is not used and can store 
  // the specified data size. Also removes the entry from the free list and returns 
  // the actual block size (this is needed if this block has to be placed back on
  // the free list.
  // ----------------------------------------------------------------------------
  int GetFreeDiskBlock(EVf_FreeSpaceOp mode, int block_size, int& actual_size, int orig_loc = -1);


  // ----------------------------------------------------------------------------
  // Decrements the total number of unused bytes for this file.
  // ----------------------------------------------------------------------------
  void DecUnusedBytes(int num) {unused_bytes -= num; }

  // ----------------------------------------------------------------------------
  // Increments the total number of unused bytes for this file.
  // ----------------------------------------------------------------------------
  void IncUnusedBytes(int num) {unused_bytes += num; }
  
  // ----------------------------------------------------------------------------
  // Increments the total number of bytes for this file.
  // ----------------------------------------------------------------------------
  void IncTotalBytes(int num) { total_bytes += num; }

  // ----------------------------------------------------------------------------
  // Decrements the total number of bytes for this file.
  // ----------------------------------------------------------------------------
  void DecTotalBytes(int num) { total_bytes -= num; }

  // ----------------------------------------------------------------------------
  // Returns the offset in the file following the last used data byte.
  // ----------------------------------------------------------------------------
  int GetLastDataByte() { return last_data_byte; }

  // ----------------------------------------------------------------------------
  // ----------------------------------------------------------------------------
  void ForceCompression() { write_compressed = 1; }

  // ----------------------------------------------------------------------------
  // ----------------------------------------------------------------------------
  void ForceUncompressed() { write_compressed = 0; }

  // ----------------------------------------------------------------------------
  // ----------------------------------------------------------------------------
  z_stream* GetCompressionObj() { return zbuffer; }

  // ----------------------------------------------------------------------------
  // ----------------------------------------------------------------------------
  EVf_FlexFileIO* GetFileIOObject() { return fileio; }

  // ----------------------------------------------------------------------------
  // ----------------------------------------------------------------------------
  char* GetIBuffer() { return ibuffer; }

  // ----------------------------------------------------------------------------
  // ----------------------------------------------------------------------------
  char* GetOBuffer() { return obuffer; }

  // ----------------------------------------------------------------------------
  // Returns the current compression mode for the flex file object. This is the
  // last mode that was used by the flexfile object when accessing the flex file.
  // This is used to determine when to Initialize or Reset the Zlib compression
  // object.
  // ----------------------------------------------------------------------------
  EVf_CompressionMode GetCompressionMode();

  // ----------------------------------------------------------------------------
  // Set the compression mode class data member to the specified value.
  // ----------------------------------------------------------------------------
  void SetCompressionMode(EVf_CompressionMode new_mode);


  // The EVf_FlexTest class is used for testing the flexfile object. 
  // it will have access to all the data members of this object so
  // it can verify propper operation of the object.
  friend class EVf_FlexTest;
  friend class EVf_Section;
  friend class EVf_FlexFileIO;

  // temporary for testing purposes only
  friend class EVf_FlexToc;
  friend class EVf_FlexVToc;
  friend class TestFlexRev;

  // ----------------------------------------------------------
  // This method is used to override the file locking mechanism
  // so a file can be opened for read and write at the same time.
  // This should be used with extreme caution.
  // ----------------------------------------------------------
  static void OverrideFileLock();

  // ----------------------------------------------------------
  // This method is used to enable the file lock (default). This
  // only needs to be called to renable the lock file after the
  // OverrideFileLock method was called.
  // ----------------------------------------------------------
  static void EnableFileLock();

  // ---------------------------------------------------------------------------
  // Returns a pointer to the main toc if the flex file has been opened.
  // ---------------------------------------------------------------------------
  EVf_FlexToc* GetMainToc();

  // --------------------------------------------------------------------
  // Returns the Cpu Architecture this file was created for.
  // --------------------------------------------------------------------
  EVf_FileArch GetFileArch() { return file_arch; }

  void ChangeOpenMode (EVf_OpenMode mode) { open_mode = mode; }
  void InitializeRevisionData();

  static void InitialzeSectionRevsion();
  static void InitializeRevisionChangeData();
  static int UpdateReleaseSectionRevisions();
                                                
  int GetReleaseMajorRev() { return releaseMajorRev; }
  int GetReleaseMinorRev() { return releaseMinorRev; }

private:            

  // ----------------------------------------------------------------------------
  // Updates the contents of last_data_byte with total_bytes.
  // ----------------------------------------------------------------------------
  void UpdateLastDataByte() { last_data_byte = total_bytes; }
  

  // ---------------------------------------------------------------------------
  // Internal method to set the update mode for the file, EVf_Immediate
  // or EVf_NoUpdate.
  // ---------------------------------------------------------------------------
  void SetUpdateMode(EVf_UpdateMode = EVf_Immediate);

  // ---------------------------------------------------------------------------
  //  Write all the sections that have been modified since the last write to the
  //  flex file, and update the header record for the flexfile.
  // ---------------------------------------------------------------------------
  void Update();

  // ---------------------------------------------------------------------------
  // Write the Free list to the flex file and trucates the file. The free list
  // is the last data written to the file.
  // ---------------------------------------------------------------------------
  void WriteFreeList();

  // ---------------------------------------------------------------------------
  // Reads the free list from the flex file.
  // ---------------------------------------------------------------------------
  int ReadFreeList(int free_list_offset);
    
  // used for testing revision number handling by FlexCheckRevSUT
  static void PresetSectionRevsions (const std::vector<int>& secRevs);
  static void PresetRevisionChangeData(std::vector<minorRevisionChangeData> revChanges);
  void UpdaeRelaseRevsion(int majorRev, int minorRev) { releaseMajorRev = majorRev;  releaseMinorRev = minorRev; }


  
  EVf_OpenMode        open_mode;          // read, write, or update
  EVf_UpdateMode      update_mode;        // EVf_NoUpdate, EVf_Immediate
  

  std::shared_ptr<std::iostream> fp;      // file handle
  EVf_Path            users_path;         // See EVf_Path.cxx
  EVf_FlexHeader*     file_header;        // See EVf_FlexHeader.cxx
  EVf_FlexToc*        MainToc;            // pointer to the files TOC.
  int                 fileMajorRev;       // Major revision number for the flex file.
  int                 fileMinorRev;       // Minor revision number for the flex file.    


 //=================================================================
  // The following variables are used to buffer the uncompressed data
  // after it has been read from the file. 
  //=================================================================

  z_stream*           zbuffer;            // pointer to the object that does the data compression
  char*               ibuffer;            // input buffer used during decompression
  char*               obuffer;            // output buffer used during compression
  EVf_FlexFileIO*     fileio;             // file io object used to read/write file data.


  // ========================================================================================
  // The following data members are used to keep track or free space that is available
  // in the flex file. This space is created when a existing section can not be replaced.
  // The old space is then put onto the free list. The total_size and unused bytes are 
  // used to gauge the fragmentation of the file. The file will automatically be defragmented
  // when the unused_bytes/total_size is .20 or greater upon file close (Future)
  //
  // The file is made of of two sections the user data section, and the TOC section. The
  // Tocs section is written to the file after all the user data has been written and starts
  // at the location last_data_byte. Any section that is written after last_data_byte will
  // not be added to the free list. The free list only contains blocks within the user data
  // section of the file. These free blocks can be created in one of two ways. The first
  // way is to update the section with one that is bigger than the existing section. This
  // will cause the new section to be written starting at last_data_byte, then last_data_byte
  // will be changed to be after this new section and the old section will be placed onto
  // the free list. The second way to get a section on the free list is to remove it by
  // using the RemoveSection or RemoveAllSections methods of the TOC or VTOC.
  // ========================================================================================

  VIntArray           free_block_offsets; // offsets (seek keys) to unused space in flex file
  VIntArray           free_block_sizes;   // sizes of unused space in flex file
  int                 total_bytes;        // total size of the file data (includes user data, free space and Tocs)
  int                 unused_bytes;       // number of unused bytes (either in free list or bytes
                                          // that were not used by a section after replacing.

  int                 last_data_byte;     // last location of user data, the data following this is
                                          // from TOCS. 
  
  static int          write_compressed;   // used to force compression, for testing purposes 
  EVf_CompressionMode compression_mode;   // current compression mode of the object (intial, compress, decompress)
  static int          override_lock;      // if true, overrides the file locking mechanism.
  EVf_FileArch        file_arch;          // CPU Arcitecture this file was create for.

  // The following data members are used to support the handling of the binary revision numbers

  static std::vector<int>                          fileSectionRevs;        // revision number for each sectionId type contained in the file
  static std::vector<int>                          releaseSectionRevs;     // revision number for each sectionId type for the release
  static std::vector<minorRevisionChangeData>      minorRevChangeData;     // change data for each minor revision
  
  std::set<int> sectionIdUsed;  // set of all the EVf_Section_ID that have been written during the update
  int releaseMajorRev;
  int releaseMinorRev;

  static void CreateSectionIdToRevMap(std::map<std::vector<sectionChangeData>, int>& sectionChangeDataToRevMap);
  void UpdateSectionsUsed(EVf_Section_ID secid) { sectionIdUsed.insert(secid); }
  void RemoveSectionsUsed(EVf_Section_ID secid) { sectionIdUsed.erase(secid); }
  int GetMinorRevNumber();
  static int GetFileSectionRevision(int secid) { return (secid < (int)fileSectionRevs.size()) ? fileSectionRevs[secid]: 0; }
  static int GetReleaseSectionRevision(int secid) { return (secid < (int)releaseSectionRevs.size()) ? releaseSectionRevs[secid]: 0; }

};
inline void  EVf_FlexFile::SetUpdateMode(EVf_UpdateMode mode)
{ update_mode = mode; }

inline void  EVf_FlexFile::SetDirName (const char *const dir_path_name)
{ users_path.SetPath (dir_path_name); }

// inline stgcore::EncryptedStream *EVf_FlexFile::GetFilePnt () const 
// { return fp; }

inline char *EVf_FlexFile::GetDirName () const
{ return users_path.GetPathName (); }

inline char *EVf_FlexFile::GetFileName () const
{ return users_path.GetFileName (); }

inline char *EVf_FlexFile::GetDirAndFileName () const
{ return users_path.GetFullPathName (); }

inline const char *EVf_FlexFile::Id() const 
{ return "EVf_FlexFile"; };

inline int EVf_FlexFile::GetFileMajorRevision() const
{ return fileMajorRev; }

inline int EVf_FlexFile::GetFileMinorRevision() const
{ return fileMinorRev; }


inline EVf_CompressionMode EVf_FlexFile::GetCompressionMode()
{ return compression_mode; }

inline void EVf_FlexFile::SetCompressionMode(EVf_CompressionMode new_mode)
{ compression_mode = new_mode; }

