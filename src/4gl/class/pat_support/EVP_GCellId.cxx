//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: EVP_GCellId.cxx
// Created: Feb 24, 1998
// Description:
//


#ifndef EVP_IDLOOKUP_HXX
#include <EVP_IdLookup.hxx>
#endif

#if !defined (STAND_ALONE)
#ifndef TESTPROG_TRIL_HXX
#endif

#if !defined(PATTERNGROUP_HXX)
#include <PatternGroup.hxx>
#endif

#else
int EVP_GCellID::cache_enabled = FALSE;
EVP_IDLookupTable* EVP_GCellID::lookup_table = NULL;

#endif // !defined (STAND_ALONE)


// ---------------------------------------------------------------------------
// Default EVP_GCell_ID constructor (create invalid EVP_GCellID)
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_GCellID_INLINES
EVP_GCellID::EVP_GCellID(): EVP_BaseID() {}
#endif

// ---------------------------------------------------------------------------
// Create an EVP_GCellID from a 32 integer that represents the index and type
// data for the GCell
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_GCellID_INLINES
EVP_GCellID::EVP_GCellID(int gcellid_value) : EVP_BaseID(gcellid_value) {}
#endif

// ---------------------------------------------------------------------------
// Create an EVP_GCellID from a integer that represents the index in the 
// EVP_IDLookupTable.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_GCellID_INLINES
EVP_GCellID::EVP_GCellID(int index,  EVP_ID_Type id_type) : EVP_BaseID(index, id_type) {}
#endif


#if !defined (STAND_ALONE)

// ---------------------------------------------------------------------------
// Creates a GCellid for the specified cellid and cpgid. This method will 
// check to see if this combination already exist in the GCell table, if it
// does it will return the id, if not the data will be submited to the table
// and a new id will be created.
// ---------------------------------------------------------------------------
EVP_GCellID::
EVP_GCellID(int cellid, int cpgid, unsigned32 gcell_type)
{
  EVP_IDLookupTable* gcell_table = GetGCellTable();

  if (gcell_type)
    cellid |= gcell_type;

  const EVP_BaseID& gcellid = gcell_table->Submit(cellid, cpgid);
  ID = gcellid.GetID();
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
EVP_GCellID::
EVP_GCellID(int cellid, int cpgid, EVP_GCellType &gcell_type)
{
  EVP_IDLookupTable* gcell_table = GetGCellTable();

  cellid |= gcell_type.GetType();

  const EVP_BaseID& gcellid = gcell_table->Submit(cellid, cpgid);
  ID = gcellid.GetID();
}


// ---------------------------------------------------------------------------
// Create a GCellid based on the aliasid and wftnameid for the specified pin.
// This method first checks to see if a cellid exists for the alias_id/wftref
// in the PatternGroup object. If a cellid already exists in the PatternGroup
// it is returned and a GCellid is made from the cellid and cpgid. If the cellid
// does not exist, a new cellid will be added to the PatternGroup and the 
// GCellID will be created from it and the cpgid. This method is currently 
// used by the DMSD WFCompiler, but it can be used in the VLSI system also.
// ---------------------------------------------------------------------------
EVP_GCellID::
EVP_GCellID(int pin, int alias_id, EV_WFTNameId wfnameid):
  EVP_BaseID()

{
  const char* wftname = wfnameid.GetName();
  if (wftname != NULL)
    {
      EV_Cpgid cpgid = wfnameid.GetCpgid();
      EVP_PatternGroup* pg = cpgid.GetPatternGroup();
      tr_assert(pg != NULL);
      
      WFTRefID  wftrefid(wftname);
      int wftefidv = (int) wftrefid;

      // check to see if the cellid exist in the group
      int cellid = pg->GetCellId(pin, alias_id, wftefidv);
      if (cellid == -1)
	cellid = pg->AddCell(pin, alias_id, wftefidv, 1);

      
      EVP_IDLookupTable* gcell_table = GetGCellTable();

      int cpgidv = (int)cpgid;
      const EVP_BaseID& gcellid = gcell_table->Submit(cellid, cpgidv);
      ID = gcellid.GetID();
    
    }
}
#endif

// ---------------------------------------------------------------------------
// Destructs the EVP_GCellID object (just removes the memory used by the ID, does
// not affet the contents of the EVP_IDLookupData, or the EVP_IDLookupTable.
// ---------------------------------------------------------------------------
EVP_GCellID::
~EVP_GCellID() 
{
}



// ---------------------------------------------------------------------------
// Copy constructor, create a EVP_GCellID from another one.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_GCellID_INLINES
EVP_GCellID::EVP_GCellID(const EVP_GCellID& obj): EVP_BaseID(obj) {}
#endif

// ---------------------------------------------------------------------------
// Create and EVP_GCellID from and EVP_BaseID
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_GCellID_INLINES
EVP_GCellID::EVP_GCellID(const EVP_BaseID& base_obj): EVP_BaseID(base_obj) {}
#endif


#if !defined (STAND_ALONE)

//----------------------------------------------------------------------------
// EnableCache (enable caching the LookupTable pointer), only to be used during
// pattern compile.
//----------------------------------------------------------------------------
void EVP_GCellID::
EnableCache()
{
  cache_enabled = TRUE;
  lookup_table =  &(EV_CURTP->Stage2()->GetGCellTable(EVP_ExecuteNormal));
}

//----------------------------------------------------------------------------
// DisableCache (disable caching the LookupTable pointer, only to be used during
// pattern compile.
//----------------------------------------------------------------------------
void EVP_GCellID::
DisableCache()
{
  cache_enabled = FALSE;
  lookup_table = NULL;
}


//----------------------------------------------------------------------------
// Returns a pointer to the current (normal mode) lookup table by reading
// it from the test prog object.
//----------------------------------------------------------------------------#ifndef EVP_DO_EVP_GCellID_INLINES
EVP_IDLookupTable* EVP_GCellID::
GetGCellTableTestProg()
{
  return  &(EV_CURTP->Stage2()->GetGCellTable(EVP_ExecuteNormal)); 
}


//----------------------------------------------------------------------------
// Returns a pointer to the current (normal mode) lookup table.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_GCellID_INLINES
EVP_IDLookupTable* EVP_GCellID::
GetGCellTable()
{
  return (cache_enabled) ? EVP_GCellID::lookup_table : GetGCellTableTestProg();
}
#endif

#endif // defined (STAND_ALONE)



#if !defined (STAND_ALONE)



// ---------------------------------------------------------------------------
// Returns the contents of the data that was stored in this gcellid
// ---------------------------------------------------------------------------
void EVP_GCellID::
GetData (int& cellid, EV_Cpgid& cpgid, EVP_GCellType& gcell_type) const
{
  switch (GetType()) 
    {
    case EVP_ID_GCellID:
      {
	EVP_IDLookupTable* gcell_table = GetGCellTable();
	unsigned32 patgrpid = 0, cellidv = 0;
	int status = gcell_table->GetData(*this, cellidv, patgrpid);
	cellid = cellidv & EVP_GCELL_CELL_MASK;
	gcell_type.SetType(cellidv & EVP_GCELL_TYPE_MASK);
	cpgid = EV_Cpgid(patgrpid);
      }
      break;
    }  
}
  

// ---------------------------------------------------------------------------
// Returns the Alias character that is represented by this gcellid. 
// ---------------------------------------------------------------------------
char EVP_GCellID::
GetAlias(int pin) const
{
  int cellid = 0;
  EV_Cpgid cpgid;
  int scan_element = 0;

  EVP_GCellType gcell_type;
  GetData(cellid, cpgid, gcell_type);
  EVP_PatternGroup* pg = cpgid.GetPatternGroup();
  tr_assert(pg != NULL);

  char alias = pg->GetAlias(pin, cellid);
  return alias;
}


// ---------------------------------------------------------------------------
// Returns the AliasId that is represented by this gcellid for the specified
// pin.
// ---------------------------------------------------------------------------
int  EVP_GCellID::
GetAliasId(int pin) const
{
 int cellid = 0;
  EV_Cpgid cpgid;
  int scan_element = 0;

  EVP_GCellType gcell_type;
  GetData(cellid, cpgid, gcell_type);
  EVP_PatternGroup* pg = cpgid.GetPatternGroup();
  tr_assert(pg != NULL);

  return (pg->GetAliasId(pin, cellid));
}

// ---------------------------------------------------------------------------
// Returns the GCellIDType of this GCell.
// ---------------------------------------------------------------------------
EVP_GCellType EVP_GCellID::
GetGCellType()
{
  int cellid;
  EV_Cpgid cpgid;
  EVP_GCellType gcell_type;

  switch (GetType()) 
    {
    case EVP_ID_GCellID:
      GetData (cellid, cpgid, gcell_type);
    }

  return gcell_type;
   
}

#endif // !defined (STAND_ALONE)

// ---------------------------------------------------------------------------
// Returns a list of cell ids that are contained in the MultiState id
// that was supplied, which had the specified idtype. Note: the caller of 
// this method is responsible for deleting the memory (the list) when they are 
// done. If the msmux_id is an id pair, it will contain a cellid (group), and
// a wftnameid (group). This method will returns requested component_type.
// ---------------------------------------------------------------------------
int* EVP_GCellID::
GetExpandedIds (int msmux_id, EVP_IdContentType idtype, int& num_ids)
{
  int *expids = NULL;
  switch (idtype) 
    {

      // GCell contains normal mode cellid.
    case EVP_NormalId:
    case EVP_ScanId:
      num_ids = 1;
      expids = new int[1];
      expids[0] = msmux_id;
      break;
    }
  
  return expids;
}



#if !defined (STAND_ALONE)

// ---------------------------------------------------------------------------
// Returns the Waveform Reference Name that is represented by this gcellid.
// ---------------------------------------------------------------------------
const char* EVP_GCellID::
GetWFTRef(int pin) const
{
  int cellid = 0;
  EV_Cpgid cpgid;
  int scan_element = 0;

  EVP_GCellType gcell_type;
  GetData(cellid, cpgid, gcell_type);
  EVP_PatternGroup* pg = cpgid.GetPatternGroup();
  tr_assert(pg != NULL);
  

  int aliasid = 0, wftrefid = 0, usage = 0;
  const char* wftref_name = NULL;

  int status = pg->GetCellData(pin, cellid, aliasid, wftrefid, usage);
  if (status == 0)
    {
      WFTRefID wftref (wftrefid);
      wftref_name = wftref.GetWFTRefName();
    }
 
  return wftref_name;
}


// ---------------------------------------------------------------------------
// returns the wftnameid that is represented by this gcell. 
// ---------------------------------------------------------------------------
EV_WFTNameId EVP_GCellID::
GetWFTNameId(int pin) const
{

  int cellid = 0;
  EV_Cpgid cpgid;
  
  const char* wftrefname = GetWFTRef(pin);
  if (wftrefname == NULL)
    return EV_WFTNameId();
  
  EVP_GCellType gcell_type;
  GetData(cellid, cpgid, gcell_type);
  return EV_WFTNameId(wftrefname, cpgid);
  
}


// ---------------------------------------------------------------------------
// Dump the contents for the Cellid specified.
// ---------------------------------------------------------------------------
void EVP_GCellID::
DumpCellContents(FILE* file, int indent, int pin, int cellid, 
		 const EV_Cpgid& cpgid, EVP_GCellType& gcell_type, int one_cell) const
{


  // Get the pattern group object
  EVP_PatternGroup* pg = cpgid.GetPatternGroup();
  
  if (pin != -1 && pg != NULL)
    {
      const char* pattern_group_name = cpgid.GetName();
      
      // get the contents of this cellid
      int aliasid = 0, wftrefid = 0, cell_usage = 0;
      int status = pg->GetCellData (pin, cellid, aliasid, wftrefid, cell_usage);

      if (status == 0)
	{
          char alias = pg->GetAliasDef(pin, aliasid);
	  WFTRefID wftref_id(wftrefid);
	  const char* wftref_name = wftref_id.GetWFTRefName();

	  fprintf(file, "%s", EV_NS(BaseSharedObject::Indent(indent)));
	  
	  if (one_cell)
	    fprintf(file, "GCellid %d = (", this->parts.id_index);
	  
	  fprintf(file, "%s, cell %d ('%c', wftref  = '%s')", 
		  EV_NS(pattern_group_name), cellid, alias, EV_NS(wftref_name));
	  
	  
	  // print the type of the cell if this is one cellid (type is printed
	  // for more than one cellid in the calling method
	  if (one_cell)
	    {
	      switch (gcell_type.GetTypeContent()) 
		{
		case EVP_NormalId:
		  fprintf (file, "Type = NormalId");
		  break;
		case EVP_ScanId:
		  fprintf (file, "Type = ScanId");
		  break;
		}
	      
	      if (gcell_type.IsKeepAlive())
		fprintf (file, ", KeepAlive");
	      
	      if (gcell_type.IsFirstVector())
		fprintf (file, ", FirstVector");
	    }

	  
	  if (one_cell)
	    fprintf (file, ")");
	  
	  fprintf (file, "\n");
	}
      else
	{

	  fprintf(file, "%s", EV_NS(BaseSharedObject::Indent(indent)));
	  
	  if (one_cell)
	    fprintf(file, "GCellid %d = (", this->parts.id_index);
	  
	  fprintf(file, "CellId = %d, Cpgid = %d, status for GetCellData is bad", 
		   cellid, (int)cpgid);
	  
	  if (one_cell)
	    fprintf (file, ")");
	  
	  fprintf (file, "\n");

	}
    }
  else
    {

      fprintf(file, "%s", EV_NS(BaseSharedObject::Indent(indent)));
	  
      if (one_cell)
	fprintf(file, "GCellid %d = (", this->parts.id_index);
	  
      fprintf(file, "CellId = %d, Cpgid = %d", cellid, (int)cpgid);

      if (one_cell)
	{
	  switch (gcell_type.GetTypeContent()) 
	    {
	    case EVP_NormalId:
	      fprintf (file, ", Type = NormalId");
	      break;
	    case EVP_ScanId:
	      fprintf (file, ", Type = ScanId");
	      break;
	    }
	  
	  if (gcell_type.IsKeepAlive())
	    fprintf (file, ", KeepAlive");
	  
	  if (gcell_type.IsFirstVector())
	    fprintf (file, ", FirstVector");
	}
      
      
      if (one_cell)
	fprintf (file, ")");
	  
      fprintf (file, "\n");
    }
}
  

// ---------------------------------------------------------------------------
//  Display the contents of the GCellID
// ---------------------------------------------------------------------------
void EVP_GCellID::
DebugDump(FILE* file, int indent, int pin) const
{
  EVP_ID_Type type = GetType();
  int cell_table_pin = pin;

  if (type != EVP_ID_GCellID )
    fprintf(file, "GCell %d is Invalid \n", this->parts.id_index);
  else
    if (type == EVP_ID_GCellID)
      {

	if (pin < 0)
	  {
	    fprintf (file, "%serror, cannot dump the CellTable data for this pin, pin = -1 \n",
		     EV_NS(BaseSharedObject::Indent(indent)));
	    return;
	  }
	
	
	int cellid  = 0;
	EV_Cpgid cpgid;
	
	EVP_GCellType gcell_type;
	GetData(cellid, cpgid, gcell_type);
	DumpCellContents(file, indent+1, cell_table_pin, cellid, cpgid, gcell_type, TRUE);
      }
}
#endif // !defined (STAND_ALONE)







// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:








