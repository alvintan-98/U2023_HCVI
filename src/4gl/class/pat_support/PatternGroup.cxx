
#include <PatternGroup.hxx>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <tr_error_handler.h>

#if !defined(STAND_ALONE)
#endif

#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "UnisonErrors.h"

#undef TC // this define in our builds screws up boost

using namespace std;


/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

    Module:
        PatternGroup.cxx

    Created:
        3/10/93

    Purpose:
        Definition of the 4gl PatternGroup object

    History:
        7/14/93     GLT   Created

 ***************************************************************************/


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
EVP_PatternGroup::
EVP_PatternGroup (const char* name) :
  EV_PWTBase (name, EV_PATTERN_GROUP),
  AliasMaps(),
  DataRatioPerPin(BASE_SYMBOL_SHMINFO, 0, 4, 0),
  DataRatiosPerDomain(BASE_SYMBOL_SHMINFO, 0, 1, 0, 1, 0),
  DigitalTypeUsagePerPin(BASE_SYMBOL_SHMINFO, 0, 4, 0),
  Cells(),
  CellIdLookup(BASE_SYMBOL_SHMINFO, -1,1,0,128),
  AliasTableSize(0),
  AllocExprs(BASE_SHARED_SHMINFO, 128),
  DomainNames(BASE_SHARED_SHMINFO, 1, 0),
  DomainRatios(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  DomainGroupNames(BASE_SHARED_SHMINFO, 1, 0),
  DomainGroupPeriodRatios(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  DomainGroupDomainIndexes(BASE_SHMINFO, -1),
  Headers(BASE_SYMBOL_SHMINFO, 4,0),
  HeaderUsageCounts(BASE_SYMBOL_SHMINFO, 0, 4, 0),
  MyCpgid(),
#if defined(STAND_ALONE)
#if (defined(PG_CACHE_ENABLED) == FALSE)
  PGPins(),
#else
  PGPins(),
  Cache (FALSE),
  CacheNumPins(0),
  CachedLookupSize(NULL),
  CachedCellIdLookup(NULL),
#endif // defined(PG_CACHE_ENABLED)

#else
  PinExpr(),
  DependentLVs(BASE_SYMBOL_SHMINFO, 8,0),
  PatSetups(BASE_SYMBOL_SHMINFO),
  CellIDToGCellID(BASE_SYMBOL_SHMINFO, -1, 10, 0),
  LWftrefToGWftref(BASE_SYMBOL_SHMINFO, -1, 1, 5),
    
  Cache (FALSE),
  CacheNumPins(0),
  CachedLookupSize(NULL),
  CachedCellIdLookup(NULL),
  UserPins(),
  patGroupDirtyBits(0),
  

#endif // defined(STAND_ALONE)

  SegmentsUsed(BASE_SHARED_SHMINFO, -1, 1, 0),
  SaveSignalHeadersFlag(TRUE),
  NumDigitalSlices(0),
  PinToSliceInfo(BASE_SHARED_SHMINFO, -1),
  m_perSetupPerPinRequirementsId(BASE_SHARED_SHMINFO, -1, 5, 0, 256, 0),
  m_perPinRequirementsId(BASE_SHARED_SHMINFO, -1, 256, 0),
  m_perPinRequirementsDirty(false),
  m_perPinRequirementsLocked(true),
  m_perPinRequirementsTC(-1),
  m_pSelIdArray(BASE_SHARED_SHMINFO, 0, 1, 0, 1, 0),
  m_pSelTransactionCount(BASE_SYMBOL_SHMINFO, 0, 1, 0),
  m_pSelLastTransactionCount(BASE_SYMBOL_SHMINFO, 0, 1, 0)
{
  // set the file format based on the PatternFormat  environment variable

#if !defined(STAND_ALONE)
  const SharedString* expr_name = EV_CURTP->GetSharedStringTable().Submit (EV_PATTERN_GROUP, PATTERN_GROUP_PIN_EXPR_NAME);
    
  Expr* pin_expr = new(BASE_SYMBOL_SHMINFO) Expr(this, expr_name); // create the pin expression
  pin_expr->FixType(EXPR_PIN);                // fix the type to pins
  UserPins.Allocate();                        // allocate the pgid
  pin_expr->Jam((int)UserPins);               // Jam the pgid into the expression
  pin_expr->SetJamOnly();                     // fix the expression so it cannot be modified
  PinExpr = *pin_expr;
#else

  const char* group_name = GetName();
  char* pg_pin_group = new char[strlen(group_name)+ 6];
  sprintf(pg_pin_group, "%s.Pins", group_name);
  PGPins = SAC_Pgid::NameToPgid((char*)pg_pin_group);

  // this is needed for the Special PatternGroup that is used for compiling patterns
  // the PatternGroup __patgrp__ is created by epc when the SAC_TestProg is created.
  // At this time the .Pins pin_group does not exist.
  if (PGPins.Valid() == FALSE)
    PGPins.Allocate();
  delete[] pg_pin_group;
  
#endif // !defined(STAND_ALONE)
  if (GetAioPathEvc() == NULL)
    PutAioPathEvc(".");

#if !defined(STAND_ALONE)
  UpdateLastPathEVC();                        // update the last path for the .cpg file 
  PutFlavorFilter("VLSI");
#endif // !defined(STAND_ALONE)

}



/****************************************************************************/
/*                                                                          */
/****************************************************************************/
EVP_PatternGroup::
~EVP_PatternGroup ()

{
#if !defined(STAND_ALONE)
  Expr* pin_expr = PinExpr.dref();    // get the pin expression
  //EV_Pgid Pins = pin_expr->GetPgid();
  delete pin_expr;

  UserPins.Deallocate();

  MyCpgid.Deallocate();                                        // deallocate this cpgid slot
  int num_local_expr = AllocExprs.LargestDefined () + 1;
  for (int local_expr_index = 0; local_expr_index < num_local_expr; local_expr_index++) {
    Expr *ee = AllocExprs[local_expr_index].dref ();
    if (ee != NULL) {
      delete ee;
      ee = NULL;
      AllocExprs.Zap (local_expr_index);
    } // if (ee != NULL)
  } // for (int local_expr_index = 0; ...)

#else
  PGPins.Deallocate();
#endif // !defined(STAND_ALONE)
  if (Cache)
    DisableCache();
  int cpgid = (int)MyCpgid;
  EVP_NameSpaceDatanManager::Instance()->RemoveResolvedDataRatios(cpgid);
  
}


#if defined(STAND_ALONE)

// ----------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------
void EVP_PatternGroup::
BeginDomainCompile(int domain_index, int domain_id)
{
    SegmentsUsed[domain_index] = domain_id;
    PGPins.Deallocate();
    PGPins.Allocate();
    DisableCache();
    AliasMaps.Zap();
    Cells.Zap();
    CellIdLookup.Zap();
    AliasTableSize = 0;
    Headers.Zap();
    HeaderUsageCounts.Zap();
}

void EVP_PatternGroup::
AddDomain(int domain_index, int domain_id)
{
    SegmentsUsed[domain_index] = domain_id;
}


#endif


/****************************************************************************/
/*                                                                          */
/****************************************************************************/
EV_Pgid EVP_PatternGroup::
GetGroupPins() const
    
{
#if !defined(STAND_ALONE)
  Expr* pin_expr = PinExpr.dref();    // get the pin expression
  return pin_expr->GetPgid();                        // get the pgid
#else
  return PGPins;
#endif // !defined(STAND_ALONE)
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
const char *EVP_PatternGroup::
GetDisplayName__vtl() const
{
  static char buff[256];
  strcpy(buff, GetName());
  char *str = strstr(buff, "__pg");
  if (str != NULL)
    *str = '\0';
  return buff;
}

#if !defined(STAND_ALONE)
//-------------------------------------------------------------------------------------------------------
// Return a pointer to the PatternMap object associated with this namespace.
//-------------------------------------------------------------------------------------------------------
EVO_PatternMap* EVP_PatternGroup::
GetPatternMap()
{
    EVO_PatternMap* PatternMap = NULL;
    const char* namespace_name = GetDisplayName();
    string pm_name = string (namespace_name) + "__pm";
    PatternMap = (EVO_PatternMap *)TR_FindSymbol (pm_name.c_str(), EV_PATTERN_MAP);
    return PatternMap;

}
#endif // !defined(STAND_ALONE)


/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int EVP_PatternGroup::
GetNumPins() const
    
{
#if !defined(STAND_ALONE)
  Expr* pin_expr = PinExpr.dref();    // get the pin expression
  return (int)pin_expr->GetPgid().Largest() +1;                    // get the number of pins
#else
  return PGPins.Largest() +1;
#endif // !defined(STAND_ALONE)
}

#if !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------------
// Returns a pointer to the specified Dependent PatternLV
//-------------------------------------------------------------------------------------------------------

const PatternLV* EVP_PatternGroup::
GetDependent(int index) const 
{ 
    if (index < 0) return NULL;
  return DependentLVs[index].dref(); 
} 

//-------------------------------------------------------------------------------------------------------
// Returns the number of PatSetups sharing this PatternGroup
//-------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::
GetNumPatSetups() const
{
    return PatSetups.LargestDefined() + 1;
}

//-------------------------------------------------------------------------------------------------------
// Returns the PatternSetup at this specfied location
//-------------------------------------------------------------------------------------------------------
const EVO_PatSetup *EVP_PatternGroup::
GetPatSetup(int setupIdx) const
{
    if ((setupIdx >= 0) && (setupIdx < PatSetups.GetSize()))
	return PatSetups[setupIdx].dref();
    return NULL;
}

//-------------------------------------------------------------------------------------------------------
// Register a PatSetup with this object
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
RegisterPatSetup(const EVO_PatSetup *setup)
{
    if (setup != NULL) {
    	int size = PatSetups.LargestDefined() + 1;
	for (int ii = 0; ii < size; ii++)
	    if (PatSetups[ii].dref() == setup)
		return;					// already registered
	PatSetups[size] = *setup;
    }
}

//-------------------------------------------------------------------------------------------------------
// Unregister a PatSetup with this object
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
UnregisterPatSetup(const EVO_PatSetup *setup)
{
    if (setup != NULL) {
    	int size = PatSetups.GetSize();
	for (int ii = 0; ii < size; ii++) {
	    if (PatSetups[ii].dref() == setup) {
		PatSetups.Squeeze(ii);
		return;
	    }
	}
    }
}

// ----------------------------------------------------------------------------------------
// Merges the UserPins in the pattern_group with the specified pgid. After this method
// is executed, the pattern group will contain a union of its original pins and the
// pins from the specified pgid. The union is only performed if the specified pins
// are not in the pattern group. This segment can not have any pins that overlap with
// any other segment in the group. Return status is 0 if the merge happened correctly,
// and -1 if there are overlapping pins.
// ----------------------------------------------------------------------------------------
int EVP_PatternGroup::
MergeUserPins(EV_Pgid pins, int segmentid, char*& error_msg)
{

  Expr* pin_expr = (Expr*)PinExpr.dref();    // get the pin expression
  EV_Pgid Pins = pin_expr->GetPgid();
  
  // make sure the pins are multually exclusive from all other segments used
  // by the pattern group.

  int num_segments = SegmentsUsed.LargestDefined() +1;
  int* segmentids = SegmentsUsed.GetArray();
  EV_Pgid overlapping_pins;
  error_msg = NULL;
  for (int seg_index = 0; seg_index < num_segments; seg_index++)
    {
      EV_Pgid segment_pins = EV_CURTP->Stage2()->GetSegmentUserPins(segmentids[seg_index]);
      overlapping_pins = pins * segment_pins;
      if (overlapping_pins.Valid() && overlapping_pins.NumPins() > 0)
	{
          EVP_DomainId new_domainId(segmentid);
	  const char* new_seg_name = EV_NS(new_domainId.GetDomainName());

          EVP_DomainId test_domainId(segmentids[seg_index]);
	  const char* test_seg_name = EV_NS(test_domainId.GetDomainName() );
	  
	  error_msg = new char[strlen(new_seg_name) +strlen(test_seg_name) + 60];
	  sprintf (error_msg, "Segment '%s' has pins that overlap with Segment '%s'", new_seg_name, test_seg_name);
	  //	  overlapping_pins.Deallocate();
	  return -1;
	}
    }

  //  overlapping_pins.Deallocate();

  SegmentsUsed[num_segments] = segmentid;

  Pins += pins;
  pin_expr->Jam((int)Pins);
  
  // get the size of the pins in the group
  int num_pins = (int)Pins.Largest() +1;
  Cells.Resize(num_pins);
      
  CellIdLookup.PreSize(num_pins-1, 0);
  
  // if caching pattern group data, rebuild the cache data with the
  // new pins.
  if (Cache && CacheNumPins != num_pins) 
    EnableCache();

  return 0;
}



//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::
GetDomainIndexForPgid(int pgid) const
{ 
    int domain_index = -1;
    int domain_id;
    int data_ratio;
    bool status = GetPinContext(pgid, domain_id, data_ratio);
    if (status == true) {
	domain_index = GetDomainIndex(domain_id);
    }
    return domain_index;
}



#endif // !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// return the header id at the specified index in the pattern group Headers list
//-------------------------------------------------------------------------------------------------------
EV_HeaderId& EVP_PatternGroup::
GetHeaderId(int index) 
{ 
#if !defined(STAND_ALONE)
  return Headers[index]; 
#else
  return (SAC_HeaderId&) Headers[index]; 
#endif // !defined(STAND_ALONE)
}




/****************************************************************************/
/*                                                                          */
/****************************************************************************/
void EVP_PatternGroup::
CreatePinGroup(EV_Pgid &group_id, const EV_HeaderId *header_ids, int num_headers)

{

  EV_Pgid temp_pins;
  temp_pins.Allocate();

  for (int index = 0; index < num_headers; index++)    // merge the pins from all the headers into group_id
    {
      EVO_SignalHeader *sh = header_ids[index].GetHeader();
      EV_Pgid pins = sh->GetSignalPins();                // get the PGid for the pins used by this header
      int num_pins = 0;
      int* pin_list = pins.GetPinList(num_pins);        // get the list of pins used by this header
      temp_pins.MergePinList(num_pins, pin_list);            // merge the pins from this header to Pins
    }

  // reorder the EV_Pgid into the order of the pins in the work space.

  int largest_pin = temp_pins.Largest();
  for (int a_pin = 0; a_pin < largest_pin +1; a_pin++)
    if (temp_pins.ElementOf(a_pin))
      group_id.GetData()->AddPin(a_pin);

  temp_pins.Deallocate();
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int EVP_PatternGroup::
DefineGroupPins(const EV_HeaderId *header_ids, int num_headers, EVP_TimesetLookupType ltsa_type)

{
  if (num_headers > 0)
    {
#if !defined(STAND_ALONE)
      Expr* pin_expr = PinExpr.dref();    // get the pin expression
      EV_Pgid Pins = pin_expr->GetPgid();
#else
      EV_Pgid& Pins = PGPins;
#endif // !defined(STAND_ALONE)
      Pins.Clear();
      CreatePinGroup(Pins, header_ids, num_headers);

#if !defined(STAND_ALONE)
      pin_expr->Jam((int)Pins);
#endif // !defined(STAND_ALONE)
      
      for (int cnt = 0; cnt < num_headers; cnt++)
	AddHeader(*(header_ids[cnt].GetHeader()));     // add the headers to list of valid headers for this group
      
      
      // get the size of the pins in the group
      int num_pins = (int)Pins.Largest() +1;
      Cells.Initialize(num_pins, ltsa_type);
      
      
#if !defined(STAND_ALONE)

      // Tell the cell table my cpgid
      Cells.SetParentCpgid(MyCpgid);
#endif // !defined(STAND_ALONE)
      
      CellIdLookup.PreSize(num_pins-1, 0);

      // if caching pattern group data, rebuild the cache data with the
      // new pins.
      if (Cache && CacheNumPins != num_pins) 
	EnableCache();
    }
  
  return 0;  /* Added for C++3.0 compatability   Neela */

}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int EVP_PatternGroup::
AddHeader( const EVO_SignalHeader& header)

{
  EV_Pgid group_pins = GetGroupPins();                    // get the pgid
  EV_Pgid header_pins = header.GetSignalPins();            // get the pgid from the signal header

  if (!(header_pins <= group_pins)) return -1;                    // can only add headers that are a subset of Pins (all pins)
  EV_HeaderId header_id = header.GetHeaderId();
  int header_index = Headers.FindValue(header_id);
  if (header_index == -1)                        // header is not in the group yet, add it in
    {
      header_index = Headers.LargestDefined() +1;
      Headers[header_index] = header_id;
    }
  HeaderUsageCounts[header_index] = HeaderUsageCounts[header_index] +1;        // increment the usage count

  return header_index;
}

#if defined(STAND_ALONE)
//-------------------------------------------------------------------------------------------------------
// Initializes data members (AliasTableSize, AliasIDLookup) for the begining of a pattern compile.
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
InitializePatternCompile()

{
  int new_alias_table_size = 0;
    new_alias_table_size = 128;
  if (AliasTableSize == 0 || AliasTableSize == new_alias_table_size) 
    {
      if (AliasTableSize == 0)
	// set the step size for the quick lookup table (the step size was originally 1)
	CellIdLookup.SetBStepSize(new_alias_table_size);

      AliasTableSize = new_alias_table_size;

#if defined(PG_CACHE_ENABLED)
      if (CachedLookupSize == NULL)
	{
	  EnableCache();
	}
#endif // !defined(PG_CACHE_ENABLED)
      
      return;
    }
  
  ChangeAliasTableSize();  
}


//-------------------------------------------------------------------------------------------------------
// Update the alias maps so we can access AliasInfo data for runtime and stand alone from
// the translator.
//-------------------------------------------------------------------------------------------------------
bool EVP_PatternGroup::
UpdateAliasMaps (const PatternLVPtr &load_var)
{
    bool status = true;
    if (load_var->GetPatternType().GetDataRatio() == EVP_ExecuteSource) {
        EVP_PinAliasMapSupportData* alias_map_data = load_var->GetPinAliasMapSupportData();
        if (alias_map_data == NULL) {
            return false;
        }
        PerPinAliasMap& pattern_alias_map = alias_map_data->GetPerPinAliasMap();
        AliasMaps = pattern_alias_map;
    }
    return status;
}


#endif // defined(STAND_ALONE)



//-------------------------------------------------------------------------------------------------------
// Returns the index into the CellTable that contains the specified Cell.
// If the cell does not exist in the CellTable -1 is returned.
//-------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::
GetCellId (int pin, int aliasid, int lwftrefid)
  
{

  int hash_code = aliasid + lwftrefid*AliasTableSize;

#if !defined(STAND_ALONE)

  if (aliasid >= AliasTableSize)
    {
      ChangeAliasTableSize();  
      return -1;
    }

  EV_Pgid group_pins = GetGroupPins();
  int status  = 0;
  if (group_pins.ElementOf(pin) == FALSE)
      return -1;

  if ( status != 0)
    return -1;
#endif // !defined(STAND_ALONE)

  return GetCellId(pin, hash_code);
   
}

//-------------------------------------------------------------------------------------------------------
// Adds the specified Cell to the CellTable. If the cell already exists
// its usage count will be incremented. The CellId is returned.
//-------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::
AddCell (int pin, int aliasid, int lwftrefid, int usage_increment)
  
{
#if !defined(STAND_ALONE)

  if (aliasid >= AliasTableSize)
    {
      ChangeAliasTableSize();  
      return -1;
    }

  EV_Pgid group_pins = GetGroupPins();
  int status  = 0;
  if (group_pins.ElementOf(pin) == FALSE)
      return -1;

  if ( status != 0)
    return -1;
#endif // !defined(STAND_ALONE)


  int hash_code = aliasid + lwftrefid*AliasTableSize;
  int cell_id = GetCellId(pin, hash_code);
  if (cell_id != -1)
    {
      if (usage_increment > 0)
	Cells.IncCellUsageCount(pin, cell_id, usage_increment);
    }
  else
    {
      cell_id = Cells.AddCell(pin, aliasid, lwftrefid, usage_increment);
      CellIdLookup[pin][hash_code] = cell_id;
    }
  
  return cell_id;
}



//-------------------------------------------------------------------------------------------------------
// Returns the cellid of the largest defined cell +1. This number can be more
// than the actual number of cells used if there are holes in the CellTable 
// caused by removing cells.
//-------------------------------------------------------------------------------------------------------
#ifndef EVP_DO_PatternGroup_INLINES
int EVP_PatternGroup::
GetNumCells(int pin)
{
  return   Cells.GetNumCells(pin);
}
#endif





#if !defined(STAND_ALONE)
//-------------------------------------------------------------------------------------------------------
// Increment the usage count for the specified cellid in the CellTable 
// by the number specified by usage. (NOTE: this version of IncCellUsage
// is used when the cell table is created by reading the .epf file.)
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
IncCellUsage (int pin, int cellid, int usage, int patlvid)
{
  Cells.IncCellUsageCount(pin, cellid, usage, patlvid);
}
#else
//-------------------------------------------------------------------------------------------------------
// Increment the usage count for the specified cellid in the CellTable 
// by the number specified by usage.
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
IncCellUsage (int the_pin, int cellid, int usage)
{
  Cells.IncCellUsageCount(the_pin, cellid, usage);
}

#endif /// !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// Returns the contents of the Cell, for the specified pin and cell_id. If
// the either the pin or cell_id are invalid -1 will be returned. Upon success
// 0 will be returned.
// -------------------------------------------------------------------------------------------------------
#ifndef EVP_DO_PatternGroup_INLINES
int EVP_PatternGroup::
GetCellData (int pin, int cell_id, int& aliasid, int& lwftrefid, int& usage)
  
{
  return Cells.GetCellData(pin, cell_id, aliasid, lwftrefid, usage);
}
#endif



//-------------------------------------------------------------------------------------------------------
// Returns the index into the CellTable hat contains the specified Cell. If the cell
// does not exist in the CellTable -1 is returned. This method will read the CellID
// from the CachedCellIDLoookup array if caching is enabled and the hash_code is
// less than the CachedLookupSize, otherwise it will be read from the shared memory array.
//-------------------------------------------------------------------------------------------------------
#ifndef EVP_DO_PatternGroup_INLINES
int EVP_PatternGroup::
GetCellId(int pin, int hash_code)
{
  if (Cache == TRUE && hash_code < CachedLookupSize[pin]) 
    return CachedCellIdLookup[pin][hash_code]; 
  else
    {
      int cellid = CellIdLookup[pin][hash_code];
      if (Cache) UpdateCellIdLookupCache(pin);
      return cellid;
    }
}
#endif


//-------------------------------------------------------------------------------------------------------
// Remaps the Data in the CellLookup array for the new alias table size
// -------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
ChangeAliasTableSize()
  
{
#if !defined(STAND_ALONE)
  int new_alias_table_size = 0;
    new_alias_table_size = EVAM_EndEvents;
#else
  int new_alias_table_size = 128;
#endif // !defined(STAND_ALONE)
  if (new_alias_table_size == AliasTableSize) return;
  
  int num_pins = CellIdLookup.LargestDefined() +1;
  for (int a_pin = 0; a_pin < num_pins; a_pin++)
    {
      if (AliasTableSize <= 0) continue; // old alias table was empty.

      int num_elements =  CellIdLookup[a_pin].LargestDefined() +1;
      if (new_alias_table_size > AliasTableSize)
	{
	  // New LookupArray is larger than the old one, start at the end
	  // of the array and transfer the cellids into the new locations
	  for (int index = num_elements -1; index >= AliasTableSize; index--)
	    {
	      int cell_id = CellIdLookup[a_pin][index];
	      if (cell_id != -1)
		{
		  // get the alias id and wftrefid for these entries
		  int aliasid = index % AliasTableSize;
		  int lwftrefid = index / AliasTableSize;
		  
		  // copy this entry to the new location in the array;
		  int hash_code = lwftrefid*new_alias_table_size + aliasid;
		  CellIdLookup[a_pin][hash_code] = cell_id;
		  
		  // Reset the old location to the default value
		  CellIdLookup[a_pin][index] = -1;
		}
	    }
	}
      else
	{
	  // New LookupArray is smaller than the old one, start at begining
	  // of the array (old wftrefid =1, aliasid = 0) and transfer the cellids
	  // to the new locations.
	  for (int index = AliasTableSize; index < num_elements; index++)
	    {
	      int cell_id = CellIdLookup[a_pin][index];
	      if (cell_id != -1)
		{
		  // get the alias id and wftrefid for these entries
		  int aliasid = index % AliasTableSize;
		  int lwftrefid = index / AliasTableSize;
		  
		  // copy this entry to the new location in the array;
		  int hash_code = lwftrefid*new_alias_table_size + aliasid;
		  CellIdLookup[a_pin][hash_code] = cell_id;
		  
		  // Reset the old location to the default value
		  CellIdLookup[a_pin][index] = -1;
		}
	    }
	}
    }

  AliasTableSize = new_alias_table_size;

#if defined(PG_CACHE_ENABLED)
  if (Cache)
    CreateCellIdLookupCache();
#endif // !defined(PG_CACHE_ENABLED)

}


#if !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------------
// Returns the Alias Character for the specified aliasid using the PerPinAliasMap
//-------------------------------------------------------------------------------------------------------
char EVP_PatternGroup::
GetAliasDef(int pin, int aliasid) const
{
    char alias = 0;
    const UNO_AliasMap* alias_map = NULL;

    int domain_index = GetDomainIndexForPgid(pin);
    alias_map = AliasMaps.GetAliasMap(pin, domain_index);

    if (alias_map != NULL)
	alias = alias_map->AliasIdToAlias(aliasid);
    return alias;
}


//-------------------------------------------------------------------------------------------------------
// Returns the Alias Character for the specified aliasid using the PerPinAliasMap
//-------------------------------------------------------------------------------------------------------
char EVP_PatternGroup::
GetAliasDef(int pin, int aliasid, int domainId) const
{
    char alias = 0;
    const UNO_AliasMap* alias_map = NULL;

    int domain_index = GetDomainIndex(domainId);
    alias_map = AliasMaps.GetAliasMap(pin, domain_index);

    if (alias_map != NULL)
	alias = alias_map->AliasIdToAlias(aliasid);
    return alias;
}


//-------------------------------------------------------------------------------------------------------
// Returns the AliasID for the specified alias using the PerPinAliasMap
//-------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::
GetAliasIdDef(int pin, char alias) const
{
    int aliasid = -1;
    int domain_index = GetDomainIndexForPgid(pin);
    aliasid = AliasMaps.GetAliasId(pin, alias, domain_index);

    return aliasid;
}


//-------------------------------------------------------------------------------------------------------
// Returns the AliasID for the specified alias using the PerPinAliasMap
//-------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::
GetAliasIdDef(int pin, char alias, int domainId) const
{
    int aliasid = -1;
    int domain_index = GetDomainIndex(domainId);
    aliasid = AliasMaps.GetAliasId(pin, alias, domain_index);

    return aliasid;
}


//-------------------------------------------------------------------------------------------------------
// Returns the AliasGrpID for the specified alias using the PerPinAliasMap
//-------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::
GetAliasGrpId(int pin, char alias) const
{
    int alias_group_id = -1;
    int domain_index = GetDomainIndexForPgid(pin);
    alias_group_id = AliasMaps.GetAliasGroupId(pin, alias, domain_index);
    return alias_group_id;
}



//-------------------------------------------------------------------------------------------------------
// Returns the AliasSrc for the specified alias using the PerPinAliasMap
//-------------------------------------------------------------------------------------------------------
UNAM_SOURCE EVP_PatternGroup::
GetAliasSrc(int pin, char alias) const
{
    UNAM_SOURCE alias_src;
    int domain_index = GetDomainIndexForPgid(pin);
    alias_src = AliasMaps.GetAliasSrc(pin, alias, domain_index);
    return alias_src;
}


//-------------------------------------------------------------------------------------------------------
// Returns the AliasId given the cell id.
//-------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::
GetAliasId(int pin, int cellid)
{
  int aliasid=-1, lwftrefid=0, usage = 0;
  int status = GetCellData (pin, cellid, aliasid, lwftrefid, usage);
  return aliasid;
}


#endif // !defined(STAND_ALONE)


//====================================================================================
// The following methods are used to Alias Table lookups
//====================================================================================

// Returns the Alias Character given the alias id.
// -------------------------------------------------------------------------------------------------------
char EVP_PatternGroup::GetAlias(int pin, int cellid) 

{  
  char alias = EVW_InvalidAlias;
  int aliasid=0, lwftrefid=0, usage = 0;
  int status = GetCellData (pin, cellid, aliasid, lwftrefid, usage);
  if (status == 0)
    {
#if !defined(STAND_ALONE)
	alias = GetAliasDef(pin, aliasid);
#else
	alias = aliasid;
#endif // !defined(STAND_ALONE)
    }
  return alias;
}



//-------------------------------------------------------------------------------------------------------
// Get the reolved alias map for the specified pgid.
//-------------------------------------------------------------------------------------------------------
const UNO_AliasMap*  EVP_PatternGroup::
GetAliasMap(int pin) const
{
    const UNO_AliasMap* alias_map = NULL;
#if !defined(STAND_ALONE)
    int domain_index = GetDomainIndexForPgid(pin);
    alias_map = AliasMaps.GetAliasMap(pin, domain_index);
#else
    alias_map = AliasMaps.GetAliasMap(pin);
#endif // !defined(STAND_ALONE)
    return alias_map;
}

//--------------------------------------------------------------------
// Returns the data value for the speciied alias. If the alias is not valid
// -1 will be returned.
//--------------------------------------------------------------------
int EVP_PatternGroup::
GetAliasData(int pgid, char alias) const
{
    int alias_data = -1;
#if !defined(STAND_ALONE)
    int domain_index = GetDomainIndexForPgid(pgid);
    alias_data = AliasMaps.GetAliasData(pgid, alias, domain_index);
#else
    alias_data = AliasMaps.GetAliasData(pgid, alias);
#endif // !defined(STAND_ALONE)
    return alias_data;
}

//****************************************************************************
// returns the num_data bits for the specified alias. If the alias is not valid
// -1 will be returned.
//****************************************************************************
int EVP_PatternGroup::
GetNumDataBits(int pin, char alias) const
{
    int num_bits = -1;
#if !defined(STAND_ALONE)
    int domain_index = GetDomainIndexForPgid(pin);
    num_bits = AliasMaps.GetNumDataBits(pin, alias, domain_index);
#else
    num_bits = AliasMaps.GetNumDataBits(pin, alias);
#endif // !defined(STAND_ALONE)
    return num_bits;
}

//====================================================================================
// The following methods are used to Support DMSD patterns.
//====================================================================================



//------------------------------------------------------------------------------
#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// Returns the index of the alias that represents the Data0 alias of the
// Data0/Data1 alias pair.
// -------------------------------------------------------------------------------------------------------
int  EVP_PatternGroup::GetData0Index(int aliasid, int pin)
  
{
    int partnerid = -1;
    int domain_index = GetDomainIndexForPgid(pin);
    partnerid = AliasMaps.GetPartnerAliasId(pin, aliasid, 0, domain_index);
    return partnerid;
}


boolean EVP_PatternGroup::WritePatternGroups( void )
{
   return TRUE;
} // EVP_PatternGroup::WritePatternGroups */


#endif



//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
int  EVP_PatternGroup::
ValidateDataRatios(PatternLV* patlv, int domain_index, int num_pins, int* data_ratios) const
{
    int status = 0;
    EVP_PatternGroup* ptr = (EVP_PatternGroup*)this;
    IntArray& per_pin_domain_data_ratios = ((EVP_PatternGroup*)this)->DataRatiosPerDomain[domain_index];
    if (per_pin_domain_data_ratios.LargestDefined() +1 == 0)
	ptr->SetDataRatios(per_pin_domain_data_ratios, num_pins, data_ratios);

#if !defined(STAND_ALONE)
    if  (DependentLVs.LargestDefined() <= 0)
#else
    int num_dr_pins = DataRatioPerPin.LargestDefined() +1;
    if  (num_dr_pins == 0)
#endif
    {
	IntArray& dataRatioPerPin = (IntArray&)DataRatioPerPin;
	ptr->SetDataRatios(dataRatioPerPin, num_pins, data_ratios);
    }
    else {
	ptr->DataRatioPerPin.PreSize(num_pins-1);
	int* per_pin_data_ratios = DataRatioPerPin.GetArray();
	for (int pinpgid = 0; pinpgid < num_pins; pinpgid++) {
	    int cpgid_data_ratio = per_pin_data_ratios[pinpgid];
	    int pat_data_ratio = data_ratios[pinpgid];
	    if (cpgid_data_ratio > 0 && pat_data_ratio > 0 && cpgid_data_ratio != pat_data_ratio) {
		// error incompatable data ratios
		EV_String error_msg;
		const char* patname = patlv->GetName();
		const char* namespace_name = GetDisplayName();
		EV_Pgid pinobj(pinpgid);
		const char* pinname = pinobj.GetName();
		error_msg.sprintf("DataRatio for Pattern %s on pin %s is not compatible with the NameSpace %s, Pattern DataRatio = %d, NameSpace DataRatio = %d,  aborting Pattern object load. ", 
				  patname, pinname, namespace_name, pat_data_ratio, cpgid_data_ratio);
		tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, "", 0, error_msg.getString());
		status = -1;
	    }
	    else {
		if (cpgid_data_ratio != pat_data_ratio && cpgid_data_ratio == 0) {
		    // data ratio was not defined for this pin in the pattern group yet
		    per_pin_data_ratios[pinpgid] = pat_data_ratio;
		}
	    }
	}
    }

    int cpgid = (int)MyCpgid;
    EVP_DataRatioResolvedData* resolved_data = EVP_NameSpaceDatanManager::Instance()->GetDataRatioResolvedData(cpgid, domain_index);
    if (resolved_data->ReSync(num_pins, data_ratios)) {	// update by pin lookup
	EVP_PatternGroup *ptr = (EVP_PatternGroup *)this;
	ptr->UpdatePinToSliceData();
    }

    return status;
}


//--------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------
int EVP_PatternGroup::
SetDataRatios(IntArray& destDataRatios, int num_pins, int* data_ratios)
{


    destDataRatios.PreSize(num_pins);
    int* per_pin_data_ratios = destDataRatios.GetArray();
    memcpy(per_pin_data_ratios, data_ratios, num_pins*sizeof(int));

    return 0;
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
int EVP_PatternGroup::
GetPinDataRatio(int pin) const
{
    int pin_data_ratio = 0;
    if ((pin >= 0) && (pin < DataRatioPerPin.GetSize())) {
        pin_data_ratio = DataRatioPerPin[pin];
    }
    return (pin_data_ratio);
}
 
//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
int  EVP_PatternGroup::
UpdatePinUsage(const PatternLV* patlv, int domain_index, int num_pins, int* pin_usages)
{
    int status = 0;
    DigitalTypeUsagePerPin.PreSize(num_pins);
    int* per_pin_pin_usages = DigitalTypeUsagePerPin.GetArray();
    int num_pg_pins = DigitalTypeUsagePerPin.LargestDefined() +1;
    if (num_pg_pins == 0) {
	// copy the pin usage information into the array directly.
	memcpy(per_pin_pin_usages, pin_usages, num_pins*sizeof(int));
    }
    else {
	// merge the pin usage data and validate the pin_usages are compatible with the
	// existing DigitalTypeUsagePerPin data.  This check will verify the new pin_usages contains
	// at least the same digital types as the existing ones.
	for (int pgid = 0; pgid < num_pins; pgid++) {
	    int pin_usage_pg = per_pin_pin_usages[pgid];
	    int pin_usage_pat = pin_usages[pgid];
	    if (pin_usage_pg > 0 && pin_usage_pat > 0 && ((per_pin_pin_usages[pgid] & pin_usages[pgid]) == 0)) {
		// error the new pin usage does not contain at least one of the digital types used in the existing patterns.
		EV_String error_msg;
		EV_Pgid pin_pgid(pgid);
		const char* patname = patlv->GetName();
		const char* pinname = pin_pgid.GetName();
		const char* namespace_name = GetDisplayName();
		error_msg.sprintf("PinUsage for Pattern %s is not compatible with the NameSpace %s for pin %s. ", patname, namespace_name, pinname);
		tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, "", 0, error_msg.getString());
		status = -1;
	    }
	    else {
		if (pin_usage_pg != pin_usage_pat && pin_usage_pg == 0)
		    // pin usage was not defined yet for this pin in the pattern group
		    per_pin_pin_usages[pgid] = pin_usages[pgid];
		else if (pin_usage_pg != 0)
		    per_pin_pin_usages[pgid] |= pin_usage_pat;
	    }
	}
    }
    return status;
}

//--------------------------------------------------------------------------
// Returns the number of DataRatios for the specified domain index
//--------------------------------------------------------------------------
int EVP_PatternGroup::
GetNumDataRatios(int domain_index) const
{
    if (domain_index >= 0) {
        EVP_DataRatioResolvedData* resolved_data_ratios = GetDataRatioResolvedData(domain_index);
        return (resolved_data_ratios == NULL) ? 0 : resolved_data_ratios->GetNumDataRatios();
    }
    return 0;
}

//--------------------------------------------------------------------------
// Returns the DataRatio for the speicifed domain index and data_ratio_index
//--------------------------------------------------------------------------
int EVP_PatternGroup::
GetDataRatio(int domain_index, int data_ratio_index) const
{
    if ((domain_index >= 0) && (data_ratio_index >= 0)) {
        EVP_DataRatioResolvedData* resolved_data_ratios = GetDataRatioResolvedData(domain_index);
        return (resolved_data_ratios == NULL) ? 0 : resolved_data_ratios->GetDataRatio(data_ratio_index);
    }
    return 0;
}

//--------------------------------------------------------------------------
// Returns the unique DataRatio for the speicifed domain index
//--------------------------------------------------------------------------
std::vector<unsigned int> EVP_PatternGroup::
GetDataRatios(int domain_index) const
{
    static std::vector<unsigned int> empty_ratios;
    EVP_DataRatioResolvedData* resolved_data_ratios = GetDataRatioResolvedData(domain_index);
    return (resolved_data_ratios == NULL) ? empty_ratios : resolved_data_ratios->GetUniqueDataRatios();
}

//--------------------------------------------------------------------------
// Returns a vector of pgids which is the list of pins used by the data
// ratio group for the specified domain and data_ratio_index.
//--------------------------------------------------------------------------
vector<int> EVP_PatternGroup::
GetDataRatioPins(int domain_index, int data_ratio_index)
{
    static vector<int> empty_pins;
    if ((domain_index >= 0) && (data_ratio_index >= 0)) {
        EVP_DataRatioResolvedData* resolved_data_ratios = GetDataRatioResolvedData(domain_index);
        return (resolved_data_ratios == NULL) ? empty_pins: resolved_data_ratios->GetPins(data_ratio_index);
    }
    return empty_pins;
}

//--------------------------------------------------------------------------
// Returns a vector of pgids which is the list of pins used by the
// specified digital slice.
//--------------------------------------------------------------------------
vector<int>  EVP_PatternGroup::
GetDigitalSlicePins(const UTLDigitalSlice& digSlice)
{
    static vector<int> empty_pins;

    int domain_index = GetDomainIndex(digSlice.GetDomainId());
    if (domain_index < 0) return empty_pins;
    EVP_DataRatioResolvedData* resolved_data_ratios = GetDataRatioResolvedData(domain_index);
    if (resolved_data_ratios == NULL) return empty_pins;

    int num_data_ratios = resolved_data_ratios->GetNumDataRatios();
    int target_data_ratio = digSlice.GetDataRatio();
    bool found = false;
    int data_ratio_index = 0;
    for (data_ratio_index = 0; data_ratio_index < num_data_ratios && found == false; data_ratio_index++)
	if (resolved_data_ratios->GetDataRatio(data_ratio_index) == target_data_ratio) {
	    found = true;
	    break;
	}
    if (found == true) 
	return GetDataRatioPins(domain_index, data_ratio_index);

    return empty_pins;
}

//--------------------------------------------------------------------------
// Returns a domain_id and data ratio representing the specified pin (pgid value).
// Returns true if pin is used, false if not.
bool EVP_PatternGroup::
GetPinContext(int pin, int &domain_id, int &data_ratio) const
{
    if ((pin >= 0) && (pin < PinToSliceInfo.GetSize()) && (PinToSliceInfo[pin] != -1)) {
	domain_id = PinToSliceInfo[pin] & 0xFFFF;
	data_ratio = (PinToSliceInfo[pin] & 0xFFFF0000) >> 16;
        return true;
    }
    return false;
}

#if !defined(STAND_ALONE)

vector<UTLDigitalSlice>& EVP_PatternGroup::
GetDigitalSliceArray() const
{
    static vector<UTLDigitalSlice> rval;
    rval.clear();
    int num_domain = GetNumDomains();
    for (int domain_index = 0; domain_index < num_domain; domain_index++) {
        const EVP_DataRatioResolvedData* resolved_data_ratios = const_cast<EVP_PatternGroup*>(this)->GetDataRatioResolvedData(domain_index);
        int domain_id = GetDomainId(domain_index);
	if (resolved_data_ratios != NULL) {
            int num_data_ratios = resolved_data_ratios->GetNumDataRatios();
            for (int data_ratio_index = 0; data_ratio_index < num_data_ratios; data_ratio_index++)
                rval.push_back(UTLDigitalSlice(domain_id, resolved_data_ratios->GetDataRatio(data_ratio_index)));
	}
    }
    return rval;
}


//--------------------------------------------------------------------------
// Returns a PinML which contains  pins used by the data
// ratio group for the specified domain and data_ratio_index.
//--------------------------------------------------------------------------
UTL::PinML EVP_PatternGroup::
GetDataRatioPinML(int domain_index, int data_ratio)
{
    UTL::PinML data_ratio_pins;
    EVP_DataRatioResolvedData* resolved_data_ratios = (domain_index >= 0) ? GetDataRatioResolvedData(domain_index) : NULL;

    return (resolved_data_ratios == NULL) ? data_ratio_pins : resolved_data_ratios->GetPinML(data_ratio);
}


//--------------------------------------------------------------------------
// Returns a utl_HWAttr which contains hw attrs for all the pins that are
// in the slice. This is used for filtering the iteration of slices.
//--------------------------------------------------------------------------
utl_HWAttr EVP_PatternGroup::
GetSlicePinAttrs(int domain_index, int data_ratio)
{
    utl_HWAttr pinAttrs;
    UTL::PinML slicePins = GetDataRatioPinML (domain_index, data_ratio);
    if (slicePins != UTL::UTL_VOID && slicePins.GetNumPins() > 0)
    {
        utl_IPinML islicePins = UTL_GetInternalPinML(slicePins); 
        return islicePins.GetAllTypes();
    }
    return pinAttrs;
}


int EVP_PatternGroup::
AllocateLocalExpr(const char *name1, const char *name2)
{
    int handle = AllocExprs.FindEmpty(1);
    if (handle > 0) {
        const SharedString *SS1 = NULL, *SS2 = NULL;
        if (name1 == NULL) {
            char buff[128];
            sprintf(buff, "Local%d", handle);
            SS1 = EV_CURTP -> GetSharedStringTable().Submit(EV_PATTERN_GROUP, buff);
         }
         else
            SS1 = EV_CURTP -> GetSharedStringTable().Submit(EV_PATTERN_GROUP, name1);
        if (name1 != NULL)
            SS2 = EV_CURTP -> GetSharedStringTable().Submit(EV_PATTERN_GROUP, name2);
        Expr *ee = new(BASE_SHARED_SHMINFO) Expr(*this, SS1, SS2);
       AllocExprs[handle] = *ee;
    }
    return handle;
}

Expr *EVP_PatternGroup::
GetLocalExpr(int handle)
{
    if ((handle >= 0) && (handle < AllocExprs.GetSize()))
        return AllocExprs[handle].dref();
    return NULL;
}


#endif // !defined(STAND_ALONE)


//--------------------------------------------------------------------------
// Update the PinToSlice lookup data for this PatternGroup object
//--------------------------------------------------------------------------
void EVP_PatternGroup::
UpdatePinToSliceData()
{
    int cpgid = (int)MyCpgid;

    NumDigitalSlices = 0;
    PinToSliceInfo.Zap();
    PinToSliceInfo.PreSize(Cells.GetNumPins() + 1);
    int num_domains = EVP_NameSpaceDatanManager::Instance()->GetNumDomains(cpgid);
    for (int ii = 0; ii < num_domains; ii++) {
	EVP_DataRatioResolvedData* resolved_data = EVP_NameSpaceDatanManager::Instance()->GetDataRatioResolvedData(cpgid, ii);
	if (resolved_data != NULL) {
	    int nsegs = SegmentsUsed.LargestDefined() + 1;
	    int domain_id = ((ii >= 0) && (ii < nsegs)) ? SegmentsUsed[ii] : 0;
	    int num_data_ratios = resolved_data->GetNumDataRatios();
            NumDigitalSlices += num_data_ratios;
	    for (int zz = 0; zz < num_data_ratios; zz++) {
		std::vector<int> pins = resolved_data -> GetPins(zz);
		if (pins.size() > 0) {
		    int data_ratio = resolved_data -> GetDataRatio(zz);
		    for (int pin = 0; pin < pins.size(); pin++)
			PinToSliceInfo[pins[pin]] = domain_id | (data_ratio << 16);
		} 
	    }
	}
    }
}
 

//--------------------------------------------------------------------------
// Returns DataRatioIterator for th specified domain_index.
//--------------------------------------------------------------------------
EVP_DataRatioResolvedData*  EVP_PatternGroup::
GetDataRatioResolvedData(int domain_index, bool pinAttr) const
{
    int cpgid = (int)MyCpgid;

    if (domain_index < 0)
        return NULL;

    EVP_DataRatioResolvedData* resolved_data = EVP_NameSpaceDatanManager::Instance()->GetDataRatioResolvedData(cpgid, domain_index);
    IntArray& DomainDataRatioPerPin = (IntArray&)DataRatiosPerDomain[domain_index];
    int num_dr_pins = DomainDataRatioPerPin.LargestDefined() +1;
    int* per_pin_data_ratios = DomainDataRatioPerPin.GetArray();
    if (resolved_data->ReSync(num_dr_pins, per_pin_data_ratios, pinAttr)) {	// update by pin lookup
	EVP_PatternGroup *ptr = (EVP_PatternGroup *)this;
	ptr->UpdatePinToSliceData();
    }

    return resolved_data;
}

//--------------------------------------------------------------------------
// Retuns the DomainId of for the specified domain_index.
// Valid value for domain_index: 0 <= domain_index < GetNumDomains()
// Returns invalid DomainId of -1 for invalid domain_index.
//--------------------------------------------------------------------------
int EVP_PatternGroup::
GetDomainId(int domain_index) const
{
    int domainId = -1;
    if ((domain_index >= 0) && (domain_index < GetNumDomains())) {
        domainId = SegmentsUsed[domain_index];
    }
    if (domainId < 0) 
	domainId = 0;
    return (domainId);
}


//--------------------------------------------------------------------------
// Retuns the DomainIdx of for the specified domain_id.
// Valid value for domain_id: 0 <= domain_id < GetNumDomains()
// Returns invalid DomainIdx of -1 for invalid domain_id.
//--------------------------------------------------------------------------
int EVP_PatternGroup::
GetDomainIndex(int domain_id) const
{
    if (SegmentsUsed.LargestDefined() +1 == 0) return 0;
    return SegmentsUsed.FindValue(domain_id);
}

static int evp_GetDomainGroupIndex(int domain_index, const Int2dArray &domain_indexes)
{
    int num = domain_indexes.LargestDefined() + 1;
    for (int ii = 0; ii < num; ii++)
	if (domain_indexes[ii].FindValue(domain_index) >= 0)
	    return ii;
    return -1;
}

//--------------------------------------------------------------------------
// Returns the DomainRatio for the specified domain_index.
// Valid value for domain_index: 0 <= domain_index < GetNumDomains()
// Returns the number 1 upon any error
int EVP_PatternGroup::
GetDomainRatio(int domain_index) const
{
    if ((domain_index >= 0) && (domain_index < DomainRatios.GetSize()))
	return DomainRatios[domain_index];
    return 1;
}

//--------------------------------------------------------------------------
// Returns the DomainRatio for the specified domain_index.
// Valid value for domain_index: 0 <= domain_index < GetNumDomains()
// Returns the number 1 upon any error
int EVP_PatternGroup::
GetPeriodRatio(int domain_index) const
{
    int domain_group_index = evp_GetDomainGroupIndex(domain_index, DomainGroupDomainIndexes);
    if ((domain_group_index >= 0) && (domain_group_index < DomainGroupPeriodRatios.GetSize()))
	return DomainGroupPeriodRatios[domain_group_index];
    return 1;
}


#if !defined(STAND_ALONE)

//--------------------------------------------------------------------------
// Returns the Domain name for the specfied domain_index.
// Valid value for domain_index: 0 <= domain_index < GetNumDomains().
// Returns "" on any error.
const char* EVP_PatternGroup::
GetDomainName(int domain_index) const
{
    if ((domain_index >= 0) && (domain_index < DomainNames.GetSize())) {
        const char *str = DomainNames[domain_index];
        if ((str != NULL) && (strcmp(str, EV_DEFAULT_SEGMENT) != 0))
	    return str;
    }
    return "";
}


//--------------------------------------------------------------------------
// Returns the DomainGroup name for the specfied domain_index.
// Valid value for domain_index: 0 <= domain_index < GetNumDomains().
// Returns "" on any error.
const char* EVP_PatternGroup::
GetDomainGroupName(int domain_index) const
{
    int domain_group_index = evp_GetDomainGroupIndex(domain_index, DomainGroupDomainIndexes);
    if ((domain_group_index >= 0) && (domain_group_index < DomainGroupNames.GetSize()))
        return DomainGroupNames[domain_group_index];
    return "";
}

// Submit the per-pin requirements IDs for a single PatternSetup. These IDs identify a set
// of pattern requirements and bindings for a pin. Pins with the same requirements and bindings
// can share a master/slave relationship.
void EVP_PatternGroup::
SubmitPerPinRequirements (int patSetupId, map <int, int> pgidToRequirementsIdMap)
{
    // copy the map into an IntArray
    IntArray newRequirements (BASE_SHARED_SHMINFO, -1, 256, 0);
    for(const auto & pgidRequirementsIdPair : pgidToRequirementsIdMap)
        newRequirements[pgidRequirementsIdPair.first] = pgidRequirementsIdPair.second;
    //
    // check against existing requirements
    if (newRequirements == m_perSetupPerPinRequirementsId[patSetupId])
        return; // no change
    //
    // requirements have changed, copy the new requirements and flag dirty
    m_perSetupPerPinRequirementsId.Zap(patSetupId); // clear any existing requirements for this patSetup
    m_perSetupPerPinRequirementsId[patSetupId] = newRequirements;
    m_perPinRequirementsDirty = true;
}

//
// get the requirements ID for the pin
int EVP_PatternGroup::
GetPinRequirementsId (int pin)
{
    bool rval = -1;
    // the requirements ID is only valid at certain times, throw an error if anyone tries to call this when
    // it is not valid.
    if (m_perPinRequirementsLocked)
    {
        UTL_ReportError (UTL_ERR_INTERNAL, "EVP_PatternGroup::GetPinRequirementsId error: It is not legal to read the pin requirements ID at this time.", NULL, __FILE__, __LINE__);
        return rval;
    }
    //
    // if the inputs have changed, recalculate the IDs
    if (m_perPinRequirementsDirty)
        ResolvePerPinRequirements();
    //
    // return the requested ID
    if (pin >= 0 && pin <= m_perPinRequirementsId.LargestDefined())
        rval = m_perPinRequirementsId[pin];
    else
        UTL_ReportError (UTL_ERR_INTERNAL, "EVP_PatternGroup::GetPinRequirementsId error: Attempted to get the requirements ID for pin which is not in the namespace.", NULL, __FILE__, __LINE__);

    return rval;
} 

//
// Compine the per patsetup requirements IDs into a global requirementsID for the namespace.
// Algorithm:
//    For each pin, construct a "signature" consisting of an array of the per-pin requirements ID 
//       for each patSetup for that pin.
//    Pins with the same signature should be assigned the same requirementsID, so...
//    Use the signature as the key for a map onto an array of pins which have that signature.
//    Once the map is constructed, iterate over the map and assign each list of pins a unique ID.
//    Iterate over the list of pins and fill in that ID in the m_perPinRequirementsId array
void EVP_PatternGroup::ResolvePerPinRequirements()
{
    if (!m_perPinRequirementsDirty) // bail if not dirty
        return;

    int maxPin = -1;
    int maxPatSetup = m_perSetupPerPinRequirementsId.LargestDefined()+1;
    //
    // find the largest defined pin
    for (int patSetupIdx = 0; patSetupIdx < maxPatSetup; patSetupIdx++)
        maxPin = max (m_perSetupPerPinRequirementsId[patSetupIdx].LargestDefined()+1, maxPin);
    //
    // For each pin, construct a "signature" consisting of an array of the per-pin requirements ID 
    //    for each patSetup for that pin.
    map < vector<int>, vector<int> > requirementsIdsToPinListMap;
    for (int pinIdx = 0; pinIdx < maxPin; pinIdx++)
    {
        bool noDef = true; // there was no definition for this pin on any pattern setup
        vector<int> pinIds(maxPatSetup, -1);
        for (int patSetupIdx = 0; patSetupIdx < maxPatSetup; patSetupIdx++)
        {
            int reqId = m_perSetupPerPinRequirementsId[patSetupIdx][pinIdx];
            if (reqId != -1)
            {
                noDef = false;
                pinIds[patSetupIdx] = m_perSetupPerPinRequirementsId[patSetupIdx][pinIdx];
            }
        }
       //
       // Add the pin to the map for this requirements signature
       if (!noDef)
           requirementsIdsToPinListMap[pinIds].push_back(pinIdx); 
    }
    //
    // Now iterate over the map and give each pin list an Id
    m_perPinRequirementsId.Zap(); // wipe old values
    m_perPinRequirementsId.PreSize(maxPin);
    //
    // PAR UDIG - possible enhancement. If a pin is not included in one or more of the
    // pattern setups, it will have -1 for its ID. This -1 is effectively a don't care
    // and those pins could be combined with pins that have any other value in that slot.
    // I don't think this will be common, so I am not worried about it for now.
    int pinRequirementsId = 0;
    for(const auto & signaturePinlistPair : requirementsIdsToPinListMap)
    {
        for(int pin : signaturePinlistPair.second)
        {
            m_perPinRequirementsId[pin] = pinRequirementsId;
        }
        pinRequirementsId++; // increment to a new id for the next list of pins
    }
    m_perPinRequirementsTC++;          // new assignments, bump the transaction count
    m_perPinRequirementsDirty = false; // reset dirty flag
} 

//
// allow the requirements IDs to be read
void EVP_PatternGroup::UnlockPerPinRequirements()
{
    m_perPinRequirementsLocked = false;
} 

#endif // !defined(STAND_ALONE)


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

using namespace std;
EVP_NameSpaceDatanManager* EVP_NameSpaceDatanManager::m_instance = NULL;

// ---------------------------------------------------------------------------

EVP_NameSpaceDatanManager::
EVP_NameSpaceDatanManager()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

EVP_NameSpaceDatanManager::
~EVP_NameSpaceDatanManager()
{
    vector <vector<EVP_DataRatioResolvedData*> >::iterator domain_it;
    for (domain_it = DataRatioData.begin(); domain_it != DataRatioData.end(); domain_it++) {
	vector<EVP_DataRatioResolvedData*>& data_ratios = *domain_it;
	vector<EVP_DataRatioResolvedData*>::iterator data_ratio_it;
	for (data_ratio_it = data_ratios.begin(); data_ratio_it != data_ratios.end(); data_ratio_it++) {
	    EVP_DataRatioResolvedData* resolved_data = *data_ratio_it;
	    delete resolved_data;
	}
    }
}

// ---------------------------------------------------------------------------

// returns singleton instance
EVP_NameSpaceDatanManager* EVP_NameSpaceDatanManager::
Instance() 
{ 
    if (m_instance == NULL) {
        m_instance = new EVP_NameSpaceDatanManager();
    }
    return m_instance;
}

void EVP_NameSpaceDatanManager::
RemoveResolvedDataRatios(int cpgid)
{
    if (cpgid < DataRatioData.size()) {
	std::vector<EVP_DataRatioResolvedData*>& cpgid_data_ratios = DataRatioData[cpgid];
	std::vector<EVP_DataRatioResolvedData*>::iterator dr_iter;
	for (dr_iter = cpgid_data_ratios.begin(); dr_iter != cpgid_data_ratios.end(); dr_iter++) {
	    EVP_DataRatioResolvedData* dr_data = *dr_iter;
	    delete dr_data;
	}
	DataRatioData[cpgid].clear();
    }
}


// ---------------------------------------------------------------------------

// get PatternExec instance for pId, or create one if necessary
EVP_DataRatioResolvedData* EVP_NameSpaceDatanManager::
GetDataRatioResolvedData(int cpgid, int domain_index)
{
    EVP_DataRatioResolvedData* resolved_data = NULL;
    if ((cpgid < 0) || (domain_index < 0))
	return (resolved_data);
    if (cpgid >= DataRatioData.size()) {
	DataRatioData.resize(cpgid+1);
    }
    vector<EVP_DataRatioResolvedData*>& data_ratio_data = DataRatioData[cpgid];
    if (domain_index >= data_ratio_data.size()) {
	data_ratio_data.resize(domain_index+1);
    }
    resolved_data = data_ratio_data[domain_index];
    if (resolved_data == NULL) {
	resolved_data = new EVP_DataRatioResolvedData;
	data_ratio_data[domain_index] = resolved_data;
    }
    return (resolved_data);
}

int EVP_NameSpaceDatanManager::
GetNumDomains(int cpgid) const
{
    if ((cpgid >= 0) && (cpgid < DataRatioData.size())) {
        const vector<EVP_DataRatioResolvedData*>& data_ratio_data = DataRatioData[cpgid];
        return data_ratio_data.size();
    }
    return 0;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
