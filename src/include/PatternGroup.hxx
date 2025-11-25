//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternGroup.hxx
// Created: Jul 29, 1997
// Description:
//

#pragma once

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

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#else
// The object is to be build for use in shared memoryw


#ifndef WFTHEADER_HXX
#include <WFTHeader.hxx>
#endif


#include <PrimitiveArrays.hxx>

#endif // defined(STAND_ALONE)

#ifndef CPGID_HXX
#include <Cpgid.hxx>
#endif



#ifndef UTL_MODEL_SUPPORT_H
#include <UTL_ModelSupport.h>
#endif

#ifndef PWT_BASE_HXX
#include <PWTBase.hxx>
#endif


#ifndef PATTERNLV_HXX
#include <PatternLV.hxx>
#endif

#ifndef PERPIN_ALIASMAP_H
#include <PerPinAliasMap.h>
#endif

#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif

#if !defined(EVP_IDLOOKUP_HXX)
#include <EVP_IdLookup.hxx>
#endif

#if !defined(EV_BUFF_HXX)
#include <EV_Buf.hxx>
#endif

#if !defined(PATTERNGROUPSUPPORT_HXX)
#include <PatternGroupSupport.hxx>
#endif

#include <DSP_Send_Common.hxx>
#include <stdio.h>
#include <dev/UTLCommonDigitalSupport.h>

// Uncoment these #define to enable inlining of potential inline methods.
#define EVP_DO_PatternGroup_INLINES

#if defined (STAND_ALONE)
// Uncomment to enable caching data for stand alone pattern compile

#define PG_CACHE_ENABLED
#else
#define PG_CACHE_ENABLED
#endif // defined (STAND_ALONE)

#define EVP_ScanTimesetMask 0x3C
#define EVW_InvalidAlias       -1
#define EVW_InvalidAliasGrpId  -1 

// max cellid allowed in the pattern.
#define EVP_MaxCellId 4096

/* ***************************************************************************** */

class EVO_WFTable;
class EVO_PatSetup;

enum EVP_GroupDirtyBits {
    EVP_GroupPinsDirty = 0x1,			// pins in group have been modified
    EVP_GroupSymbolsDirty = 0x2,		// symbol names have been modified
    EVP_GroupHeadersDirty = 0x4,		// header list has been modified
    EVP_GroupGwidsDirty	= 0x8,			// gwid data has been modified
    EVP_GroupCellsDirty	= 0x8,			// cell data has been modified
    EVP_GroupDependentsDirty = 0x10,	        // dependents list has been modified
    EVP_GroupHasOverlayedPats = 0x20,	        // A pattern in the group has been overlayed. When the group
			                        // is writen via UpdateFile, recreate the .cpg.
    EVP_MuxPartnersDirty = 0x40, 		// PatternGroup WFTables have been modified
    EVP_GroupVectorIdDirty = 0x80               // VectorID lookup table is dirty (DNT > only) 
};

#define PATTERN_GROUP_PIN_EXPR_NAME  "Pins"

class EVZ_GroupDataTranslator;  // art test program class 
class EVA_PatternVec;
class EVP_PatternGroup;





//=================================================================================
// This class contains the pattern group object. This information is used durring 
// pattern compile and waveform/timing resolve. The contents include: The EVP_CellTable, 
// the EVP_VectorID table, and the EVP_PatRefReq table. 
//=================================================================================
class EVP_PatternGroup : public EV_PWTBase {

public:
  //----------------------------------------------------------------
  // Constructor to create a PatternGroup object with the specified
  // name.
  //----------------------------------------------------------------
  EVP_PatternGroup (const char* name);


  //----------------------------------------------------------------
  // Destructor for the EVP_PatternGroup. Removes all memory
  // used by the object and its sub objects.
  //----------------------------------------------------------------
  ~EVP_PatternGroup();


  //-------------------------------------------------------------------------------------------------------
  // create a pin group of all pins contained in the headers specified and the Pins parameter
  //-------------------------------------------------------------------------------------------------------
  void CreatePinGroup (EV_Pgid &Pins, const EV_HeaderId* header_ids, int num_headers);
  
  //-------------------------------------------------------------------------------------------------------
  // Define the group of pins associated with the common pattern group
  //-------------------------------------------------------------------------------------------------------
  int DefineGroupPins (const EV_HeaderId* header_ids, int num_headers, EVP_TimesetLookupType ltsa_type = EVP_HomogeneousCards);

  int MergeGroupPins(EV_Pgid pins);
  
  //-------------------------------------------------------------------------------------------------------
  // Add a header to the common pattern group. The return value of the method is the
  // index where the header was added. The method will return -1 if the pins in the header 
  // are not in the pinset Pins.
  //-------------------------------------------------------------------------------------------------------
  int AddHeader (const EVO_SignalHeader &header);
  
  //-------------------------------------------------------------------------------------------------------
  // returns the number of headers in the group
  //-------------------------------------------------------------------------------------------------------
  int GetNumHeaders() { return Headers.LargestDefined() +1; }
  

  //-------------------------------------------------------------------------------------------------------
  // return the header id at the specified index in the pattern group Headers list
  //-------------------------------------------------------------------------------------------------------
  EV_HeaderId& GetHeaderId(int index);
    
  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the headerd is used in this pattern group
  //-------------------------------------------------------------------------------------------------------
  int HeaderValid (const EV_HeaderId& header_id);

  //-------------------------------------------------------------------------------------------------------
  // Returns the Pgid that represents all pins for this pattern group
  //-------------------------------------------------------------------------------------------------------
  EV_Pgid GetGroupPins() const;
	
  
  //-------------------------------------------------------------------------------------------------------
  // Returns the number of pins contained in the common pattern group
  //-------------------------------------------------------------------------------------------------------
  int GetNumPins() const;


#if defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Initializes data members (AliasTableSize, and possible the AliasIDLookup) for the 
  // begining of a pattern compile.
  //-------------------------------------------------------------------------------------------------------
  void InitializePatternCompile();

  //-------------------------------------------------------------------------------------------------------
  // Update the Alias maps so that AliasMapInfo structure contains something interesting
  // at stand alone compile time.
  //-------------------------------------------------------------------------------------------------------
  bool UpdateAliasMaps(const PatternLVPtr &load_var);

#endif // defined(STAND_ALONE)


  //====================================================================================
  // The following methods are used to perform CellId lookups.
  //====================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Returns the index into the CellTable that contains the specified Cell.
  // If the cell does not exist in the CellTable -1 is returned.
  //-------------------------------------------------------------------------------------------------------
  int GetCellId (int pin, int alias_id, int wftref_id);

  //-------------------------------------------------------------------------------------------------------
  // Adds the specified Cell to the CellTable. If the cell already exists
  // its usage count will be incremented. The CellId is returned.
  //-------------------------------------------------------------------------------------------------------
  int AddCell (int pin, int alias_id, int wftref_id, int usage_increment = 1);


#if defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Increment the usage count for the specified cellid in the CellTable 
  // by the number specified by usage.
  //-------------------------------------------------------------------------------------------------------
  void IncCellUsage (int pin, int cellid, int usage = 1);
#endif // defined(STAND_ALONE)



  //-------------------------------------------------------------------------------------------------------
  // Returns the cellid of the largest defined cell +1. This number can be more
  // than the actual number of cells used if there are holes in the CellTable 
  // caused by removing cells.
  //-------------------------------------------------------------------------------------------------------
  int GetNumCells(int pin);

  

  //====================================================================================
  // The following methods are used to Alias Table lookups
  //====================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Returns number of Unique AliasMaps used
  //-------------------------------------------------------------------------------------------------------
  int GetNumUniqueAliasMaps() { return AliasMaps.GetNumAliasMaps(); }

  //-------------------------------------------------------------------------------------------------------
  // Returns pointers to the unique AliasMaps
  //-------------------------------------------------------------------------------------------------------
  const UNO_AliasMap* GetUniqueAliasMap(int index) { return AliasMaps.GetAliasMapByIndex(index); }

#if !defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Returns the Alias Character for the specified aliasid using the PerPinAliasMap
  //-------------------------------------------------------------------------------------------------------
  char GetAliasDef(int pin, int aliasid) const;
    char GetAliasDef(int pin, int aliasid, int domainId) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the AliasID for the specified alias using the PerPinAliasMap
  //-------------------------------------------------------------------------------------------------------
  int GetAliasIdDef(int pin, char alias) const;
    int GetAliasIdDef(int pin, char alias, int domainId) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the AliasGrpID for the specified alias using the PerPinAliasMap
  //-------------------------------------------------------------------------------------------------------
  int GetAliasGrpId(int pin, char alias) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the AliasSrc for the specified alias using the PerPinAliasMap
  //-------------------------------------------------------------------------------------------------------
  UNAM_SOURCE GetAliasSrc(int pin, char alias) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the AliasId given the cell id.
  //-------------------------------------------------------------------------------------------------------
  int GetAliasId(int pin, int cellid);

  //-------------------------------------------------------------------------------------------------------
  // Returns the index of the alias that represents the Data0 alias of the
  // Data0/Data1 alias pair.
  //-------------------------------------------------------------------------------------------------------
  int  GetData0Index(int alias_id, int pin);

#endif // !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // Get the resolved alias map for the specified pgid.
  //-------------------------------------------------------------------------------------------------------
  const UNO_AliasMap* GetAliasMap(int pgid) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the Alias Character given the cell id.
  //-------------------------------------------------------------------------------------------------------
  char GetAlias(int pin, int cellid);

  //--------------------------------------------------------------------
  // Returns the data value for the speciied alias. If the alias is not valid
  // -1 will be returned.
  //--------------------------------------------------------------------
  int GetAliasData(int pgid, char alias) const;

  //****************************************************************************
  // returns the num_data bits for the specified alias. If the alias is not valid
  // -1 will be returned.
  //****************************************************************************
  int GetNumDataBits(int pgid, char alias) const;

  // UDIG help, the following mehtods are old, there are only being left here to make the buld
  // compile. They need to be removed with the code that uses them has been switched to the new
  // methsos/

  //-------------------------------------------------------------------------------------------------------
  // Returns the index of the alias that represents the Data0 alias of the
  // Data0/Data1 alias pair.
  //-------------------------------------------------------------------------------------------------------
  int  GetData0Index(int alias_id, int pin) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the Color id associated with the specified alias id
  //-------------------------------------------------------------------------------------------------------
  int  GetColorID(int aliasid, int pin);


  //-------------------------------------------------------------------------------------------------------
  // Returns the Color id associated with the specified alias id (Const method)
  //-------------------------------------------------------------------------------------------------------
  int  GetColorID(int aliasid, int pin) const;



  //=================================================================================================================
  // The following methods support virtual memory caching of speed critical pattern group data.
  // These methods should only be used during pattern compile. They will be enabled by pattern
  // compiler, and disable when the pattern group (.cpg) file is written at the end of the load.
  //=================================================================================================================


  //-------------------------------------------------------------------------------------------------------
  // Returns the index into the CellTable hat contains the specified Cell. If the cell
  // does not exist in the CellTable -1 is returned. This method will read the CellID
  // from the CacheCellIDLoookup array if caching is enabled and the hash_code is
  // less than the CacheLookupSize, otherwise it will be read from the shared memory array.
  //-------------------------------------------------------------------------------------------------------
  int GetCellId(int pin, int hash_code);

  //-------------------------------------------------------------------------------------------------------
  // Remaps the Data in the CellLookup array for the new alias table size
  //-------------------------------------------------------------------------------------------------------
  void ChangeAliasTableSize();

  //-------------------------------------------------------------------------------------------------------
  // Returns the contents of the Cell, for the specified pin and cell_id. If
  // the either the pin or cell_id are invalid -1 will be returned. Upon success
  // 0 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int GetCellData (int pin, int cell_id, int& alias_id, int& wftref_id, int& usage);

  //-------------------------------------------------------------------------------------------------------
  // Returns the AliasID of the data partner for the specified aliasid. If a partner
  // does not exist the return value will be EVW_InvalidAlias.
  //-------------------------------------------------------------------------------------------------------
    int GetDataPartnerID (int aliasid, int the_pin) {return 0; }
  
  //-------------------------------------------------------------------------------------------------------
  // Decrements the usage count for the specified cell in the cell table. if
  // the usage count is 0 after decrementing the cell is removed from the table
  // and the cellid is freed for reuse.
  //-------------------------------------------------------------------------------------------------------
  int RemoveCell (int pin, int cellid, int usage);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  EVP_CellTable& GetCellTable() { return Cells; }

#if defined(PG_CACHE_ENABLED)

  //-------------------------------------------------------------------------------------------------------
  // Creates or modifies (if the cache has already been created) the CellIdLookup 
  // virtual memory cache.
  //-------------------------------------------------------------------------------------------------------
  void CreateCellIdLookupCache();

  //-------------------------------------------------------------------------------------------------------
  // Updates the contents of the the CellIdLookup virtual memory cache for the specified pin
  //-------------------------------------------------------------------------------------------------------
  void UpdateCellIdLookupCache(int pin);

  //-------------------------------------------------------------------------------------------------------
  // Enable virtual memory caching of pattern group data. This is only to be used when the
  // pattern compile is being done.
  //-------------------------------------------------------------------------------------------------------
  void EnableCache();

  //-------------------------------------------------------------------------------------------------------
  // Disable virtual memory caching of the pattern group data. This is called when all the 
  // pattern compiles are completed. It will remove clear the virual memory pointers and 
  // reset the cache flag so all subsiquent accesses use the shared memory objects.
  //-------------------------------------------------------------------------------------------------------
  void DisableCache();

#endif // defined(PG_CACHE_ENABLED)


  EV_Cpgid GetCpgid() const { return MyCpgid; }
  
  // ----------------------------------------------------------------------------------------
  // ----------------------------------------------------------------------------------------
  void SetCpgid(EV_Cpgid cpgid) { MyCpgid = cpgid; }



#if !defined(STAND_ALONE)

  //-------------------------------------------------------------------------
  // Returns the default alias id for the specified pin
  //-------------------------------------------------------------------------
  int GetDefaultAliasId(int pin);

  //-------------------------------------------------------------------------
  // Marks the Default AliasIds dirty to cause them to be recreated the
  // next execution of GetDefaultAliasIds();
  //-------------------------------------------------------------------------
  void SetDefaultAliasIdsDirty();

  //-------------------------------------------------------------------------------------------------------
  // Initialize the pattern group object for reading cell data from the .epf
  // file. This method resizes the CellTable, and CellIdLookup data members 
  // of the pattern group to prepare it to add cells from the .epf file.
  //-------------------------------------------------------------------------------------------------------
  void Initialize(int num_pins, EVP_TimesetLookupType ltsa_type = EVP_HomogeneousCards);


  //-------------------------------------------------------------------------------------------------------
  // Adds the specified Cell to the CellTable. If the cell already exists
  // its usage count will be incremented. The CellId is returned. (NOTE:
  // this version of AddCell is used when the cell table is created by
  // reading the .epf file.
  //-------------------------------------------------------------------------------------------------------
  int AddCell (int pin, int alias_id, int wftref_id, int usage, int patlvid);

  //-------------------------------------------------------------------------------------------------------
  // Increment the usage count for the specified cellid in the CellTable 
  // by the number specified by usage. (NOTE: this version of IncCellUsage
  // is used when the cell table is created by reading the .epf file.)
  //-------------------------------------------------------------------------------------------------------
  void IncCellUsage (int pin, int cellid, int usage, int patlvid);

  //-------------------------------------------------------------------------------------------------------
  // Decrements the usage count for the specified cell in the cell table. if
  // the usage count is 0 after decrementing the cell is removed from the table
  // and the cellid is freed for reuse.(NOTE: this version of RemoveCell is used 
  // when the cell table is created by reading the .epf file)
  //-------------------------------------------------------------------------------------------------------
  int RemoveCell (int pin, int cellid, int usage, int patlvid);

  //-------------------------------------------------------------------------------------------------------
  // displays the contents of the PatternGroup
  //-------------------------------------------------------------------------------------------------------
  virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent =0, const char* selector = NULL) const;

  
  //-------------------------------------------------------------------------------------------------------
  //  Returns TRUE/FALSE that tells wether the group was loaded from cache or not
  //-------------------------------------------------------------------------------------------------------
  int LoadedFromCache() const;  // inline
  
  
  //-------------------------------------------------------------------------------------------------------
  // This method adds the specified load variation to the list of load variations that are dependent
  // on this pattern group. This list is used to notify the load variations of changes in the pattern
  // group.  The return value of the method is the number of dependents (after this one is added).
  //-------------------------------------------------------------------------------------------------------
  int	AddDependent (const PatternLVPtr &load_var);
  
  //-------------------------------------------------------------------------------------------------------
  // This method removes the specified load variation from the list of dependents. The return value 
  // is the number of load variations that are dependent on this pattern group after this load variation
  // has been removed.
  //-------------------------------------------------------------------------------------------------------
  int RemoveDependent (const PatternLVPtr &load_var);
  
  //-------------------------------------------------------------------------------------------------------
  // Returns the number of load variations that are dependent on this pattern group
  //-------------------------------------------------------------------------------------------------------
  int GetNumDependents () const { return DependentLVs.LargestDefined() +1; }
  
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the specified Dependent PatternLV
  //-------------------------------------------------------------------------------------------------------
  const PatternLV* GetDependent(int index) const ;

  //-------------------------------------------------------------------------------------------------------
  // Returns pointer to the IntArray which contains the local to global vectorid array
  // for the specified exec mode.
  //-------------------------------------------------------------------------------------------------------
  IntArray* GetLVectorIdToVectorId(EVP_ExecutionMode exec_mode) { return LVectorIDtoVectorID[exec_mode].dref(); }


  //-------------------------------------------------------------------------------------------------------
  // Returns the number of PatSetups sharing this PatternGroup
  //-------------------------------------------------------------------------------------------------------
  int GetNumPatSetups() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the PatternSetup at this specfied location
  //-------------------------------------------------------------------------------------------------------
  const EVO_PatSetup *GetPatSetup(int setupIdx) const;

  //-------------------------------------------------------------------------------------------------------
  // Register a PatSetup with this object
  //-------------------------------------------------------------------------------------------------------
  void RegisterPatSetup(const EVO_PatSetup *setup);

  //-------------------------------------------------------------------------------------------------------
  // Unregister a PatSetup with this object
  //-------------------------------------------------------------------------------------------------------
  void UnregisterPatSetup(const EVO_PatSetup *setup);

  //----------------------------------------------------------------
  // Return an array of integers which contains the LTS Address mappings
  // for each cell for the specified pin. If the pin is invalid NULL
  // will be returned.
  //----------------------------------------------------------------
  unsigned8* GetLTSAddresses (int pin, int mode_index = 0,
			      EVP_ExecutionMode exec_mode = EVP_ExecuteNormal, 
			      boolean even_vector = TRUE,
			      int wftrefid = 0);

  //----------------------------------------------------------------
  // Return the LTS Address mappings for the specified pin and cellid
  // If either the pin or cellid is invalid  -1 will be returned.
  //----------------------------------------------------------------
  unsigned8 GetLTSAddress(int pin, int cellid, int mode_index  = 0,
			  EVP_ExecutionMode exec_mode = EVP_ExecuteNormal, 
			  boolean even_vector = TRUE,
			  int wftrefid = 0);

  //----------------------------------------------------------------
  // Return the LTS Address mappings for the specified pin and alias.
  // If either the pin or alias is invalid  -1 will be returned.This
  // is used for HFM patterns (MultiState).
  //----------------------------------------------------------------
  unsigned8 GetLTSAddress(int pin, char alias, EVP_ExecutionMode exec_mode);
  

  //----------------------------------------------------------------
  // Returns the time of the timset lookup
  //----------------------------------------------------------------
  EVP_TimesetLookupType GetLookupType() const;

  //----------------------------------------------------------------
  // Sets the value for the LTS Address mapping for the specified
  // pin and gwid. 
  //----------------------------------------------------------------
  //TBD::LRS void SetLTSAddress(int pin, int aliasgrpid, unsigned8 ltsa, EVP_ExecutionMode exec_mode);
 
  //----------------------------------------------------------------
  // Sets the value for the LTS Address mapping for the specified
  // pin and alias. This is used for HFM patterns (MultiState). 
  // This method is used for FX1 testers and Beyond to support 
  // differnt timesets per card mode for mixed card test heads.
  //----------------------------------------------------------------
  void SetLTSAddress(int pin, char alias, unsigned8 ltsa, EVP_ExecutionMode exec_mode, int site, unsigned32 site_bits = EVP_SiteBitsNotUsed);
  

  //----------------------------------------------------------------
  // Returns contents of the LTSAddressLookup for MultiState patterns.
  //----------------------------------------------------------------
  Word2dArray* GetMultiStateLTSAddressLookup(EVP_ExecutionMode exec_mode) const;


  //----------------------------------------------------------------
  // Returns a pointer to a 2d array (cellid by wftrefid) whose
  // contents is the LTSA for the odd address. This is only used by
  // Vx250 patterns.
  //----------------------------------------------------------------
  Byte2dArray* GetOddLTSAddresses(int pin);


  //-------------------------------------------------------------------------------------
  // Returns the number of groups which have the same timset for a pin. Each group is
  // is one or more sites which have the same timeset.  For the non-mixed card mode tester
  // there is one group which all the sites.
  //-------------------------------------------------------------------------------------
  int GetNumCardModeGroups (int pin) const;

  //-------------------------------------------------------------------------------------
  // Returns the mode type for the specified mode index. For mixed card testers the
  // timesets are store per mode group (a mode group is a set of sites that have the
  // same timing requirements). The mode index is a relative index into the mode group.
  // This method also returns the sites specified mode index. The sites variable contains
  // a a bit field of the sites used for the specified mode_index.  If Site 1 is used 
  // bit 1 will be set, etc.
  //-------------------------------------------------------------------------------------
  int GetCardModeType (int pin, int mode_index, unsigned32& sites) const;


  //-------------------------------------------------------------------------------------
  // Initialize all the lookup arrays for the next timing resolve and initializes
  // scan load information in the PatternLV objects.. This is called when the AdapterBoard 
  // is changed, because pins could change from 16ch mode to 32 ch mode in the new adapterboard 
  // and the timsetlookup needs to be recreated.
  //-------------------------------------------------------------------------------------
  void InitLTSAValues();

  //-------------------------------------------------------------------------------------------------------
  // Returns the HeaderID corresponding to the specified local header id.
  //-------------------------------------------------------------------------------------------------------
  EV_HeaderId GetHeaderID(int lheaderid);


  //====================================================================================
  // The following methods are used to access GCellids
  //====================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Returns the GCellId for the specified cellid (does not modify the usage count)
  //-------------------------------------------------------------------------------------------------------
  EVP_GCellID GetGCellid (int cellid);

  
  EVO_WFTable* GetDefaultsTable () const;
  


  // ========================================================================================
  // ========================================================================================
  //  The following functions are public but should only be used by PatternLV or its descendents
  // ========================================================================================
  // ========================================================================================

  // For loading, will check pattern group
  static boolean WritePatternGroups( void );


  //==========================================================================================
  // The following methods are used to support MultiState patterns
  //==========================================================================================

  // ----------------------------------------------------------------------------------------
  // Merges the UserPins in the pattern_group with the specified pgid. After this method
  // is executed, the pattern group will contain a union of its original pins and the
  // pins from the specified pgid. The union is only performed if the specified pins
  // are not in the pattern group. This segment can not have any pins that overlap with
  // any other segment in the group. Return status is 0 if the merge happened correctly,
  // and -1 if there are overlapping pins.
  // ----------------------------------------------------------------------------------------
  int MergeUserPins(EV_Pgid pins, int segmentid, char*& error_msg);


  // ----------------------------------------------------------------------------------------
  // Returns the Pgid for the user pins
  // ----------------------------------------------------------------------------------------
  EV_Pgid GetUserPins() const { return UserPins; }

  // ----------------------------------------------------------------------------------------
  // Disables Saving the SignalHeader list when the PatternGroup is saved.
  // Note: this should only be used for the LogicVision to enVision interface.
  // ----------------------------------------------------------------------------------------
  boolean  DisableSavingSignalHeaders() { return SaveSignalHeadersFlag = FALSE; }

  // ----------------------------------------------------------------------------------------
  // Enables Saving the SignalHeader list when the PatternGroup is saved.
  // Note: this should only be used for the LogicVision to enVision interface.
  // ----------------------------------------------------------------------------------------
  void EnableSavingSignalHeaders() { SaveSignalHeadersFlag = TRUE; }

  // ----------------------------------------------------------------------------------------
  // Returns TRUE if the PatternGroup should save the SignalHeader list when the
  // PatternGroup object is saved, and FALSE if the SignalHeader list should not
  // be saved.
  // ----------------------------------------------------------------------------------------
  boolean SaveSignalHeaders() { return SaveSignalHeadersFlag; }


  // waveform Tool sets dirty
  void SetGroupDirtyBits(int bits) { patGroupDirtyBits = patGroupDirtyBits | bits; }
  int  GetGroupDirtyBits() { return patGroupDirtyBits; }
  int  GroupDirtyBitSet(int bits) { return (patGroupDirtyBits & bits); }
  void ClearGroupDirtyBits(int bits) { patGroupDirtyBits = patGroupDirtyBits & (~bits); }

#else
  // ----------------------------------------------------------------------------------------
  // Returns the Pgid for the user pins
  // ----------------------------------------------------------------------------------------
  EV_Pgid GetUserPins() const { return PGPins; }

  // ----------------------------------------------------------------------------------------
  // ----------------------------------------------------------------------------------------
  void BeginDomainCompile(int domain_index, int domain_id);

  // ----------------------------------------------------------------------------------------
  // ----------------------------------------------------------------------------------------
  void AddDomain(int domain_index, int domain_id);
    
#endif // !defined(STAND_ALONE)


    //--------------------------------------------------------------------------
    // Returns the number of DataRatios for the specified domain index
    //--------------------------------------------------------------------------
    int GetNumDataRatios(int domain_index) const;

    //--------------------------------------------------------------------------
    // Returns the DataRatio for the speicifed domain index and data_ratio_index
    //--------------------------------------------------------------------------
    int GetDataRatio(int domain_index, int data_ratio_index) const;

    //--------------------------------------------------------------------------
    // Returns the unique DataRatio for the speicifed domain index
    //--------------------------------------------------------------------------
    std::vector<unsigned int> GetDataRatios(int domain_index) const;

    //--------------------------------------------------------------------------
    // Returns a vector of pgids which is the list of pins used by the data
    // ratio group for the specified domain and data_ratio_index.
    //--------------------------------------------------------------------------
    std::vector<int> GetDataRatioPins(int domain_index, int data_ratio_index);

    //--------------------------------------------------------------------------
    // Returns a vector of pgids which is the list of pins used by the
    // specified digital slice.
    //--------------------------------------------------------------------------
    std::vector<int> GetDigitalSlicePins(const UTLDigitalSlice& digSlice);

    //--------------------------------------------------------------------------
    // Returns a domain_id and data ratio representing the specified pin (pgid value).
    // Returns true if pin is used, false if not.
    bool GetPinContext(int pin, int &domain_id, int &data_ratio) const;
    
#if !defined(STAND_ALONE)

    //--------------------------------------------------------------------------
    // Returns a vector of digital slices
    //--------------------------------------------------------------------------
    vector<UTLDigitalSlice>& GetDigitalSliceArray() const;

    //--------------------------------------------------------------------------
    // Returns a PinML which contains  pins used by the data
    // ratio group for the specified domain and data_ratio.
    //--------------------------------------------------------------------------
    UTL::PinML GetDataRatioPinML(int domain_index, int data_ratio);

    //--------------------------------------------------------------------------
    // Returns a utl_HWAttr which contains hw attrs for all the pins that are
    // in the slice. This is used for filtering the iteration of slices.
    //--------------------------------------------------------------------------
    utl_HWAttr GetSlicePinAttrs(int domain_index, int data_ratio);

    int AllocateLocalExpr(const char *name1 = NULL, const char *name2 = NULL);
    Expr *GetLocalExpr(int handle);

#endif // !defined(STAND_ALONE)

    

    //--------------------------------------------------------------------------
    // Update the PinToSlice lookup data for this PatternGroup object
    //--------------------------------------------------------------------------
    void UpdatePinToSliceData();


    //--------------------------------------------------------------------------
    // Returns DataRatioIterator for th specified domain_index.
    //--------------------------------------------------------------------------
    EVP_DataRatioResolvedData* GetDataRatioResolvedData(int domain_index, bool pinAttr = false) const;


    //--------------------------------------------------------------------------
    //--------------------------------------------------------------------------
    int ValidateDataRatios(PatternLV* patlv, int domain_index, int num_pins, int* data_ratios) const;

    //--------------------------------------------------------------------------
    //--------------------------------------------------------------------------
    int SetDataRatios(IntArray& destDataRatios, int num_pins, int* data_ratios);

    //--------------------------------------------------------------------------
    //--------------------------------------------------------------------------
    int GetPinDataRatio(int pin) const;

    //--------------------------------------------------------------------------
    //--------------------------------------------------------------------------
    int UpdatePinUsage(const PatternLV* patlv, int domain_index, int num_pins, int* pin_usages);

    int GetNumDomains() const { int su = SegmentsUsed.LargestDefined() +1; return (su == 0) ? 1 : su; }

    //--------------------------------------------------------------------------
    // Retuns the DomainId of for the specified domain_index.
    // Valid value for domain_index: 0 <= domain_index < GetNumDomains()
    // Returns invalid DomainId of -1 for invalid domain_index.
    //--------------------------------------------------------------------------
    int GetDomainId(int domain_index) const;

    //--------------------------------------------------------------------------
    // Retuns the DomainIdx of for the specified domain_id.
    // Valid value for domain_id: 0 <= domain_id < GetNumDomains()
    // Returns invalid DomainIdx of -1 for invalid domain_id.
    //--------------------------------------------------------------------------
    int GetDomainIndex(int domain_id) const;

    //--------------------------------------------------------------------------
    // Returns the DomainRatio for the specified domain_index.
    // Valid value for domain_index: 0 <= domain_index < GetNumDomains()
    // Returns the number 1 upon any error
    int GetDomainRatio(int domain_index) const;

    //--------------------------------------------------------------------------
    // Returns the DomainRatio for the specified domain_index.
    // Valid value for domain_index: 0 <= domain_index < GetNumDomains()
    // Returns the number 1 upon any error
    int GetPeriodRatio(int domain_index) const;


    //--------------------------------------------------------------------------
    // Returns the DomainGroup name for the specfied domain_index.
    // Valid value for domain_index: 0 <= domain_index < GetNumDomains().
    // Returns "" on any error.
    const char* GetDomainGroupName(int domain_index) const;

    int GetNumDigitalSlices() const { return NumDigitalSlices; }

#if !defined(STAND_ALONE)

    //--------------------------------------------------------------------------
    // Returns the Domain name for the specfied domain_index.
    // Valid value for domain_index: 0 <= domain_index < GetNumDomains().
    // Returns "" on any error.
    const char* GetDomainName(int domain_index) const;

    void SubmitPerPinRequirements (int patSetupId, std::map <int, int> pgidToRequirementsIdMap);
    int GetPinRequirementsId (int pin); // get the requirements ID for the pin
    void ResolvePerPinRequirements(); // combine the requirements, if dirty
    void UnlockPerPinRequirements(); // allow the requirements IDs to be read

    //-------------------------------------------------------------------------------------------------------
    // Return a pointer to the PatternMap object associated with this namespace.
    //-------------------------------------------------------------------------------------------------------
    EVO_PatternMap* GetPatternMap();
#endif // !defined(STAND_ALONE)
    


  friend class PatternLV;
  friend class EVO_WFTable;
  friend class EVZ_GroupDataTranslator;
  friend class EVA_PatternVec;
  friend class EVP_DNT_PatternLV;
  friend class EVP_VX500_PatternLV;
  friend class EVP_VX4_PatternLV;
  friend class EVP_VX6_PatternLV;



protected:

  friend class CPGLocalWFTRefData;
  friend class WFTRefID;
  friend class UTLPatternGroup;

#if !defined(STAND_ALONE)



  //=========================================================================================================
  // The following methods Are used to Get/Create local WFTRefids
  //=========================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Returns the number of Local WftrefIds in the pattern group.
  //-------------------------------------------------------------------------------------------------------
  int GetNumWFTRefIDs() const;

  //-------------------------------------------------------------------------------------------------------
  // Return a pointer to the list of Global WFTRefIDS. This method is used by the
  // object that writes the wftrefids to the .cpg file.
  //-------------------------------------------------------------------------------------------------------
  int* GetWFTRefIDs() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the Glocal WFTRefid that is represented by local_wftrefid. If this is
  // no corresponding global id -1 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int GetGlobalWFTRefID(int local_wftrefid);

  //-------------------------------------------------------------------------------------------------------
  // Given the global WFTRefid, returns the local WFTRefid for this pattern group.
  // If the local id does not exist -1 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int FindLocalWFTRefID(int global_wftrefid);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  virtual void SetAncChange__vtl (BaseStatusObj *, const EVO_Status &, EVO_StatusData *);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  int GetDomainIndexForPgid(int pgid) const;

#endif // !defined(STAND_ALONE)




private:

  PerPinAliasMap                AliasMaps;
  IntArray                      DataRatioPerPin;        // DataRatio per pin, currenly only 1 domain so DataRatios are here.
  Int2dArray                    DataRatiosPerDomain;    // DataRatio per pin for each domain (DataRatio == 0 if pin is not used in domain);
  IntArray                      DigitalTypeUsagePerPin; // Merged Pin usages from all the patterns in the PatternGroup
  EVP_CellTable                 Cells;                  // Contains the pattern cells (one cell per unique alias/wftref (per pin)
  Word2dArray                   CellIdLookup;           // contains lookup matrix per pin to get the cellid given the wftrefid and alias id.
  int                           AliasTableSize;         // current size of the alias table

  EV_HeaderIdArray 		Headers;                // Array of signal headers used by this group
  IntArray 			HeaderUsageCounts;      // Usage counts for signal headers

  Int2dArray                    m_pSelIdArray;               // PSELId identifiers indexed by domain id
  IntArray                      m_pSelTransactionCount;      // number of changes to the PSELId fields in the vector, indexed by domain id
  IntArray                      m_pSelLastTransactionCount;  // last time number of changes to the PSELId fields in the vector, indexed by domain id
  EV_Cpgid                      MyCpgid;                        // Cpgid of this pattern group.

#if defined(STAND_ALONE)
  EV_Pgid                       PGPins;                   

#else
  ExprPtr 			PinExpr;
  PatternLVArray 		DependentLVs;

  EVO_PatSetupArray 		PatSetups;			// Array of PatSetup objects that share this PatternGroup

  // The following data members are used to provide a quick lookup of the cellid (per pin)
  // given the aliasid and the wftrefid. This is done by creating a hash code = aliasid + wftrefid*AliasTableSize
  // The contents of that location for the pin will contain the cellid for that wftref, aliasid pair

  IntArray          CellIDToGCellID;                        // fast lookup of GCellID given the Cellid (only for Vx125 mode gcells)

  // The following is used to translate between LocalWFTRefids and GlobalWFTRefids.
  IntArray         LWftrefToGWftref;

  // The following is used to translate between LocalVectorIDs and GlobalVectorIDs.
  IntArrayPtr 	LVectorIDtoVectorID[EVP_END_EXECUTE_MODE]; 
  IntArrayPtr        LVectorIDUsages[EVP_END_EXECUTE_MODE];

  EV_Pgid           UserPins;
  int     patGroupDirtyBits;              // waveform Tool sets dirty

#endif // defined(STAND_ALONE)

#if defined(PG_CACHE_ENABLED)
  // The following data members are used to support caching of the CellIdLookup Data.

  int               Cache;              // true if the data is being cached by the pattern group 
  int               CacheNumPins;
  int*              CachedLookupSize;    // size of cache lookup array for each pin
  int16**           CachedCellIdLookup;  // virtual memory pointers to cellid lookup array.

#endif // defined(PG_CACHE_ENABLED)

  IntArray          SegmentsUsed;
  int               SaveSignalHeadersFlag; // flag tell the PatternGroup object whether it should save
                                           // the signalheaders when the pattern group is saved.
                                           // This should only be used for the LogicVision interface.


   // Per-pin requirements ID structures - these are used by drivers for master/slave associations
   Int2dArray m_perSetupPerPinRequirementsId; // Submitted requirements from the PatternSetups. First index is the
                                        // PatternSetup ID. Second index is the pgid. Data is the requirements ID;
   IntArray m_perPinRequirementsId;     // combined requirements ID from all PatternSetups.
   bool m_perPinRequirementsDirty;      // true if requirements have changed and not yet been resolved
   bool m_perPinRequirementsLocked;     // prevents the per-pin IDs from being read before all requirements are
                                        // submitted.
   int m_perPinRequirementsTC;          // Transaction count for per-pin requirements
   int             NumDigitalSlices;    // Identifies total number of unique digital slices (DomainId, DataRatio) combination
   IntArray        PinToSliceInfo;	// Indexed by pin PGID, lower 16 is DomainID, upper 16 is DataRatio, -1 if not valid
   ExprShallowArray AllocExprs;		// Array of expressions for Model Support to provide Expression allocation services

  // Domain defintion data
  ShmStringArray          DomainNames;
  IntArray                DomainRatios;
  // DomainGroup Defintion data
  ShmStringArray          DomainGroupNames;           // Names of DomainGroups
  IntArray                DomainGroupPeriodRatios;    // PeriodRatios for DomainGroups
  Int2dArray              DomainGroupDomainIndexes;   // Array of Domains per domain group stored as the index to the Domain


  // Namespace is named using the <namespace>__pg so that the PatSetup name can be used as the Namespace
  // name. The GetDisplayName__vtl virtual method returns the true Namespace name.
  const char *GetDisplayName__vtl() const;

  // To remove warning EVP_PatternGroup::GetHeaderId hides the
  // function EV_PWTBase::GetHeaderId(int, int).
  EV_HeaderId GetHeaderId(int , int ){ EV_ASSERT0(FALSE ,"Method not defined"); return EVP_NULL_HEADER_ID;  } 


  // ========================================================================================
  // ========================================================================================
  //  The following methods are use by PatternLV to get the information required to write
  //  the .epf file.
  // ========================================================================================
  // ========================================================================================


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  EV_HeaderIdArray& GetHeaderIdList() { return Headers; }
  
  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  IntArray& GetHeaderIdUsageCounts() { return HeaderUsageCounts; }


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  Word2dArray& GetCellIdLookup() { return CellIdLookup; }

  


};

#ifdef EVP_DO_PatternGroup_INLINES
inline int  EVP_PatternGroup::GetColorID(int, int) {  return  0;}
inline int  EVP_PatternGroup::GetColorID(int aliasid, int the_pin) const { return 0;}

inline int  EVP_PatternGroup::GetNumCells(int the_pin) { return Cells.GetNumCells(the_pin); }

inline int  EVP_PatternGroup::GetCellData (int the_pin, int cell_id, int& aliasid, int& wftrefid, int& usage) {  return Cells.GetCellData(the_pin, cell_id, aliasid, wftrefid, usage); }


inline int EVP_PatternGroup::HeaderValid(const EV_HeaderId& header_id)
{
  return !(Headers.FindValue(header_id) == -1);
}


#if defined(STAND_ALONE) 

#if (defined(PG_CACHE_ENABLED) == FALSE)

inline int EVP_PatternGroup::GetCellId(int the_pin, int hash_code) {return CellIdLookup[the_pin][hash_code];}


#endif // defined(PG_CACHE_ENABLED) == FALSE)

#else
inline EV_HeaderId EVP_PatternGroup::GetHeaderID(int lheaderid) {  return Headers[lheaderid]; }
inline int EVP_PatternGroup::GetNumWFTRefIDs() const { return LWftrefToGWftref.LargestDefined() +1; }
inline int* EVP_PatternGroup::GetWFTRefIDs() const { return LWftrefToGWftref.GetArray(); }
inline int EVP_PatternGroup::GetGlobalWFTRefID(int local_wftrefid) {  return LWftrefToGWftref[local_wftrefid];}
inline int EVP_PatternGroup::FindLocalWFTRefID(int global_wftrefid) {  return LWftrefToGWftref.FindValue(global_wftrefid);}

// UDIO temporay API's need to be removed when the WFCompiler code is removed that calls them.

inline unsigned8* EVP_PatternGroup::GetLTSAddresses (int , int, EVP_ExecutionMode, boolean, int) { return NULL; }
inline Byte2dArray* EVP_PatternGroup::GetOddLTSAddresses (int) { return NULL; }
inline unsigned8 EVP_PatternGroup::GetLTSAddress(int, int, int, EVP_ExecutionMode, boolean, int) { return 0; }
inline unsigned8 EVP_PatternGroup::GetLTSAddress(int, char, EVP_ExecutionMode) { return 0; }
inline Word2dArray* EVP_PatternGroup::GetMultiStateLTSAddressLookup(EVP_ExecutionMode) const { return NULL; }
inline int EVP_PatternGroup:: GetNumCardModeGroups (int) const { return 0; }
inline int EVP_PatternGroup::GetCardModeType (int, int, unsigned32&) const { return 0; }
inline int EVP_PatternGroup::GetDefaultAliasId(int pin) { return Cells.GetDefaultAliasId(pin); }
inline void EVP_PatternGroup::SetDefaultAliasIdsDirty() { Cells.SetDefaultAliasIdsDirty(); }

#endif // !defined(STAND_ALONE)

#if defined(PG_CACHE_ENABLED)

// The following are inlines for STAND_ALONE compile only, Caching is always 
// enabled for stand alone compile, thus we don't have to check to see if
// it is enabled to access the cache data.  This is being done to make the 
// STAND_ALONE compiler be as fast as possible.
#if defined(STAND_ALONE) 
inline int EVP_PatternGroup::GetCellId(int the_pin, int hash_code)
{
  if (hash_code < CachedLookupSize[the_pin]) return CachedCellIdLookup[the_pin][hash_code]; 
  else
    { int cellid = CellIdLookup[the_pin][hash_code]; UpdateCellIdLookupCache(the_pin); return cellid; }
}

#else
inline int EVP_PatternGroup::GetCellId(int the_pin, int hash_code)
{
  if (Cache == TRUE && hash_code < CachedLookupSize[the_pin]) return CachedCellIdLookup[the_pin][hash_code]; 
  else
    { int cellid = CellIdLookup[the_pin][hash_code]; if (Cache) UpdateCellIdLookupCache(the_pin); return cellid; }
}
#endif // defined(STAND_ALONE) 

#endif // defined(PG_CACHE_ENABLED)


#endif //  EVP_DO_PatternGroup_INLINES




//==========================================================================
// This class is used to read and write the PatternGroup WFTRef Table to the 
// .epf file  It is used for Fusion testers.  
//==========================================================================
class WFTRefTableData : public EVf_Section {

public:

  //------------------------------------------------------------------------
  // Constructor for Writing the Local WFTRef table object (STAND_ALONE Compiler)
  // File Format : epf
  //------------------------------------------------------------------------
  WFTRefTableData(const EVD_SymbolLookup* table); 

  //------------------------------------------------------------------------
  // Constructor for Writing the Local WFTRef table object (enVision runtime)
  // File Format : epf
  //------------------------------------------------------------------------
  WFTRefTableData(const IntArray* local_ids, const EVD_SymbolLookup* table); 

  //------------------------------------------------------------------------
  // Constructor for Writing the Local WFTRef table object (enVision runtime)
  // File Format : .cpg
  //------------------------------------------------------------------------
  WFTRefTableData(const IntArray* local_ids, EVP_PatternGroup* pg); 

  //------------------------------------------------------------------------
  // Constructor for Reading the Local WFTRef table object (enVision runtime)
  // File Format : epf
  //------------------------------------------------------------------------
  WFTRefTableData(IntArray* local_ids, EVD_SymbolLookup* table); 

  //------------------------------------------------------------------------
  // Constructor for Reading the Local WFTRef table object (enVision runtime)
  // File Format : cpg
  //------------------------------------------------------------------------
  WFTRefTableData(IntArray* local_ids,  EVP_PatternGroup* pg); 

  //------------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------------
  ~WFTRefTableData (); 

  //------------------------------------------------------------------------
  // Reads the data from the .cpg file into the wftref table object (passed in
  // via the constructor).  Returns number of bytes read (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexRead(); 

  //------------------------------------------------------------------------
  // Writes the data in the wftref table object (passed in via the constructor)
  // to the .cpg file. Returns the number of bytes that were written.
  // (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexWrite(); 


  //------------------------------------------------------------------------
  // Displays the contens of the wftref table object.
  //------------------------------------------------------------------------
  void DebugDump(FILE *file=stderr, unsigned int indent=0) const; 

  //------------------------------------------------------------------------
  // Returns a string which contains the name of the object.
  //------------------------------------------------------------------------
  const char* Id() const; 
  
private:

  EVD_SymbolLookup* wftref_table;
  IntArray*        local_to_global_id;
  int               write_stand_alone_data;
  EVP_PatternGroup* group;
  
  //------------------------------------------------------------------------
  // Disable the copy constructor
  //------------------------------------------------------------------------
  WFTRefTableData(const WFTRefTableData &obj);
  
  //------------------------------------------------------------------------
  // Disable the operator= function
  //------------------------------------------------------------------------
  WFTRefTableData &operator=(const WFTRefTableData &obj);
  
};



//==========================================================================
// This class is used to read and write the PatternGroup CellTable to the 
// .efp file  It is used for Fusion testers
//==========================================================================
class CellTableData : public EVf_Section {

public:

  //------------------------------------------------------------------------
  // Constructor used for writing data to the .epf file (STAND_ALONE)
  //------------------------------------------------------------------------
  CellTableData(EV_Pgid pins, 
		const EVP_CellTable* cell_table, 
		const EVP_PatternGroup* group); 

#if !defined(STAND_ALONE)
  //------------------------------------------------------------------------
  // Constructor used for Read/Write data to the epf file (runtime)
  //------------------------------------------------------------------------
  CellTableData(EV_Pgid pins,
		const IntArray* wftref_local_to_global,
		const Int2dArray* local_id_to_global_id, 
		int patlvid,
		const EVP_PatternGroup* group,
		const EVP_CellTable* cell_table,
		int domainId);


#endif // !defined(STAND_ALONE)

  //------------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------------
  ~CellTableData (); 

  //------------------------------------------------------------------------
  // Reads the data from the .cpg file into the CellTable object (passed in
  // via the constructor).  Returns number of bytes read (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexRead(); 

  //------------------------------------------------------------------------
  // Writes the data in the CellTable object (passed in via the constructor)
  // to the .cpg file. Returns the number of bytes that were written.
  // (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexWrite(); 


  //------------------------------------------------------------------------
  // Displays the contens of the CellTable object.
  //------------------------------------------------------------------------
  void DebugDump(FILE *file=stderr, unsigned int indent=0) const; 

  //------------------------------------------------------------------------
  // Returns a string which contains the name of the object.
  //------------------------------------------------------------------------
  const char* Id() const; 
  
private:
  EV_Pgid           Pins;
  int               PatLVId;
  EVP_CellTable*    CellTable;
  int               WriteStandAlone;
  Int2dArray*      LocalIdToGlobalId;
  IntArray*        WFTRefLocalToGlobal;
  EVP_PatternGroup* Group;
  int               DomainId;
  
  //------------------------------------------------------------------------
  // Disable the copy constructor
  //------------------------------------------------------------------------
  CellTableData(const CellTableData &obj);
  
  //------------------------------------------------------------------------
  // Disable the operator= function
  //------------------------------------------------------------------------
  CellTableData &operator=(const CellTableData &obj);
  
};


class EVP_NameSpaceDatanManager{
   public:
        ~EVP_NameSpaceDatanManager();

        // returns singleton instance
        static EVP_NameSpaceDatanManager * Instance(); 

        // get PatternExec instance for pId, or create one if necessary
        EVP_DataRatioResolvedData* GetDataRatioResolvedData(int cpgid, int domain_index);
        int GetNumDomains(int cpgid) const;
        void RemoveResolvedDataRatios(int cpgid);

   private:
        EVP_NameSpaceDatanManager();

        static EVP_NameSpaceDatanManager * m_instance;
        std::vector <std::vector<EVP_DataRatioResolvedData*> > DataRatioData;
};




// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
