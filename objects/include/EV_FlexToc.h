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

class EVf_FlexFile;
class EVf_FlexVToc;

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

const char* GetOpenModeName(EVf_OpenMode);
const char* GetUpdateModeName(EVf_UpdateMode);

class EVf_FlexToc: public EVf_Section
{
public:
  

  //-----------------------------------------------------------------
  // Constructor for the EVf_FlexToc, used by flexfile internals only
  //-----------------------------------------------------------------
    EVf_FlexToc (EVf_UpdateMode update, std::shared_ptr<std::iostream> fp, EVf_FlexFile* ff, EVf_WriteMode wr_mode = EVf_DefaultWriteMode);
  
  
  //-----------------------------------------------------------------
  // Destructor for EVf_FlexToc
  //-----------------------------------------------------------------
  virtual ~EVf_FlexToc        ();
  

  //-----------------------------------------------------------------
  // Move the file pointer to point to the specified section.
  //-----------------------------------------------------------------
  std::shared_ptr<std::iostream> PositionTo(EVf_Section_ID,int occurence);
  



  //=============================================================================
  //     Toc Read/write functions
  //=============================================================================
  
  //-----------------------------------------------------------------
  // Write the Specified section to the file
  //-----------------------------------------------------------------
  void SubmitSection (EVf_Section* section,int occurance = 0); 

  //-----------------------------------------------------------------
  // Read the specified section from the file
  //-----------------------------------------------------------------
  int RetrieveSection(EVf_Section* section,int occurance = 0);


  //-----------------------------------------------------------------
  // This methods remove all the sections contained in this Toc and
  // any subsiquent sub_tocs from the file. The space the sections 
  // were using is put back on the free list for reuse at a later time.
  //-----------------------------------------------------------------
  void RemoveAllSections();
  
  //-----------------------------------------------------------------
  // This methods remove all the the specified section for this
  // toc. The space used by this sections is put back on the free list 
  // for reuse at a later time.
  //-----------------------------------------------------------------
  void RemoveSection(EVf_Section_ID section_id,  int occurence = 0);

  //-----------------------------------------------------------------
  // Reads the section header for the PinData section  for the specified
  // pin_index. This method is only valid if the toc is used to store
  // many occurances of the same data type. This is used for 
  // PatternLV_Loader when loading all pins (use with EXTREME caution);
  //-----------------------------------------------------------------
  EVf_Section* ReadPinDataHeader(int pin_index, 
				 EVf_WriteMode wr_mode, 
				 bool force_seek=false, 
				 EVf_Section_ID target_section_id = EVf_VecNTSignalData_ID);
  
  //-----------------------------------------------------------------
  // Add a new SubToc to the Toc object
  //-----------------------------------------------------------------
  EVf_FlexToc* CreateSubToc(int occurence = 0);

  //-----------------------------------------------------------------
  // Add a new VToc to the Toc object
  //-----------------------------------------------------------------
  EVf_FlexVToc* CreateVToc(int occurence = 0);

  //-----------------------------------------------------------------
  // Read the specified SubToc from the file.
  //-----------------------------------------------------------------
  EVf_FlexToc* RetrieveSubToc(int occurence = 0);

  //-----------------------------------------------------------------
  // Read the specified VToc from the file
  //-----------------------------------------------------------------
  EVf_FlexVToc* RetrieveVToc(int occurence = 0);

  //-----------------------------------------------------------------
  // This method removes the specified TOC object from this TOC.
  //-----------------------------------------------------------------
  void RemoveToc(int occurence);

  

  //=============================================================================
  // Methods to access Toc record information 
  //=============================================================================

  //-----------------------------------------------------------------
  // Returns the total number of entries that are contained
  // by this Toc object.
  //-----------------------------------------------------------------
  int GetNumTocEntries() const;

  //-----------------------------------------------------------------
  // Returns the SectionOffset (seek_key) for the specified Toc entry
  //-----------------------------------------------------------------
  int GetSectionOffset(unsigned int which) const;
  
  //-----------------------------------------------------------------
  // Writes the Toc and its sub tocs to the flex file
  //-----------------------------------------------------------------
  int UpdateFile();

  //-----------------------------------------------------------------
  // Displays the contents of the FlexToc object
  //-----------------------------------------------------------------
  void DebugDump(FILE* fp = stderr,unsigned int indent = 0) const;

  //-----------------------------------------------------------------
  // Returns a string ID for the EVf_FlexToc object, used in DebugDump
  //-----------------------------------------------------------------
  const char* Id() const;

  //-----------------------------------------------------------------
  // Returns the Base size of the toc on the disk. This size includes
  // only the data that will be written reguardless of the number of
  // entries in the toc. This method is used for testing the flexfile.
  //-----------------------------------------------------------------
  static int GetBaseTocSize();

  // The EVf_FlexTest class is used for testing the flexfile object. 
  // it will have access to all the data members of this object so
  // it can verify propper operation of the object.
  friend class EVf_FlexTest;
  friend class EVf_FlexFile;
  friend class EVf_FlexVToc;
  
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
  // Read the specified Toc from the file located at the specified.
  // offset.
  //-----------------------------------------------------------------
  int RetrieveToc(int toffset);


  //-----------------------------------------------------------------
  // Reads all the tocs in the current toc and adds their disk block
  // to the free list, updates the section_pointer to point to the
  // memory resident object.
  //-----------------------------------------------------------------
  int RetrieveAllTocs();
  
  
  EVf_UpdateMode update_mode;         // EVf_NoUpdate, EVf_Immediate

  VIntArray      section_id;          // EVf_Section_ID for the sections contained in this Toc
  VIntArray      section_offset;      // offsets (seek_key) for each section contained in this Toc.
  VIntPtrArray   section_pointer;     // pointers to all the sections contained in this Toc
  VIntArray      section_occurrence;  // occurenece numbers for all the sections contained in this Toc
  VIntArray      section_size;        // sizes of the sections, used to make it possible to replace sections.
  VIntArray      section_unused_bytes;// unused_bytes per section, used to make it possible to keep a free list
};

inline int            EVf_FlexToc::GetNumTocEntries() const { return section_id.GetSize(); };
inline const char*    EVf_FlexToc::Id() const { return "EVf_FlexToc"; };

