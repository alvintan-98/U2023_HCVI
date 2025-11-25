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

#include "EV_FlexSection.h"
#include "dev/VirtArray.h"

class EVf_FlexToc;

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

class EVf_FlexVToc : public EVf_Section
{
  public:
    
  //-----------------------------------------------------------------
  //  Constructor for the EVf_FlexVToc, used by flexfile internals only
  //-----------------------------------------------------------------
    EVf_FlexVToc (EVf_UpdateMode update, std::shared_ptr<std::iostream> fp, EVf_FlexFile* ff, EVf_WriteMode wr_mode = EVf_DefaultWriteMode);

  //-----------------------------------------------------------------
  // Destructor for EVf_FlexVToc
  //-----------------------------------------------------------------
  ~EVf_FlexVToc();


  //=============================================================================
  //     Toc Read/write functions
  //=============================================================================
  
  //-----------------------------------------------------------------
  // Write the Specified section to the file
  //-----------------------------------------------------------------
  void SubmitSection(EVf_Section* section, int address);

  //-----------------------------------------------------------------
  // Read the specified section from the file. Returns 0 if error, non
  // zero offset (seek key) if OK.
  //-----------------------------------------------------------------
  int RetrieveSection(EVf_Section* section, int address);

  //-----------------------------------------------------------------------------
  //    Create a sub-toc object for the specified section_index, addr_index pair.  
  //    Submit it to the current VToc.
  //-----------------------------------------------------------------------------
  EVf_FlexToc *CreateSubToc(int addrress);

  //-----------------------------------------------------------------------------
  // Returns a pointer to the specified Toc object, If contains index is true
  // the address parameter is the index of the address block not the actual
  // address.
  //-----------------------------------------------------------------------------
  EVf_FlexToc* RetrieveSubToc(int address, int contains_index = FALSE);

  //-----------------------------------------------------------------
  // Removes the specified section from the file and adds its disk block 
  // to the Free List so its disk space can be reused.
  //-----------------------------------------------------------------
  void SetSectionToEmpty(int which, int at);

  //-----------------------------------------------------------------
  // This methods remove all the sections contained in this Vtoc from 
  // the file. The space the sections were using is put back on the
  // free list for reuse at a later time.
  //-----------------------------------------------------------------
  void RemoveAllSections();


  //-----------------------------------------------------------------
  // Chages the Section address in the VTOC from the old_addresss to
  // the new address.
  //-----------------------------------------------------------------
  void ResetSectionAddress(int old_address,int new_address); 

  //------------------------------------------------------------------
  // Inserts a block for the specified addrees in the VTOC. This
  // method is called when a block is inserted into the WorkSpace.
  // This creates the corresponding VTOC entries to support writing
  // the new block.
  //------------------------------------------------------------------
  void InsertAddress(int address);


  //=============================================================================
  //  The vtoc is organized as a 2D array, types by vector block addresses.
  //  These methods give the array size and indiviual types and addresses.
  //=============================================================================

  //-----------------------------------------------------------------
  // Returns the number of section types that are contained in the Vtoc
  //-----------------------------------------------------------------
  int GetNumTypes() const;  

  //-----------------------------------------------------------------
  // Returns the number of Address Blocks that are contained in the VToc
  //-----------------------------------------------------------------
  int GetNumBlocks() const;

  //-----------------------------------------------------------------
  // Returns the Address for the specified index.
  //-----------------------------------------------------------------
  int GetAddress(int n); // make const after VIntArray handles [].

  //-----------------------------------------------------------------
  // Returns the SectionId for the specified index.
  //-----------------------------------------------------------------
  EVf_Section_ID  GetSectionId(int n);
  
  
  //-----------------------------------------------------------------
  // Updates the VTOC in the flex file.
  //-----------------------------------------------------------------
  int UpdateFile();


  //-----------------------------------------------------------------
  // Returns the offset in the file for the section indexed by the
  // section_index and the addr_index specified.
  //-----------------------------------------------------------------
  int GetOffset (int section_index, int addr_index);

  //-----------------------------------------------------------------
  // Reads the section header for the section pointed to by the specified
  // indexes. This is used for PatternLV_Loader only (use with caution);
  //-----------------------------------------------------------------
  EVf_Section* ReadSectionHeader(int section_index, int addr_index);

  //-----------------------------------------------------------------
  // Returns the size of the section indexed by the
  // section_index and the addr_index specified.
  //-----------------------------------------------------------------
  int GetDataSize (int section_index, int addr_index);


  //-----------------------------------------------------------------
  // Displays the contents of the VTOC object.
  //-----------------------------------------------------------------
  void DebugDump(FILE* fp = stderr,unsigned int indent = 0) const;

  //-----------------------------------------------------------------
  // Returns a string indentifier for the VTOC
  //-----------------------------------------------------------------
  const           char* Id() const;

  //-----------------------------------------------------------------
  // Returns the Base size of the vtoc on the disk. This size includes
  // only the data that will be written reguardless of the number of
  // entries in the toc. This method is used for testing the flexfile.
  //-----------------------------------------------------------------
  static int GetBaseVTocSize();

  // The EVf_FlexTest class is used for testing the flexfile object. 
  // it will have access to all the data members of this object so
  // it can verify propper operation of the object.
  friend class EVf_FlexTest;
  friend class EVf_FlexToc;
  
private:

  //=============================================================================
  //     Virtual functions
  //=============================================================================

  //-----------------------------------------------------------------
  // Write the contents of the Toc object to the file
  //-----------------------------------------------------------------
  int FlexWrite();

  //-----------------------------------------------------------------
  // Read the Toc Object from the flex file
  //-----------------------------------------------------------------
  int FlexRead();

  //-----------------------------------------------------------------
  // Reads all the tocs in the current VToc and adds their disk block
  // to the free list, updates the section_pointer to point to the
  // memory resident object. Returns TRUE upon successfull completion.
  //-----------------------------------------------------------------
  int RetrieveAllTocs();

  
  EVf_UpdateMode  update_mode;
  int             n_sections;
  
  //        Data saved in VToc section on disk 
  
  VIntPtr2dArray   section_pnt;          //  pointers all all sections in memory 
  VInt2dArray      section_offset;       //  file offset to the section
  VIntArray        section_id;           //  EVf_Section_ID values.
  VIntArray        section_address;      //  'address' of data 
  VInt2dArray      section_size;         //  sizes of the sections, used to make it possible to replace sections.
  VInt2dArray      section_unused_bytes; //  unused_bytes per section, used to make it possible to keep a free list


  //-----------------------------------------------------------------
  // Read the specified VToc from the file located at the specified.
  // offset.
  //-----------------------------------------------------------------
  int RetrieveVToc(int toffset);
};


inline const char* EVf_FlexVToc::Id()           const { return "EVf_FlexVToc"; };
inline int EVf_FlexVToc::GetNumTypes()  const { return section_id.GetSize(); } 
inline int EVf_FlexVToc::GetNumBlocks() const { return section_address.GetSize(); }
inline int EVf_FlexVToc::GetAddress(int n)    { return section_address[n]; };
inline int EVf_FlexVToc::GetOffset (int section_index, int addr_index) { return section_offset[section_index][addr_index]; }
inline int EVf_FlexVToc::GetDataSize (int section_index, int addr_index) { return section_size[section_index][addr_index] - GetBaseSectionSize(); }
inline EVf_Section_ID EVf_FlexVToc::GetSectionId(int n)  { return (EVf_Section_ID)section_id[n]; };

