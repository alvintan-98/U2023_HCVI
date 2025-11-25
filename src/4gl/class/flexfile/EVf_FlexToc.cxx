/*
    Module:  EVf_FlexToc.cxx
    Author:  Ed McLaughlin
      Date:  Feb. 5, 1993

   Purpose:

	     5/14/97 GLT removed unused code and modified to support file compression

*/

#include <ShmDebugInfo.hxx>
#include "EV_FlexFile.h"
#include <assert.h>
#include <string.h>
#include <primitives.h>

//-----------------------------------------------------------------------------
// Constructor for Flex File Table Of Contents object.
//-----------------------------------------------------------------------------
EVf_FlexToc::EVf_FlexToc(EVf_UpdateMode update, std::shared_ptr<std::iostream> fp, EVf_FlexFile* ff, EVf_WriteMode wr_mode): 
  
  EVf_Section(EVf_FlexToc_ID, fp, ff, wr_mode),
  update_mode(update),
#if defined(STAND_ALONE)
  section_id(BASE_SHMINFO, -1),
  section_offset(BASE_SHMINFO,-1, 1, 0),
  section_size(BASE_SHMINFO,-1),
  section_unused_bytes(BASE_SHMINFO,-1),
  section_pointer(BASE_SHMINFO,0),
  section_occurrence(BASE_SHMINFO,-1)
#else
  section_id(-1),
  section_offset(-1, 1, 0),
  section_size(-1),
  section_unused_bytes(-1),
  section_pointer(0),
  section_occurrence(-1)
#endif // defined(STAND_ALONE)
  

{
}




//-----------------------------------------------------------------------------
// Destructor
//-----------------------------------------------------------------------------
EVf_FlexToc::~EVf_FlexToc()
{
  int n_section_ids = section_id.GetSize();
  for (int section_index=0;section_index<n_section_ids;section_index++)
    {
      EVf_Section_ID id = (EVf_Section_ID)section_id[section_index];
      if (id == EVf_FlexToc_ID || id == EVf_FlexVToc_ID)
        {
	  EVf_Section* pnt = (EVf_Section*)section_pointer[section_index];
	  if (pnt != NULL)
	    delete pnt; 
        }
    }
}

//-----------------------------------------------------------------------------
//    Create a new sub-toc object.  Submit it to the current toc.
//-----------------------------------------------------------------------------
EVf_FlexToc *EVf_FlexToc::CreateSubToc(int occurence)
{

  EVf_FlexToc *subtoc = new EVf_FlexToc(update_mode, file_ptr, flexfile, write_mode);
  
  SubmitSection (subtoc, occurence);
  return subtoc;
}

//-----------------------------------------------------------------------------
//    Create a new vtoc object.  Submit it to the current toc.
//-----------------------------------------------------------------------------
EVf_FlexVToc *EVf_FlexToc::CreateVToc (int occurence)
{

  EVf_FlexVToc *v_toc = new EVf_FlexVToc(update_mode, file_ptr, flexfile, write_mode);
  
  SubmitSection (v_toc, occurence);
  return v_toc;
}




//-----------------------------------------------------------------------------
// write the specified occurance of the specified section to the file. If the 
// section already exist in the file, it will be replaced if the new section is
// the same size of smaller than the existing copy. If the new section is bigger
// than the existing one, the free list will be searched to see if there are empty
// spaces in the file that are big enough for the new section. If not the new 
// section will be written to the end of the file, and the old section will be 
// added to the free sections list.
//-----------------------------------------------------------------------------
void EVf_FlexToc::        
SubmitSection (EVf_Section* section, int occurrence)
{
  
  EVf_Section_ID id = section -> GetSectionId ();

  // initialize file I/O information for the section
  section->SetFilePtr(file_ptr);
  section->SetFlexFileObj(flexfile);
  //  Check if this section/occurrence is already in the toc. 
  
  int found = FALSE;
  int section_ix = 0;
  
  int n_section_ids = section_id.GetSize();
  int* section_ids = section_id.GetArray();
  int* section_occurrences = section_occurrence.GetArray();
  for (section_ix = 0; section_ix<n_section_ids; section_ix++) 
    if ((section_ids[section_ix] == id)  && (section_occurrences[section_ix] == occurrence))
      {
	found = TRUE;
	// set the offset, size and unused_bytes in the object. This is the
	// information that was obtained when the TOC was read from the disk.
	// This corresponds to the section that is on disk now (the orignal section)
	section->SetOffset(section_offset[section_ix]);
	section->SetSectionSize(section_size[section_ix]);
	section->SetUnusedBytes(section_unused_bytes[section_ix]);
	break;
      }


  // write the section to the flex file.
  int status = section->FLWriteSection(found, update_mode);
  
  // update the offset, section size, and unused bytes. The FLWriteSection method 
  // updates the information in the object. This code makes sure that the TOC information
  // corresponds to the object that is on disk.
  section_offset[section_ix] = section->GetOffset();
  section_size[section_ix] = section->GetSectionSize();
  section_unused_bytes[section_ix] = section->GetUnusedBytes();
  if (id == EVf_FlexToc_ID || id == EVf_FlexVToc_ID) {
      section_pointer[section_ix] = (intptr_t)section; // 32_to_64_porting
  }

  if (found == FALSE)
    {
      section_id[section_ix] = id;
      section_occurrence[section_ix] = occurrence;
    }
  
}


//-----------------------------------------------------------------------------
//  Finds the required section in the toc and loads it into the users object.
//  Return the file offset of the section or zero if not found and -1 if there
//  was a problem reading the file.
//-----------------------------------------------------------------------------
int EVf_FlexToc::        
RetrieveSection (EVf_Section* section, int occurrence)
{

  assert(file_ptr);
  assert(section);
  assert(occurrence >= 0 );

  // initialize file I/O information for the section
  section->SetFilePtr(file_ptr);
  section->SetFlexFileObj(flexfile);

  EVf_Section_ID id = section->GetSectionId();
  int sec_offset = -1;
  int stat = 0;
  int n_section_ids = section_id.GetSize();

  // using the TOC section_id, section_occurence and section_offset data
  // members find the offset for the requested section.
  int ix = 0;
  for (ix=0;ix<n_section_ids;ix++)
    {
      if (section_id[ix] == id && section_occurrence[ix] == occurrence)
        {
	  sec_offset = section_offset[ix];
	  break;
        }
    }
  
  if (sec_offset == -1) return 0; // Error, section is not on disk

  
  stat = file_ptr->seekg(sec_offset).fail();
  if (stat!=0) return 0; // Error 

  // set the section_offset, section_size and unused_bytes in the object
  section->SetOffset(sec_offset);

  // Tocs and VTocs store their section size and unused bytes in the object
  // (for all other sections the size and unused_bytes comes from the TOC or
  // VTOC section_size, and section_unused_bytes lists.
  if (id != EVf_FlexToc_ID && id != EVf_FlexVToc_ID)
    {
      section->SetSectionSize(section_size[ix]);
      section->SetUnusedBytes(section_unused_bytes[ix]);
    }
  else
    section_pointer[ix] = (intptr_t)section; // 32_to_64_porting


  if (section->GetWriteMode() == EVf_WriteCompressed || EVf_FlexFile::write_compressed)
    InitDecompression();
  
  // Read the section from the disk;
  stat = section->FlexRead();

  if (section->GetWriteMode() == EVf_WriteCompressed || EVf_FlexFile::write_compressed)
    InflateReset();

  if ((id != EVf_FlexToc_ID && id != EVf_FlexVToc_ID) &&
      (section->GetWriteMode() == EVf_WriteCompressed || EVf_FlexFile::write_compressed) &&
      (section->GetBlockSize() == -1 || stat == -1))
    
    // error unable to correcly read the compressed data from the file.
    sec_offset = -1;
    

  return sec_offset;
}

//-----------------------------------------------------------------
// Reads the section header for the PinData section  for the specified
// pin_index. This method is only valid if the toc is used to store
// many occurances of the same data type. This is used for 
// PatternLV_Loader when loading all the pins (use with EXTREME caution);
//-----------------------------------------------------------------
EVf_Section*  EVf_FlexToc::
ReadPinDataHeader(int pin_index, 
		  EVf_WriteMode wr_mode, 
		  bool force_seek, 
		  EVf_Section_ID target_section_id)
{

  int sec_offset = -1;
  int n_section_ids = section_id.GetSize();

  // using the TOC section_id, section_occurence and section_offset data
  // members find the offset for the requested section.
  
  int section_index = 0;
  for (section_index=0; section_index < n_section_ids; section_index++)
    {
      if (section_id[section_index] == target_section_id && section_occurrence[section_index] == pin_index)
        {
	  sec_offset = section_offset[section_index];
	  break;
        }
    }
  
  if (sec_offset > 0) 
    { 
      // The pin data is normall stored in order in the file. Check to see if this
      // is the case, if it is avoid doing the seek. Otherwise seek to the offset
      // on the disk (Always seek for pin 0)
      // 
      if ((pin_index == 0) || 
	  (section_unused_bytes[section_index-1] > 0) || 
	  (section_offset[section_index-1] + section_size[section_index-1] != section_offset[section_index]) ||
	  force_seek == true)
	{
          int stat = file_ptr->seekg(sec_offset).fail();
	  if (stat != 0)
	    return 0; // Error
	}
      
      EVf_Section_ID id = (EVf_Section_ID) section_id[pin_index];
      EVf_Section* section = new EVf_Section(id, file_ptr, flexfile, wr_mode);
      section->SetSectionSize(section_size[pin_index]);
      section->SetOffset(sec_offset);
      section->SetUnusedBytes(section_unused_bytes[pin_index]);
      
      if (section->GetWriteMode() == EVf_WriteCompressed || EVf_FlexFile::write_compressed)
	{
	  InitDecompression();
	  section->SetAutoInit();
	}
      
      int bytes_read = section->FlexRead();
      
      return section;
    }
  
  return NULL;
}


//-----------------------------------------------------------------------------
// Returns a pointer to the specified Toc object
//-----------------------------------------------------------------------------
EVf_FlexToc* EVf_FlexToc::        
RetrieveSubToc(int occurrence)
{

  //  Look to see if it already exists and is in memory.  
  
  int found = FALSE;
  int index = 0;
  
  int n_section_ids = section_id.GetSize();
  for (index=0;index<n_section_ids && found == FALSE; index++) 
    if (section_id[index] == EVf_FlexToc_ID && section_occurrence[index] == occurrence)
      {
	found = TRUE;
	break;
      }
  
  if (found)
    {
      
      EVf_FlexToc* retval = (EVf_FlexToc*) section_pointer[index];
      if (retval != NULL) 
        {
	  return retval;
        }
    }
  
  // toc is not in memory, Make a TOC object, fill it out from disk section and return a pointer to it. 
  
  EVf_FlexToc* subtoc = new EVf_FlexToc(update_mode, file_ptr, flexfile, write_mode);
  
  int sec_offset = RetrieveSection (subtoc, occurrence);
  if (sec_offset <= 0) 
    {
      delete subtoc;
      return 0;
    }
  return subtoc;
}

//-----------------------------------------------------------------------------
// Read the Toc at the specified offset into this object
//-----------------------------------------------------------------------------
int EVf_FlexToc::        
RetrieveToc(int toffset)
{
  int bytes_read = 0;
  int stat = 0;

  // seek to absolute location in file, offset bytes from begining of file
  stat = file_ptr->seekg(toffset).fail();
  if (stat != 0) return 0;

  if (GetWriteMode() == EVf_WriteCompressed || EVf_FlexFile::write_compressed)
    InitDecompression();
  
  bytes_read = FlexRead();

  if (GetWriteMode() == EVf_WriteCompressed || EVf_FlexFile::write_compressed)
    InflateReset();

  SetOffset(toffset);
  return bytes_read;
}



//-----------------------------------------------------------------------------
// Returns a pointer to the specified VTOC object.
//-----------------------------------------------------------------------------
EVf_FlexVToc * EVf_FlexToc::        
RetrieveVToc(int occurrence)
{
  
  //  Look to see if it already exists and is in memory. 
  
  int index = 0;
  int found = FALSE;
  int n_section_ids = section_id.GetSize();
  for (index=0;index<n_section_ids && found == FALSE;index++) 
    if (section_id[index] == EVf_FlexVToc_ID && section_occurrence[index] == occurrence)
      {
	found = TRUE;
	break;
      }
  
  if (found)
    {
      EVf_FlexVToc* retval = (EVf_FlexVToc*) section_pointer[index];
      if (retval != NULL) return retval;
    }
  
  // VToc not found in memory, Make a TOC object, fill it out from disk section and return a pointer to it. 
  
  EVf_FlexVToc *vtoc = new EVf_FlexVToc(update_mode, file_ptr, flexfile, write_mode);
  int sec_offset = RetrieveSection (vtoc, occurrence);
  if (sec_offset <= 0) {
    delete vtoc;
    return 0;
  }
  return vtoc;
}




//-----------------------------------------------------------------
// Reads all the tocs in the current toc into memory, and add their 
// disk block to the free list, updates the section_pointer to point to the
// memory resident object.
//-----------------------------------------------------------------
int EVf_FlexToc::        
RetrieveAllTocs()

{
  int status  = 1;
  int n_section_ids = section_id.GetSize();
  for (int ix = 0; ix < n_section_ids; ix++) 
    {
      EVf_Section_ID id = (EVf_Section_ID)section_id[ix];
      int toffset = section_offset[ix];
      if (toffset <=  0) return 0;
      
      flexfile->UpdateSectionsUsed(id);
      switch (id) {
      case EVf_FlexToc_ID:
	{
	  // create the new toc  
	  EVf_FlexToc* toc = new EVf_FlexToc(update_mode, file_ptr, flexfile);

	  // read the toc from the file
	  status = toc->RetrieveToc(toffset);
	  if (status <=  0) {
	      delete toc;
	      return 0;
	  }
	  
	  // set the section_pointer to point to it.
	  section_pointer[ix] = (intptr_t)toc; // 32_to_64_porting
	  
	  // get all the TOCS contained by this toc
	  status = toc->RetrieveAllTocs();
	  if (status <=  0) return 0;
	}	  
      break;
      
      
      case EVf_FlexVToc_ID:
	{
	  // create the new vtoc  
	  EVf_FlexVToc* vtoc = new EVf_FlexVToc(update_mode, file_ptr, flexfile);
	  
	  // read the toc from the file
	  status = vtoc->RetrieveVToc(toffset);
	  if (status <=  0) {
	      delete vtoc;
	      return 0;
	  }
	  
	  // set the section_pointer to point to it.
	  section_pointer[ix] = (intptr_t)vtoc; // 32_to_64_porting
	  status = vtoc->RetrieveAllTocs();
	  if (status <=  0) return 0;
	}

      break;
      default:
	break;
      }
      
    }

  // add the block that contained this toc to the free list.
  int size = EVf_Section::GetSectionSize();
  int toc_offset = GetOffset();
  flexfile->AddBlockToFreeList(toc_offset, size);
  // account for old unused bytes for this section (this section has been added
  // to the free list or modified and replaced (thus the unused bytes changed)
  flexfile->DecUnusedBytes(unused_bytes); 
  SetUnusedBytes(0);

  if (toc_offset >= flexfile->GetLastDataByte())
    flexfile->DecTotalBytes(size);
  return status;
}

//-----------------------------------------------------------------
// This methods remove all the the specified section for this
// toc. The space used by this sections is put back on the free list 
// for reuse at a later time.
//-----------------------------------------------------------------
void EVf_FlexToc::
RemoveSection(EVf_Section_ID sectionid,  int occurence)
{

  int stat = -1;
  int n_section_ids = section_id.GetSize();
  int sec_index = 0;
  for (sec_index = 0;sec_index < n_section_ids;sec_index++)
    {
      if (section_id[sec_index] == sectionid && section_occurrence[sec_index] == occurence)
	  break;
    }

  if (sec_index >= n_section_ids) return;
      
  switch (sectionid) {
  case EVf_FlexToc_ID:
    {
      EVf_FlexToc* toc_ptr = (EVf_FlexToc*) section_pointer[sec_index];
      if (toc_ptr == NULL) break;
      toc_ptr ->RemoveAllSections ();
      
      delete toc_ptr;
      section_offset[sec_index] = -1;
      section_pointer[sec_index] = 0;
      section_size[sec_index] = 0;
    }
  break;
      
  case EVf_FlexVToc_ID:
    {
      EVf_FlexVToc* vtoc_ptr = (EVf_FlexVToc*) section_pointer[sec_index];
      if (vtoc_ptr == NULL) break; 
      vtoc_ptr->RemoveAllSections();
      
      delete vtoc_ptr;
      section_offset[sec_index] = -1;
      section_pointer[sec_index] = 0;
      section_size[sec_index] = 0;
    }
      break;
      
  default:
    {
      int sec_offset = section_offset[sec_index];
      if (sec_offset == -1) break;
      
      int size = section_size[sec_index];
      flexfile->AddBlockToFreeList(sec_offset, size);
      
      // account for old unused bytes for this section (this section has been added
      // to the free list or modified and replaced (thus the unused bytes changed)
      flexfile->DecUnusedBytes(section_unused_bytes[sec_index]); 
      
      section_offset[sec_index] = -1;
      section_pointer[sec_index] = 0;
      section_size[sec_index] = 0;
      break;
    }
  }
}
  

//-----------------------------------------------------------------
// This methods remove all the sections contained in this Vtoc from 
// the file. The space the sections were using is put back on the
// free list for reuse at a later time.
//-----------------------------------------------------------------
void EVf_FlexToc::
RemoveAllSections()
{
  int n_section_ids = section_id.GetSize();
  for (int ix = 0; ix < n_section_ids; ix++) 
    {
      
      EVf_Section_ID id = (EVf_Section_ID)section_id[ix];
      
      switch (id) {
      case EVf_FlexToc_ID:
	{
	  EVf_FlexToc* toc_ptr = (EVf_FlexToc*) section_pointer[ix];
	  if (toc_ptr == NULL) break;
	  toc_ptr ->RemoveAllSections ();
	  
	  delete toc_ptr;
	  section_offset[ix] = -1;
	  section_pointer[ix] = 0;
	  section_size[ix] = 0;
	}
      break;
      
      case EVf_FlexVToc_ID:
	{
	  EVf_FlexVToc* vtoc_ptr = (EVf_FlexVToc*) section_pointer[ix];
	  if (vtoc_ptr == NULL) break; 
	  vtoc_ptr->RemoveAllSections();
	  
	  delete vtoc_ptr;
	  section_offset[ix] = -1;
	  section_pointer[ix] = 0;
	  section_size[ix] = 0;
	}
      break;
      
      default:
	{
          flexfile->RemoveSectionsUsed(id);
	  int sec_offset = section_offset[ix];
	  if (sec_offset == -1) break;
	  
	  int size = section_size[ix];
	  flexfile->AddBlockToFreeList(sec_offset, size);
	  
	  // account for old unused bytes for this section (this section has been added
	  // to the free list or modified and replaced (thus the unused bytes changed)
	  flexfile->DecUnusedBytes(section_unused_bytes[ix]); 
	  
	  section_offset[ix] = -1;
	  section_pointer[ix] = 0;
	  section_size[ix] = 0;
	  break;
	}
      }
    }
}
  

//-----------------------------------------------------------------
// This method removes the specified TOC object from this TOC.
//-----------------------------------------------------------------
void EVf_FlexToc::
RemoveToc(int occurrence)
{
  //  Look to see if it already exists and is in memory.  
  
  int found = FALSE;
  int index = 0;
  
  int n_section_ids = section_id.GetSize();
  for (index=0;index<n_section_ids && found == FALSE; index++) 
    if (section_id[index] == EVf_FlexToc_ID && section_occurrence[index] == occurrence)
      {
	found = TRUE;
	break;
      }
  
  if (found)
    {
      
      EVf_FlexToc* toc_ptr = (EVf_FlexToc*) section_pointer[index];
      if (toc_ptr == NULL) return;

      delete toc_ptr;
      
      // remove the specified toc
      section_pointer[index] = 0;
      section_offset[index] = -1;
    }
}





// -------------------------------------------------------------------------- 
//    Update the file. Any sections that need to be written or rewritten, do it now.
//    Returns an offset if the file was written. 
//    The offset is where this toc was written and us saved by parent toc.
// -------------------------------------------------------------------------- 
int EVf_FlexToc::        
UpdateFile ()
{
  int ix = 0;
  int toc_offset = -1;
  
  /*  Loop through all tocs in memory. Enter each to update.  */
  
  int n_section_ids = section_id.GetSize();
  for (ix = 0; ix < n_section_ids; ix++) {
    
    EVf_Section_ID id = (EVf_Section_ID)section_id[ix];
    
    if (section_offset[ix] == -1 && section_pointer[ix] == 0)
      {
	// this section is no longer used, remove it from the list
	// and update the number of sectionids and the ix, since
	// the next time through the loop we want to look at this
	// same index
	section_id.Squeeze(ix);
	section_occurrence.Squeeze(ix);
	section_offset.Squeeze(ix);
	section_size.Squeeze(ix);
	section_unused_bytes.Squeeze(ix);
	section_pointer.Squeeze(ix);
	ix--;
	n_section_ids--;
	continue;
      }
    
    switch (id) {
    case EVf_FlexToc_ID:
      {
	EVf_FlexToc* pnt = (EVf_FlexToc*) section_pointer[ix];
	toc_offset = pnt -> UpdateFile ();
	if (toc_offset > 0) {
	  section_offset[ix] = toc_offset;
	}
      }
    break;
    case EVf_FlexVToc_ID:
      {
	EVf_FlexVToc* vpnt = (EVf_FlexVToc*) section_pointer[ix];

	toc_offset = vpnt -> UpdateFile ();
	if (toc_offset >0) {
	  section_offset[ix] = toc_offset;
	}
      }
    break;
    default:
      break;
    }
  }
  
  // tell the fileio object about the compression mode and flexfile
  SetFlexFileObj(flexfile);
  
  // update the toc section of the file
  // FALSE-> section_exists is false, Write the TOC to the file, TRUE-> writing_toc
  
  int status = FLWriteSection(FALSE, update_mode, TRUE);
  toc_offset = GetOffset();
  
  return toc_offset;
}
/* ========================================================================== */
const char *SectionTypeNames[] = {
    "EVf_LastTocEntry",
    "EVf_EmptySection_ID", "EVf_FlexToc_ID", "EVf_FlexVToc_ID",
    "EVf_FileRef_ID", "EVf_BackFileRef_ID",

"EVf_LastSection_ID"};


//-----------------------------------------------------------------------------
// Displays the contents of the FlexToc Object
//-----------------------------------------------------------------------------
void EVf_FlexToc::
DebugDump (FILE * df, unsigned int indent) const
{

    this->EVf_Section::DebugDump (df,indent);

    fprintf (df, "\n%sEVf_FlexToc:: (%s)\n", EV_NS(" "), EV_NS(__FILE__));
    fprintf (df, "%s        this: %0*tx\n", EV_NS(" "),int(sizeof(uintptr_t)<<1),(uintptr_t)this); // 32_to_64_porting
    const char* yyy = GetUpdateModeName(update_mode) ;
    fprintf(df, "%s Update_mode: %d <=> %s\n", EV_NS(" "), update_mode,
        EV_NS(yyy) );
    fprintf (df, "%s    flexfile: %0*tx\n", EV_NS(" "),int(sizeof(uintptr_t)<<1),(uintptr_t)flexfile); // 32_to_64_porting
    int n_section_ids = GetNumTocEntries();;
    fprintf (df, "\n%s  Num Entries: %d\n", EV_NS(" "), GetNumTocEntries ());
    if (n_section_ids)
      {
        fprintf (df, "\n%s     offset   mem_ptr   occ     size EVf_Section_ID\n", EV_NS(" "));
	for (int ix = 0; ix < n_section_ids; ix++) 
	  {
	    fprintf (df, "%s%3d. %08x %08lx %4d %8d %d <=> %s", EV_NS(" "), ix,
		     section_offset[ix], section_pointer[ix], section_occurrence[ix], EVf_Section::GetSectionSize(),
		     section_id[ix],EV_NS(::GetSectionName ((EVf_Section_ID) section_id[ix])));
	    fprintf (df, "\n");
	  }
      }
}

/* -------------------------------------------------------------------------- */







