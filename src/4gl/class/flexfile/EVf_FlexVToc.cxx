/*
    Module:  EVf_FlexVToc.cxx
    Author:  Ed McLaughlin
      Date:  March 22, 1993
*/

#define __STDC_FORMAT_MACROS
#include <inttypes.h>
#include <ShmDebugInfo.hxx>
#include <EV_FlexFile.h>
#include <assert.h>
#include <string.h>
#include <primitives.h>

//-----------------------------------------------------------------------------
//  Constructor for the EVf_FlexVToc, used by flexfile internals only
//-----------------------------------------------------------------------------
EVf_FlexVToc::
EVf_FlexVToc (EVf_UpdateMode update, std::shared_ptr<std::iostream> fp, EVf_FlexFile* ff, EVf_WriteMode wr_mode):

  EVf_Section(EVf_FlexVToc_ID, fp, ff, wr_mode),
  update_mode(update),
#if defined(STAND_ALONE)
  section_pnt(BASE_SHMINFO,0),
  section_offset(BASE_SHMINFO,-1),
  section_id(BASE_SHMINFO),
  section_address(BASE_SHMINFO,-1),
  section_size(BASE_SHMINFO,-1),
  section_unused_bytes(BASE_SHMINFO,-1)
#else
  section_pnt(0),
  section_offset(-1),
  section_id(),
  section_address(-1),
  section_size(-1),
  section_unused_bytes(-1)
#endif //defined STAND_ALONE)
  
{
}


//-----------------------------------------------------------------------------
// Destructor for EVf_FlexVToc
//-----------------------------------------------------------------------------
EVf_FlexVToc::
~EVf_FlexVToc ()
{
  int n_section_ids = section_id.GetSize();
  for (int section_index=0;section_index<n_section_ids;section_index++)
    {
      EVf_Section_ID id = (EVf_Section_ID)section_id[section_index];
      if (id == EVf_FlexToc_ID)
        {
	  int n_addrs = section_address.GetSize();
	  for (int addr_index =0; addr_index <n_addrs; addr_index++) 
	    {

	      EVf_Section* pnt = (EVf_Section*)section_pnt[section_index][addr_index];
		    delete pnt;
	    }
        }
    }

}




//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void EVf_FlexVToc::SubmitSection (EVf_Section *section, int address)
{

  EVf_Section_ID id = section->GetSectionId();
  int n_ids = section_id.GetSize (); // set up for a new ID value.
  int id_index = n_ids;

  // initialize file I/O information for the section
  section->SetFilePtr(file_ptr);
  section->SetFlexFileObj(flexfile);

  int n_addresses = section_address.GetSize ();
  int address_index = n_addresses;

  int new_element = FALSE;  
    
  //  see if this section_id is already contained in the VTOC.
    
  int index = 0;
  for (index = 0; index < n_ids && section_id[index] != id; index++);
  if (index < n_ids && section_id[index] == id)
    id_index = index;
  else
    {
      // new id, clear the information for the new row for each address
      for (int addr_index = 0; addr_index < n_addresses; addr_index++)
        {
	  section_offset[id_index][addr_index] = -1;
	  section_pnt[id_index][addr_index] = 0;
	  section_size[id_index][addr_index] = 0;
	  section_unused_bytes[id_index][addr_index] = 0;
        }
      new_element = TRUE;
    }
  
  
  /*  Search the address array for a match. If none, its a new one. [row] */
  
  for (index = 0; index < n_addresses && section_address[index] != address; index++);
  if (index < n_addresses && section_address[index] == address)
    address_index = index;
  else
    {
      // new address, clear the information for all the ids for this address
      for (int section_index = 0; section_index < n_ids; section_index++)
        {
	  section_offset[section_index][address_index]= -1;
	  section_pnt[section_index][address_index] = 0;
	  section_size[section_index][address_index]= 0;
	  section_unused_bytes[section_index][address_index]= 0;
        }
      new_element = TRUE;
    }

  // check to see if this element is really a new element or not. If the
  // id was already used and the address has already been used new_element
  // will be false (this will happen at the second_id, second addr of the 
  // VTOC, even though the new section is new). This check makes sure that
  // the section is by checking the section_offset.
  if (new_element == FALSE && section_offset[id_index][address_index] == -1)
    new_element = TRUE;

  // set the contents of the offset, size and unused bytes in the object if
  // this object is replacing an existing object. These values will be set to
  // the value of the existing object to start. The FLWriteSection method will
  // update them if needed
  if (new_element == FALSE)
    {
    section->SetOffset(section_offset[id_index][address_index]);
    section->SetSectionSize(section_size[id_index][address_index]);
    section->SetUnusedBytes(section_unused_bytes[id_index][address_index]);
    }

  int status = section->FLWriteSection(new_element == FALSE, update_mode);

  // update the values of the offset, size and unused bytes in the VTOC list
  section_offset[id_index][address_index] = section->GetOffset();
  section_size[id_index][address_index] = section->GetSectionSize();
  section_unused_bytes[id_index][address_index] = section->GetUnusedBytes();
  if (id == EVf_FlexToc_ID)
    section_pnt[id_index][address_index] = (intptr_t)section;

  if (new_element)
    {
      section_id[id_index] = id;
      section_address[address_index] = address;
    }
  
}


//-----------------------------------------------------------------------------
// Read the specified section from the file. Return the file offset of the 
// section or zero if not found and -1 if there was a problem reading the file.
//-----------------------------------------------------------------------------
int  EVf_FlexVToc::RetrieveSection(EVf_Section* section,int address)
{

  assert(section);
  assert(address >= 0);

  int stat = 0;
  EVf_Section_ID needed_id = section->GetSectionId();

  // initialize file I/O information for the section
  section->SetFilePtr(file_ptr);
  section->SetFlexFileObj(flexfile);

  int size = section_id.GetSize();
  int section_index=0;
  for (section_index=0; section_index<size && section_id[section_index] != needed_id; section_index++);
  if (section_id[section_index] != needed_id) return -1;  // error cannot find section in VTOC


  // This loop finds the best fit for the row (address). We want 
  // the block that  has the specified address in it.

  // find the best address match 
  int best_addr_index = 0;
  int n_addrs = section_address.GetSize();
  for (int addr_index =0; addr_index <n_addrs; addr_index++) 
    {
      if (section_address[addr_index] <= address && 
	  section_address[addr_index] >= section_address[best_addr_index])
	best_addr_index = addr_index;
    }


  int sec_offset = section_offset[section_index][best_addr_index];
  if (sec_offset > 0) 
    { 
      stat = file_ptr->seekg(sec_offset).fail();
      if (stat != 0)
	return 0; // Error

      // set the section_offset, section_size and unused_bytes in the object
      section->SetOffset(sec_offset);
      section->SetSectionSize(section_size[section_index][best_addr_index]);
      section->SetUnusedBytes(section_unused_bytes[section_index][best_addr_index]);
      
      if (section->GetWriteMode() == EVf_WriteCompressed || EVf_FlexFile::write_compressed)
	InitDecompression();
      
      int stat_inner = section->FlexRead();
      
      if (section->GetWriteMode() == EVf_WriteCompressed || EVf_FlexFile::write_compressed)
	InflateReset();
      
      if (section_id[section_index] == EVf_FlexToc_ID)
	section_pnt[section_index][best_addr_index]= (intptr_t) section;

      if ((needed_id != EVf_FlexToc_ID && needed_id != EVf_FlexVToc_ID) &&
	  (section->GetWriteMode() == EVf_WriteCompressed || EVf_FlexFile::write_compressed) &&
	  (section->GetBlockSize() == -1 || stat_inner == -1))
	
	// error, did not read the block correctly
	sec_offset = -1;

      return sec_offset;
    }

  return 0;
}


//-----------------------------------------------------------------------------
//    Create a sub-toc object for the specified section_index, addr_index pair.  
//    Submit it to the current VToc.
//-----------------------------------------------------------------------------
EVf_FlexToc *EVf_FlexVToc::CreateSubToc(int address)
{

  EVf_FlexToc *subtoc = new EVf_FlexToc(update_mode, file_ptr, flexfile, write_mode);
  SubmitSection (subtoc, address);
  return subtoc;
}



//-----------------------------------------------------------------------------
// Returns a pointer to the specified Toc object
//-----------------------------------------------------------------------------
EVf_FlexToc* EVf_FlexVToc::        
RetrieveSubToc(int address, int contains_index)
{

  //  Look to see if it already exists and is in memory.  
  
  int found = FALSE;

  int size = section_id.GetSize();
  int section_index = 0;
  for (section_index=0; section_index<size && section_id[section_index] != EVf_FlexToc_ID; section_index++);
  if (section_index == size || section_id[section_index] != EVf_FlexToc_ID) return NULL;  // error cannot find TOC section in VTOC


  // This loop finds the best fit for the row (address). We want 
  // the block that  has the specified address in it.

  // find the best address match 
  int best_addr_index = 0;
  if (contains_index == FALSE)
    {
      int n_addrs = section_address.GetSize();
      for (int addr_index =0; addr_index <n_addrs; addr_index++) 
	{
	  if (section_address[addr_index] <= address && 
	      section_address[addr_index] >= section_address[best_addr_index])
	    best_addr_index = addr_index;
	}
    }
  else
    best_addr_index = address;
      
  // the section offset should point to the TOC object for this VTOC and section address
  int sec_offset = section_offset[section_index][best_addr_index];
  if (sec_offset <= 0) return NULL;
      
  // Check to see if the TOC is already in memory
  EVf_FlexToc* retval = (EVf_FlexToc*) section_pnt[section_index][ best_addr_index];
  if (retval != NULL)
    {
      return retval;
    }
  
  // toc is not in memory, Make a TOC object, fill it out from disk section and return a pointer to it. 
  
  EVf_FlexToc* subtoc = new EVf_FlexToc(update_mode, file_ptr, flexfile, write_mode);
  
  sec_offset = RetrieveSection (subtoc, section_address[best_addr_index]);
  if (sec_offset <= 0) 
    {
      delete subtoc;
      return NULL;
    }
  return subtoc;
}

//-----------------------------------------------------------------------------
// Reads the section header for the section at the specified section, addr index
// pair. Returns the BaseClass Section (contains data_size, and  user values.
//-----------------------------------------------------------------------------
EVf_Section*  EVf_FlexVToc::ReadSectionHeader(int section_index, int addr_index)
{

  int bytes_read = 0;
  int stat = 0;
  int sec_offset = section_offset[section_index][addr_index];
  if (sec_offset > 0) 
    { 
      stat = file_ptr->seekg(sec_offset).fail();
      if (stat != 0)
	return 0; // Error

      EVf_Section* section = new EVf_Section((EVf_Section_ID)section_id[section_index], file_ptr, flexfile);
      section->SetSectionSize(section_size[section_index][addr_index]);
      section->SetOffset(sec_offset);
      section->SetUnusedBytes(section_unused_bytes[section_index][addr_index]);

      if (section->GetWriteMode() == EVf_WriteCompressed || EVf_FlexFile::write_compressed)
	{
	InitDecompression();
	section->SetAutoInit();
	}

      int stat_inner = section->FlexRead();

      return section;
    }

  return NULL;
}




//-----------------------------------------------------------------------------
// Chages the Section address in the VTOC from the old_addresss to
// the new address.
//-----------------------------------------------------------------------------
void EVf_FlexVToc::ResetSectionAddress(int old_address,int new_address)
{
  //int ok = FALSE;
  int n_blocks = GetNumBlocks();
  for (int addr_index =0; addr_index < n_blocks; addr_index++)
    if (section_address[addr_index] == old_address) 
      {
	section_address[addr_index] = new_address;
	//ok = TRUE;
	break;
      }
  //assert(ok);
  return; 
};


//------------------------------------------------------------------
// Inserts a block for the specified addrees in the VTOC if it does
// not already exist. This  method is called when a block is inserted
// into the WorkSpace. This creates the corresponding VTOC entries to 
// support writing the new block.
//------------------------------------------------------------------
void EVf_FlexVToc::
InsertAddress(int address)
{
  // find the address index to insert the new address entry after

  int n_addrs = section_address.GetSize();
  int addr_index = 0;
  for (addr_index =0; addr_index <n_addrs && section_address[addr_index] < address; addr_index++);
  if (section_address[addr_index] == address) return;  // no need to insert a new block it already exists.

  // insert a space in each of the arrays for the new address and initialize its
  // contents.
  section_address.Skootch(addr_index);
  section_address[addr_index] = address;

  int n_ids = section_id.GetSize (); // set up for a new ID value.
  for (int section_index = 0; section_index < n_ids; section_index++)
    {
      section_offset[section_index].Skootch(addr_index);
      section_offset[section_index][addr_index]= -1;

      section_pnt[section_index].Skootch(addr_index);
      section_pnt[section_index][addr_index] = 0;

      section_size[section_index].Skootch(addr_index);
      section_size[section_index][addr_index]= 0;

      section_unused_bytes[section_index].Skootch(addr_index);
      section_unused_bytes[section_index][addr_index]= 0;
    }
}

//-----------------------------------------------------------------------------
// Read the VToc at the specified offset into this object
//-----------------------------------------------------------------------------
int EVf_FlexVToc::        
RetrieveVToc(int toffset)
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

//-----------------------------------------------------------------
// Reads all the tocs in the current VToc into memory, and add their 
// disk block to the free list, updates the section_pointer to point to the
// memory resident object.
//-----------------------------------------------------------------
int EVf_FlexVToc::        
RetrieveAllTocs()

{
  int status  = 1;
  int n_section_ids = section_id.GetSize();
  for (int section_index = 0; section_index < n_section_ids; section_index++) 
    {
      EVf_Section_ID id = (EVf_Section_ID)section_id[section_index];
      flexfile->UpdateSectionsUsed(id);
      
      switch (id) {
      case EVf_FlexToc_ID:
	{
	  
	  int n_addrs = section_address.GetSize();
	  for (int addr_index =0; addr_index <n_addrs; addr_index++) 
	    {
	      // the toffset should point to the TOC object for this VTOC and section address
	      int toffset =  section_offset[section_index][addr_index];
	      if (toffset <= 0) return 0;
	      
	      // create the new toc object
	      EVf_FlexToc* toc = new EVf_FlexToc(update_mode, file_ptr, flexfile);
	      
	      // read the toc from the file
	      status = toc->RetrieveToc(toffset);
	      if (status <=  0) 
	      {
	        delete toc;
	        return 0;  
	      }
	      
	      // set the section_pointer to point to it.
	      section_pnt[section_index][addr_index] = (intptr_t)toc;
	      
	      // get all the TOCS contained by this toc
	      status = toc->RetrieveAllTocs();
	      if (status <=  0) return 0;
	    }
	}	  
      break;
      

      // The following code will only be needed if the VTOC object is allowed to contain 
      // a VTOC object. This is not currently allows, this the code has been commented out.
      // It is left here in case that option is implemented in the future.

      /*
      case EVf_FlexVToc_ID:
	{
	  
	  int n_addrs = section_address.GetSize();
	  for (int addr_index =0; addr_index <n_addrs; addr_index++) 
	    {
	      // the toffset should point to the TOC object for this VTOC and section address
	      int toffset =  section_offset[section_index][addr_index];
	      if (sec_offset <= 0) return NULL;
	      
	      // create the new vtoc  
	      EVf_FlexVToc* vtoc = new EVf_FlexVToc(update_mode, file_ptr, flexfile);
	      
	      // read the toc from the file
	      status = vtoc->RetrieveVToc(toffset);
	      if (status <=  0) return 0;
	      
	      // set the section_pointer to point to it.
	      section_pnt[section_index][addr_index] = (intptr_t)vtoc;
	      status = vtoc->RetrieveAllTocs();
	      if (status <=  0) return 0;
	    }
	  
	}
	break;
	*/

      default:
	break;
      }
      
    }


  // add the block that contained this VToc to the free list.
  int size = EVf_Section::GetSectionSize();
  int toc_offset = EVf_Section::GetOffset();
  flexfile->AddBlockToFreeList(toc_offset, size);

  // account for old unused bytes for this section (this section has been added
  // to the free list or modified and replaced (thus the unused bytes changed)
  flexfile->DecUnusedBytes(unused_bytes); 
  SetUnusedBytes(0);

  if (toc_offset >= flexfile->GetLastDataByte())
    flexfile->DecTotalBytes(size);
  return status;
}

//-----------------------------------------------------------------------------
// Updates the VTOC in the flex file.
//-----------------------------------------------------------------------------
int  EVf_FlexVToc::
UpdateFile ()
{
  int toc_offset = -1;    
  int section_index = 0;
  
  //  Loop through all tocs. Enter each to update.  
  
  int n_section_ids = section_id.GetSize();
  for (section_index = 0; section_index < n_section_ids; section_index++)
    {
      
      EVf_Section_ID id = (EVf_Section_ID)section_id[section_index];
    
      switch (id) {
      case EVf_FlexToc_ID:
	{

	  // write the TOCS for each address used in the VTOC
	  int n_addrs = section_address.GetSize();
	  for (int addr_index =0; addr_index <n_addrs; addr_index++) 
	    {
	      EVf_FlexToc* toc_ptr = (EVf_FlexToc*) section_pnt[section_index][addr_index];
	      if (toc_ptr == NULL) break;
	      toc_offset = toc_ptr -> UpdateFile ();
	      if (toc_offset > 0) {
		section_offset[section_index][addr_index] = toc_offset;
	      }
	    }
	}
      break;


      // The following code will only be needed if the VTOC object is allowed to contain 
      // a VTOC object. This is not currently allows, this the code has been commented out.
      // It is left here in case that option is implemented in the future.

      /*
      case EVf_FlexVToc_ID:
	{
	  // write the VTOCS for each address used in the VTOC
	  int n_addrs = section_address.GetSize();
	  for (int addr_index =0; addr_index <n_addrs; addr_index++) 
	    {
	      EVf_FlexVToc* vtoc_ptr = (EVf_FlexVToc*) section_pnt[section_index];
	      if (vtoc_ptr == NULL) break; 
	      toc_offset = vtoc_ptr -> UpdateFile ();
	      if (toc_offset >0) {
		section_offset[ix] = toc_offset;
	      }
	    }
	}
      break;
      */

      default:
	break;
      }
    }

  // tell the fileio object about the compression mode and flexfile
  SetFlexFileObj(flexfile);

  // update the Vtoc section of the file
  // FALSE-> section_exists is false, Write the VTOC to the file, TRUE-> writing_toc
  int status = FLWriteSection(FALSE, update_mode, TRUE);
  toc_offset = EVf_Section::GetOffset();
  
  return toc_offset;
}


//-----------------------------------------------------------------------------
// Removes the specified section from the file and adds its disk block 
// to the Free List so its disk space can be reused.
//-----------------------------------------------------------------------------
void EVf_FlexVToc::
SetSectionToEmpty(int section_index, int address)
{

  // find the old address index
  int n_addrs = section_address.GetSize();
  int addr_index = 0;
  for (addr_index =0; addr_index <n_addrs && section_address[addr_index] != address; addr_index++) ;
  if (section_address[addr_index] != address) return;
  
  
  // Add the block for this section to the free list if the section type is not a TOC
  // (tocs do not use any disk space until the file is closed, UpdateFile is called)
  
  if ((EVf_Section_ID)section_id[section_index] != EVf_FlexToc_ID)
    {
      int size = section_size[section_index][addr_index];
      int sec_offset = section_offset[section_index][addr_index];
      flexfile->AddBlockToFreeList(sec_offset, size);

      // account for old unused bytes for this section (this section has been added
      // to the free list or modified and replaced (thus the unused bytes changed)
      flexfile->DecUnusedBytes(section_unused_bytes[section_index][addr_index]); 
    }
  else
    {
      EVf_FlexToc* toc = (EVf_FlexToc*)section_pnt[section_index][addr_index];
      // remove the contents of the TOC
      toc->RemoveAllSections();
      delete toc;
    }


  section_pnt[section_index][addr_index] = 0;

  // Reset the section offset to -1, section does not exsit.
  section_offset[section_index][addr_index] = -1;

  // check to see if all the sections have removed the data at this address index, if so
  // compress the arrays for this address index.
  int num_sections = section_id.GetSize();
  int index_outer = 0;
  for (index_outer = 0; index_outer < num_sections && section_offset[index_outer][addr_index] == -1; index_outer++);
  if (index_outer >= num_sections)
    {
      for (int index = 0; index < num_sections; index++)
      {
	// Remove the section from the Toc.
	section_offset[index].Squeeze(addr_index);
	section_pnt[index].Squeeze(addr_index);
	section_size[index].Squeeze(addr_index);
	section_unused_bytes[index].Squeeze(addr_index);
      }
      section_address.Squeeze(addr_index);
    }

}

//-----------------------------------------------------------------
// This methods remove all the sections contained in this Vtoc from 
// the file. The space the sections were using is put back on the
// free list for reuse at a later time.
//-----------------------------------------------------------------
void EVf_FlexVToc::
RemoveAllSections()
{

  // loop through each address and remove all the sections for that addrees.
  int n_addrs = section_address.GetSize();
  for (int addr_index =0; addr_index <n_addrs; addr_index++) 
    
    {
      // loop through all the sections a remove the contents for this address.
      // If the section is a TOC, remove its contents then remove the TOC.
      int n_section_ids = section_id.GetSize();
      for (int section_index = 0; section_index < n_section_ids; section_index++)
	{
	  
	  EVf_Section_ID id = (EVf_Section_ID)section_id[section_index];
	  
	  switch (id) {
	  case EVf_FlexToc_ID:
	    {
	      
	      EVf_FlexToc* toc_ptr = (EVf_FlexToc*) section_pnt[section_index][addr_index];
	      if (toc_ptr == NULL) break;
	      toc_ptr->RemoveAllSections ();
		  
	      // destruct the toc object itself
	      delete toc_ptr;
	      section_offset[section_index][addr_index] = -1;
	      section_pnt[section_index][addr_index] = 0;
	      section_size[section_index][addr_index] = 0;
	    }
	  break;
	  
	  default:
	    {
	      // remove the contents of this section for all addresses
	      int size = section_size[section_index][addr_index];
	      int sec_offset = section_offset[section_index][addr_index];
	      flexfile->AddBlockToFreeList(sec_offset, size);
	      
	      // account for old unused bytes for this section (this section has been added
	      // to the free list or modified and replaced (thus the unused bytes changed)
	      flexfile->DecUnusedBytes(section_unused_bytes[section_index][addr_index]); 
	      section_pnt[section_index][addr_index] = 0;
		  
	      // Reset the section offset to -1, section does not exsit.
	      section_offset[section_index][addr_index] = -1;
	      section_size[section_index][addr_index] = 0;
	    }
	  break;
	  }
	}
    }
}
  
/* -------------------------------------------------------------------------- */
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void EVf_FlexVToc::
DebugDump (FILE * df, unsigned int indent) const
{

    this->EVf_Section::DebugDump (df,indent);

    fprintf (df, "\n%s%s:: (%s)\n", EV_NS(" "),EV_NS(Id()), EV_NS(__FILE__));
    fprintf (df, "%s             this: %0*tx\n", EV_NS(" "),int(sizeof(uintptr_t)<<1),(uintptr_t)this); // 32_to_64_porting
    const char* mode = GetUpdateModeName(update_mode);
    fprintf (df, "%s      update_mode: %d <=> %s\n", EV_NS(" "), update_mode,EV_NS(mode));
    int n_ids = section_id.GetSize ();
    int n_addresses = section_address.GetSize ();
    fprintf (df, "%s        n_addresses= %d\n", EV_NS(" "), n_addresses);
    fprintf (df, "%s            n_ids= %d\n", EV_NS(" "), n_ids);

    /*  Display each address in this vtoc.  */

    int address = 0;

    if (n_addresses)
        fprintf (df, "\n%s        offset   mem_ptr  EVf_Section_ID\n", EV_NS(" "));
    for (int address_index = 0; address_index < n_addresses; address_index++) {
        fprintf (df, "%s      address[%2d]: %d  \n", EV_NS(" "), address_index,
                 section_address[address_index]);
        for (int id_index = 0; id_index < n_ids; id_index++) {
 
            const char* name = ::GetSectionName ((EVf_Section_ID) section_id[id_index]);
            int s_offset = section_offset[id_index][address_index];
            intptr_t s_pnt = section_pnt[id_index][address_index];
            int s_id = section_id[id_index];

            fprintf (df, "%s %2d %08x %zx %d <=> %s\n", EV_NS(" "),
                     address++, s_offset, s_pnt, s_id, EV_NS(name));
        }
    }


}









