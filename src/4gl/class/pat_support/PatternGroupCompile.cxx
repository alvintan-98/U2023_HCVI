//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternGroupCompile.cxx
// Created: May 01, 2000
// Description:
//
//    This file contains support classes for the PatternGroup object. The classes
//    contained in this file include EVP_CellTable, EVP_PatRefReqData
//    and EVP_PatRefReqTable.
//

#include <PatternGroup.hxx>

#if !defined (STAND_ALONE)
#include <PatSetup.hxx>
#endif // !defined (STAND_ALONE)




//=================================================================================
// This object contains a per pin list of all the unique cells that are used by
// any of the patterns that are in this pattern group. The data contained in the
// Cell is the usage count, AliasID and WFTRefID for that cell. This table is 
// implemented as an 2d integer array and a shmptr. The shmptr points to a pool
// of cell data. The contents of the 2d integer array is the offset in this 
// cell data pool where the data for the cell resides. If a cell is not used
// the value for the offset will be -1.
//=================================================================================


//----------------------------------------------------------------
// Constructor for the EVP_CellTable object
//----------------------------------------------------------------
EVP_CellTable::
EVP_CellTable():

  BaseSharedObject(),
  NumPins(0), 

  CellInfo(BASE_SHARED_SHMINFO, -1, 1, 0, 32, 0),
#if !defined(STAND_ALONE)
  LVUsage(),
  ParentPatternGroup(),
  DefaultAliasesDirty(TRUE),
  DefaultAliasIds(BASE_SHARED_SHMINFO, -1, 1, 0),
#endif

  Cache(FALSE),
  CellOffsetsNumCells(NULL),
  CachedCellInfo(NULL)
{
}

//----------------------------------------------------------------
// Destructor for the EVP_CellTable object
//----------------------------------------------------------------
EVP_CellTable::
~EVP_CellTable()
  
{
}

#if defined(STAND_ALONE)

//----------------------------------------------------------------
// clear the contents of the cell table
//----------------------------------------------------------------
void EVP_CellTable::
Zap()
{
    CellInfo.Zap();
    NumPins = 0;
}

#endif


//----------------------------------------------------------------
// Returns the contents of the Cell in the alias_id, wftrefid and
// usage_count parameters. The return status is 0 on success and
// non zero for an error.
//----------------------------------------------------------------
int  EVP_CellTable::
GetCellData(int pin, int cell_id, int& aliasid, int& wftrefid, int& usage_count) const

{
  EVP_CellInfo* cell_info = (EVP_CellInfo *) &(CellInfo[pin][cell_id << 1]);
  if (cell_info->AliasID == -1)
    return -1;

  aliasid = cell_info->AliasID;
  wftrefid = cell_info->WFTRefID;
  usage_count = cell_info->Usage;
  return 0;
}



//----------------------------------------------------------------
// Allocate space to store cells for the specified number
// of pins.
//----------------------------------------------------------------
void EVP_CellTable::
Initialize(int num_pins, EVP_TimesetLookupType)
  
{
  if (NumPins == 0)
    {
      // create room for ten cells per pin to start (doing pattern compile)
      CellInfo.PreSize(num_pins -1, 9);
#if !defined(STAND_ALONE)
      LVUsage.Initialize(num_pins, 1);
#endif
      NumPins = num_pins;
    }
}


//----------------------------------------------------------------
// Resize the space to store cells to the specified number
// of pins.
//----------------------------------------------------------------
void EVP_CellTable::
Resize(int num_pins)
  
{
  if (num_pins > NumPins)
    {
      // create room for ten cells per pin to start (doing pattern compile)
      CellInfo.PreSize(num_pins -1, 9);
#if !defined(STAND_ALONE)
      LVUsage.Resize(num_pins);
#endif
      NumPins = num_pins;
    }
}


//----------------------------------------------------------------
// Adds a Cell to the Table for the specified pin. The contents of
// the cell is the specified alias_id, and wftref_id, usage count
// will be set to 1. The return value is the index (ID) of the 
// cell in the CellDataPool
//----------------------------------------------------------------
int EVP_CellTable::
AddCell (int pin, int alias_id, int wftref_id, int initial_usage)
  
{
  int cell_id = (CellInfo[pin].LargestDefined() + 2) >> 1; 


  EVP_CellInfo* cell_info = (EVP_CellInfo *) &(CellInfo[pin][cell_id << 1]);
  cell_info->AliasID = alias_id;
  cell_info->WFTRefID = wftref_id;
  cell_info->Usage = initial_usage;
  
  return cell_id;
}


#if !defined(STAND_ALONE)  


//-------------------------------------------------------------------------
// Displays the contents of this object
//-------------------------------------------------------------------------

static int GetLCellId (const EV_Cpgid &cpgid, int pin, int cell_id, int lvid)
{
  EVP_PatternGroup *PG = cpgid.GetPatternGroup ();
  if (PG != NULL)
    {
      const PatternLV *PatLV = PG -> GetDependent(lvid);
      if (PatLV != NULL)
        {
          const Int2dArray *LVLookup = PatLV -> GetLtoGCellIds ();
          if (LVLookup != NULL)
            {
	      const IntArray* LCellToCell = &(*LVLookup)[pin];
	      if (LCellToCell != NULL)
		{
		  int lcellid = LCellToCell->FindValue (cell_id);
		  if (lcellid >= 0)
		    return lcellid;
		}
            }
        }
    }
  return -1;
}


//----------------------------------------------------------------
// Adds a Cell to the Table for the specified pin. The contents of
// the cell is the specified alias_id, and wftref_id, usage count
// will be set to 1. The return value is the index (ID) of the 
// cell in the CellDataPool. (NOTE: this method is used when creating 
// the cell table by reading the .efp file).
//----------------------------------------------------------------
int EVP_CellTable::
AddCell (int pin, int alias_id, int wftref_id, int usage, int patlvid)
  
{
  int cell_id = (CellInfo[pin].LargestDefined() + 2) >> 1; 

  EVP_CellInfo* cell_info = (EVP_CellInfo *) &(CellInfo[pin][cell_id << 1]);
  cell_info->AliasID = alias_id;
  cell_info->WFTRefID = wftref_id;
  cell_info->Usage = usage;
  EVP_PatternGroup *PG = ParentPatternGroup.GetPatternGroup ();
  if (PG != NULL)
    {
      const PatternLV *PatLV = PG -> GetDependent(patlvid);
      if (PatLV != NULL)
        {
	  Int2dArray *LVLookup = (Int2dArray*) PatLV -> GetLtoGCellIds ();
          if (LVLookup != NULL)
            {
              int lcellid = (*LVLookup)[pin].LargestDefined () + 1;
	      (*LVLookup)[pin][lcellid] = cell_id;
              LVUsage.IncUsage (patlvid, pin, lcellid, usage);
            }
        }
    }

  return cell_id;
}



#endif // !defined(STAND_ALONE)  


//----------------------------------------------------------------
// Increments the Usage count for the specified cell. The return
// value will be 0 if the method was successfull. It will be non
// zero if the pin and or cell_id are invalid.
//----------------------------------------------------------------
int EVP_CellTable::
IncCellUsageCount (int pin, int cell_id, int inc)
  
{
  EVP_CellInfo* cell_info =  (EVP_CellInfo *)&(CellInfo[pin][cell_id << 1]);
  cell_info->Usage += inc;
  return 0;
}

//----------------------------------------------------------------
// Decrements the Usage count for the specified cell. The return
// value will be usage count of the cell. If the pin or cell_id are
// not valid the return value will be -1. 
//----------------------------------------------------------------
int EVP_CellTable::
DecCellUsageCount (int pin, int cell_id, int inc)
  
{
  EVP_CellInfo* cell_info = (EVP_CellInfo *) &(CellInfo[pin][cell_id << 1]);
  cell_info->Usage -= inc;
  if (cell_info->Usage <= 0)
    return 0;

  return cell_info->Usage;
}

#if !defined(STAND_ALONE)
  //----------------------------------------------------------------
  // Increments the Usage counts for the specified cell. The return
  // value will be 0 if the method was successfull. It will be non
  // zero if the pin and or cell_id are invalid. (NOTE: this method
  // is used when creating the cell table by reading the .efp file).
  //----------------------------------------------------------------
int EVP_CellTable::
IncCellUsageCount (int pin, int cell_id, int inc, int patlvid)
  
{
  EVP_CellInfo* cell_info = (EVP_CellInfo *) &(CellInfo[pin][cell_id << 1]);
  cell_info->Usage += inc;
  EVP_PatternGroup *PG = ParentPatternGroup.GetPatternGroup ();
  if (PG != NULL)
    {
      const PatternLV *PatLV = PG -> GetDependent(patlvid);
      if (PatLV != NULL)
        {
	  Int2dArray *LVLookup = (Int2dArray*) PatLV -> GetLtoGCellIds ();
          if (LVLookup != NULL)
            {
	      const IntArray* LCellToCell = &(*LVLookup)[pin];
	      if (LCellToCell != NULL)
		{
		  int lcellid = LCellToCell->FindValue (cell_id);
		  if (lcellid < 0)
		  {
		    lcellid = (*LVLookup)[pin].LargestDefined () + 1;
		    (*LVLookup)[pin][lcellid] = cell_id;
		  }
		  
		  LVUsage.IncUsage (patlvid, pin, lcellid, inc);
		}
            }
        }
    }
  return 0;
}

//----------------------------------------------------------------
// Decrements the Usage count for the specified cell. The return
// value will be usage count of the cell. If the pin or cell_id are
// not valid the return value will be -1. 
//----------------------------------------------------------------
int EVP_CellTable::
DecCellUsageCount (int pin, int cell_id, int inc, int patlvid)
  
{
  EVP_CellInfo* cell_info = (EVP_CellInfo *) &(CellInfo[pin][cell_id << 1]);
  cell_info->Usage -= inc;
  EVP_PatternGroup *PG = ParentPatternGroup.GetPatternGroup ();
  if (PG != NULL)
    {
      const PatternLV *PatLV = PG -> GetDependent(patlvid);
      if (PatLV != NULL)
        {
          const Int2dArray *LVLookup = PatLV -> GetLtoGCellIds ();
          if (LVLookup != NULL)
            {
	      const IntArray* LCellToCell = &(*LVLookup)[pin];
	      if (LCellToCell != NULL)
		{

		  int lcellid = LCellToCell->FindValue (cell_id);
		  if (lcellid >= 0)
		    LVUsage.DecUsage (patlvid, pin, lcellid, inc);
		}
	    }
        }
    }
  if (cell_info->Usage <= 0)
    return 0;

  return cell_info->Usage;
}


#endif // !defined(STAND_ALONE)


//----------------------------------------------------------------
// Returns the number of pins that are contained in this cell table
//----------------------------------------------------------------
#ifndef EVP_DO_CellTable_INLINES
int EVP_CellTable::GetNumPins() const {  return NumPins;}
#endif



//----------------------------------------------------------------
// Return the number of Cell offsets contained by the specifed pin.
// If the pin is invalid 0 is returned.
//----------------------------------------------------------------
int EVP_CellTable::GetNumCells(int pin) const
{  
  if (pin >= NumPins) 
    return 0;  
  return (CellInfo[pin].LargestDefined() + 2) >> 1; 
}


//=================================================================================================================
// The following methods support virtual memory caching of speed critical pattern group CellTable
// These methods should only be used during pattern compile. They will be enabled by pattern
// compiler, and disable when the pattern group (.cpg) file is written at the end of the load.
//=================================================================================================================


#if defined(STAND_ALONE)
//-------------------------------------------------------------------------------------------------------
// Enable virtual memory caching of pattern group speed critical CellTable data. 
// This is only to be used when the pattern compile is being done.
//-------------------------------------------------------------------------------------------------------
void EVP_CellTable::
EnableCache()
{
  if (CellOffsetsNumCells != NULL)
    {
      // remove the contents of the old cell table cache
      delete[] CellOffsetsNumCells;
      delete[] CachedCellInfo;
    }

  Cache = TRUE;
  CellOffsetsNumCells = new int[NumPins];
  CachedCellInfo = new int*[NumPins];
  VIntArray** cell_info_ptr = CellInfo.GetArray();

  for (int pin = 0; pin < NumPins; pin++)
    {
      IntArray& cell_info = *(cell_info_ptr[pin]);
      CellOffsetsNumCells[pin] = cell_info.GetSize() >> 1;
      CachedCellInfo[pin] = cell_info.GetArray();
    }

}
#else

//-------------------------------------------------------------------------------------------------------
// Enable virtual memory caching of pattern group speed critical CellTable data. 
// This is only to be used when the pattern compile is being done.
//-------------------------------------------------------------------------------------------------------
void EVP_CellTable::
EnableCache()
{
  if (CellOffsetsNumCells != NULL)
    {
      // remove the contents of the old cell table cache
      delete[] CellOffsetsNumCells;
      delete[] CachedCellInfo;
    }

  Cache = TRUE;
  CellOffsetsNumCells = new int[NumPins];
  CachedCellInfo = new int*[NumPins];
  BaseSharedShmP<IntArray>* cell_info_ptr = CellInfo.GetArray();

  for (int pin = 0; pin < NumPins; pin++)
    {
      IntArray& cell_info = *(cell_info_ptr[pin].dref());
      CellOffsetsNumCells[pin] = cell_info.GetSize() >> 1;
      CachedCellInfo[pin] = cell_info.GetArray();
    }

}

#endif

//-------------------------------------------------------------------------------------------------------
// Disable virtual memory caching of the speed cirtical pattern group CellTable data. 
// This is called when all the  pattern compiles are completed. It will remove clear the 
// virual memory pointers and reset the cache flag so all subsiquent accesses use the 
// shared memory objects.
//-------------------------------------------------------------------------------------------------------
void EVP_CellTable::
DisableCache()
{
  if (Cache == TRUE)
    {
      delete[] CellOffsetsNumCells;
      delete[] CachedCellInfo;
    }
  
  Cache = FALSE;
  CellOffsetsNumCells = NULL;
  CachedCellInfo = NULL;
}

#if !defined(STAND_ALONE)


//----------------------------------------------------------------
// Sets the CPGid of the parent pattern group, The parent pattern
// group is used by the DebugDump method
//----------------------------------------------------------------
#ifndef EVP_DO_CellTable_INLINES
void EVP_CellTable::SetParentCpgid(EV_Cpgid parent_group) {ParentPatternGroup = parent_group; }
#endif




void EVP_CellTable::
DebugDump(FILE* fout, int indent) const
  
{

  EVP_PatternGroup* pg = ParentPatternGroup.GetPatternGroup();
  int numLVs = LVUsage.GetNumPatLVs ();

  EVP_CellTable* const non_const_ptr = (EVP_CellTable* const)this;
  
  fprintf (fout, "%sDebugDump of EVP_CellTable, NumPins = %d", 
	   EV_NS(BaseSharedObject::Indent(indent)), NumPins);

  for (int pin = 0; pin < NumPins; pin++)
    {
      int aliasid=0, wftrefid=0, usage = 0;
      int num_ids = GetNumCells (pin);
      fprintf (fout, "\n%sCellData pin %d\n", EV_NS(BaseSharedObject::Indent(indent+1)), pin); 
      for (int index = 0; index < num_ids; index++)
	{
	  int status = GetCellData(pin, index, aliasid, wftrefid, usage);
	  char alias = pg->GetAliasDef(pin, aliasid);
	  
	  WFTRefID wftref_id(wftrefid);
	  const char* wftref_name = wftref_id.GetWFTRefName();
	  
	  // the file format is .epf, thus the pattern group contains some extra information
	  // used to determine which patterns contributed to the cells.
	  
	  
	  fprintf(fout, "%sCell[%d] - AliasID = %d (%c), WftrefID = %d (%s), Usage = %d,LVUsage[",
		  EV_NS(BaseSharedObject::Indent(indent+2)), index, aliasid, alias, wftrefid,
		  EV_NS(wftref_name), usage);
	  for (int lv = 0; lv < numLVs; lv++)
	    {
	      int lcellid = GetLCellId(ParentPatternGroup, pin, index, lv);
	      if (lcellid >= 0)
		{
		  int lvusage = LVUsage.GetUsage (lv, pin, lcellid);
		  fprintf (fout, "(%d) %d, ", lv, lvusage);
		}
	    }
	  fprintf (fout, "] \n");
	}
    }
  
  if (Cache)
    fprintf (fout, "%sCache Enabled for CellTable\n", EV_NS(Indent(indent +1)));
  else
    fprintf (fout, "%sCache Disabled for CellTable\n", EV_NS(Indent(indent +1)));
}






/* ***************************************************************************** */
/* PinUsageArray */
/* ***************************************************************************** */

PinUsageArray::
PinUsageArray () : BaseSharedObject (), PinList (BASE_SHMINFO,-1, 0, 1, 0, 2)
{
}

PinUsageArray::
PinUsageArray (const PinUsageArray &other) : BaseSharedObject (), PinList (other.PinList,BASE_SHMINFO)
{
}

PinUsageArray::
~PinUsageArray ()
{
}

PinUsageArray &PinUsageArray::
operator = (const PinUsageArray &other)
{
    PinList = other.PinList;
    return *this;
}

void PinUsageArray::
Initialize (int num_pins)
{
    PinList.PreSize (num_pins - 1, 7);
}

void PinUsageArray::
Initialize (int *sizes, int num_pins)
{
    if ((sizes != NULL) && (num_pins > 0))
    	PinList.SetSizes (sizes, num_pins);
}

int *PinUsageArray::
GetAllUsage () const
{
    int dummy = 0;
    return ((PinUsageArray *) this) -> PinList.GetAllData (dummy);
}

int PinUsageArray::
IncUsage (int pin, int lcellid, int usage)
{
    int *info = PinList.GetArray (pin);
    int len = PinList.LargestDefined (pin) + 1;
    if ((lcellid >= 0) && (lcellid < len)) {
	info[lcellid] += usage;
	return info[lcellid];
    }
    PinList.SetSize (pin, len + 1);		/* Usually they come in pairs */
    info = PinList.GetArray (pin);
    info[len] = usage;
    return usage;
}

int PinUsageArray::
DecUsage (int pin, int lcellid, int usage)
{
    int *info = PinList.GetArray (pin);
    int len = PinList.GetSize (pin);
    if ((lcellid >= 0) && (lcellid < len)) {
	info[lcellid] -= usage;
	if (info[lcellid] < 0) info[lcellid] = 0;
	return info[lcellid];
    }
    return 0;
}

int PinUsageArray::
GetUsage (int pin, int lcellid) const
{
    int *info = PinList.GetArray (pin);
    int len = PinList.GetSize (pin);
    if ((lcellid >= 0) && (lcellid < len))
	return info[lcellid];
    return 0;
}

/* ***************************************************************************** */
/* LVUsageArray */
/* ***************************************************************************** */

LVUsageArray::
LVUsageArray () : BaseSharedObject (), PatList (BASE_SHMINFO, 32), NumPins (0)
{
}

LVUsageArray::
LVUsageArray (const LVUsageArray &other) : BaseSharedObject (), PatList (BASE_SHMINFO, 32), NumPins (0)
{
    *this = other;
}

LVUsageArray::
~LVUsageArray ()
{
    Zap ();
}

void LVUsageArray::
Zap ()
{
    if (NumPins > 0) {
	PinUsageArrayPtr *Arr = PatList.GetArray ();
	for (int ii = 0; ii < NumPins; ii++) {
	    PinUsageArray *Usage = Arr[ii].dref ();
	    if (Usage != NULL) {
		delete Usage;
		Arr[ii].Zap ();
	    }
	}
    }
    PatList.Zap ();
    NumPins = 0;
}

LVUsageArray &LVUsageArray::
operator = (const LVUsageArray &other)
{
    Zap ();
    NumPins = other.NumPins;
    if (NumPins > 0) {
	PatList.PreSize (NumPins - 1);
    	PinUsageArrayPtr *Arr = PatList.GetArray ();
    	PinUsageArrayPtr *OArr = PatList.GetArray ();
	
    	for (int ii = 0; ii < NumPins; ii++) {
	    PinUsageArray *OUsage = OArr[ii].dref ();
	    if (OUsage != NULL) {
	    	PinUsageArray *Usage = new(BASE_SHMINFO) PinUsageArray (*OUsage);
		Arr[ii] = *Usage;
	    }
	}
    }
    return *this;
}

void LVUsageArray::
Initialize (int num_pins, int)
{
  // to prevent resizing of the array we are assuming the 
  // number of patterns is proportional to the number of pins
  // and thus are using NumPins to size the pattern list array.
    if (num_pins != NumPins) {
    	NumPins = num_pins;
    	if (NumPins > 0)
	    PatList.PreSize (NumPins - 1);
    }
}

void LVUsageArray::
Resize (int num_pins)
{
  // to prevent resizing of the array we are assuming the 
  // number of patterns is proportional to the number of pins
  // and thus are using NumPins to size the pattern list array.
    if (num_pins > NumPins) {
      NumPins = num_pins;
      PatList.PreSize (NumPins - 1);
      for (int index = 0; index < NumPins; index++)
	{
	  PinUsageArray *Usage = (PinUsageArray *) PatList[index].dref ();
	  if (Usage != NULL)
	    {
	      // resize the pin arrays for the correct number of pins
	      Usage->Initialize(NumPins);
	    }
	}
    }
}

void LVUsageArray::
Initialize (int LVId, int *sizes)
{
    PinUsageArray *Usage = (PinUsageArray *) PatList[LVId].dref ();
    if (Usage == NULL) {
	Usage = new(BASE_SHMINFO) PinUsageArray ();
	PatList[LVId] = *Usage;
    }
    Usage -> Initialize (sizes, NumPins);
}

int LVUsageArray::
GetNumPatLVs () const
{
    return PatList.LargestDefined () + 1;
}

int LVUsageArray::
IncUsage (int LVId, int pin, int cellid, int usage)
{
    PinUsageArray *Usage = (PinUsageArray *) PatList[LVId].dref ();
    if (Usage == NULL) {
	Usage = new(BASE_SHMINFO) PinUsageArray ();
	Usage -> Initialize (NumPins);
	 PatList[LVId] = *Usage;
    }
    return Usage -> IncUsage (pin, cellid, usage);
}

int LVUsageArray::
DecUsage (int LVId, int pin, int cellid, int usage)
{
    PinUsageArray *Usage = (PinUsageArray *) PatList[LVId].dref ();
    if (Usage == NULL) {
	Usage = new(BASE_SHMINFO) PinUsageArray ();
	Usage -> Initialize (NumPins);
	 PatList[LVId] = *Usage;
    }
    return Usage -> DecUsage (pin, cellid, usage);
}

int LVUsageArray::
GetUsage (int LVId, int pin, int cellid) const
{
    PinUsageArray *Usage = (PinUsageArray *) PatList[LVId].dref ();
    if (Usage != NULL)
	return Usage -> GetUsage (pin, cellid);
    return 0;
}

int *LVUsageArray::
GetAllUsage (int LVId) const
{
    PinUsageArray *Usage = (PinUsageArray *) PatList[LVId].dref ();
    if (Usage != NULL)
	return Usage -> GetAllUsage ();
    return NULL;
}

#endif 		/* #if !defined(STAND_ALONE) */
/* ***************************************************************************** */
#if defined(STAND_ALONE)

//=======================================================================================================
// SAC_PatRefReqTable
// 
// This object contains a list of the cellids, and their usage counts that are
// used by a Pattern. It is used only for the STAND_ALONE version of the pattern
// compiler. The object is a 2d array (pins, cellid) whose contents is the usage
// count for that cellid).  The data in this array will be written to the .epf file, 
// and translated into the EVP_PatRefReqTable upon  loading the pattern object.
// The cellid and usage counts are stored by indexing the array by the cellid. This
// is being done to speed up the process of adding a element to the array. To
// add an element the usage count is incremented (there is not need to search the
// array to see if the cellid is in it as there would be if the array was just a
// list of cellids used. The tradeoff is speed vs memory, it can take more memory
// to store the information (if the array only contains one cell (cell 10), then
// the array size has to be 11 and only the index 10 is used).
// 
// In order to recreate the GCell, we need to store the cellid and the gcell type
// information. To do this the cellid will be stored in the index which is calculated 
// by shifting the actual cellid left 4 bits and oring it with the gcell type. By doing
// this it is possible to add unique cells for all gcell types by incrementing the
// usage count (no searching is required to add a cell) NOTE: the cellid passed into
// this class has already been modified (shifted and ored).
//=======================================================================================================



//----------------------------------------------------------------
// Default Constructor
//----------------------------------------------------------------
SAC_PatRefReqTable::
SAC_PatRefReqTable(): 
  CellIdList(BASE_SHARED_SHMINFO, 0, 1, 0, 10, 0), 
  CacheNumPins(0),
  CacheCellList(NULL),
  CacheNumCellIds(NULL),
  CacheListSizes(NULL),
  GwidList(BASE_SHARED_SHMINFO, -1, 5, 0),
  GwidListUsages(BASE_SHARED_SHMINFO, -1, 5, 0) 
{
}
  
//----------------------------------------------------------------
// Destructor
//----------------------------------------------------------------
SAC_PatRefReqTable::
~SAC_PatRefReqTable()
{
  if (CacheCellList != NULL)
    {
      delete[] CacheCellList;
      delete[] CacheNumCellIds;
      delete[] CacheListSizes;
    }

  CacheCellList = NULL;
  CacheNumCellIds = NULL;
  CacheListSizes = NULL;
}

//----------------------------------------------------------------
// Allocate space for num_pins of data.
//----------------------------------------------------------------
void SAC_PatRefReqTable::
Initialize(int num_pins)
{
  CellIdList.PreSize(num_pins, 4);
  CacheNumPins = num_pins;
  CacheCellList = new int*[num_pins];
  CacheNumCellIds = new int[num_pins];
  CacheListSizes = new int[num_pins];
  for (int pin = 0; pin < num_pins; pin++)
    {
      CacheCellList[pin] = CellIdList[pin].GetArray();
      CacheNumCellIds[pin] = 0;
      CacheListSizes[pin] = 10;  // step size is 10
    }
  GwidList.PreSize(25);
  GwidListUsages.PreSize(25);
}


//----------------------------------------------------------------
// Resizes the array of pins to the number of pins specified.
//----------------------------------------------------------------
void SAC_PatRefReqTable::
ChangeNumPins (int num_pins)
{
  // increase the number of pins in the CellIdList
  CellIdList.PreSize(num_pins, 4);
  
  // remove the old cache cell list, recreate with extra elements
  delete[] CacheCellList;
  CacheCellList = new int*[num_pins];
  int pin = 0;
  for (pin = 0; pin < num_pins; pin++)
    CacheCellList[pin] = CellIdList[pin].GetArray();
  
  // create space for CacheNumCellids and CacheListSizes
  int* new_list_sizes = new int[num_pins]();
  int* new_num_cells = new int[num_pins]();
  
  // copy the old contents of the list sizes into the new list
  if (CacheListSizes)
    memcpy (new_list_sizes, CacheListSizes, CacheNumPins * sizeof(int));
  
  // copy the old contents of the num_cells into the new list
  if (CacheNumCellIds)
    memcpy (new_num_cells, CacheNumCellIds, CacheNumPins * sizeof(int));
  
  // initialize the remaining new elements
  for (pin = CacheNumPins; pin < num_pins; pin++)
    {
      new_list_sizes[pin] = 10;  // step size of this list is 10
      new_num_cells[pin] = 0;
    }
  
  // remove old lists and copy new lists
  delete[] CacheNumCellIds;
  delete[] CacheListSizes;
  
  CacheListSizes = new_list_sizes;
  CacheNumCellIds = new_num_cells;
  CacheNumPins = num_pins;
}


//----------------------------------------------------------------
// Add the specified cell id to the list of pattern reference 
// requirements for the specified pin and patrefid. It the cell
// already exist the usage count for it will be incremented.
//----------------------------------------------------------------
void SAC_PatRefReqTable::
AddCellID (int pin, int cell_id, int usage)
{
  int list_size = GetCellIdListSize(pin);
  int* cellids = NULL;
  if (cell_id < list_size)
    {
      // the list does not need to grow
      cellids = GetCellIDList(pin);
      cellids[cell_id] += usage;

      // if caching the data, and cellid is a new id increment
      // the number of cellids used for this pin.

      if (cell_id >= CacheNumCellIds[pin])
	CacheNumCellIds[pin] = cell_id +1;
    }
  else
    {
      // the list does not have enough space, expand the array
      // update the cache data.
      CellIdList[pin][cell_id] += usage;
      // list size has changed and num cellids has changed update the cache
      CacheListSizes[pin] = CellIdList[pin].GetSize();
      CacheNumCellIds[pin] = cell_id +1;
      CacheCellList[pin] = CellIdList[pin].GetArray();
    }
}


//----------------------------------------------------------------
// Merge the contents of the specified PatRefReqTable into this one.
// While merging, expand the cellids to normal cells if they are
// IdGroups or IdPairs.
//----------------------------------------------------------------

void SAC_PatRefReqTable::
MergeAndExpand (const SAC_PatRefReqTable& source)
{
  int source_pins = source.GetNumPins();
  if (source_pins <= 0) return;

  ChangeNumPins(source_pins);

  // merge the cellids for each of the pins

  for (int pin = 0; pin < source_pins; pin++)
    {

      // The stand alone compiler stores the pat ref req table differently
      // than the enVision version. Usage counts are kept at the index corresponding
      // to the cellid. Because of this, the code to get the aliases used is
      // different (For a more complete description of this see the comment in
      // PatternGroupCompile.cxx, for the SAC_PatRefRefreqs object.
      int* cellid_usage =  source.GetCellIDList(pin);
      int num_gcellids = 0;
	      
      // to find the number of cellids used we need to look at the array
      // and find all cellids which have usage counts > 0.
      int num_cells_used  = source.GetNumCellIdsUsed(pin);
      if (num_cells_used > 0)
	{
	  cellid_usage = source.GetCellIDList(pin);
	  for (int cindex =0; cindex < num_cells_used; cindex++)
	    {
	      if (cellid_usage[cindex] > 0)
		{
		  // decode the cell id. The cellid is stored by encoding the cellid and
		  // cell type into the index. this is done by left shifting the cellid
		  // and oring the cell_type
		  int cellid = cindex >> EVP_GCELL_TYPE_SIZE;  
		  int gcelltypev = cindex & SAC_GCELL_TYPE_MASK;
	      
		  EVP_GCellType idtype  (gcelltypev << 28);
		  EVP_IdContentType  cell_type = idtype.GetTypeContent();
		  int num_expanded_cells = 0;
		  int* cellids = EVP_GCellID::GetExpandedIds(cellid, cell_type, num_expanded_cells);
		  for (int cell_index = 0; cell_index < num_expanded_cells; cell_index++)
		    {
		      int expanded_cell = cellids[cell_index] << EVP_GCELL_TYPE_SIZE;
		      // set the gcelltype to be the type of the original Group/Pairid
		      // This is used by GetInvalidAliasVectorList to expand the pattern
		      // workspace correctly.
		      expanded_cell |= gcelltypev; 
		      
		      // add the cellid into the cell list for this PatRefReqTable
		      AddCellID(pin, expanded_cell, cellid_usage[cindex]);
		    }
		  delete [] cellids;
		}
	    }
	}
    }
}


//----------------------------------------------------------------
// Add a global GWID value to the array.  Only add the value once.
// Keep track of each time we try and add it because we are using it.
//----------------------------------------------------------------
void SAC_PatRefReqTable::
AddGwidToList (int gwid_id)
{
    int found = GwidList.FindValue(gwid_id);
    if (found >= 0) {
       GwidListUsages[found]++;
    }
    else {
    	int index = GwidList.LargestDefined();
    	GwidList[index+1] = gwid_id;
    	GwidListUsages[index+1] = 1;
    }
}


//=================================================================================
// SAC_WFTNameId - This is the equivalent of the WFTNameId but for the 
// STAND_ALONE pattern compiler. Previous to this EV_WFTNameId was defined
// as an int for the stand alone compiler. This class only implemnts the 
// parts of EV_WFTNameId that are required by the STAND_ALONE compiler.
//=================================================================================


//----------------------------------------------------------------------
// Returns name of WFTNameId object if not a groupid, otherwise returns
// NULL.
//----------------------------------------------------------------------
const char* SAC_WFTNameId::
GetName() const
{
  const char* wftname = NULL;
  WFTRefID wftref(name_index);
  wftname = wftref.GetWFTRefName();
  return wftname;
}
#endif // defined(STAND_ALONE)


 

//=================================================================================
// This object contains a list of the pattern requirements that need to be resolved
// by the WaveformCompiler. The data is stored as an array of CellIDs per pin. 
//=================================================================================




//=================================================================================
// This object is an indetifier for a wftref name. It is used by the
// DNT Pattern system.
//=================================================================================


//----------------------------------------------------------------

#if !defined (STAND_ALONE)


//----------------------------------------------------------------
// Default constructor
//----------------------------------------------------------------
WFTRefID::
WFTRefID(): ID(WFTRefID_INVALID)
{
}

//----------------------------------------------------------------
// Create an WFTRefID from a name.
//----------------------------------------------------------------
WFTRefID::
WFTRefID(const char* name): 
  ID(WFTRefID_INVALID)
  
{

  EVD_StateDataId state_id = EV_CURTP->Stage2()->GetWFTNameLookup().Find(name);
  if (state_id.Valid() == FALSE)
      state_id = EV_CURTP->Stage2()->GetWFTNameLookup().Insert(name);
  if (state_id.Valid())
    ID = (int)state_id;
}


//----------------------------------------------------------------
// Create an WFTRefID from an integer that represents the ID.
//----------------------------------------------------------------
WFTRefID::
WFTRefID(int id): 
  ID(id)
  
{
}

//----------------------------------------------------------------
// Create an WFTRefID from an WFTNameId
//----------------------------------------------------------------
WFTRefID::
WFTRefID(EV_WFTNameId& name_id): 
  ID(WFTRefID_INVALID)
  
{
  const char* name = name_id.GetName();
  if(name != NULL) {
    EVD_StateDataId state_id = EV_CURTP->Stage2()->GetWFTNameLookup().Find(name);
    if (state_id.Valid() == FALSE)
        state_id = EV_CURTP->Stage2()->GetWFTNameLookup().Insert(name);
    if (state_id.Valid())
      ID = (int)state_id;
  }

}

//----------------------------------------------------------------
// Create an WFTRefID from another WFTRefID
//----------------------------------------------------------------
WFTRefID::
WFTRefID(const WFTRefID& obj): ID(obj.ID)
  
{
}


//----------------------------------------------------------------
// Destructor
//----------------------------------------------------------------
WFTRefID::
~WFTRefID()
  
{
}

//----------------------------------------------------------------
// Converts WFTRefID to an integer
// ----------------------------------------------------------------
WFTRefID::operator int () 
{ 
  return ID; 
}



//----------------------------------------------------------------
// Returns the wftref name associated with this id
// ----------------------------------------------------------------
#ifndef EVP_DO_WFTRefID_INLINES
const char* WFTRefID::GetWFTRefName() const 
{  return EV_CURTP->Stage2()->GetWFTNameLookup().GetName(ID);}
#endif


#else
//=============================================================================
//=============================================================================
// Stand alone pattern compiler defintions of WFTRefID class
//=============================================================================
//=============================================================================

WFTRefID::
WFTRefID(): ID(WFTRefID_INVALID)
{
}

//----------------------------------------------------------------
// Create an WFTRefID from a name.
//----------------------------------------------------------------
WFTRefID::
WFTRefID(const char* name, int domainIndex, EVP_ExecutionMode exec_mode): 
  ID(WFTRefID_INVALID)
  
{

  EVD_StateDataId state_id = SAC_TestProg::GetWFTRefLookup()->Find(name);
  int new_id = FALSE;
  if (state_id.Valid() == FALSE)
    {
      state_id = SAC_TestProg::GetWFTRefLookup()->Insert(name);

      // the first occurence of the wftref will cause the PatRefReqTable to be created
      new_id = TRUE;
    }
  if (state_id.Valid())
    {
      ID = (int)state_id;
      if (exec_mode != EVP_ExecuteNormal)
	{
	  ID |= (exec_mode << 28);
	  SAC_PatRefReqTable* xn_refreq = SAC_TestProg::GetPatRefReq(ID & WFTRefIdMask, domainIndex, exec_mode);
	  if (xn_refreq == NULL)
	    new_id = TRUE;
	}
      
      if (new_id)
	{
	  // create the PatReqReqTable object for this wftrefid
	  SAC_PatRefReqTable* refreq = new SAC_PatRefReqTable();
	  SAC_TestProg::SetPatRefReq(refreq, ID & WFTRefIdMask, domainIndex, exec_mode);
	}
    }
}

//----------------------------------------------------------------
// Create an WFTRefID from an integer that represents the ID.
//----------------------------------------------------------------
WFTRefID::
WFTRefID(int id): ID(id)
  
{
}

//----------------------------------------------------------------
// Create an WFTRefID from a wftref index and the exec_mode.
//----------------------------------------------------------------
WFTRefID::
WFTRefID(int id, int domainIndex, EVP_ExecutionMode exec_mode)
{
  ID = id |= (exec_mode << 28);

  int new_id = FALSE;

  SAC_PatRefReqTable* xn_refreq = SAC_TestProg::GetPatRefReq(ID & WFTRefIdMask, domainIndex, exec_mode);
  if (xn_refreq == NULL)
    new_id = TRUE;
  
  if (new_id)
    {
	  // create the PatReqReqTable object for this wftrefid
      SAC_PatRefReqTable* refreq = new SAC_PatRefReqTable();
      SAC_TestProg::SetPatRefReq(refreq, ID & WFTRefIdMask, domainIndex, exec_mode);
    }
}


//----------------------------------------------------------------
// Create an WFTRefID from another WFTRefID
//----------------------------------------------------------------
WFTRefID::
WFTRefID(const WFTRefID& obj): ID(obj.ID)
  
{
}


//----------------------------------------------------------------
// Destructor
//----------------------------------------------------------------
WFTRefID::
~WFTRefID()
  
{
}

//----------------------------------------------------------------
// Converts WFTRefID to an integer
// ----------------------------------------------------------------
WFTRefID::operator int () { return ID; }



//----------------------------------------------------------------
// Returns the wftref name associated with this id
// ----------------------------------------------------------------
#ifndef EVP_DO_WFTRefID_INLINES
const char* WFTRefID::GetWFTRefName() const 
{  return SAC_TestProg::GetWFTRefLookup()->GetName(ID & WFTRefIdMask);}
#endif


//----------------------------------------------------------------	
// Returns a pointer to the PatReqReqTable for this wftref
//----------------------------------------------------------------
SAC_PatRefReqTable* 
WFTRefID::GetPatRefReqs(int domainIndex, int data_ratio)
{
    return SAC_TestProg::GetPatRefReq(ID & WFTRefIdMask, domainIndex, data_ratio);
}


//----------------------------------------------------------------	
 
#endif // !defined (STAND_ALONE)



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:




#if defined(PG_CACHE_ENABLED)
//=================================================================================================================
// The following methods support virtual memory caching of speed critical pattern group data.
// These methods should only be used during pattern compile. They will be enabled by pattern
// compiler, and disable when the pattern group (.cpg) file is written at the end of the load.
//=================================================================================================================


#if defined (STAND_ALONE)
//-------------------------------------------------------------------------------------------------------
// Creates or modifies (if the cache has already been created) the CellIdLookup 
// virtual memory cache.
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
CreateCellIdLookupCache()
{
  CacheNumPins = CellIdLookup.LargestDefined() +1;
  if (CachedCellIdLookup != NULL)
    {
      // remove the contents of the old cellid lookup cache
      delete[] CachedLookupSize;
      delete[] CachedCellIdLookup;
    }

  CachedLookupSize = new int[CacheNumPins];
  CachedCellIdLookup = new int16*[CacheNumPins];

  VInt16Array** cellid_lookup_ptr = CellIdLookup.GetArray();


  for (int pin = 0; pin < CacheNumPins; pin++)
    {
      WordArray& cellid_lookup = *(cellid_lookup_ptr[pin]);
      CachedCellIdLookup[pin] = cellid_lookup.GetArray();
      CachedLookupSize[pin] =  cellid_lookup.GetSize();
    }
}



#else
//-------------------------------------------------------------------------------------------------------
// Creates or modifies (if the cache has already been created) the CellIdLookup 
// virtual memory cache.
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
CreateCellIdLookupCache()
{
  CacheNumPins = CellIdLookup.LargestDefined() +1;
  if (CachedCellIdLookup != NULL)
    {
      // remove the contents of the old cellid lookup cache
      delete[] CachedLookupSize;
      delete[] CachedCellIdLookup;
    }

  CachedLookupSize = new int[CacheNumPins];
  CachedCellIdLookup = new int16*[CacheNumPins];

  BaseSharedShmP<WordArray>* cellid_lookup_ptr = CellIdLookup.GetArray();


  for (int pin = 0; pin < CacheNumPins; pin++)
    {
      WordArray& cellid_lookup = *(cellid_lookup_ptr[pin].dref());
      CachedCellIdLookup[pin] = cellid_lookup.GetArray();
      CachedLookupSize[pin] =  cellid_lookup.GetSize();
    }
}


//-------------------------------------------------------------------------------------
// Initialize all the lookup arrays for the next timing resolve and initializes
// scan load information in the PatternLV objects.. This is called when the AdapterBoard 
// is changed, because pins could change from 16ch mode to 32 ch mode in the new adapterboard 
// and the timsetlookup needs to be recreated.
//-------------------------------------------------------------------------------------
void EVP_PatternGroup::
InitLTSAValues() 
{ 
}


#endif // defined (STAND_ALONE)

  
//-------------------------------------------------------------------------------------------------------
// Updates the contents of the the CellIdLookup virtual memory cache for the specified pin
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
UpdateCellIdLookupCache(int pin)
{
  CachedCellIdLookup[pin] = CellIdLookup[pin].GetArray();
  CachedLookupSize[pin] =  CellIdLookup[pin].GetSize();
}

//-------------------------------------------------------------------------------------------------------
// Enable virtual memory caching of pattern group data. This is only to be used when the
// pattern compile is being done.
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
EnableCache()
{
  Cache = TRUE;
  CreateCellIdLookupCache();
  Cells.EnableCache();

}



//-------------------------------------------------------------------------------------------------------
// Disable virtual memory caching of the pattern group data. This is called when all the 
// pattern compiles are completed. It will remove clear the virual memory pointers and 
// reset the cache flag so all subsiquent accesses use the shared memory objects.
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
DisableCache()
{
  if ( Cache == TRUE)
    {
      delete[] CachedCellIdLookup;
      delete[] CachedLookupSize;
      Cells.DisableCache();
    }

  Cache = FALSE;
  CachedCellIdLookup = NULL;
  CachedLookupSize = NULL;

}


#endif // defined(PG_CACHE_ENABLED)



//-------------------------------------------------------------------------------------------------------
// Decrements the usage count for the specified cell in the cell table. if
// the usage count is 0 after decrementing the cell is removed from the table
// and the cellid is freed for reuse.
// -------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::RemoveCell (int pin, int cellid, int usage)  
{  

  int usage_count = Cells.DecCellUsageCount(pin, cellid, usage); 

  // Removed the code that reuses cellids. This was done to make sure that every
  // unique wftrefid/aliasid that was used by the pattern has a unique cellid.
  
  return usage_count;
}





//==============================================================================================================
//==============================================================================================================
// NOTE: The following methods are used to support compiling patterns when enVision is
//       running. These methods are not used by the offline pattern compiler.
//==============================================================================================================
//==============================================================================================================



#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// Decrements the usage count for the specified cell in the cell table. if
// the usage count is 0 after decrementing the cell is removed from the table
// and the cellid is freed for reuse.
// -------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::RemoveCell (int pin, int cellid, int usage, int patlvid)  
{  

  int usage_count = Cells.DecCellUsageCount(pin, cellid, usage, patlvid); 

  // Removed the code that reuses cellids. This was done to make sure that every
  // unique wftrefid/aliasid that was used by the pattern has a unique cellid.
  
  return usage_count;
}

//-------------------------------------------------------------------------------------------------------
// Adds the specified Cell to the CellTable. If the cell already exists
// its usage count will be incremented. The CellId is returned. (NOTE:
// this version of AddCell is used when the cell table is created by
// reading the .epf file.
//-------------------------------------------------------------------------------------------------------
int EVP_PatternGroup::
AddCell (int pin, int aliasid, int lwftrefid, int usage, int patlvid)
  
{

  int hash_code = aliasid  + lwftrefid*AliasTableSize;
  int cell_id = GetCellId(pin, hash_code);
  if (cell_id != -1)
    {
      if (usage > 0)
	Cells.IncCellUsageCount(pin, cell_id, usage, patlvid);
    }
  else
    {
      cell_id = Cells.AddCell(pin, aliasid, lwftrefid, usage, patlvid);
      CellIdLookup[pin][hash_code] = cell_id;
    }
  
  return cell_id;
}

//-------------------------------------------------------------------------------------------------------
// Returns the HeaderID corresponding to the specified local header id.
// -------------------------------------------------------------------------------------------------------
#ifndef EVP_DO_PatternGroup_INLINES
EV_HeaderId EVP_PatternGroup::GetHeaderID(int lheaderid) {  return Headers[lheaderid]; }
#endif



//-------------------------------------------------------------------------------------------------------
// Returns the number of Local WftrefIds in the pattern group.
//-------------------------------------------------------------------------------------------------------
#ifndef EVP_DO_PatternGroup_INLINES
int EVP_PatternGroup::GetNumWFTRefIDs() const { return LWftrefToGWftref.LargestDefined() +1; }
#endif

//-------------------------------------------------------------------------------------------------------
// Return a pointer to the list of Global WFTRefIDS. This method is used by the
// object that writes the wftrefids to the .cpg file.
//-------------------------------------------------------------------------------------------------------
#ifndef EVP_DO_PatternGroup_INLINES
int EVP_PatternGroup::GetWFTRefIDs() const { return LWftrefToGWftref.GetArray(); }
#endif

//-------------------------------------------------------------------------------------------------------
// Returns the Glocal WFTRefid that is represented by local_wftrefid. If this is
// no corresponding global id -1 will be returned.
//-------------------------------------------------------------------------------------------------------
#ifndef EVP_DO_PatternGroup_INLINES
int EVP_ PatternGroup::GetGlobalWFTRefID(int local_wftrefid) {  return LWftrefToGWftref[local_wftrefid];}
#endif



#endif // !defined(STAND_ALONE)



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:


