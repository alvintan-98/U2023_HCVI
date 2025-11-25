//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternGroupSupport.hxx
// Created: Aug 21, 1997
// Description:
//

#ifndef PATTERNGROUPSUPPORT_HXX
#define PATTERNGROUPSUPPORT_HXX


#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#if !defined(SAC_TESTPROG_HXX)
#include <SAPatCompile/SAC_TestProg.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#if !defined (EVP_IDLOOKUP_HXX)
#include <EVP_IdLookup.hxx>
#endif

#else

#if !defined(TESTPROG_TRIL_HXX)
#include <TestProg_TRIL.hxx>
#endif

#ifndef MTP_ENDIAN
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>
#endif

#include <PackInt2dArray.hxx>

#include <PrimitiveArrays.hxx>


#endif // defined(STAND_ALONE)

#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif


// Uncoment these #define to enable inlining of potential inline methods.
// #define EVP_DO_CellTable_INLINES
#define EVP_DO_PatRefReqData_INLINES
#define EVP_DO_PatRefReqTable_INLINES
#define EVP_DO_WFTRefID_INLINES

enum EVP_TimesetLookupType {
  EVP_HomogeneousCards,
  EVP_MixedCards
};

#if defined (STAND_ALONE)
// Uncomment to enable caching data for stand alone pattern compile

#define PG_CACHE_ENABLED
#else
#define PG_CACHE_ENABLED
#endif // defined (STAND_ALONE)

#define EVP_SiteBitsNotUsed 0xFFFFFFFF

class DNT_WFData;

struct EVP_CellInfo {
  unsigned32 Usage;
  short WFTRefID;
  short AliasID;
};

#if !defined(STAND_ALONE)

struct EVP_UsageInfo {
    unsigned32 CellId	: 9;
    unsigned32 Usage	: 23;
};

class PinUsageArray : public BaseSharedObject {
    public:
	PinUsageArray ();
	PinUsageArray (const PinUsageArray &);
	~PinUsageArray ();

	PinUsageArray &operator = (const PinUsageArray &);

	void Initialize (int num_pins);
	void Initialize (int *cellnums, int ncells);

	
	int IncUsage (int pin, int lcellid, int usage = 1);
	int DecUsage (int pin, int lcellid, int usage = 1);
	int GetUsage (int pin, int lcellid) const;
	int *GetAllUsage () const;

	void Zap ();
    private:
	PackInt2dArray PinList;
};

class LVUsageArray : public BaseSharedObject {
    public:
	LVUsageArray ();
	LVUsageArray (const LVUsageArray &);
	~LVUsageArray ();

	LVUsageArray &operator = (const LVUsageArray &);

	void Initialize (int num_pins, int num_pats);
        void Resize(int num_pins);
	void Initialize (int LVId, int *cellnums);

	int GetNumPatLVs () const;

	int IncUsage (int LVId, int pin, int lcellid, int usage = 1);
	int DecUsage (int LVId, int pin, int lcellid, int usage = 1);
	int GetUsage (int LVId, int pin, int lcellid) const;
	int *GetPinUsage (int LVId, int pin) const;
	int *GetAllUsage (int LVId) const;

	void Zap ();
    private:
	PinUsage2dArray PatList;
	int NumPins;
};

#endif		/* #if !defined(STAND_ALONE) */

//=================================================================================
// This object contains the data for a EVP_Cell. This data includes the
// Usage count of the cell, the AliasID and the WFTRefID.
//=================================================================================
class EVP_CellData {
public:

  //----------------------------------------------------------------
  // Constructor for the EVP_CellData object
  //----------------------------------------------------------------
  EVP_CellData():
    Usage(0), 
    AliasData(-1), 
#if !defined(STAND_ALONE)
    WFTRefID(-1), 
    PatUsageCounts(BASE_SHMINFO) 
#else
    WFTRefID(-1)
#endif // !defined(STAND_ALONE)

  {}

  //----------------------------------------------------------------
  // Destructor for the EVP_CellData object
  //----------------------------------------------------------------
  ~EVP_CellData() {}

  
  //----------------------------------------------------------------
  // Set the value of the Usage count for this cell
  //----------------------------------------------------------------
  void SetUsageCount(int uc = 1) { Usage = uc; }

  //----------------------------------------------------------------
  // Increment the Usage count for this cell
  //----------------------------------------------------------------
  void IncUsageCount(int inc = 1) { Usage += inc; }

  //----------------------------------------------------------------
  // Decrement the Usage count for this cell
  //----------------------------------------------------------------
  int DecUsageCount(int inc = 1) { Usage -= inc; return Usage; }
  
  //----------------------------------------------------------------
  // Returns the Usage count;
  //----------------------------------------------------------------
  int GetUsageCount() const { return Usage; }

  //----------------------------------------------------------------
  // Returns the Alias ID for this cell
  //----------------------------------------------------------------
  int GetAliasID() const { return alias_parts.AliasID; }

  //----------------------------------------------------------------

  //----------------------------------------------------------------
  // Changes the value of the Alias ID.
  //----------------------------------------------------------------
  void SetAliasID(int alias_id) {alias_parts.AliasID = alias_id; }

  //----------------------------------------------------------------
  // Changes the value of the WFTRefid.
  //----------------------------------------------------------------
  void SetWFTRefID(int wftrefid) { WFTRefID = wftrefid; }

  //----------------------------------------------------------------

#if !defined(STAND_ALONE)
  //----------------------------------------------------------------
  // Returns the number of patternlv objects that contributed to

  //----------------------------------------------------------------

  //----------------------------------------------------------------
  // Set the usage count contribution for the specified pattern object.

  //----------------------------------------------------------------
  // Set the usage count contribution for the specified pattern object.
  
  
  //----------------------------------------------------------------
#endif // !defined(STAND_ALONE)

  struct _alias_parts_{
      BITFIELD2(
        unsigned int AliasID:8,
        unsigned int spare:24
      )
    } ;

private:

  friend class EVP_PGSupportTest;
  
  int Usage;
  int WFTRefID;
  union {
    int AliasData;
    _alias_parts_ alias_parts;
  };

#if !defined(STAND_ALONE)
  IntArray PatUsageCounts;
#endif // !defined(STAND_ALONE)
};


//=================================================================================
// This structure contains the data definition that the cell data used when it
// was stored in the .cpg file. It is required so we can read the cell data from
// the cpg file. The data will be read into an array of EVP_OldCellData, then
// the contents of each cell will be set into the array of EVP_CellData objects.
//=================================================================================
  struct _alias_parts_{
      BITFIELD2(
        unsigned int AliasID:8,
        unsigned int spare:24
      )
    } ;

struct EVP_OldCellData {
  int Usage;
  int WFTRefID;
  union {
    int AliasData;
    _alias_parts_ alias_parts;
  };
};


  struct _component_data_{
    BITFIELD2(
      unsigned char  alias : 8,
      unsigned8  timeset:8
    )
  } ;

union EVP_MS_LTSA_Data {
  unsigned16 data;
  _component_data_ component_data;
};





//=================================================================================
// This object contains a per pin list of all the unique cells that are used by
// any of the patterns that are in this pattern group. The data contained in the
// Cell is the usage count, AliasID and WFTRefID for that cell. This table is 
// implemented as an 2d integer array and a shmptr. The shmptr points to a pool
// of cell data. The contents of the 2d integer array is the offset in this 
// cell data pool where the data for the cell resides. If a cell is not used
// the value for the offset will be -1.
//=================================================================================
class EVP_CellTable : public BaseSharedObject {
public:

  //----------------------------------------------------------------
  // Constructor for the EVP_CellTable object
  //----------------------------------------------------------------
  EVP_CellTable();

  //----------------------------------------------------------------
  // Destructor for the EVP_CellTable object
  //----------------------------------------------------------------
  ~EVP_CellTable();


  //----------------------------------------------------------------
  // Allocate space to store cells for the specified number
  // of pins.
  //----------------------------------------------------------------
  void Initialize(int num_pins, EVP_TimesetLookupType lookup_type);

  //----------------------------------------------------------------
  // Resize the space to store cells to the specified number
  // of pins.
  //----------------------------------------------------------------
  void Resize(int num_pins);

  //----------------------------------------------------------------
  // Adds a Cell to the Table for the specified pin. The contents of
  // the cell is the specified alias_id, and wftref_id, usage count
  // will be set to 1. The return value is the index (ID) of the 
  // cell
  //----------------------------------------------------------------
  int AddCell (int pin, int alias_id, int wftref_id, int initial_usage = 1);


  //----------------------------------------------------------------
  // Increments the Usage count for the specified cell. The return
  // value will be 0 if the method was successfull. It will be non
  // zero if the pin and or cell_id are invalid.
  //----------------------------------------------------------------
  int IncCellUsageCount (int pin, int cell_id, int inc = 1);


  //----------------------------------------------------------------
  // Decrements the Usage count for the specified cell. The return
  // value will be usage count of the cell. If the pin or cell_id are
  // not valid the return value will be -1.
  //----------------------------------------------------------------
  int DecCellUsageCount (int pin, int cell_id, int inc = 1);
  
  //----------------------------------------------------------------
  // Returns the usage count for the specified cell. If the pin or
  // cell_id are not valid the return value wil be -1.
  //----------------------------------------------------------------
  int GetCellUsageCount (int pin, int cell_id) const;
  
  //----------------------------------------------------------------
  // Returns the contents of the Cell in the alias_id, wftrefid and
  // usage_count parameters. The return status is 0 on success and
  // non zero for an error.
  //----------------------------------------------------------------
  int GetCellData(int pin, int cell_id, int& aliasid, int& wftrefid, int& usage_count) const;



  //----------------------------------------------------------------
  // Returns the number of pins that are contained in this cell table
  //----------------------------------------------------------------
  int GetNumPins() const;
  
  //----------------------------------------------------------------
  // Return the number of Cell offsets contained by the specifed pin.
  // If the pin is invalid 0 is returned.
  //----------------------------------------------------------------
  int GetNumCells(int pin) const;




  //=================================================================================================================
  // The following methods support virtual memory caching of speed critical pattern group CellTable
  // These methods should only be used during pattern compile. They will be enabled by pattern
  // compiler, and disable when the pattern group (.cpg) file is written at the end of the load.
  //=================================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Enable virtual memory caching of pattern group speed critical CellTable data. 
  // This is only to be used when the pattern compile is being done.
  //-------------------------------------------------------------------------------------------------------
  void EnableCache();

  //-------------------------------------------------------------------------------------------------------
  // Disable virtual memory caching of the speed cirtical pattern group CellTable data. 
  // This is called when all the  pattern compiles are completed. It will remove clear the 
  // virual memory pointers and reset the cache flag so all subsiquent accesses use the 
  // shared memory objects.
  //-------------------------------------------------------------------------------------------------------
  void DisableCache();

#if !defined(STAND_ALONE)

  //----------------------------------------------------------------
  // Sets the CPGid of the parent pattern group, The parent pattern
  // group is used by the DebugDump method
  //----------------------------------------------------------------
  void SetParentCpgid(EV_Cpgid parent_group);

  //----------------------------------------------------------------
  // Adds a Cell to the Table for the specified pin. The contents of
  // the cell is the specified alias_id, and wftref_id, usage count
  // will be set to 1. The return value is the index (ID) of the 
  // cell. (NOTE: this method is used when creating the cell table by 
  // reading the .efp file).
  //----------------------------------------------------------------
  int AddCell (int pin, 
	       int alias_id, 
	       int wftref_id, 
	       int usage, 
	       int patlvid);

  //----------------------------------------------------------------
  // Increments the Usage counts for the specified cell. The return
  // value will be 0 if the method was successfull. It will be non
  // zero if the pin and or cell_id are invalid. (NOTE: this method
  // is used when creating the cell table by reading the .efp file).
  //----------------------------------------------------------------
  int IncCellUsageCount (int pin, int cell_id, int inc, int patlvid);

  //----------------------------------------------------------------
  // Decrements the Usage count for the specified cell. The return
  // value will be usage count of the cell. If the pin or cell_id are
  // not valid the return value will be -1.(NOTE: this method is used
  // when the pattern file format is .epf.
  //----------------------------------------------------------------
  int DecCellUsageCount (int pin, int cell_id, int inc, int patlvid);

  //-------------------------------------------------------------------------
  // Displays the contents of this object
  //-------------------------------------------------------------------------
  void  DebugDump(FILE* fout = stderr, int indent = 1) const;

  //-------------------------------------------------------------------------
  //-------------------------------------------------------------------------
  Int2dArray& GetCellInfo() { return CellInfo; }

  //-------------------------------------------------------------------------
  // Returns the default alias id for the specified pin
  //-------------------------------------------------------------------------
  int GetDefaultAliasId(int pin) { return DefaultAliasIds[pin]; }

  //-------------------------------------------------------------------------
  // Marks the Default AliasIds dirty to cause them to be recreated the
  // next execution of GetDefaultAliasIds();
  //-------------------------------------------------------------------------
  void SetDefaultAliasIdsDirty() { DefaultAliasesDirty = TRUE; }

#endif // !defined(STAND_ALONE)


private:
  friend class EVP_PGSupportTest;
  friend class CPGCellTableData;
  friend class CellTableData;
  friend class EVP_PatternGroup;

  //----------------------------------------------------------------
  // Disable to copy constructor
  //----------------------------------------------------------------
  EVP_CellTable(const EVP_CellTable& obj);
  
  //----------------------------------------------------------------
  // Disable operator = 
  //----------------------------------------------------------------
  EVP_CellTable& operator=(const EVP_CellTable& obj);

#if defined (STAND_ALONE)

  //----------------------------------------------------------------
  // clear the contents of the cell table
  //----------------------------------------------------------------
  void Zap();

#endif

  int            NumPins;
  Int2dArray    CellInfo;


#if !defined(STAND_ALONE)
  LVUsageArray	       LVUsage;
  EV_Cpgid             ParentPatternGroup;
  boolean              DefaultAliasesDirty;
  ByteArray            DefaultAliasIds;

#endif // !defined(STAND_ALONE)


  // The following data members are used to support caching of the speed critical
  // CellTable data that is used during pattern compile.

  int            Cache;               // true if the data is being cached by CellTable
  int*           CellOffsetsNumCells; // virtual memory array of number of cells per pin
  int**          CachedCellInfo;      // virtual memory cache of CellOffsets array
};

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Inline definitions for EVP_CellTable
#ifdef EVP_DO_CellTable_INLINES
inline int EVP_CellTable::GetNumPins() const {  return NumPins;}
//GetNumCells moved to DNT_PatternGroupSupport.cxx

#if !defined(STAND_ALONE)
inline void EVP_CellTable::SetParentCpgid(EV_Cpgid parent_group) {ParentPatternGroup = parent_group; }


#else
#if (defined (PG_CACHE_ENABLED) == FALSE)
inline EVP_CellData* EVP_CellTable::GetCellData() const { return (EVP_CellData*)CellDataPool.dref();}
#endif // (defined (PG_CACHE_ENABLED) == FALSE)

#endif // !defined(STAND_ALONE)

#if defined (PG_CACHE_ENABLED)

#if !defined(STAND_ALONE)
inline EVP_CellData* EVP_CellTable::GetCellData() const { return  (Cache) ? CachedCellDataPool : (EVP_CellData*)CellDataPool.dref();}

#else
// The following are inlines for STAND_ALONE compile only, Caching is always 
// enabled for stand alone compile, thus we don't have to check to see if
// it is enabled to access the cache data.  This is being done to make the 
// STAND_ALONE compiler be as fast as possible.
inline EVP_CellData* EVP_CellTable::GetCellData() const { return  CachedCellDataPool;}


#endif // !defined(STAND_ALONE)

#endif // defined (PG_CACHE_ENABLED)

#endif // defined EVP_DO_CellTable_INLINES




#if !defined(STAND_ALONE)




//=================================================================================================================
// The following structure contained the virtual memory cache for the EVP_PatRefReqTable object.
// This data is time critical during pattern compile. The caching of the  EVP_PatRefReqTable
// is enabled at the begining of a pattern compile and disabled when the compile for that pattern
// is complete.
//=================================================================================================================

struct EVP_PatRefTableCache {
  int** GCellIdList;     // This array contains virtual memory pointers to the gcell lists for each pin 
  int*  GCellIdListSize; // Contains the size allocated for the gcellids lists (per pin)
  int*  NumGCellIdsUsed; // Contains the number of GCellIds (largest index allocated +1)
  int** GCellIdUsage;    // This array contains cached values for the usage counts for the above gcell lists.
};


//=================================================================================
// This object contains a list of the pattern requirements that need to be resolved
// by the WaveformCompiler. The data is stored as an array of CellIDs per pin for
// each PatReID.  
//
// NOTE:  The structure of this class is done the way it is to  minimize the amount 
// of shared memory required and to minimize the pattern compile time. 
//
//  NOT MODIFY THE DATA MEMBERS OF THIS CLASS UNLESS YOU KNOW WHAT YOU ARE
//  DOING. ANY EXTRA DATA ADDED TO THIS CLASS CAN EXPAND SHARED MEMORY USAGE
//  BY A VERY LARGE AMOUNT.
//=================================================================================
class EVP_PatRefReqTable : public BaseSharedObject {
public:

  //----------------------------------------------------------------
  // Default Constructor
  //----------------------------------------------------------------
  EVP_PatRefReqTable(EVP_ExecutionMode Mode);

  //----------------------------------------------------------------
  // Destructor
  //----------------------------------------------------------------
  ~EVP_PatRefReqTable();

  //----------------------------------------------------------------
  // Allocate space for num_pins of data.
  //----------------------------------------------------------------
  void Initialize(int num_pins);

  //----------------------------------------------------------------
  // Allocate space for num_pins of data for the GCellId list
  //----------------------------------------------------------------
  void InitializeGCellIds(int num_pins);

  //----------------------------------------------------------------
  // Allocate space for num_pins of data for the GCellUsageCount list
  //----------------------------------------------------------------
  void InitializeUsageCounts();

  //----------------------------------------------------------------
  // Creates the PatRefReqTable cache.
  //----------------------------------------------------------------
  void CreatePatRefReqCache();

  //----------------------------------------------------------------
  // Returns the number of pins of data that are contained in this
  // table.
  //----------------------------------------------------------------
  int GetNumPins() const;

  //----------------------------------------------------------------
  // Returns the number of GCelids that are currently used in the
  // GCellIdList for the specified pin. The method gets the number
  // used  by reading from if virtual memory cache if cache is TRUE
  // otherwise it reads the shared memory object.
  //----------------------------------------------------------------
  int GetNumGCellIdsUsed(int pin) const;

  //----------------------------------------------------------------
  // Returns TRUE if the PatRefReqTable currently contains the Cell
  // usage counts.
  //----------------------------------------------------------------
  int CellUsageCountsAvailable() const { return (GCellIdUsages.IsNull() == FALSE); }


  //-------------------------------------------------------------------------
  // Access function to the CellId array given a pin. Returns the size of
  // the cellid list using the cache if Cache == TRUE, otherwise uses the
  // shared memory object.
  //-------------------------------------------------------------------------
  int GetGCellIdListSize (int pin) const;


  //----------------------------------------------------------------
  // Returns a pointer to the list of Cellids used by the specified
  // pin. This is used by the Pattern Sequence and PatternLV objects.
  // This version reads the list from cache if Cache is TRUE, otherwise
  // it uses the shared memory object.
  //----------------------------------------------------------------
  int* GetGCellIDList (int pin) const;




  //=================================================================================================================
  // The following methods support virtual memory caching of speed critical PatRefReqTable data.
  // These methods should only be used during pattern compile. They will be enabled by pattern
  // compiler, and disabled when the pattern is done compiling.
  //=================================================================================================================

  //-------------------------------------------------------------------------
  // Sets the Cache flag to TRUE. This is called before a pattern compile is started
  // (Before the PatRefReqTable is contstructed), When the constructor goes off
  // if Cache is TRUE, the virtual memory cache will be created.
  //-------------------------------------------------------------------------
  static void EnableCache() { Cache = TRUE; }

  //-------------------------------------------------------------------------
  // This method removes the virtual memory cache data for the PatRefReqTable 
  // object. This method is called after a pattern has been compiled or translated.
  //-------------------------------------------------------------------------
  void RemoveCachedData();


  //-------------------------------------------------------------------------
  // This method sets the Cache flag to FALSE. This cause caching to be disabled
  // for any new PatRefReqTable objects (Call RemoveCachedData() to delete the
  // cached data for a specific PatRefReqTable) It should be called after the 
  // cached data has been removed from all the wftids that had cached data.
  //-------------------------------------------------------------------------
  static void DisableCache() { Cache = FALSE; }

  //-------------------------------------------------------------------------
  //-------------------------------------------------------------------------
  static boolean CacheEnabled() { return Cache; }
  
  //----------------------------------------------------------------
  // Add the specified cell id to the list of pattern reference 
  // requirements for the specified pin and patrefid. It the cell
  // already exist the usage count for it will be incremented.
  // Returns -1 for new cell.
  //----------------------------------------------------------------
  int AddGCellID (int pin, int cell_id, int usage = 1);

  //----------------------------------------------------------------
  // Decrements the usage count for the cell_id in the Patttern 
  // Reference Requirements for the specified pin and cell_id. If
  // the usage count is 0, the cell will be removed from the 
  // requirements list. Returns the usage count of the cell (0 if
  // it was removed). The removed_patreqid parameter will be true
  // if all the CellIDS have been removed from the specified patrefid.
  //----------------------------------------------------------------
  int RemoveGCellID (int pin, int cell_id, int& removed_reqdata, int usage = 1);

  //----------------------------------------------------------------
  // Returns a pointer to the list of usages for the Cellids used 
  // by the specified pin. 
  //----------------------------------------------------------------
  int* GetGCellUsageList (int pin) const;

  //----------------------------------------------------------------
  // Sets the Dirty flag for the specified pin.
  //----------------------------------------------------------------
  void SetPinDirty(int pin, int dirty_value);

  //----------------------------------------------------------------
  // Returns TRUE the the contents of the pin is dirty (a cell has
  // been added to the pin or a cell has been removed from the pin).
  // Returns FALSE otherwise.
  //----------------------------------------------------------------
  int PinDirty(int pin) const;

  //-------------------------------------------------------------------------
  // Displays the contents of this object
  //-------------------------------------------------------------------------
  void  DebugDump(FILE* fout = stderr, int indent = 1) const;

  //----------------------------------------------------------------
  // Returns the GWID array directly for this pattern 
  //----------------------------------------------------------------
  int* GetGwidArray() const { return GwidList.GetArray(); }

  //----------------------------------------------------------------
  // Returns the GWID usages array directly for this pattern 
  //----------------------------------------------------------------
  int* GetGwidUsagesArray() const { return GwidListUsages.GetArray(); }

  //----------------------------------------------------------------
  // Returns the GWID list.
  //----------------------------------------------------------------
  IntArray* GetGwidList() { return &GwidList; }

  //----------------------------------------------------------------
  // Returns the GWID usages for this pattern 
  //----------------------------------------------------------------
  IntArray* GetGwidListUsages() { return &GwidListUsages; }

  //----------------------------------------------------------------
  // Returns the GWID List size which should be same for usages.
  //----------------------------------------------------------------
  int GetGwidListSize() const { return GwidList.LargestDefined() + 1; }

  //----------------------------------------------------------------
  // Add a GWID id to the GWID list.  If the gwid is already found 
  // then it is not added again, otherwise this just appends to list 
  // unless the index into the array is specified.  The manageUsage
  // setting will bump usage or set it to 1 initially if the variable
  // is set to true. Setting manageUsage = false leaves the usage count
  // alone.  Pos contains the gwid list array index where it was added.
  // Returns -1 if new gwid added to the list.
  //----------------------------------------------------------------
  int AddGwidToList(int gwid, int &pos, int index = -1, bool manageUsage = true);

  //----------------------------------------------------------------
  // Merges usage counts for a given GWID index.  Usage counts are
  // originally set to -1 during initialization. 
  //----------------------------------------------------------------
  void MergeGwidIdUsages(int index, int usage_count);

  //----------------------------------------------------------------
  // Decrement the usage count for an entry in the GwidList.
  // If it goes to zero then remove it from the gwid list.
  //----------------------------------------------------------------
  int DecrementGwidUsage(int gwidId, int &usage_count);
  
  struct _bit_field_parts_{
// May17,04 When changing bit fields. Please make sure there are enough fields for all the elements in the enum.
      BITFIELD3(
	unsigned int      NumPins:15,   // Number of pins in the PatRefReqTable object
	unsigned int      StepSize:12,  // how large of a step should be taken in resizing the Array
	EVP_ExecutionMode ExecMode:5    // the length of the array
      )
    } ;
  
private:
  friend class EVP_PGSupportTest;
  friend class DNT_WftidsFileData;
  friend class EV_WFTidArray;
  friend class EV_WFTData;
  friend class PatRefReqListData;
  friend class X2PatRefReqListData;
  friend class EVP_XnVectorGroup;
  friend class UTLPatternLV;

  //----------------------------------------------------------------
  // Sorts the contents of the object (Cellids and Usages) by the 
  // Cellid value.
  //----------------------------------------------------------------
  void Sort(int pin);

  //----------------------------------------------------------------
  // Resize the list of GCellId usages or GCellids for a pin.
  // The IntPtr passed in is pointer to the existing array.
  // The first element of the array is the current size of the
  // array (number of elements of data that it contains). The return
  // value is a pointer to the new array.
  //----------------------------------------------------------------
  int* ResizeList(IntPtr & list_pointer, int new_size, int default_value);


  //----------------------------------------------------------------
  // Modifies the size of the GCellIdList for the
  // specified pin to the new size;
  //----------------------------------------------------------------
  void PreSizeGCellIdList(int pin, int new_size);

  //----------------------------------------------------------------
  // Modifies the size of the GCellUsages for the
  // specified pin to the new size;
  //----------------------------------------------------------------
  void PreSizeGCellUsageList(int pin, int new_size);

  //----------------------------------------------------------------
  // Modifies the size of the GCellList and GCellUsages for the
  // specified pin to the new size;
  //----------------------------------------------------------------
  void ResizeGCellLists(int pin, int new_size);

  //----------------------------------------------------------------
  // Resizes the array of shmptrs for the GCellIdList to the make
  // the array be the specified size. The arrays that this array points
  // to are arrays of integers, the first element of the array is
  // the size of the array.
  //----------------------------------------------------------------
  void ChangeNumPinsGCellIdList (int new_size, int set_num_pins_value = FALSE);

  
  //----------------------------------------------------------------
  // Resizes the array of pins to the number of pins specified.
  //----------------------------------------------------------------
  void ChangeNumPins (int num_pins);



  //----------------------------------------------------------------
  // Returns the number of GCelids that are currently used in the
  // GCellIdList for the specified pin. The method gets the number
  // used  by reading the shared memory object.
  //----------------------------------------------------------------
  int GetNumGCellIdsUsedSM(int pin) const;

  //-------------------------------------------------------------------------
  // Access function to the CellId array given a pin. Returns the size of
  // the cellid list from the shared memory object.
  //-------------------------------------------------------------------------
  int GetGCellIdListSizeSM (int pin) const;

  //----------------------------------------------------------------
  // Returns a pointer to the list of usage counts for the Cellids 
  // used by the specified pin.
  //----------------------------------------------------------------
  int* GetGCellUsageListSM (int pin) const;

  //----------------------------------------------------------------
  // Sets the contents of the GCellId and Usage arrays for the specified
  // pin and index. The method sets the values using the shared memory
  // object.
  //----------------------------------------------------------------
  void SetGCellIdSM(int pin, int index, int value, int usage);
    
  //----------------------------------------------------------------
  // Sets the contents of the GCellId and Usage arrays for the specified
  // pin and index. The method sets the values using the the virual memory
  // cache if Cache is TRUE and index < size, otherwise the shared memory
  // object is used
  //----------------------------------------------------------------
  void  SetGCellId(int pin, int index, int value, int usage);

  //----------------------------------------------------------------
  // Increments the usage count for the specified index. This method
  // usages the shared memory usage array to increment the usages.
  //----------------------------------------------------------------
  void IncUsageCountSM(int pin, int index, int usage);
    
  //----------------------------------------------------------------
  // Increments the usage count for the specified index. This method
  // usages the shared memory usage array to increment the usages.
  //----------------------------------------------------------------
  void IncUsageCount(int pin, int index, int usage);

  //----------------------------------------------------------------
  // Returns a pointer to the list of Cellids used by the specified
  // pin. This is used by the Pattern Sequence and DNT_PatternLV objects.
  //----------------------------------------------------------------
  int* GetGCellIDListSM (int pin) const;
  
  //----------------------------------------------------------------
  // compresses the GCellList and GCellUsages  for the specified
  // pin.
  //----------------------------------------------------------------
  void SqueezeGCellList(int pin, int index);
  
  //----------------------------------------------------------------
  // Disable the copy constructor
  //----------------------------------------------------------------
  EVP_PatRefReqTable(const EVP_PatRefReqTable& obj);
  
  //----------------------------------------------------------------
  // Disable the operator= method
  //----------------------------------------------------------------
  EVP_PatRefReqTable& operator= (const EVP_PatRefReqTable& obj);

  //----------------------------------------------------------------
  // Returns the location in the list that contains the specified 
  // cell id. If the cell_id is not found in the list -1 will be
  // returned.
  //----------------------------------------------------------------
  int  FindGCellID(int pin, int cell_id) const;

  //----------------------------------------------------------------
  // Resizes the array of shmptrs for the GCellIdUsages to the make
  // the array be the specified size.
  //----------------------------------------------------------------
  void ChangeNumPinsGCellIdUsageList (int new_size);

  //----------------------------------------------------------------
  // Clears the contents of the PatRefReqTable object. Makes it the
  // same as if it were just newed.
  //----------------------------------------------------------------
  void ClearContents();

  //----------------------------------------------------------------
  // Returns the number of times this object has been shared between
  // WFTData objects. This will be 1 normally, and 2 for patterns
  // that are SVM and DVM.
  //----------------------------------------------------------------
  int GetObjectUsageCount() const { return ObjectUsageCount; }

  //----------------------------------------------------------------
  // Increments the number of times this object has been shared
  // between WFTData objects.
  //----------------------------------------------------------------
  void IncObjectUsageCount() { ObjectUsageCount++; }

  //----------------------------------------------------------------
  // Decrements the number of times this object has been shared
  // between WFTData objects.
  //----------------------------------------------------------------
  void DecObjectUsageCount() { ObjectUsageCount--; }

  union {
    int all_bit_fields;
    _bit_field_parts_ bit_field_parts;
  };

  IntPtrPtr GCellIdList;    // pointer to list of gcells per pin
  EVP_PatRefTableCache* CachedData;  // pointer to virtual memory cache object structure
  static int   Cache;                // True-> virtual memory caching of the object is enabled.

  IntPtrPtr GCellIdUsages;  // pointer to list of gcells usages per pin
  IntArray  PinDirtyList;
  IntArray  GwidList;       // 
  IntArray  GwidListUsages;       // 
  int       ObjectUsageCount; // how many times this object is shared by a WFData object.

  //----------------------------------------------------------------
  // Updates the virtual memory cache for the the specified pin. This
  // includes the GCellIdList, GCellIdUsage, GCellIDListSize and
  // the MaxGCellId for the specified pin.
  //----------------------------------------------------------------
  int UpdateGcellListCache(int pin);


};

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Inline definitions for EVP_PatRefReqTable
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifdef EVP_DO_PatRefReqTable_INLINES
inline int EVP_PatRefReqTable::GetNumPins() const {  return bit_field_parts.NumPins;}
inline int EVP_PatRefReqTable::GetGCellIdListSize (int pin) const{  return (Cache && CachedData != NULL) ? CachedData->GCellIdListSize[pin] : GetGCellIdListSizeSM(pin);}

inline void  EVP_PatRefReqTable::IncUsageCount(int pin, int index, int usage)
{ if (Cache && CachedData != NULL) CachedData->GCellIdUsage[pin][index+1] += usage; else IncUsageCountSM(pin, index+1, usage);}

inline int* EVP_PatRefReqTable::GetGCellIDList (int pin) const { return  (Cache && CachedData != NULL) ? &(CachedData->GCellIdList[pin][1]) :GetGCellIDListSM(pin);}
inline int* EVP_PatRefReqTable::GetGCellUsageList (int pin) const { return (Cache && CachedData != NULL) ? &(CachedData->GCellIdUsage[pin][1]) : GetGCellUsageListSM(pin); }

#endif


#else

//=================================================================================
// SAC_PatRefReqTable
// 
// This object contains a list of the cellids, and their usage counts that are
// used by a Pattern. It is used only for the STAND_ALONE version of the pattern
// compiler. The object is a 2d array (pins, cellid) whose contents is the usage
// count for that cellid). This array will be written to the .epf file, and translated
// into the EVP_PatRefReqTable upon loading the pattern object.
//=================================================================================

class SAC_PatRefReqTable {

public:
  //----------------------------------------------------------------
  // Default Constructor
  //----------------------------------------------------------------
  SAC_PatRefReqTable();
  
  //----------------------------------------------------------------
  // Destructor
  //----------------------------------------------------------------
  ~SAC_PatRefReqTable();

  //----------------------------------------------------------------
  // Allocate space for num_pins of data.
  //----------------------------------------------------------------
  void Initialize(int num_pins);

  //----------------------------------------------------------------
  // Resizes the array of pins to the number of pins specified.
  //----------------------------------------------------------------
  void ChangeNumPins (int num_pins);
  
  //----------------------------------------------------------------
  // Returns the number of pins of data that are contained in this
  // table.
  //----------------------------------------------------------------
  int GetNumPins() const { return  CacheNumPins; }
  
  //----------------------------------------------------------------
  // Returns the number of GCellids that are currently used in the
  // GCellIdList for the specified pin. The method gets the number
  // used  by reading from if virtual memory cache if cache is TRUE
  // otherwise it reads the shared memory object.
  //----------------------------------------------------------------
  int GetNumCellIdsUsed(int pin) const { return CacheNumCellIds[pin];}
  
  //-------------------------------------------------------------------------
  // Access function to the CellId array given a pin. Returns the size of
  // the cellid list using the cache if Cache == TRUE, otherwise uses the
  // shared memory object.
  //-------------------------------------------------------------------------
  int GetCellIdListSize (int pin) const { return CacheListSizes[pin]; }
  
  //----------------------------------------------------------------
  // Returns a pointer to the list of Cellids used by the specified
  // pin. This is used by the Pattern Sequence and PatternLV objects.
  // This version reads the list from cache if Cache is TRUE, otherwise
  // it uses the shared memory object.
  //----------------------------------------------------------------
  int* GetCellIDList (int pin) const { return CacheCellList[pin]; }

  
  //----------------------------------------------------------------
  // Add the specified cell id to the list of pattern reference 
  // requirements for the specified pin and patrefid. It the cell
  // already exist the usage count for it will be incremented.
  //----------------------------------------------------------------
  void AddCellID (int pin, int cell_id, int usage);
  
  //----------------------------------------------------------------
  // Merge the contents of the specified PatRefReqTable into this one.
  // While merging, expand the cellids to normal cells if they are
  // IdGroups or IdPairs.
  //----------------------------------------------------------------
  void MergeAndExpand (const SAC_PatRefReqTable& source);

  //----------------------------------------------------------------
  // Returns the number of times this object has been shared between
  // WFTData objects. This will be 1 normally, and 2 for patterns
  // that are SVM and DVM.
  //----------------------------------------------------------------
  int GetObjectUsageCount() const { return ObjectUsageCount; }

  //----------------------------------------------------------------
  // Increments the number of times this object has been shared
  // between WFTData objects.
  //----------------------------------------------------------------
  void IncObjectUsageCount() { ObjectUsageCount++; }

  //----------------------------------------------------------------
  // Decrements the number of times this object has been shared
  // between WFTData objects.
  //----------------------------------------------------------------
  void DecObjectUsageCount() { ObjectUsageCount--; }
  
  //----------------------------------------------------------------
  // Returns the GWID list for this pattern 
  //----------------------------------------------------------------
  const VIntArray* GetGwidList() const { return &GwidList; }

  //----------------------------------------------------------------
  // Returns the GWID list Usage counts for this pattern 
  //----------------------------------------------------------------
  const VIntArray* GetGwidListUsages() const { return &GwidListUsages; }

  //----------------------------------------------------------------
  // Returns the GWID array directly.
  //----------------------------------------------------------------
  const int* GetGwidArray() const { return GwidList.GetArray(); }

  //----------------------------------------------------------------
  // Returns the GWID usages array directly.
  //----------------------------------------------------------------
  const int* GetGwidUsagesArray() const { return GwidListUsages.GetArray(); }

  //----------------------------------------------------------------
  // Returns the GWID List size
  //----------------------------------------------------------------
  int GetGwidListSize() const { return GwidList.LargestDefined() + 1; }

  //----------------------------------------------------------------
  // Add a GWID id to the GWID list.
  //----------------------------------------------------------------
  void AddGwidToList(int gwid);


private:
  VInt2dArray CellIdList;
  VIntArray GwidList; 
  VIntArray GwidListUsages; 

  int  CacheNumPins;
  int** CacheCellList;
  int* CacheNumCellIds;
  int* CacheListSizes;
  int  ObjectUsageCount; // how many times this object is shared by a WFData object.
};



#endif // !defined(STAND_ALONE)





class EVP_VectorID;

#define WFTRefID_INVALID -1
#define WFTRefXnMode 0xF0000000
#define WFTRefIdMask 0x0fffffff

//=================================================================================
// This object is an indetifier for a wftref name. It is used by the
// DNT Pattern system.
//=================================================================================
class WFTRefID {
public:
  //----------------------------------------------------------------
  // Default constructor
  //----------------------------------------------------------------
  WFTRefID();


#if !defined(STAND_ALONE)
  //----------------------------------------------------------------
  // Create an WFTRefID from a name. 
  //----------------------------------------------------------------
  WFTRefID(const char* name);

  //----------------------------------------------------------------
  // Create an WFTRefID from an WFTNameId  (USED FOR FLEX/CPG OR EPF FILE MODES,
  // PatternGroup is not ignored in EPF file mode)
  //----------------------------------------------------------------
  WFTRefID(EV_WFTNameId& name_id);

  //----------------------------------------------------------------
  // Return the ID value for this WFTRefID, this ID can be used
  // by the WFTRefID(int id) constructor to create a WFTRefID object.
  //----------------------------------------------------------------
  int GetID() { return ID; }

#else

  //----------------------------------------------------------------
  // Create an WFTRefID from a name. (EPF STAND ALONE)
  //----------------------------------------------------------------
    WFTRefID(const char* name, int domainIndex, EVP_ExecutionMode exec_mode = EVP_ExecuteNormal);

  //----------------------------------------------------------------
  // Create an WFTRefID from a wftref index and the exec_mode.
  //----------------------------------------------------------------
  WFTRefID(int id, int domainIndex, EVP_ExecutionMode exec_mode);

  
#endif // !defined(STAND_ALONE)



  //----------------------------------------------------------------
  // Create an WFTRefID from an integer that represents the ID.
  //----------------------------------------------------------------
  WFTRefID(int id);



  //----------------------------------------------------------------
  // Create an WFTRefID from another WFTRefID
  //----------------------------------------------------------------
  WFTRefID(const WFTRefID& obj);

  //----------------------------------------------------------------
  // Destructor
  //----------------------------------------------------------------
  ~WFTRefID();

  //----------------------------------------------------------------
  // Converts WFTRefID to an integer
  //----------------------------------------------------------------
  operator int ();

  //----------------------------------------------------------------
  // Returns TRUE if the ID is valid, FALSE if the id is not valid
  //----------------------------------------------------------------
  boolean Valid ();

  //----------------------------------------------------------------
  // Returns the wftref name associated with this id
  //----------------------------------------------------------------
  const char* GetWFTRefName() const ;

#if defined(STAND_ALONE)
  //----------------------------------------------------------------	
  // Returns a pointer to the PatReqReqTable for this wftref
  //----------------------------------------------------------------
  SAC_PatRefReqTable* GetPatRefReqs(int domainIndex, int data_ratio = 1);
  
  //----------------------------------------------------------------	
  // Returns the number of VectorIds contained by this wftrefid.
  //----------------------------------------------------------------	
  int GetNumVectorIds();
  

#endif // defined(STAND_ALONE)

private:
  int ID;                         // this is the global WFTREF ID
};

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Inline definitions for WFTRefID
#ifdef EVP_DO_WFTRefID_INLINES

#if !defined(STAND_ALONE)
inline const char* WFTRefID::GetWFTRefName() const {  return EV_CURTP->Stage2()->GetWFTNameLookup().GetName(ID);}
#else
inline const char* WFTRefID::GetWFTRefName() const {  return SAC_TestProg::GetWFTRefLookup()->GetName(ID);}

#endif // !defined(STAND_ALONE)

#endif


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif







