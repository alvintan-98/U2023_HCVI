#include <PatternGroup.hxx>

#if !defined(STAND_ALONE)
#endif // !defined(STAND_ALONE)


/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module:
		PatternGroupFileInt.cxx

	Created:
		3/10/93

	Purpose:
		contains file interface classes for the PatternGroup object

	History:
		9/3/93     GLT   Created

 ***************************************************************************/


//==========================================================================
// This class is used to read and write the WFTRef Table to the 
// .cpg file  It is only used for the DNT tester.  
//==========================================================================


//------------------------------------------------------------------------
// Constructor for Writing the WFTRefTable object (STAND_ALONE compile)
// File Format : epf
//------------------------------------------------------------------------
WFTRefTableData::
WFTRefTableData(const EVD_SymbolLookup* table):

  EVf_Section(EVf_WFTRefTable_ID),
  wftref_table((EVD_SymbolLookup*)table),
  local_to_global_id(NULL),
  write_stand_alone_data(TRUE),
  group(NULL)
  
  
{
}

//------------------------------------------------------------------------
// Constructor for Writing the WFTRefTable object (enVision runtime)
// File Format : epf
//------------------------------------------------------------------------
WFTRefTableData::
WFTRefTableData(const IntArray* local_ids, const EVD_SymbolLookup* table):

  EVf_Section(EVf_WFTRefTable_ID),
  wftref_table((EVD_SymbolLookup*)table),
  local_to_global_id((IntArray*)local_ids),
  write_stand_alone_data(FALSE),
  group(NULL)
  
{
}


//------------------------------------------------------------------------
// Constructor for Writing the Local WFTRef table object (enVision runtime)
// File Format : .cpg
//------------------------------------------------------------------------
WFTRefTableData::
WFTRefTableData(const IntArray* local_ids, EVP_PatternGroup* pg):
  EVf_Section(EVf_WFTRefTable_ID),
  wftref_table(NULL),
  local_to_global_id((IntArray*)local_ids),
  write_stand_alone_data(FALSE),
  group(pg)
{
}



//------------------------------------------------------------------------
// Constructor for Reading the WFTRefTable object
//------------------------------------------------------------------------
WFTRefTableData::
WFTRefTableData(IntArray* local_ids, EVD_SymbolLookup* table):
  EVf_Section(EVf_WFTRefTable_ID),
  wftref_table(table),
  local_to_global_id(local_ids),
  write_stand_alone_data(FALSE),
  group(NULL)
  
{
}

//------------------------------------------------------------------------
// Constructor for Reading the Local WFTRef table object (enVision runtime)
// File Format : cpg
//------------------------------------------------------------------------
WFTRefTableData::
WFTRefTableData(IntArray* local_ids,  EVP_PatternGroup* pg):
  EVf_Section(EVf_WFTRefTable_ID),
  wftref_table(NULL),
  local_to_global_id(local_ids),
  write_stand_alone_data(FALSE),
  group(pg) 
{
}

//------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------
WFTRefTableData::
~WFTRefTableData () 
  
{
}


  //------------------------------------------------------------------------
// Reads the data from the .cpg/.epf file into the wftlookup object (passed in
// via the constructor).  Returns number of bytes read (0 if an error occured).
//------------------------------------------------------------------------
int WFTRefTableData::
FlexRead() 
  
{
  int bytes_read = 0;
#if !defined(STAND_ALONE)
  EVf_Section::FlexRead();				// read flex file section header
  int num_names=0;
  bytes_read += FLReadInt32(num_names);	// read the size of name array
  (*local_to_global_id).PreSize(num_names);
  int* id_lookup = local_to_global_id->GetArray();

  for (int local_id = 0; local_id < num_names; local_id++)
    {
      char* wftname = NULL;
      id_lookup[local_id] = -1;
      bytes_read += FLReadStringCB(wftname, 0);		        // read the wftname
      if (wftname != NULL)
	{
	  WFTRefID wftrefid;
	  // reading from .epf file, create global wftrefid
	  wftrefid = WFTRefID(wftname);
	  int global_id = (int)wftrefid;

	  // if group == NULL we are reading from the .epf file.
	  // fill in the id lookup array. If group != NULL we are
	  // reading from .cpg file, operator int() will fill in
	  // the localtoglobal array of the pattern group.
	  if (group == NULL)
	    // fill in the local_to_global_id entry 
	    id_lookup[local_id] = global_id;
	}
      delete[] wftname;
    }
  
#endif // !defined(STAND_ALONE)
  return bytes_read;
}

  //------------------------------------------------------------------------
  // Writes the data in the wftlookup object (passed in via the constructor)
// to the .cpg file. Returns the number of bytes that were written.
// (0 if an error occured).
//------------------------------------------------------------------------
int WFTRefTableData::
FlexWrite() 
  
{
  int bytes_written = 0;
  EVf_Section::FlexWrite();    // write the section header

  int num_names=0;
  int* id_lookup = NULL;

  // for the stand alone compiler write all the wftref names
  // that are contained in the wftref_table. for the enVision
  // runtime, write the global ids contained in the 
  // local_to_global_id lookup array.
  if (write_stand_alone_data)
    num_names = wftref_table->IndexAllocated();            // get number of elements
  else
    {
      num_names = local_to_global_id->LargestDefined() +1;
      id_lookup = local_to_global_id->GetArray();
    }
  
  bytes_written += FLWriteInt32(num_names);            // write the number of wftref names
  for (int local_id = 0; local_id < num_names; local_id++)
    {
      const char* name = NULL;
      if (write_stand_alone_data)
	name = wftref_table->GetName(local_id);
      else
	// if group == NULL, we are writing the data to the .epf file. the
	// contents of the id_lookup[local_id] is the global wftrefid
	name = wftref_table->GetName(id_lookup[local_id]);
					
      int name_len = 0;
      if (name != NULL)
	name_len = strlen(name);
      bytes_written += FLWriteInt32 (name_len);    // write the name length
      if (name_len > 0)
	bytes_written += FLWriteInt8Array((int8*)name, name_len);          // write the name
    }
   
  return bytes_written;
}


//------------------------------------------------------------------------
// Displays the contens of the wftlookup object.
//------------------------------------------------------------------------
void WFTRefTableData::
DebugDump(FILE *file, unsigned int indent) const 
  
{
    wftref_table->DebugDump(file, indent);

}

//------------------------------------------------------------------------
// Returns a string which contains the name of the object.
//------------------------------------------------------------------------
const char* WFTRefTableData::
Id() const 
  
{
  return "CPGWFTRefTableData";
}





//==========================================================================
// This class is used to read and write the PatternGroup CellTable to the 
// .epf file  It is used for the Fusion tester.  
//==========================================================================


//------------------------------------------------------------------------
// Constructor used for writing data to the .epf file (StandAlone)
//------------------------------------------------------------------------
CellTableData::
CellTableData(EV_Pgid pins, 
	      const EVP_CellTable* cell_table, 
	      const EVP_PatternGroup* group):
  
  EVf_Section(EVf_NoCpgCellTable_ID), 
  Pins(pins),
  CellTable((EVP_CellTable*)cell_table),
  WriteStandAlone(TRUE),
  LocalIdToGlobalId(NULL),
  WFTRefLocalToGlobal(NULL),
  Group((EVP_PatternGroup*)group)
{
}

#if !defined(STAND_ALONE)	      

//------------------------------------------------------------------------
// Constructor used for read/write data to the .epf file (envision)
//------------------------------------------------------------------------
CellTableData::
CellTableData(EV_Pgid pins,
	      const IntArray* wftref_local_to_global,
	      const Int2dArray* local_to_global_ids, 
	      int patlvid,
	      const EVP_PatternGroup* group,
	      const EVP_CellTable* cell_table,
	      int domainId):
  
  EVf_Section(EVf_NoCpgCellTable_ID), 
  Pins(pins),
  PatLVId(patlvid),
  CellTable((EVP_CellTable*)cell_table),
  WriteStandAlone(FALSE),
  LocalIdToGlobalId((Int2dArray*)local_to_global_ids),
  WFTRefLocalToGlobal((IntArray*)wftref_local_to_global),
  Group((EVP_PatternGroup*)group),
  DomainId(domainId)
{
}




#endif // !defined(STAND_ALONE)	      

//------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------
CellTableData::
~CellTableData () 
  
{
}

//------------------------------------------------------------------------
// Reads the data from the .cpg file into the wftlookup object (passed in
// via the constructor).  Returns number of bytes read (0 if an error occured).
//------------------------------------------------------------------------

struct ev_pat_info_t {
    int alias;
    int lwftrefid;
    int usage;
};

#include <alloca.h>

int CellTableData::
FlexRead() 
  
{
  int bytes_read = 0;

#if !defined(STAND_ALONE)	      

  EVf_Section::FlexRead();				// read flex file section header
 
  tr_assert (CellTable != NULL);
  int num_pins = 0;
  int* pin_list = Pins.GetPinList (num_pins);
  int total_num_pins = (int)Pins.Largest() +1;

  // presize the pin dimension of the array
  (void)(*LocalIdToGlobalId)[total_num_pins-1];

  int num_cell_pins = 0;
  bytes_read += FLReadInt32(num_cell_pins);         // read the number pins in the cell table

  
  // Allocate space for the cell data
  Group->Initialize(total_num_pins);

  // enable caching cell data to speed up AddCell
  Group->EnableCache();

  // Find the number of vectors for this pattern
  const PatternLV * patlv = Group->GetDependent(PatLVId);
  int num_vectors = patlv->GetPatternSize();

  // worst case number of cells from the default vector
  int num_default_vector_cells = patlv->GetNumLocalWftreIds();

  // get the number of background and default vectors

  int num_def_bck_vectors = (( PatternLV * const)patlv)->GetNumBackgroundVectors();
  int maximum_cellids = num_default_vector_cells + num_def_bck_vectors + num_vectors;

  int* cached_wftref_ltog = WFTRefLocalToGlobal -> GetArray ();
  std::vector<int> NumCells(total_num_pins, 0);
  std::vector<int> PinLoc(total_num_pins, 0);
  std::vector<int> UsageArr(num_cell_pins * 256);
  int ULoc = 0;

  CellTable->LVUsage.Initialize (total_num_pins, 1);
  
  for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
      int num_cells=0;
      int pin = pin_list[pin_index];
      bytes_read += FLReadInt32(num_cells);   // read the number cells for this pin

      NumCells[pin] = num_cells;
      PinLoc[pin] = ULoc;
      if (num_cells > 0)
	{
	  // get the local to global cellid list for this pin
	  IntArray& cellid_list = (*LocalIdToGlobalId)[pin];
	  cellid_list.PreSize(num_cells);
	  int *cached_cellid_list = cellid_list.GetArray ();

	  for (int local_cellid = 0; local_cellid < num_cells; local_cellid++)
	    {
	      ev_pat_info_t pinfo;
	      int aliasid=0;
	      int cellid = -1;    // Initially indicate an unused cell
	      // read the cell data (aliasid, wftrefid, patlv usage)
	      bytes_read += FLReadInt32(pinfo.alias);
	      bytes_read += FLReadInt32(pinfo.lwftrefid);
	      bytes_read += FLReadInt32(pinfo.usage);

	      // Check for corrupt pattern file data.
	      // Aliases must be printable characters (pinfo.alias is the ascii
	      // code for the alias) and lwftrefid can't be larger than the
	      // number of pattern vectors (The num_vectors +1, +1 is for the
	      // case where a default waveform table is defined that is different
	      // than the waveform table used on the vectors). 
	      if((!isprint(pinfo.alias)) || (pinfo.lwftrefid < 0) || (pinfo.lwftrefid > num_vectors+1))
		  {
		      // the file data is corrput.
		      bytes_read = -1;
		      goto process_error;
		  }


	      // If wftrefid is unused (pinfo.usage==0) then we need to skip the following
	      if(0 <= pinfo.usage)
	      {
		  aliasid = Group->GetAliasIdDef(pin, pinfo.alias, DomainId);

	        // get the global wftrefid for this wftref. The wftrefid stored in
	        // the file is the local wftrefid for this pattern object. The pattern
	        // group CellTable contains global wftredids. Convert the local id to
	        // the globalid.
	        int wftrefid = cached_wftref_ltog[pinfo.lwftrefid];

	        // add the cell to the pattern group, increment usage overall and
	        // for this patternlv object.
	        cellid = Group->AddCell(pin, aliasid, wftrefid, pinfo.usage);
	      }

	      // cellid is not used, add the flag and store the original cellid with the flag
	      // in the ltogcellid lookup for the patternlv object. The flag will prevent the
	      // cellid from being used in the load. If the cellid is used again the flag will
	      // be unused flag will be removed from the ltogcellid array.
	      if ( pinfo.usage == 0) 
		  cellid |= 0x80000000;
	      // fill in the LocalCellId to Cellid array of the patternlv object.
	      // Note cellid will be -1 if pinfo.usage==0
	      cached_cellid_list[local_cellid] = cellid;

	      // store this usage count for this cell, note this stores the usage 
	      // counts, in a 2d array, pins by cell. The pins are being stored
	      // relative to the pin index, the code below will rearange the data
	      // to store it releative to the pgid.
              if (ULoc >= UsageArr.size()) {
                  UsageArr.resize(ULoc+256);
              }
	      UsageArr[ULoc++] = pinfo.usage;
	    }
	}
    }
  if (ULoc > 0)
    {

        CellTable->LVUsage.Initialize (PatLVId, NumCells.data());
       int *cell_usage = CellTable->LVUsage.GetAllUsage (PatLVId);
       tr_assert (cell_usage != NULL);
      
      // make the usage array and num cells be in terms if the pin, instead of the
      // pin index (move the contents of the usage array to be in pgid order).
      int UsageLoc = 0;
      for (int pin = 0; pin < total_num_pins; pin++)
	{
	  int num_cells = NumCells[pin];
	  if (num_cells > 0)
	    {
	      memcpy(&cell_usage[UsageLoc], &UsageArr[PinLoc[pin]], num_cells*sizeof(int));
	      UsageLoc += num_cells;
	    }
	}
    }

 process_error:

#endif // !defined(STAND_ALONE)	      

  Group->DisableCache();
  return bytes_read;
}

  //------------------------------------------------------------------------
  // Writes the data in the wftlookup object (passed in via the constructor)
// to the .cpg file. Returns the number of bytes that were written.
// (0 if an error occured).
//------------------------------------------------------------------------
int CellTableData::
FlexWrite() 
  
{
  int bytes_written = 0;
  EVf_Section::FlexWrite();				    // Write the section header

  tr_assert (CellTable != NULL);
  int num_pins = 0;
  int *pin_list = Pins.GetPinList (num_pins);

  bytes_written += FLWriteInt32(num_pins);         // write number of pins

  // now write cell data for each pin in the cell table
   for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
      int pin = pin_list[pin_index];
      int num_cells = 0;
      int* lcellid_to_cellid = NULL;

      if (WriteStandAlone)
	num_cells = CellTable->GetNumCells(pin);
      else
	{
	  num_cells = (*LocalIdToGlobalId)[pin].LargestDefined() +1;
	  lcellid_to_cellid = (*LocalIdToGlobalId)[pin].GetArray();
	}
      
      bytes_written += FLWriteInt32(num_cells);   // write number of cells for this pin
      
      if (num_cells > 0)
	{
	  EVP_CellInfo *cell_info = (EVP_CellInfo *)CellTable->CellInfo[pin].GetArray ();
	  // write the data for each cell  of this pin individually. This is 
	  // done so when the pattern object loads it can add its contributions
	  // to the pattern group object by calling AddCell
          
	  for(int lcell = 0; lcell < num_cells; lcell++)
	    {
	      int alias=0;
	      int aliasid = -1;
	      int wftrefid = -1;
	      int lwftrefid = -1;
	      int usage = 0;

	      // if the cellid has 0 usage count the ltogcellid will have bit 0x80000000 set. Removing
	      // this bit will get back the orignal cellid and we can store the alias and wftref that
	      // it used along with the usage count of 0.
	      int cell_offset = (WriteStandAlone) ? lcell : (lcellid_to_cellid[lcell] & 0x7FFFFFFF);

	      // If cell_offset==-1 it was set that way in FlexRead because the cell is unused.
	      // In this case we don't want to write valid cell info
	      if(0 <= cell_offset)
	      {
	        // write the cell info for this cell (aliasid, wftrefid, and usage)
	        aliasid = cell_info[cell_offset].AliasID;
	        wftrefid = cell_info[cell_offset].WFTRefID;
	        lwftrefid = wftrefid;
	      }
#if !defined(STAND_ALONE)
	      if(0 <= cell_offset)
	      {
	        // get the usage contributed by this patternlv, they are sorted by lcellid
	        usage = CellTable->LVUsage.GetUsage(PatLVId, pin, lcell);

	        // get the local wftrefid for this cell, write this id in the file
	        // all the data in the file is relative to this pattern object.
	        lwftrefid = WFTRefLocalToGlobal->FindValue(wftrefid);
		
		// alias character to the file.
		alias = Group->GetAliasDef(pin, aliasid, DomainId);
	      }
#else
	      // when the pattern is compiled stand alone, only one pattern
	      // is compiled at a time (only one pattern submits contributions
	      // to the pattern object) thus the total usage count for the cell
	      // is the usage count for this pattern lv object.
	      usage = cell_info[cell_offset].Usage;
		// the aliasid is actually the alias character. 
		// write the alias character to the file.
	      alias = aliasid;
#endif // !defined(STAND_ALONE)	      

	      bytes_written += FLWriteInt32(alias);
	      bytes_written += FLWriteInt32(lwftrefid);
	      bytes_written += FLWriteInt32(usage);
	    }
	}
    }

  return bytes_written;
}


//------------------------------------------------------------------------
// Displays the contens of the wftlookup object.
//------------------------------------------------------------------------
void CellTableData::
DebugDump(FILE *, unsigned int) const 
  
{
}

//------------------------------------------------------------------------
// Returns a string which contains the name of the object.
//------------------------------------------------------------------------
const char* CellTableData::
Id() const 
  
{
  return "CellTable";
}
  



