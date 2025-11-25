
#ifndef PATTERNLV_HXX
#define PATTERNLV_HXX
/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      PatternLV.hxx

   Created:
      3/11/93

   Purpose:
      Definition of the 4gl PatternLV object.  This object contains the 
       TesterSpecific parts of the pattern. The load varition consists of a 
       pointer to the work space object, the load variation name, the pattern
       type, the load location and a back pointer to the pattern TIPattern.

   History:
      3/10/93     GLT   - Created
      10/8/96     GLT   - Modified to make this be the base class for tester
                          specific pattern information.
      4/28/97     HFZ   - Added functions declarations for setting and obtaining 
                          physical load addresses
                        - Removed the in-line SetPID function.  SetPID was expanded
                          for the pattern location report requirments and is now
                          located in PatterLV_Loader.cxx
			
      7/25/97     GLT   - Moved D50 Specific pattern methods and data into D50_PatternLV.hxx
                        - Removed D100 and MM pattern method and data.
     02/16/98     vas   - Added member functions to incrementally load "dirty pins" (SPR LTXtr13916)
     03/12/98     vas   - Revised function declaration for LoadPatternFromWS() (SPR LTXtr15271)
     10/08/98     GLT   - Modified to Add the TranslateMicroInstr method to support Vx250 APG.
     01/04/2000   GLT     Modified to remove unused code in preparation for stand alone compiler.

 ***************************************************************************/

enum EV_TranslationState {
  LV_TranslationNeeded,
  LV_TranslationInProgress,
  LV_TranslationDone
};

enum EV_TranslationStatus {
  LV_TranslationUnused = -500,
  LV_TranslationError = -1,
  LV_TranslationOk  = 0
};

enum UTLPatVecFields {
    UTLPatLABEL,
    UTLPatVECTOR,
    UTLPatDSP,
    UTLPatCOMMENT,
    UTLPatCOMMENT_BEFORE,
    UTLPatCOMMENT_AFTER,
    UTLPatSYNC,
    UTLPatWFREF,
    UTLPatMICRO,
    UTLPatLAST
};

// This enum has the same values as PatDataField in PatBuf.hxx from pattern_motif
// These values need to be the same for search/replace.
enum UTLPatVecSearchFields {
    UTLSearchPatLABEL = 1,
    UTLSearchPatWFREF =3, 
    UTLSearchPatMICRO =4,
    UTLSearchPatDSP =5,
    UTLSearchPatSYNC =6, 
    UTLSearchPatCOMMENT =7,
    UTLSearchPatCOMMENT_BEFORE =8,
    UTLSearchPatCOMMENT_AFTER =9,
    UTLSearchPatVECTOR = 10,
    UTLSearchPatAllFields = 11,
    UTLSearchPatLAST
};



enum UTLPatReplaceMode {
    UTLPatReplaceNone,
    UTLPatReplaceOne,
    UTLPatReplaceAll,
};




#define EVP_GenericSelectDPM 4095


#if defined(STAND_ALONE)		 
#define NEW_BASESYM_OBJECT new
#define NEW_BASESHARED_OBJECT new
#define NEW_BASETYPED_OBJECT new
#else
#define NEW_BASESYM_OBJECT new(BASE_SYMBOL_SHMINFO)
#define NEW_BASESHARED_OBJECT new(BASE_SHMINFO)
#define NEW_BASETYPED_OBJECT new(BASE_TYPED_SHMINFO)
#endif

#define EVP_GenericPatCpmIndex 0
#define EVP_GenericPatDpmIndex 1

#include <stdio.h>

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

#if !defined(PATTERNGROUPSUPPORT_HXX)
#include <PatternGroupSupport.hxx>
#endif

#include <string_typedefs.hxx>

#define SAC_CELL_SCAN_FLAG 0x00000008
#define SAC_GCELL_TYPE_MASK 0x0000000F
#define SAC_CELL_MASK 0xFFFFFFF0

 

#else
// The object is to be build for use in shared memoryw


#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif


#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

#ifndef BASE_STATUS_HXX
#include <BaseStatusObj.hxx>
#endif

#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif

#ifndef TESTPROG_HXX
#include <TestProg.hxx>
#endif

#ifndef WAVEFORMTABLE_HXX
#include <WaveformTable.hxx>
#endif


#ifndef STATUSDATA_HXX
#include <StatusData.hxx>
#endif


#ifndef WFTID_HXX
#include <WFTid.hxx>
#endif


#ifndef EVP_IDLOOKUP_HXX
#include <EVP_IdLookup.hxx>
#endif

#ifndef STSUPPORT_HXX
#include <STSupport.hxx>
#endif


#include <PrimitiveArrays.hxx>


#endif // defined(STAND_ALONE)

#ifndef CPGID_HXX
#include <Cpgid.hxx>
#endif


#include <dev/UTLCommonPatTypes.h>
#include <dev/UTLPatternSupport.h>
#include "include/dev/UTL_BaseWrapper.h"

#ifndef MICRO_INST_PARSER_HXX
#include "MicroInstParser.hxx"
#endif


#ifndef _char_list_hxx_
#include <char_list.hxx>
#include <stdlib.h>
#include <string.h>
#endif

#ifndef WSVECTOR_DATA_STORAGE_HXX
#include <WSVectorDataStorage.hxx>
#endif

#ifndef PWT_BASE_HXX
#include <PWTBase.hxx>
#endif

#ifndef SIGNAL_HEADER_HXX
#include <SignalHeader.hxx>
#endif

#ifndef PATTERNLV_LABELS_HXX
#include <PatternLV_Labels.hxx>
#endif

#ifndef PATTERNLV_MICRO_INST_TABLE_HXX
#include <PatternLV_MicroInstTable.hxx>
#endif

#ifndef PATTERNLV_SUPPORT_HXX
#include <PatternLV_Support.hxx>
#endif

#ifndef SEG_LOOKUP_HXX
#include <EVP_SegLookup.hxx>
#endif


#if !defined(EVO_ALIASMAP_HXX)
#include <EVO_AliasMap.hxx>
#endif

#if !defined(DSPCONTROLREFID_HXX)
#include <DspControlRefId.hxx>
#endif




#include <array_typedefs.hxx>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>
#include <set>
#include <vector>

const int MAX_VECTOR_STR_SIZE = EV_MAX_POSSIBLE_TESTER_PINS * 4;


// This enumeration is used to determine which field to search.

enum ev_FindInField {
  ev_FindFieldLabel = 1,
  ev_FindFieldUInst,
  ev_FindFieldLast
};


// This enumeration defines the file format of the pattern file. It is
// used to switch the pattern object between reading/writing flex/cpg
// format or epf format files. It is enabled by the LTX_PAT_FORMAT 
// environment variable.
enum EVP_PatFileFormat { 
  EVP_FlexCPG,
  EVP_EPF
};

#define PatFileFormatName    "PATTERN_FORMAT"
#define PatFileFormatFCName  "FlexCpg"
#define PatFileFormatEPFName "EPF"
#define PatLVGenericToc 10000
#define EVP_GenericSelctDPM 4095

#define EVP_SEC_ALIAS_MAP_NAME 0
#define EVP_SEC_MEM_DESC 1
#define EVP_SEC_COMMENT 2
#define EVP_SEC_PIN_LIST 3
#define EVP_SEC_SCAN_WS 0
char const *const DefSubsetPinsName = "DefSubsetPins"; 


// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
//  The Following Classe EVP_CachedWFTData is used to speed up the pattern
//  compilation process. It contains the PSIndex and Data information that
//  corresponds to each alias character that is used by The test program.
//  This data is created by when the OpenSession method is called.
// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

enum EVP_CompileCacheDataMode {
  EVP_OneDataBit,
  EVP_ThreeDataBits
};

// This enum is used for returning the status of 
// patternLV::AliasToLTSALookup()
enum EV_LTSALookupStatus {
  LV_ExecErr,
  LV_ParamErr,
  LV_NumAliasErr,
  LV_InValidPattMode,
  LV_InValidCell,
  LV_InValidAlias,
  LV_NumVecsErr,
  LV_LookupPass
};




enum LVGlobalFileDirtyBits {
  LV_GlobalDirtyBitsClear     = 0x0,
  LV_CPGNameDirty             = 0x1,
  LV_WFTIDsDirty              = 0x2,
  LV_LabelTableDirty          = 0x4,
  LV_MicroInstTableDirty      = 0x8,
  LV_MicroInstRefTableDirty   = 0x10,
  LV_PinTypesDirty            = 0x20,
  LV_WFTransitInfoDirty       = 0x40,
  LV_PatternAddrXrefDirty     = 0x80,
  LV_MemoryDescDirty          = 0x100,
  LV_PatternCommentDirty      = 0x200,
  LV_PatternDefaultsDirty     = 0x400,
  LV_WFTRefsDirty             = 0x800,
  LV_SignalHeadersDirty       = 0x1000,
  LV_CellTableDirty           = 0x2000,
  LV_VectorIdsDirty           = 0x4000,
  LV_PinListDirty             = 0x8000,
  LV_PatternEVOXrefDirty      = 0x10000,
  LV_SegmentLookupDirty       = 0x20000,
  LV_BackgroundVectorDirty    = 0x40000,
  LV_MSAliasIDLookupDirty     = 0x80000, // FIXME
  LV_SyncRefUsagesDirty       = 0x80000,
  LV_TranslationDirty         = 0x100000,
  LV_FLMLookupDataDirty       = 0x400000,
  LV_GenericXrefDirty         = 0x1000000,
  LV_PinReferencesDirty      = 0x2000000,
  LV_PatternMapSaveRequested  = 0x4000000,
  LV_SubrRefDirty             = 0x10000000,
  LV_SubrDefDirty             = 0x20000000,
  LV_PSELIDsDirty             = 0x40000000,
  LV_DirIDsDirty              = 0x80000000,

  LV_StandAloneDirty = LV_PinTypesDirty | LV_WFTIDsDirty | LV_WFTransitInfoDirty | LV_WFTRefsDirty | 
                       LV_SignalHeadersDirty | LV_CellTableDirty | LV_VectorIdsDirty | LV_PinListDirty |
                       LV_PatternEVOXrefDirty | LV_SegmentLookupDirty | LV_PatternCommentDirty |
                       LV_SyncRefUsagesDirty |  LV_PSELIDsDirty | LV_DirIDsDirty
};




#define MICRO_ID_NOP        0x7FFF
#define MICRO_ID_SHD        0x7FFE
#define MICRO_ID_RPT        0x7FFD
#define MICRO_ID_RPTP       0x7FFC
#define MICRO_ID_RPT_DPM    0x7FFB
#define MICRO_ID_RPT_MATCH  0x7FFA
#define MICRO_ID_RPTP_DPM   0x7FF9
#define MICRO_ID_RPTP_MATCH 0x7FF8
#define MICRO_ID_LAST       0x7FF8


union micro_instr_id {
  int data;
  struct id_data{
      unsigned int repeat_count:16;
      unsigned inst_id:15;
      unsigned is_const:1;     // flag for indicating a constant RPT was specified
			       // flag is also set for non "other" instructions above to preserve compatibility

  } id;
};


class EVO_TIPattern;                                  // forward reference
class EVA_PatternVec;                                 // forward reference
class EVP_PatRefReqTable;

struct eve_pat_scan_data;


class BaseTranslation;
class WFTRefID;
class TriggerRefId;


// Status codes for pattern errors
#define EVP_PatternStatusOK 0
#define EVP_PatternStatusTransError -500

// Arguments for DisplayCorruptFileError(int)
#define EVP_CorruptFileContinue (0)
#define EVP_CorruptFileKill     (1)

// MSDI Pattern mode flags
#define EVP_Msdi_non_generic 0x80000000
#define EVP_Msdi_generic_cpm 0x40000000
#define EVP_Msdi_comp_mode_mask 0x3FFFFFFF


enum EVP_ScanBinaryType {
  EVP_LegacyScanBinary,
  EVP_SeaOfScanBinary,
  EVP_BothBinaries,
  EVP_NoScanBinary
};


// Used for distinguishing UODXref table data
enum RecurseType {
    Subr_Recurse = 0,
    Loop_Recurse = 1,
    Main_Recurse = 2,
    Match_Recurse = 3
};


enum EVP_VecType {
    EVP_VecBackground,
    EVP_VecDefault,
    EVP_VecPattern
};

/****************************************************************************
                               PatternLV Class
    ****************************************************************************/
class PatternLV : public BaseStatusObj  {
public:

  union PatternLVFlags {
    unsigned32 all;
    struct patlv_flags {
      BITFIELD30
      (
       unsigned32 SourceLV:1,                 // TRUE -> if the this load variation is the source lv for a translation
       unsigned32 Translated_LV:1,            // TRUE -> if this load variation is dependent on another lv.
       unsigned32 ScanPattern:2,              // TRUE if this pattern is s scan pattern
       unsigned32 using_default_vec:1,        // TRUE, this pattern uses the default vector 
       unsigned32 MicroInstTableUsed:1,       // TRUE if the micro instruction table is used for this LV 
       unsigned32 ReferenceTableUsed:1,       // TRUE if the reference table is used in this load variation
       unsigned32 FirstVector:1,              // True -> this is the first vector being compiled in this pattern (used for cell transitions)
       unsigned32 VectorContainsScanPins:1,   // TRUE -> the current vector contains scan pins (only valid during vector operations).
       unsigned32 ScanControlPat:1,           // TRUE if this pattern is a scan control pattern.
       unsigned32 no_cache:1,                 // disables using cache pointers for ws_ptr and pattern_group
       unsigned32 ContainsExternalLabel:1,    // TRUE, if pattern contains a label used by another pattern.
       unsigned32 OverlayedPat:1,             // This pattern is an overlayed pattern
       unsigned32 CacheDecompileData:1,       // Temp flag, True if caching data to speed up pattern decompile.
       unsigned32 NewEvoTranslation:1,        // True -> LV is being translated from changes in the .evo file
       unsigned32 DspSendDirtyFlag:1,         // True -> dps send data is dirty needs reload.
       unsigned32 EditSupportPagedIn:1,       // TRUE if the edit support data has been paged in (usage counts for patrefreq)
       unsigned32 SpareFlag1:1,               // spare flag
       unsigned32 GenericCPMPat:1,            // TRUE if the pattern is a user CPM pattern, that will be created as Generic forced to CPM
       unsigned32 ContainsPiplelineInstrs:1,  // TRUE if pattern contains RPT Pipeline instructions (SendPipeline or MatchPipeline).
       unsigned32 ScanBinaryType:2,           // Enum for types of scan patterns contained in epf (EVP_Legacy, EVP_SeaOfScan, EVP_Both).
       unsigned32 ContainsInvalidVectors:1,   // TRUE if the pattern contains invalid vectors
       unsigned32 DataRatioAliasesDiffer:1,   // TRUE if aliases differ on a pin between the elements for the data ratio.
       unsigned32 EnableGWIDs:1,              // TRUE compile time flag for supporting GWIDs.
       unsigned32 UseIndirectData:1,          // TRUE pattern data is stored in IndirectData objects.
       unsigned32 TranslateVectorAliases:1,   // TRUE if vector aliases need translation
       unsigned32 EnablePSELIds:1,            // TRUE compile time flag for supporting PSELIds.
       unsigned32 EnableDirIds:1,             // TRUE compile time flag for supporting PSELIds.
       unsigned32 ContainsMSPGInst:1,         // TRUE if the pattern contains a MSPG instruction.
       unsigned32 RemoveMicroInstCache:1,     // TRUE micro inst cache for translation is dirty remove it before translation 
       unsigned32 ContainsMultipleSlices:1    // TRUE if the pattern contains more that one slice.
       )
	} p;
    

    void Init() { all = 0; p.no_cache = 1; p.FirstVector = 1; p.DspSendDirtyFlag = 1; p.EnableGWIDs = 0; }
  };
  

    void SetRemoveMicroCacheFlag(bool flag) { Flags.p.RemoveMicroInstCache = flag; }
    bool GetRemoveMicroCacheFlag() const { return Flags.p.RemoveMicroInstCache; }

  //=======================================================================================================
  //=======================================================================================================
  // Initialization Methods
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // constructor to create a new load variation object with defalut data (no labels, no wtfids, etc)
  //-------------------------------------------------------------------------------------------------------
  PatternLV( EV_PatternType pattern_type,
	     const BaseSymbolPtr &back_ptr,
	     int segment_index,
	     int cpgid_value,
	     EVf_OpenMode file_mode);
    
#if !defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // contructor to create a load variation that loads itself from the flex file
  //-------------------------------------------------------------------------------------------------------
  PatternLV( EV_PatternType pattern_type,
	     int size,
	     int count,
	     const BaseSymbolPtr &back_ptr,
	     int domain_index,
	     int cpgid_value,
	     int rec_instance,
	     EVf_OpenMode file_mode,
	     int& file_load_status);

#endif // defined(STAND_ALONE)


#if defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // destructor for the PatternLV object
  //-------------------------------------------------------------------------------------------------------
  ~PatternLV();
#endif // !defined(STAND_ALONE)



  int GetSegmentId() const { return SegmentId; }

  void SetSegmentId(int segid) { SegmentId = segid; }

  int GetDomainId() const { return SegmentId; }

  //-------------------------------------------------------------------------------------------------------
  // Returns the name of the Domain for the PatternLV object.
  //-------------------------------------------------------------------------------------------------------
  const char* GetDomainName() const;

  void SetDomainId(int segid) { SegmentId = segid; }


  //-------------------------------------------------------------------------------------------------------
  // Define the pins that are used in this pattern. The header_array input parameter specifies 
  // the set of pins that when merged together comprise the pins used by the pattern group. 
  // This method is only valid when you initially
  // create a common pattern group (if the load variation is based an existing common pattern
  // group -1 will be returned. The value 0 is returned on successful completion.
  //-------------------------------------------------------------------------------------------------------
  int DefinePins (int segment_index, const EV_HeaderId* header_ids, int num_headers);

  //-------------------------------------------------------------------------------------------------------
  // Define the pins that are used in translated patternlv. 
  //-------------------------------------------------------------------------------------------------------
  void DefinePins (std::vector<int>& patPins);
  //-------------------------------------------------------------------------------------------------------
  // Returns the Number of SignalHeaders defined for this pattern. There must be at least
  // one SignalHeader defined. For Generic patterns this is defined via the PinList
  // directive.
  //-------------------------------------------------------------------------------------------------------
  int GetNumSignalHeadersDefined() const;


  //-------------------------------------------------------------------------------------------------------
  // Returns the index SignalHeaderId defined for this pattern.
  // For generic patterns this is defined via the PinList and SubsetPins and Scan directive.
  //-------------------------------------------------------------------------------------------------------
  EV_HeaderId GetSignalHeadersId(const int header_index) const;

  //-------------------------------------------------------------------------------------------------------
  // Creates the work space  for this load variation. The ws_mode parameter specifies the mode that the
  // work space should run in. 
  //-------------------------------------------------------------------------------------------------------
  int OpenSession(int ws_mode = EV_WS_RANDOM, 
		  int removable = TRUE, 
		  int disable_cache_pointers = FALSE,
		  bool instr_specific = false);

//-------------------------------------------------------------------------------------------------------
// Creates the work space used for Scan Pattern scan chain data.
//-------------------------------------------------------------------------------------------------------
int OpenScanSession(int ws_mode = EV_WS_RANDOM, 
		    int removable = FALSE, 
		    int disable_cache_pointers = FALSE);


  //-------------------------------------------------------------------------------------------------------
// Check for valid aliases in MSDI KAP patterns. The return value is 0 if there are no
// errors, and non zero if there are errors. This method will return a list of the
// invalid aliases that were found and a encoded error type in the upper 16 bits of
// the alias. 
//-------------------------------------------------------------------------------------------------------
int CheckMsdiKapAliases (UNO_AliasMap* dmsd_alias_map, 
			 const int* kap_aliasids, 
			 int* invalid_aliases,
			 int   max_invalid_aliases,
			 int& num_alais_errors);

    

    
  //=======================================================================================================
  //=======================================================================================================
  // General Access Methods
  //=======================================================================================================
  //=======================================================================================================

    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the WorkSpace, a removable WorkSpace will be opened if create_ws is
  // TRUE and the WorkSpace does not exist yet.
  //-------------------------------------------------------------------------------------------------------
  WSVectorDataStorage* GetWSPtr(bool& opened_session, bool 
                                create_ws = FALSE, 
                                bool disable_cache_pointers = FALSE, 
                                bool instr_specific = false);
    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the WorkSpace, a removable WorkSpace will be opened if create_ws is
  // TRUE and the WorkSpace does not exist yet.
  //-------------------------------------------------------------------------------------------------------
  WSVectorDataStorage* GetScanWSPtr(bool& opened_session, bool create_ws = FALSE, bool disable_cache_pointers = FALSE);
    
  //-------------------------------------------------------------------------------------------------------
  // GetDataRatioWSPtr returns pointer to DataRatio WS. DataRatio workspaces must have been open
  // before its caled, otherwise NULL pointer will be returned.
  //-------------------------------------------------------------------------------------------------------
  WSVectorDataStorage* GetDataRatioWSPtr(int data_ratio);

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the PatternGroup object
  //-------------------------------------------------------------------------------------------------------
  EVP_PatternGroup* GetPGPtr();

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the PatternGroup used for pin data (MTD pattern compile)
  //-------------------------------------------------------------------------------------------------------
    EVP_PatternGroup* GetPGDomainPinsPtr();
    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the PatternErrorObject.
  //-------------------------------------------------------------------------------------------------------
  PatternErrorObject* GetErrorPtr();
    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the pattern error object
  //-------------------------------------------------------------------------------------------------------
  const PatternErrorObject* GetErrorPtr() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the name used in error messages for problems in creating or compiling
  //-------------------------------------------------------------------------------------------------------
  const char* GetName() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the TIPattern parent object
  //-------------------------------------------------------------------------------------------------------
  EVO_TIPattern* GetParentObj() const;

  //-------------------------------------------------------------------------------------------------------
  // returns the default vector string if, a default vector is used, if not it will return NULL. (inline)
  //-------------------------------------------------------------------------------------------------------
  const char* GetDefaultVectorString() const;


  //-------------------------------------------------------------------------------------------------------
  // returns the default vector HeaderId (inline)
  //-------------------------------------------------------------------------------------------------------
  EV_HeaderId& GetDefaultHeaderId();


  //-------------------------------------------------------------------------------------------------------
  // returns the default subset pins HeaderId (inline)
  //-------------------------------------------------------------------------------------------------------
  EV_HeaderId& GetDefaultSubsetPinsHeaderId();

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the default vector is used. (inline)
  //-------------------------------------------------------------------------------------------------------x
  int DefaultVectorUsed();

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the MicroInstrTable is used.
  //-------------------------------------------------------------------------------------------------------
  boolean MicroInstrTableUsed() const;
  boolean MicroInstrTableUsedI() const;

  // Returns TRUE if the ReferenceInstrTable is used.
  boolean ReferenceTableUsedI() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the PGid that contains all the pins used by the current PatternLV.
  //-------------------------------------------------------------------------------------------------------
  const EV_Pgid &GetLVPins () const;
  
  //-------------------------------------------------------------------------------------------------------
  // Gets the TesterType according to the type of build this PatternLV was created for.
  //-------------------------------------------------------------------------------------------------------
  static EVP_TesterType GetTesterTypeBuild();

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if this pattern is a scan pattern.
  //-------------------------------------------------------------------------------------------------------
    int IsScanPattern() const {return (Pattern_type.GetPatternContent() == UTL_SCAN_PAT); }

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if this pattern is a dpm only scan pattern.
  //-------------------------------------------------------------------------------------------------------
  void SetDPMOnlyScan() {Flags.p.ScanPattern |= 0x2; }

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if this pattern is a dpm only scan pattern.
  //-------------------------------------------------------------------------------------------------------
  int IsDPMOnlyScan() const {return Flags.p.ScanPattern & 0x2; }

  //-------------------------------------------------------------------------------------------------------
  // set TRUE if this pattern requires IOSets.
  //-------------------------------------------------------------------------------------------------------
  void SetIOSetFlag( );

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if this pattern uses IOSets.
  //-------------------------------------------------------------------------------------------------------
  bool IsIOSetEnabled( void ) const;
  
  //-------------------------------------------------------------------------------------------------------
  // Speed up pattern compile, do not check alias while compiling vectors. Check

  //-------------------------------------------------------------------------------------------------------
  // Display TranslationValidation Warnings/Errors during pattern compile.
  //-------------------------------------------------------------------------------------------------------
  static void Verbose() { VerboseTransValidate = TRUE; } 

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  const char* GetExt() { return ".upf"; }


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  static const char* GetSrcExtS() {  return  ".uno"; }

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  static const char* GetExtS() {  return  ".upf"; }


  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the SegmentLookup object.
  //-------------------------------------------------------------------------------------------------------
  EV_SegmentLookup* GetSegmentLookup(int x = FALSE) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the SegmentLookup object.
  //-------------------------------------------------------------------------------------------------------
  EV_SegmentLookup* GetSegmentLookupI() const;


  //--------------------------------------------------------------------------------
  // Creates the segment_lookup data structure for load variations where the lookup
  // is being added.
  //--------------------------------------------------------------------------------
  EV_SegmentLookup* CreateSegmentLookup();


#if !defined (STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if this pattern has JSRI or CJSRI microinstructions
  //-------------------------------------------------------------------------------------------------------
    bool HasJSRIUsage() const;

#endif


  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the pattern was created online and has not been saved yet.
  // This is used by PSeq_Loader so errors will not be given from OpenFlexFile
  // in LoadAllPatternParts, when an pattern that was created online is being
  // loaded.
  //-------------------------------------------------------------------------------------------------------
#if defined(STAND_ALONE)
  int CreatedOnline() { return FALSE; }
#else
  int CreatedOnline() { return (Flags.p.OverlayedPat && file_open_mode == EVf_Create); }
#endif


  //===================================================================================================
  // The following methods are used to get/set Trigger information for the MS trigger use model
  //===================================================================================================

  // -----------------------------------------------------------------------------
  // Returns the number of TriggerRefs used by this pattern object
  // -----------------------------------------------------------------------------
  int GetNumTriggerRefs() const;

  //-------------------------------------------------------------------------------------------------------
  // Add a TriggerRef to the PatternLV object.
  //-------------------------------------------------------------------------------------------------------
  void AddTriggerRef (const char* trigger_ref_name);

  // -----------------------------------------------------------------------------
  // Returns the TriggerRef name for the specified index.
  // -----------------------------------------------------------------------------
  const char* GetTriggerRefName(int index) const;

  // -----------------------------------------------------------------------------
  // Returns the TriggerRefId for the specified TriggerRef.
  // -----------------------------------------------------------------------------
  TriggerRefId GetTriggerRefId (int index) const;

  // -----------------------------------------------------------------------------
  // Returns the int for the specified TriggerRefId. returns -1 if the TriggerRefId
  // is not used in the pattern.
  // -----------------------------------------------------------------------------
  int  GetTriggerRefIndex (TriggerRefId tridrefid) const;

  // -----------------------------------------------------------------------------
  // Access to MicroCodeFirstFlag.
  // -----------------------------------------------------------------------------
  void SetMicroCodeFirstFlag (int flag) { MicroCodeFirstFlag = flag; SetFileDirtyBits(LV_MicroInstTableDirty); }

  int GetMicroCodeFirstFlag () {return MicroCodeFirstFlag; }



  //=======================================================================================================
  //=======================================================================================================
  // Generic Pattern support methods
  //=======================================================================================================
  //=======================================================================================================


  //-------------------------------------------------------------------------------------------------------
  // Set the value of the Generic Pattern Flag
  //-------------------------------------------------------------------------------------------------------
  void SetGenericPatternFlag (int) { }

  //-------------------------------------------------------------------------------------------------------
  // Returns the value of the Generic Pattern Flag
  //-------------------------------------------------------------------------------------------------------
  int GetGenericPatternFlag() const { return true; }

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  boolean GetTranslateVectorAliasesFlag() const { return (boolean)Flags.p.TranslateVectorAliases; }

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void SetTranslateVectorAliasesFlag(boolean flag) { Flags.p.TranslateVectorAliases = flag; }
     

  //-------------------------------------------------------------------------------------------------------
  // Get the Default AliasMap name
  //-------------------------------------------------------------------------------------------------------
  const char* GetDefaultAliasMapName() const;


  //-------------------------------------------------------------------------------------------------------
  // Get the Default PinUsage DigitalTypeName name
  //-------------------------------------------------------------------------------------------------------
  const char* GetDefaultPinUsageDigitalType() const;
    
  //-------------------------------------------------------------------------------------------------------
  // Get the name of the pattern type (Logic, Scan, KeepAlive)
  //-------------------------------------------------------------------------------------------------------
  const char* GetUserPatternTypeName() const;

  //-------------------------------------------------------------------------------------------------------
  // Set the Default AliasMap by name, this version is meant for the tool API and is gated so that it can 
  // only be done on the first pattern of the namespace, and that pattern cannot have any vectors in it.
  //-------------------------------------------------------------------------------------------------------
  void   SetDefaultAliasMapNameIncremental(const char* default_alias_map_name);
  //-------------------------------------------------------------------------------------------------------
  // Set the Default AliasMap by name
  //-------------------------------------------------------------------------------------------------------
  void SetDefaultAliasMapName(const char* default_alias_map_name);
 
  //-------------------------------------------------------------------------------------------------------
  // Get the number of PinAliasMap records defined in pattern
  //-------------------------------------------------------------------------------------------------------
  int GetNumPinAliasMapRecords() const;

  //-------------------------------------------------------------------------------------------------------
  // Get the AliasMap name of the index PinAliasMap record
  //-------------------------------------------------------------------------------------------------------
  const char* GetPinAliasMapName(int index) const;

  //-------------------------------------------------------------------------------------------------------
  // Set the Pin AliasMap by name, this version is meant for the tool API and is gated so that it can 
  // only be done on the first pattern of the namespace, and that pattern cannot have any vectors in it.
  //-------------------------------------------------------------------------------------------------------
  bool SetPinAliasMapNameIncremental(int index, const char* pin_alias_map_name);

  //-------------------------------------------------------------------------------------------------------
  // Set the PinAliasMap by name
  //-------------------------------------------------------------------------------------------------------
  bool SetPinAliasMapName(int index, const char* pin_alias_map_name);

  //-------------------------------------------------------------------------------------------------------
  // Get the PinList of the index PinAliasMap record
  //-------------------------------------------------------------------------------------------------------
  const char* GetPinAliasMapPins(int index) const;

  //-------------------------------------------------------------------------------------------------------
  // Set the PinList of the index PinAliasMap, this version is meant for the tool API and is gated so that it can 
  // only be done on the first pattern of the namespace, and that pattern cannot have any vectors in it.
  //-------------------------------------------------------------------------------------------------------
  bool SetPinAliasMapPinsIncremental(int index, const char* pin_list);

  //-------------------------------------------------------------------------------------------------------
  // Set the PinList of the index PinAliasMap
  //-------------------------------------------------------------------------------------------------------
  bool SetPinAliasMapPins(int index, const char* pin_list);

#if defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Set the PinList of the index PinAliasMap record
  //-------------------------------------------------------------------------------------------------------
    bool SetPinAliasMapPgids(int index, EV_Pgid pgid) const;
#endif

  //-------------------------------------------------------------------------------------------------------
  // Inserts an entry for AliasMap record definition at the given index, this version is meant for the tool 
  // API and is gated so that it can only be done on the first pattern of the namespace, and that pattern 
  // cannot have any vectors in it.
  //-------------------------------------------------------------------------------------------------------
  bool InsertPinAliasMapRecIncremental(int index);

  //-------------------------------------------------------------------------------------------------------
  // Deletes the AliasMap record definition at the given index, this version is meant for the tool API and 
  // is gated so that it can only be done on the first pattern of the namespace, and that pattern cannot 
  // have any vectors in it.
  //-------------------------------------------------------------------------------------------------------
  bool DeletePinAliasMapRecIncremental(int index);

  //-------------------------------------------------------------------------------- 
  // Check to see if this is the only pattern in the namespace and no vector
  // data exists yet. If these conditions are met we can change the AliasMap, etc.
  //-------------------------------------------------------------------------------- 
  bool HeaderFieldsEditable() const;

  //-------------------------------------------------------------------------------------------------------
  // returns TRUE if we are working with GWIDs
  //-------------------------------------------------------------------------------------------------------
  bool GetGwidFlag() const;

  //-------------------------------------------------------------------------------------------------------
  // Set GWID enabled to true/false depending on tester and MSDI compiling.
  //-------------------------------------------------------------------------------------------------------
  void SetGwidFlag(bool val);

  //-------------------------------------------------------------------------------------------------------
  // returns TRUE if we are working with PSelIds
  //-------------------------------------------------------------------------------------------------------
  bool GetPSelIdFlag() const;

  //-------------------------------------------------------------------------------------------------------
  // Set PSelIds enabled to true/false depending on tester
  //-------------------------------------------------------------------------------------------------------
  void SetPSelIdFlag(bool val);
  //-------------------------------------------------------------------------------------------------------
  // returns TRUE if we are working with direction ids
  //-------------------------------------------------------------------------------------------------------
  bool IsDirEnabled() const;

  bool GetDataRatioAliasesDifferFlag() const;

  //-------------------------------------------------------------------------------------------------------
  // Enable direction flag to true/false depending on tester.
  //-------------------------------------------------------------------------------------------------------
  void SetDirFlag(bool val);

#if !defined(STAND_ALONE)  


  //=======================================================================================================
  //=======================================================================================================
  // Generic Pattern TriggerRef Edit methods, these methods allow the user to add, remove,
  // or change the ordering of the trigger refs in a Generic pattern.
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Delete the TriggerRef at the specified index. If the index is inalid, -1 will
  // be returned, otherwise 0 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int DeleteTriggerRef (int index);

  //-------------------------------------------------------------------------------------------------------
  // Change the name of the the specified TriggerRef at the specified index. If the index
  // is inalid, -1 will be returned, otherwise 0 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int SetTriggerRefName (int index, const char* trigger_ref_name);


#endif // !defined(STAND_ALONE)  

  //=======================================================================================================
  //=======================================================================================================
  // Flex file support methods
  //=======================================================================================================
  //=======================================================================================================

    
  //-------------------------------------------------------------------------------------------------------
  // Close the work space, this call will remove the work space unless it is being shared by another object.
  // If it is being shared the work space will be removed  when the other objects have all closed their
  // sessions also. Returns 0 if no errors were found, non zero if an error exists.
  //-------------------------------------------------------------------------------------------------------
  int CloseSession();

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the LoadVariation or the work space for this Load Variation is dirty. If neither is
  // dirty FALSE is returned.
  //-------------------------------------------------------------------------------------------------------
  int PatternDirty();
    
  //-------------------------------------------------------------------------------------------------------
  // Creates the Pattern Flex file and initializes the TOC structures in it. The file is left open
  // and the cache pointers are set for the flex_file and the top level and WS TOCS. This method is
  // called by EndVectorData when the first block of the file is about to be written, or CloseSession
  // if the file is smaller than one block.
  //-------------------------------------------------------------------------------------------------------
  int InitPatternFlexFile();

  //-------------------------------------------------------------------------------------------------------
  // This method will cause the global information in the PatternLV to be written to the flex file, the
  // whatever is dirty in the work space to be written, and the LVEntry records to be updated. When all
  // of this is done the file will be closed. (this method will return a non zero number if the file was
  // not already open or some kind of write error occurs). This method is for the non translated 
  // patternlv objects. This method is called by UpdateFlexFileContents.
  //-------------------------------------------------------------------------------------------------------
  int UpdateFlexFileContents();
    
  //-------------------------------------------------------------------------------------------------------
  // This method writes all the dirty PatternLV info and any dirty WorkSpace blocks the to .flex file.
  // The flex file will be opened, modified and closed by this method. This method is called by the
  // ObjectProcessor Save function. If change_overlay_path is TRUE and the pattern is Overlayed, the
  // epf path will be set back to the original path when the epf data is writen.
  //-------------------------------------------------------------------------------------------------------
  int WriteFlexFile (boolean change_overlay_path);


  //-------------------------------------------------------------------------------------------------------
  // Sets the Flex file dirty bits
  //-------------------------------------------------------------------------------------------------------
  void SetFileDirtyBits (int bits);
    
  //-------------------------------------------------------------------------------------------------------
  // Clears the Flex file dirty bits
  //-------------------------------------------------------------------------------------------------------
  void ClearFileDirtyBits (int bits);
    
  //-------------------------------------------------------------------------------------------------------
  // Checks the Flex file dirty bits
  //-------------------------------------------------------------------------------------------------------
  int FileDirtyBitSet (int bits);
   

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the TOC where the LV Toc and LVEntryRecs are stored. For normal
  // patterns this is the file toc, but Generic patterns have all their patternlvs and
  // EntryRecs stored in a GenericToc.
  //-------------------------------------------------------------------------------------------------------
  EVf_FlexToc* GetDataRatioToc(int segment_index, 
			     EVO_TIPattern* tipat, 
			     EVf_FlexToc* file_toc, 
			     int& rec_instance,
			     int update_instance = TRUE);
  

  //=======================================================================================================
  // Vector Compilation  methods
  //=======================================================================================================
  //-------------------------------------------------------------------------------------------------------
  // Sets the vector data, same as above method execpt a header_id is specified instead of
  // the header string.  This can only be called in SEQUENTIAL mode. The last parameters
  // is used when this method is called for an EFM pattern. The partner_gwid represents the
  // gwid to pass the DT3 edge to. If this gwid is not a lookahead giver the partner_gwid will be
  // EV_INVALID_GWID. 
  //-------------------------------------------------------------------------------------------------------
    int SetVectorData (int vector_offset, const char* vector_str, const char* waveform_ref, 
		       const EV_HeaderId& header_id, int check_header, const char* background_id = NULL);


  //-------------------------------------------------------------------------------------------------------
  // Specifies that all the data for the specified vector has been set.
  // The method returns 0 if the method executed correctly.  This can only be called in SEQUENTIAL mode.
  //-------------------------------------------------------------------------------------------------------
  int EndVectorData (int vector_offset);


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void SetDefaultHeaderId (const char* header);

  void SetDefaultHeaderId (EV_HeaderId defid) { default_header_id =defid; SetFileDirtyBits (LV_PatternDefaultsDirty); }

  void SetDefaultSubsetPinsHeaderId (EV_HeaderId defssid) { default_subset_header_id =defssid; }

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void SetDefaultWaveformRef (const char* wftref);

  //-------------------------------------------------------------------------------------------------------
  // returns the default waveform reference
  //-------------------------------------------------------------------------------------------------------
  const char* GetDefaultWaveformRef() const;

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void  SetDefaultVectorString(const char* vector_data);
    
  //-------------------------------------------------------------------------------------------------------
  // This method will set the default vector data that will be used to automatically
  // default pins in the vector that are not contained in the vectors SignalHeader list.
  // This will make it possible to only have the active data pins in the .evo thus making
  // the evo file much smaller.  If this is not called all pins will cleared to 0 data and
  // 0 EV_ATTR data. (returns 0, immediately if X2mode pattern).
  //-------------------------------------------------------------------------------------------------------
    int SetDefaultVector ( const char* vector_str, const char* waveform_ref, const char* header, bool getCellidsOnly = false);


  //-------------------------------------------------------------------------------------------------------
  // This method will set the background vector data that will be used to automatically
  // generate cpm patterns for executing scan data.
  //-------------------------------------------------------------------------------------------------------
  int SetBackgroundString ( const char* vector_str, const char* background_id, int update_flag = FALSE);

  //-------------------------------------------------------------------------------------------------------
  // This method will set the background vector data that will be used to automatically
  // generate cpm patterns for executing scan data.
  //-------------------------------------------------------------------------------------------------------
  int SetBackgroundVector ( const char* waveform_ref, const char* background_id, int force_compile = FALSE);

        
  //-------------------------------------------------------------------------------------------------------
  // returns the number of background vectors that are contained in the pattern.
  //-------------------------------------------------------------------------------------------------------
  int GetNumBackgroundVectors ();
        
  //-------------------------------------------------------------------------------------------------------
  // returns the flag indicating if the default background vector was defined.
  //-------------------------------------------------------------------------------------------------------
  int GetDefaultBackgroundDefined ();

        
  //-------------------------------------------------------------------------------------------------------
  // returns the background vector cellids for the specified index
  //-------------------------------------------------------------------------------------------------------
  int16* GetBackgroundVectorData (int index);

        
  //-------------------------------------------------------------------------------------------------------
  // returns the number of background ids
  //-------------------------------------------------------------------------------------------------------
  int GetNumBackgroundIds () const;

        
  //-------------------------------------------------------------------------------------------------------
  // returns the background id for the specified background string index
  //-------------------------------------------------------------------------------------------------------
  const char* GetBackgroundId (int background_str_index) const;

        
  //-------------------------------------------------------------------------------------------------------
  // returns the background string index for the specified index
  //-------------------------------------------------------------------------------------------------------
  int GetBackgroundStrIndex (int index);

        
  //-------------------------------------------------------------------------------------------------------
  // returns the background id for the specified vector offset
  //-------------------------------------------------------------------------------------------------------
  const char* GetVectorBackgroundId (int vector_offset);

  //-------------------------------------------------------------------------------------------------------
  // returns the background index for the specified vector offset
  //-------------------------------------------------------------------------------------------------------
  int GetVectorBackgroundIndex (int vector_offset);


  // Save off the BG vector domain gwid because it is only parsed once but may be used many times.
  int SetBackgroundVectorGwid(int index, int domain_gwid, const char *background_id);

  // Save off the BG vector domain pselid because it is only parsed once but may be used many times.
  int SetBackgroundVectorPSelId(int index, int domain_pselid, const char *background_id);

  // Save off the BG vector domain direction id because it is only parsed once but may be used many times.
  int SetBackgroundVectorDirId(int index, int local_domain_dirid, const char *background_id);

  //-------------------------------------------------------------------------------------------------------
  // methods for managing ActionUsage data. Contains data for the use of trigger
  // and action microinstruction.
  //-------------------------------------------------------------------------------------------------------
#if !defined(STAND_ALONE)
  int UpdateTrigRefIdTrigRefSet(boolean send_notify, boolean add_ancestor = TRUE, int sh_index = -1);
  //-------------------------------------------------------------------------------------------------------
  // This method resolves changes to the trigger ref ids in the pattern when changes are
  // made to syncRef names.
  //-------------------------------------------------------------------------------------------------------
  void ResolveTrigRefChanges(const char* old_name, const char* new_name);
  //-------------------------------------------------------------------------------------------------------
  // This method resolves changes to the PinReference ref ids in the pattern when changes are
  // made to the PinReference.  Adding a PinReference takes no work. Removing or renaming need
  // to update the pattern object with the changes. (when a reference is removed the new_name will
  // be set to NULL).
  //-------------------------------------------------------------------------------------------------------
  void ResolvePinReferenceChanges(const char* old_name, const char* new_name);

  //-------------------------------------------------------------------------------------------------------
  // This method looks at all the dsp references in the pattern and registers each dsp reference
  // with the global storage in the TestProg object.  Conflicts that are encountered within a 
  // pattern namespace object are reported within this context and an error code is returned.
  //-------------------------------------------------------------------------------------------------------
  int ResolveDspReferences(int namespace_id);

  //-------------------------------------------------------------------------------------------------------
  // At runtime the Loader can call this method and have the parser walk through 
  // the micro instructions.  This can be used to pre-screen for old micro instructions that are 
  // no longer supported.  Returns TRUE if no problems were encountered.
  //-------------------------------------------------------------------------------------------------------
  boolean CheckForValidMicroInstr(char* &microBuf, std::vector<int> &label_locations);
 
  //-------------------------------------------------------------------------------------------------------
  // Returns the text representaion for the micro instruction a the specified vector.
  // If no micro instruction is found at the vector specified a NULL will be returned.
  //-------------------------------------------------------------------------------------------------------
  const char* GetExceptionedMicroInst (int vector_offset, boolean remove_trigs = TRUE);

#endif


  //-------------------------------------------------------------------------------------------------------
  // Returns the text representaion for the micro instruction a the specified vector.
  // If no micro instruction is found at the vector specified a NULL will be returned.
  //-------------------------------------------------------------------------------------------------------
  const char* GetMicroInst (int vector_offset, boolean remove_trigs = TRUE);
        
  //-------------------------------------------------------------------------------------------------------
  // This method validates the micro instruction and creates at micro instruction id which is stored
  // in the work space. The method will return 0 upon successful completion and -1 (non zero) if there 
  // is a error. If clearInst is true all Trig and DSP instruction will be remove before setting the
  // new micro-instruction, otherwise the Trig and DSP part will be saved before setting the new instr.
  //-------------------------------------------------------------------------------------------------------
    int SetMicroInst (int vector_offset, const char* micro_inst, bool clearInst = false);

  //-------------------------------------------------------------------------------------------------------
   // This method checks the loops to make sure the start/end types match. Returns true if the loops
   // match and false if there is an error, also display error messages for error conditions. Used during
   // patternEdit to verify loop
   //-------------------------------------------------------------------------------------------------------
   bool CheckGenericLoops();

  // -----------------------------------------------------------------------------
  // Returns the repeat count for generic patterns. Generic Pattern can have rpt counts
  // greater than 65K  which is the limit of the microid for storing the count value.
  // Because of this rpts which are greater than 65K will be stored in the micro
  // instruction table. This method will reparse the instruction to get the rpt count.
  // -----------------------------------------------------------------------------
  int GetGenericRptCount(micro_instr_id microid);

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the pattern contains any dsp micro instructions. This is used to
  // by pattern debug vector simulation to determine where to get the vector data from.
  //-------------------------------------------------------------------------------------------------------
  boolean ContainsDspMicroInstr();

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the pattern contains more that one slice.
  //-------------------------------------------------------------------------------------------------------
  boolean ContainsMultipleSlices()  {  return Flags.p.ContainsMultipleSlices; }


  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the pattern Generic Pattern force to CPM. This is used for
  // user patterns that are defined as CPM, so other generic features can be used
  // such as KA, Virtual Repeats, error check for micro-instructins on last vector,
  // etc. 
  //-------------------------------------------------------------------------------------------------------
  boolean GenericCpmPattern () const { return Flags.p.GenericCPMPat; }

  //-------------------------------------------------------------------------------------------------------
  // Returns the Types of scan binaries that are contained in the epf file.
  //-------------------------------------------------------------------------------------------------------
  EVP_ScanBinaryType GetScanBinaryType () { return (EVP_ScanBinaryType)Flags.p.ScanBinaryType; }

  //-------------------------------------------------------------------------------------------------------
  // Returns the Types of scan binaries that are contained in the epf file.
  //-------------------------------------------------------------------------------------------------------
  void SetScanBinaryType( EVP_ScanBinaryType binary_type) {Flags.p.ScanBinaryType = binary_type; }

  //-------------------------------------------------------------------------------------------------------
  // Sets the flag that tells the Pattern object that the generic pattern is to
  // be forced to CPM.
  //-------------------------------------------------------------------------------------------------------
  void SetGenericCpmPatternFlag() { Flags.p.GenericCPMPat = TRUE; }

  //=======================================================================================================
  // Trigger/PinReference Access / Compile  methods
  //=======================================================================================================


  // -----------------------------------------------------------------------------
  // Returns the Trigger instruction for the specified vector and trigger ref index.
  // The trigref_index is in terms of the pattern index. In this case the instruction
  // will be NULL is the trigref_index represents a trigger ref that is not valid
  // in the signal header for this vector.
  // -----------------------------------------------------------------------------
  const char* GetTriggerInst (int vec, TriggerRefId trigrefid);


  // -----------------------------------------------------------------------------
  // This is used to begin an incremental compile for the trigger/dsp_control refs 
  // on a vector. This method is called before the SetTriggerInst or SetPinReferenceInst
  // method is called. After calling this method call SetTriggerInst/SetPinReferenceInst
  //  for each of the trigger/dsp constrols that changed, then call 
  // ReferenceParseComplete.
  // -----------------------------------------------------------------------------
  void InitReferenceParse(int vec);

  // -----------------------------------------------------------------------------
  // Complete the incremental compile of the trigger/dsp control refs for the specified vector.
  // -----------------------------------------------------------------------------
  void ReferenceParseComplete(int vec);


  // -----------------------------------------------------------------------------
  // Incrementally compile a trigger ref for the specified vector. The trigref_index
  // is in terms of the Pattern (ie., the index into the TriggerRefList section
  // of the PatternLV object. The instruction is "TRIG/SYNC/NOP" or NULL.The 
  // instruction is "TRIG/SYNC/NOP" or NULL. The return status will be 0 if there 
  // were no errors, and non-zero if there are errors.
  // -----------------------------------------------------------------------------
  int SetTriggerInst (int vec, TriggerRefId trigrefid, const char* instr);


#if defined (STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Sets the Internal Trigger String data member used for compiling
  // the pattern.
  //-------------------------------------------------------------------------------------------------------
    void SetTriggerString (int line_number, const char* trig_string) { GetTriggerInstr() = (trig_string ?: ""); delete[] trig_string; TriggerInstrLine = line_number; }


#endif // defined (STAND_ALONE)



  //===================================================================================================
  // The following methods are used for Access/Creation of the PinReferences used in the MSDI use model
  //===================================================================================================

 
  // -----------------------------------------------------------------------------
  // Static method to return the number of the PinReference type names
  // -----------------------------------------------------------------------------
  static int GetNumPinReferenceTypeNames();

  // -----------------------------------------------------------------------------
  // Static method to return the index name of the PinReference
  // -----------------------------------------------------------------------------
  static const char* GetPinReferenceTypeNameByIndex(int index);

  // -----------------------------------------------------------------------------
  // Static method to return the name of the PinReference with the specified type
  // -----------------------------------------------------------------------------
  static const char* GetPinReferenceTypeNameByType(UTL_ReferenceType dsptype);

  // -----------------------------------------------------------------------------
  // Static method to return the type of the PinReference with the specified name
  // -----------------------------------------------------------------------------
  static UTL_ReferenceType GetPinReferenceTypeByName(const char* tname);


  // -----------------------------------------------------------------------------
  // Returns the number of PinReference used by this pattern object
  // -----------------------------------------------------------------------------
  int GetNumPinReferences() const;

  // -----------------------------------------------------------------------------
  // Returns the PinReferenceType of the specified id.
  // -----------------------------------------------------------------------------
  UTL_ReferenceType GetPinReferenceType(PinReferenceId pinrefid) const;

  // -----------------------------------------------------------------------------
  // Returns the index for the specified id.
  // -----------------------------------------------------------------------------
  int GetPinReferenceIndex(PinReferenceId pinrefid) const;


  // -----------------------------------------------------------------------------
  // Adds a PinReference to the Pattern object list. Return status will be 0 if
  // the reference was added, and non zero if there is an error.
  // -----------------------------------------------------------------------------
  int AddPinReference(UTL_ReferenceType type, const char* name, EV_Pgid pgid, const char* pgid_pinlist);

  // -----------------------------------------------------------------------------
  // Returns the type of the PinReference at the specified index.
  // -----------------------------------------------------------------------------
  UTL_ReferenceType GetPinReferenceType(int index) const;

  //-----------------------------------------------------------------------------
  // Returns the PinReferenceId for the specified index.
  //-----------------------------------------------------------------------------
  int GetPinReferenceId(int index) const;

  // -----------------------------------------------------------------------------
  // Returns the PinReference name for the specified index.
  // -----------------------------------------------------------------------------
  const char* GetPinReferenceName(int index) const;

#if !defined (STAND_ALONE)
  // -----------------------------------------------------------------------------
  // Returns the a string for the type of the PinReference at the specified index.
  // -----------------------------------------------------------------------------
  const char* GetPinReferenceTypeName(int index) const;


  // -----------------------------------------------------------------------------
  // Returns the PinReference name for the specified index.
  // -----------------------------------------------------------------------------
  const char* GetPinReferencePins(int index) const;


  //-------------------------------------------------------------------------------------------------------
  // Set the PinReference Ref name for the specified index. The return value 
  // will be 0 if the index is valid (>=0 and < NumPinReferences), if the
  // index is not valid -1 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int SetPinReferenceName(int index, const char* name);

  //-------------------------------------------------------------------------------------------------------
  // Set the PinReference Pins for the specified index. The return value 
  // will be 0 if the index is valid (>=0 and < NumPinReferences), if the
  // index is not valid -1 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int SetPinReferencePins(int index, const char* name);

  //-------------------------------------------------------------------------------------------------------
  // Set the PinReference Ref type for the specified index. The return value 
  // will be 0 if the index is valid (>=0 and < NumPinReferences), if the
  // index is not valid -1 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int SetPinReferenceTypeName(int index, const char* ref_type);
  //-------------------------------------------------------------------------------------------------------
  // Delete the PinReference at the specified index. If the index is inalid, -1 will
  // be returned, otherwise 0 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int DeletePinReference (int pinref_index);

  //-------------------------------------------------------------------------------------------------------
  // A PinReference needs a name, type, and EV_Pgid to be considered qualified.
  // Find the type and reference for the local_index and return the information and 
  // true/false as to whether the PinReference is fully specified.
  //-------------------------------------------------------------------------------------------------------
  bool CheckFullyQualifiedDspRef(int local_index, int& pgidv, int& reftype);

  //-------------------------------------------------------------------------------------------------------
  // Updates the global PinReference when the local information is updated.
  // This is used for renaming a reference via the patternTool.
  // This may be called when a PinReference is flagged as being in conflict with global PinReferences.
  //-------------------------------------------------------------------------------------------------------
  //int ModifyGlobalPinReferenceName(int local_index, const char* old_name, const char* new_name);

  //-------------------------------------------------------------------------------------------------------
  // Updates the global PinReference when the local information is updated.
  // This is used when changing reference pgid or reftype via the patternTool.
  // This may be called when a PinReference is flagged as being in conflict with global PinReferences.
  //-------------------------------------------------------------------------------------------------------
  //int ModifyGlobalPinReferenceInfo(int local_index, int newEntry);

  //-------------------------------------------------------------------------------------------------------
  // If no more conflicts in the PinReferenceConflicts array then set the flag back to false
  //-------------------------------------------------------------------------------------------------------
  void ResolveConflictFlag();

  //-------------------------------------------------------------------------------------------------------
  //
  //-------------------------------------------------------------------------------------------------------

  //====================================================================================================
  // RunTime methods for PinReferences
  //====================================================================================================

  //-----------------------------------------------------------------------------
  // Returns a merge list of pins that are used by the PinReference for the
  // specified ref type. The returned Pgid will be NIL Pgid, if there are no
  // references of reftype in current Pattern. If there are one or more references
  // of reftype, their Pins are merged in a temporary Pgid and returned.
  //-----------------------------------------------------------------------------
  EV_Pgid GetPinReferencePins(UTL_ReferenceType reftype);

  //-----------------------------------------------------------------------------
  // Copys the speicified pgid into the msdi_dsp_send_pins data member.
  //-----------------------------------------------------------------------------
  void SetDspSendPins(EV_Pgid dspPins) { return GetDspSupportData()->SetDspSendPins(dspPins); }

  //-----------------------------------------------------------------------------
  // Returns a pgid that contains all the DspSend pins that are used by this patterns.
  //-----------------------------------------------------------------------------
  EV_Pgid GetDspSendPins();
  
#endif // !defined (STAND_ALONE)

  //-----------------------------------------------------------------------------
  // Returns the PinReferencePgid name for the specified index.
  //-----------------------------------------------------------------------------
  int GetPinReferencePgid(int index) const;

  //---------------------------------------------------------------------------------------------------------------
  // PinReference Vector methods
  //---------------------------------------------------------------------------------------------------------------


  // -----------------------------------------------------------------------------
  // Returns the PinReference instruction for the specified vector and PinReferenceId.
  // If the index is not valid/ the return value will be NULL.
  // -----------------------------------------------------------------------------
  const char* GetPinReferenceInst (int vec, PinReferenceId pinref_id);


  // -----------------------------------------------------------------------------
  // Returns the PinReference instruction for the specified vector and PinRefeence index.
  // If the index is not valid/ the return value will be NULL.
  // -----------------------------------------------------------------------------
  const char* GetPinReferenceInst (int vec, int pinref_index);


  // -----------------------------------------------------------------------------
  // Incrementally compile a PinReference for the specified vector. 
  // The instruction is "START/NEXT/HOLD/BEGIN/END/ALIGN/NOP  or NULL. The
  //
  // -----------------------------------------------------------------------------
  int SetPinReferenceInst (int vec, int pinref_index, const char* instr);


  // -----------------------------------------------------------------------------
  // Incrementally compile a PinReference for the specified vector. 
  // The instruction is "START/NEXT/HOLD/BEGIN/END/ALIGN/NOP  or NULL. The
  //
  // -----------------------------------------------------------------------------
  int SetPinReferenceInst (int vec, PinReferenceId refid, const char* instr);


  //-------------------------------------------------------------------------------------------------------
  // This method Sets the comment data for a vector in the work space
  // The method will return 0 upon successful completion and -1 (non zero) if there is a error.
  //-------------------------------------------------------------------------------------------------------
  int AddComments (int vector_offset, 
		   ConstCharPtrArray* comment, 
		   VIntArray* comment_type,
		   int num_comments);




    
  //-------------------------------------------------------------------------------------------------------
  // This method Sets the comment data for a vector in the work space
  // The method will return 0 upon successful completion and -1 (non zero) if there is a error.
  //-------------------------------------------------------------------------------------------------------
  int SetComment (int vector_offset, 
		  const char* comment, 
		  EV_VectorCommentType comment_type = EV_COMMENT_AT_VECTOR,  
		  int occurance =  0);


  //-------------------------------------------------------------------------------------------------------
  // Returns the number of labels on the specified vector.
  // The method will return 0 upon successful completion and -1 (non zero) if there is a error.
  //-------------------------------------------------------------------------------------------------------
  int GetNumLabels (int vector_offset);

  //-------------------------------------------------------------------------------------------------------
  // Returns the label string for the specified vector. The label_index parameter is used to 
  // to specfy which label to return if the vector has more than one label on it.
  // If this method is called on a vector that does not contain a label it will return NULL.
  //-------------------------------------------------------------------------------------------------------
  const char* GetLabel (int vector_offset, int label_index = 0);

  //-------------------------------------------------------------------------------------------------------
  // Adds a label to the specified vector.
  // The method will return 0 upon successful completion and -1 (non zero) if there is a error.
  //-------------------------------------------------------------------------------------------------------
  int AddLabel (int vector_offset, const char* label);

    
  //-------------------------------------------------------------------------------------------------------
  // returns a pointer to the pattern label table used by this load variation. This method should only
  // be used by the work space for the function of writing the labels data to the flex file.
  //-------------------------------------------------------------------------------------------------------
  TSLabelData& GetLabelTable() const;



  //=======================================================================================================
  //=======================================================================================================
  // The following methods are public but should only be used with caution. 
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // This method updates the usage counts of the CellTable for the cells that were created
  // by compiling the default vector. When the pattern is compiling (using the default vector)
  // these usage counts will all be 1 more than they should be. This method corrects these 
  // counts.
  //-------------------------------------------------------------------------------------------------------
  void UpdateCellUsageCounts();


  //-------------------------------------------------------------------------------------------------------
  // Returns the WFTRefID for the specified vector.
  //-------------------------------------------------------------------------------------------------------
  int GetWFTRefID(int vector_number);


#if !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // This method sets the flag on the PatternWorkSpace to make it permanent. This method is called by the 
  // TestProg MakeRemovableWSPermanent method.
  //-------------------------------------------------------------------------------------------------------
  void MakeWorkSpacePermanent();
#endif //!defined(STAND_ALONE)


#if !defined(STAND_ALONE)

  //=======================================================================================================
  //=======================================================================================================
  // Pattern Tool support methods
  //=======================================================================================================
  //=======================================================================================================

    // Label Methods

    //-------------------------------------------------------------------------------------------------------
    // Returns the label for the specified vectorOffset in the label string.. If there 
    // is no label an empty string will be returned. The return value will be true if the 
    // operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool GetLabel(int vectorOffset, std::string& label) const;
    
    
    //-------------------------------------------------------------------------------------------------------
    // Modifies the label for the specified vector. If the labelName is an empty string
    // the label on that vector will be removed. Returns true if the operation succeeded
    // and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool SetLabel(int vectorOffset, const std::string& labelName);
    
    //-------------------------------------------------------------------------------------------------------
    // Checks the specified labelName to verify that it is not a duplicate label. Returns
    // true if the label name is valid, and false if the label already exists in the pattern.
    //-------------------------------------------------------------------------------------------------------
    bool ValidateLabel(const std::string labelName);
    
    // SignalHeader Methods

    //-------------------------------------------------------------------------------------------------------
    // Returns the SignalHeader ID (EV_HeaderId) for the specified vectorOffset.
    //-------------------------------------------------------------------------------------------------------
    EV_HeaderId  GetSignalHeaderId(int vectorOffset) const;
    
    //-------------------------------------------------------------------------------------------------------
    // Modifies the SignalHeader for the vector at the sepcified vectorOffset. Returns 
    // true if the operation succeeded and  false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool SetSignalHeaderId(int vectorOffset, const EV_HeaderId& newHeaderId);
    


    // VectorData methods
    
    //-------------------------------------------------------------------------------------------------------
    // Returns the string of vector alias characters for the vector at the speicified
    // vectorOffset. The string will be in the order of the SignalHeader for that vector
    // and will include spaces for sparators. The return value will be true if the 
    // operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool GetVectorAliases(int vectorOffset, std::string& vectorString) const;

    //-------------------------------------------------------------------------------------------------------
    // Modifies the vector at the specified vectorOffset using the vectorString. The 
    // vectorString is required to have its pins in the order of the SignalHeader for
    // that vector.  Returns true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool SetVectorAliases(int vectorOffset, const std::string& vectorString);


    //-------------------------------------------------------------------------------------------------------
    // Translates the contents of the a vector from one SignalHeader to another without
    // saving the cellids into the workspace. The return result will be true upon success
    // and false if there was an error with the conversion. If the new header has more 
    // pins than the current header, the pins will be filled with the DefaultVector contents.
    //-------------------------------------------------------------------------------------------------------
    bool SubsetPinTranslateVector(const std::string& currVectorStr, 
				  const EV_HeaderId& currHeaderId, 
				  const std::string& currWFTRefName, 
				  const EV_HeaderId& newHeaderId, 
				  std::string& newVectorStr); 

    //-------------------------------------------------------------------------------------------------------
    // Validate all the alias in the specified vector. The vector alias need to be 
    // in the format defined by the headerId specified. The return string will contain
    // spaces for any alias that is valid, the invalid aliases will remain in the string.
    // Returns true if the vector aliases are valid and false if there are invalid aliases
    // in the string.
    //-------------------------------------------------------------------------------------------------------
    bool ValidateVectorAliases(const EV_HeaderId& headerId, std::string& vectorString);
    
    // WFTref methods
    
    //-------------------------------------------------------------------------------------------------------
    // Returns the WaveformRef for the specified vectorOffset in the wftrefName parameter.
    // The return value will be true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool GetWFRef(int vectorOffset, std::string& wftrefName) const;

    //-------------------------------------------------------------------------------------------------------
    // Modifies the WaveformRef for the specified vector. The return value will be true 
    // if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool SetWFTRef(int vectorOffset, const std::string& wftrefName);
    
    // PinReference methods

    //-------------------------------------------------------------------------------------------------------
    // Returns a string of all the PinReferences for the specified vector. The string is in the order
    // of the PinReferences defined in the pattern. The string will contain space if the PinReference
    // is not used on the vector, H, N, S, B, or E, dedending on the reference type and instruction 
    // usage.  If the pattern does not contain PinReferences the pinRefs string will be empty.
    // Returns true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool  GetPinReferences(int vectorOffset, std::string& pinRefs) const;

    //-------------------------------------------------------------------------------------------------------
    // Modifies the pinRefs for the specified vector. The pinRefs string must either an empty string
    // which removes all PinReferences from the vector or a string containing space, H, N, S, B, E, or A.
    // Returns true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool  SetPinReferences(int vectorOffset, const std::string& pinRefs);

    // SyncRefs methods
    
    //-------------------------------------------------------------------------------------------------------
    // Returns the string in the syncRefs parameter which contains either space, R, or T for each 
    // of the syncrefs used in the pattern. The list is in the of syncrefs defined in the pattern object. 
    // If the pattern contains no syncrefs the syncRefs string will be empty. Returns true if the operation 
    // succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool GetSyncRefs(int vectorOffset, std::string& syncRefs) const;

    //-------------------------------------------------------------------------------------------------------
    // Modifies the Syncref usage for the specified vector. the syncRefs string must either be
    // an empty string which causes all the syncRefs usages to be removed from the vector, or
    // a string containing space, R or T.   Returns true if the operation succeeded and false 
    // if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool SetSyncRefs(int vectorOffset, const std::string& syncRefs);
    
    // Comments methods

    //-------------------------------------------------------------------------------------------------------
    // Returns the comment of the specified type for the vector at vectorOffset. If there is no
    // comment of that type the comment parameter will contain an empty string.  Returns true 
    // if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool  GetComment(int vectorOffset, EV_VectorCommentType commentType, std::string& comment) const;

    //-------------------------------------------------------------------------------------------------------
    // Modifies the comment for the speicifed commentType for the vector at vectorOffset. If the 
    // string is an empty string, the comment of the specified commentType will be removed. Returns 
    // true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool  SetComment(int vectorOffset, EV_VectorCommentType commentType, const std::string& comment);
    
    
    // MicroInstructions

    //-------------------------------------------------------------------------------------------------------
    // Returns the MicroInstruction for the specified vectorOffset in the microInstrs parameter.
    // The return value will be true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool GetMicroInstruction(int vectorOffset, std::string& microInstrs) const;

    //-------------------------------------------------------------------------------------------------------
    // Modifies the MicroInstruction for the specified vector. If the microInstrs is an empty string
    // the label on that vector will be removed. Returns true if the operation succeeded
    // and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool SetMicroInstruction(int vectorOffset, const std::string& microInstrs);

    //-------------------------------------------------------------------------------------------------------
    // Checks the specified microInstrs to verify that it is a valid micro-instruction. Returns
    // true if the microInstrs is valid, and false if it is not valid.
    //-------------------------------------------------------------------------------------------------------
    bool ValidateMicroInstruction(const std::string& microInstrs) const;


    //    Insert/Delete
    
    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    //    bool InsertVector(int vectorOffset, int numVectors);

    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    //    bool DeleteVector(int vectorOffset, int numVectors);
    
    // ======================
    // Default Vector support
    // ======================

    //-------------------------------------------------------------------------------------------------------
    // Returns the string of vector alias characters for the default vector in defVectorString.
    // The string will be in the order of the default SignalHeader and will include spaces for separators.
    // The return value will be true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool GetDefaultVectorAliases(std::string& defVectorString) const;

    //-------------------------------------------------------------------------------------------------------
    // Modifies the default vector using the defVectorString.
    // The defVectorString is required to have its pins in the order of the default SignalHeader.
    // Returns true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool SetDefaultVectorAliases(const std::string& defVectorString);

    // ==============================
    // Scan Background Vector support
    // ==============================

    // int GetNumBackgroundIds() const; already defined above
    // 
    //-------------------------------------------------------------------------------------------------------
    // Returns the string of vector alias characters for the default scan background vector.
    // The string will be in the order of the default SignalHeader.
    // The return value will be true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool GetDefaultBackgroundVectorAliases(std::string& bgVectorString) const;

    //-------------------------------------------------------------------------------------------------------
    // Modifies the default scan background vector using bgVectorString.
    // The bgVectorString is required to have its pins in the order of the default SignalHeader.
    // Returns true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool SetDefaultBackgroundVectorAliases(const std::string& bgVectorString);

    //-------------------------------------------------------------------------------------------------------
    // Returns the index'th scan backgrouond vector identifier (name).
    // The return value will be true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool GetBackgroundVectorId(int bvIndex, std::string& bgVectorId) const;

    //-------------------------------------------------------------------------------------------------------
    // Modifies the index'th scan background vector identifier (name).
    // Returns true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool SetBackgroundVectorId(int bvIndex, const std::string& bgVectorId);

    //-------------------------------------------------------------------------------------------------------
    // Returns the string of vector alias characters for the index'th scan background vector.
    // The string will be in the order of the default SignalHeader.
    // The return value will be true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool GetBackgroundVectorAliases(int bvIndex, std::string& bgVectorString) const;

    //-------------------------------------------------------------------------------------------------------
    // Modifies the index'th scan background vector using bgVectorString.
    // The bgVectorString is required to have its pins in the order of the default SignalHeader.
    // Returns true if the operation succeeded and false if there was an error.
    //-------------------------------------------------------------------------------------------------------
    bool SetBackgroundVectorAliases(int bvIndex, const std::string& bgVectorString);




    //-------------------------------------------------------------------------------------------------------
    // Returns the string of vector alias characters for the vector at the speicified
    // vectorOffset. The string will be in the order of the SignalHeader for that vector
    // and will include spaces for sparators. This method does not call CleanupVectorData
    // at the end and thus is very dangerous. It is used by the PatternToolAPI unit test
    // to verify the BackgroundVector and DefaultVectors are being compiled and changed
    // correectly. . The return value will be true if the  operation succeeded and false
    // if there was an error.  
    //
    // NOTE: Do not use this anywhere but the unit test.
    //-------------------------------------------------------------------------------------------------------
    bool GetVectorAliasesDoNotCleanupVectorData(int vectorOffset, std::string& vectorString) const;



    //-------------------------------------------------------------------------------------------------------
    // Search for a string in the pattern, or search for the string and replace it with another
    // string. The method can search/replace a string in one field of mulitple fields, the startField
    // specifies the first field to search/replace, and the endField specifies the last field. The search/replace
    // will search/replace all fields between startField and endField (inclusive). If regExpression is true,
    // the searchString can contain regular expressions. Returns the status of the operation (true -> string
    // was found/ replace happened without error). Also returns the matchVec, matchField, matchIndex and
    // matchLength.
    //-------------------------------------------------------------------------------------------------------
    bool SearchReplaceHorz(std::string searchString,
			   std::string replaceString,
			   UTLPatReplaceMode replaceMode,
			   int startField,
			   int searchField,
			   int startVec,
			   int endVec, 
			   int startIndex,
			   int endIndex,
			   bool caseSensitive,
			   bool regExpression,
			   int& matchVec,
			   int& matchField,
			   int& matchIndex,
			   int& matchLength,
			   int& numOccurrences);


    //-------------------------------------------------------------------------------------------------------
    // Search or Search and Replace  a string vertically in the vector data. If regExpression is true,
    // the searchString can contain regular expressions. Returns the status of the operation (true -> string
    // was found/ replace happened without error). Also returns the matchVec, matchField, matchIndex and
    // matchLength.
    //-------------------------------------------------------------------------------------------------------
    bool SearchReplaceVert(std::string searchString,
			   std::string replaceString,
			   UTLPatReplaceMode replaceMode,
			   int startVec,
			   int endVec, 
			   int startIndex,
			   int endIndex,
			   bool caseSensitive,
			   bool regExpression,
			   int& matchVec,
			   int& matchIndex,
			   int& matchLength,
			   int& numOccurrences);

    //-------------------------------------------------------------------------------------------------------
    // dispStatusProgress - percents of the find/replace progress 
    // Sends the dispStatusProgress to patternTool which will indicate the progress of the find/replace action
    // on the status window (one dot per every 10 percent)
    //-------------------------------------------------------------------------------------------------------
    void SetDisplayStatus(int dispStatusProgress);

#endif // !defined(STAND_ALONE)

  //=======================================================================================================
  //=======================================================================================================
  // Debug dump methods
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------
  // Print out debug information about the PatternLV class
  //-------------------------------------------------------------------------------------------------
  virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent =0, const char* selector = NULL) const;


  //=======================================================================================================
  //=======================================================================================================
  // PatternTranslation support methods (compile time)
  //=======================================================================================================
  //=======================================================================================================


  //-------------------------------------------------------------------------------------------------------
  // Removes the flex file at the directory associated with this pattern. The extension allows this
  //.method to also be used to remove .flex.bak files.  Returns TRUE if load variation was removed
  // successfully and  FALSE if it was not.
  //-------------------------------------------------------------------------------------------------------
  int RemovePatternFile(const char* file_ext);

  //-------------------------------------------------------------------------------------------------------
  // Removes the content of the load variation from the .flex file. Returns TRUE if load variation was removed and
  // FALSE if it did not exist in the .flex file. Note: if this file contains more than one load variation
  // the file is not removed only the contents of the load variation. The space used by this load variation
  // is put back on the freelist so it can be reused.
  //-------------------------------------------------------------------------------------------------------
  int RemoveLVFromFile();

  //-------------------------------------------------------------------------------------------------------
  // returns TRUE if this load variation was created from a translation (inline)
  //-------------------------------------------------------------------------------------------------------
  int GetTranslatedLV() const;

  //-------------------------------------------------------------------------------------------------------
  // returns the value of the TranslationState data member
  //-------------------------------------------------------------------------------------------------------
  EV_TranslationState GetTranslationState ();
    
  //-------------------------------------------------------------------------------------------------------
  // returns TRUE if this load variation is the source of a translation. (inline)
  //-------------------------------------------------------------------------------------------------------
  int GetSourceLV() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the current translation type. This is used by the translators to determine
  // how to do the translation.
  //-------------------------------------------------------------------------------------------------------
  UTL_TranslationType GetTranslationType();

    
#if !defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Sets the value of the NewEvoTranslation flag. This flag controls whether the
  // translated epf remains in the original location (TRUE) or if the epf is copied
  // to the /tmp directory and then translated (FALSE).
  //-------------------------------------------------------------------------------------------------------
  void SetNewEvoTranslationFlag(int flag) { Flags.p.NewEvoTranslation = flag; }
#endif // !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // This method is used to convert the vector address to the actual source file line number.
  //-------------------------------------------------------------------------------------------------------
  int GetEVOLineNumber (int vector_number, int& source_line_number, int phase = 0, int even_pin = TRUE) const;
  
  //-------------------------------------------------------------------------------------------------------
  // Initialize the EVOXref, creates the PatternEVOXref object.
  //-------------------------------------------------------------------------------------------------------
  void InitEVOXref();
    
  //-------------------------------------------------------------------------------------------------------
  // This method adds an entry in the EVOXref that is used to convert vector number to
  // source pattern line number. vector_number is the current vector which is not
  // contegous with the previous vector, and evo_line_number is the actual line
  // number of that vector in the original source pattern.
  //-------------------------------------------------------------------------------------------------------
  void AddEVOXrefEntry (int evo_line_number, int vector_number);

    
  //-------------------------------------------------------------------------------------------------------
  // Updates the PatternCount of the LoadVariation by adding count_offset to the PatternCount. 
  // This method should only be called by pattern translators.
  //-------------------------------------------------------------------------------------------------------
  void UpdatePatternCount (int count_offset);

    
  //-------------------------------------------------------------------------------------------------------
  // Setup the parameters for a pattern translation, if the translation type is
  // LV_Complete translation the loc parameter is not used. This should only be
  // use by PatternLV or Pattern translators.
  //-------------------------------------------------------------------------------------------------------
  void SetupTranslation (UTL_TranslationType type, int loc = -1); 

  //-------------------------------------------------------------------------------------------------------
  // returns the status from the last pattern translation. This should only be
  // use by PatternLV or Pattern translators.
  //-------------------------------------------------------------------------------------------------------
  int GetTranslationStatus();

  int GetTranslationVec();

  //-------------------------------------------------------------------------------------------------------
  // Sets the status from the last pattern translation. This should only be
  // use by PatternLV or Pattern translators.
  //-------------------------------------------------------------------------------------------------------
  void SetTranslationStatus(int status) { TranslationStatus = status; }
    
  //-------------------------------------------------------------------------------------------------------
  // Sets the TranslationState data member. This should only be
  // use by PatternLV or Pattern translators.
  //-------------------------------------------------------------------------------------------------------
  void SetTranslationState(EV_TranslationState trans_state);

  //-------------------------------------------------------------------------------------------------------
  // Returns cellids from the TranslationPadVector, if the user supplied it.
  //-------------------------------------------------------------------------------------------------------
  int16* GetTranslationPadVector(int& num_pins) { num_pins = int (lv_pins.Largest()) +1; return NULL; }
  
  //-------------------------------------------------------------------------------------------------------
  // Returns the VectorID from the TranslationPadVector.
  //-------------------------------------------------------------------------------------------------------
  EVP_VectorID GetTranslationPadVectorId() { return EVP_VectorID(); }


#if defined(STAND_ALONE)

  //---------------------------------------------------------------------------------------------------------
  // This method checks for the invalid alias for the corresponding pin.To improve the performance compilation ,
  // the check for the invalid   alias during compilation checks for the validity of the name of the alias without checking it for its corresponding pin
  // This method is called just before closing the session of compilation. Returns 0 if no errors,
  // returns non zero if error found.
  //---------------------------------------------------------------------------------------------------------
   int CheckInvalidAlias();  


  //------------------------------------------------------------------------------------------------
  // Check the aliases used on a specific pin in the PatRefReqTable to see if there is an invalid
  // alias used. Returns an array of invalid cellids found, and the number of invalid cellids found.
  // Note: it is the users resposibility to delete the array when they are done with the results.
  //------------------------------------------------------------------------------------------------
    int* CheckPatRefReqPin(PerPinAliasMap& AliasMap, EVP_PatRefReqTable& patrefreq, int pin, EVP_IdContentType& cell_type,
			   int& num_cellid_errors, int& status);

  //------------------------------------------------------------------------------------------------
  // Generate a string containing a list of vectors containing invalid aliases.
  //------------------------------------------------------------------------------------------------
   void GetInvalidAliasVectorList(int cellid, EVP_IdContentType celltype, int pin, int& display_vector_string, 
				  char* err_string, int err_string_size);

  //------------------------------------------------------------------------------------------------
  // Add the specified header id to the list of header ids used by this pattern. Returns 0 if
  // there is no error, and non zero if there is a problem with the signal header.
  //------------------------------------------------------------------------------------------------
  int AddHeaderIdUsed(const EV_HeaderId& headerid);


  //------------------------------------------------------------------------------------------------
  // This method checks to see if pgid1 contains pins that are not contained
  // in pgid2. If this is the case an error will be displayed which gives a
  // list of the extra pins.
  //------------------------------------------------------------------------------------------------
  int ContainsExtraPins( EV_Pgid pgid1, EV_Pgid pgid2, const char* error_str);


#endif // defined(STAND_ALONE)

  //=======================================================================================================
  //=======================================================================================================
  // Misc. PatternLV methods
  //=======================================================================================================
  //=======================================================================================================



  //-------------------------------------------------------------------------------------------------------
  // change the file mode, do not use, only called by TIPattern
  //-------------------------------------------------------------------------------------------------------
  int SetFileOpenMode (EVf_OpenMode file_mode);

  EVf_OpenMode GetFileOpenMode() { return file_open_mode; }


  //-------------------------------------------------------------------------------------------------------
  // Set the number of vectors in the load variation. This call should not be used, it is used
  // internally by the work space, should be private and probably be a friend enventually.
  //-------------------------------------------------------------------------------------------------------
  void SetPatternSize(int size);

 
  void SetPatternSizeUOD(int size) {vec_offset = size;}

  //=======================================================================================================
  //=======================================================================================================
  // PWTBase functions for PatternLV (These are not virtual methods in the new pattern object model,
  // a wrapper has been created for each method to access the __vtl function that contains the code).
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Returns the EV_PatternType for the object for the current context.
  //-------------------------------------------------------------------------------------------------------
  EV_PatternType GetPatternType() const;
    

  //------------------------------------------------------------------------------------------------
  // Return the GenericPatternLV object for this PatternLV. 
  //------------------------------------------------------------------------------------------------
  PatternLV* GetGenericPatternLV() const;

  //------------------------------------------------------------------------------------------------
  // Opens the flex file for the specified pattern type.
  //-------------------------------------------------------------------------------------------------
  EVf_FlexFile* OpenFlexFile(EVf_OpenMode open_mode, 
			     const char* file_extension, 
			     EVf_FlexToc*& file_toc,
			     int segment_index,
			     boolean report_errors = TRUE);



  //-------------------------------------------------------------------------------------------------------
  // Removes load variation data from the pattern group and .flex file for this load variation.
  //-------------------------------------------------------------------------------------------------------
  int RemoveLoadVariation(const char* file_ext, int errors_detected);
  




  //-------------------------------------------------------------------------------------------------------
  // Set the value of the SourceLV data member. DO NOT USE, only for internal use and aio_patternlv.cxx
  //-------------------------------------------------------------------------------------------------------
  void SetSourceLV(int source_lv);



  //=======================================================================================================
  //=======================================================================================================
  // The following methods are used for Serial Scan patterns
  //=======================================================================================================
  //=======================================================================================================

  
  //-------------------------------------------------------------------------------------------------------
  // Returns the size of the largest vector (aprroximately. Normally a vector will be no larger than
  // 2x MaxPins, but scan vectors can be considerably larger than this. This method returns the size of
  // the largest scan vector + MaxPins, or MaxPins*2 if there are no scan vectors in the program. It does
  // this by finding all the signal headers that are Scan headers, and calculating there size based on
  // the ChainLength and number of scan pins.
  //-------------------------------------------------------------------------------------------------------
  static int GetMaxVectorStringSize(int& ScanVector);


  //-------------------------------------------------------------------------------------------------------
  // Disables TesterSpecific cache objects
  //-------------------------------------------------------------------------------------------------------
  void DisableTSCacheObjects();

  //-------------------------------------------------------------------------------------------------------
  // Returns the number of vectors contained in this Load Variation. This number is
  // the number of vectors that are contained in the user pattern. For ScanPatterns
  // a user pattern can have a different number of user vectors, than the number of
  // vectors that are loaded to the tester. MultiState patterns also have a different
  // number of user vectors vs loaded vectors. To get the number of vectors loaded to
  // the tester used the NumVectors() method.
  //-------------------------------------------------------------------------------------------------------
  int GetPatternSize() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the number of vectors that are contained in the workspace for this pattern
  // this number.
  //-------------------------------------------------------------------------------------------------------
  int GetPatternSizeInternal() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the inter number of counts executed in this Load Variation. This is
  // valid for patterns which contain only rpt and nop micro-instructions.
  //-------------------------------------------------------------------------------------------------------
  int GetPatternCountI() const;

#if !defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Returns true if the pattern contains instructions that cannot be simulated by the SegLookup
  // object. This method is used by GetPatternCount() to determine whether to attempt simulation
  // of the pattern to get the count or not.
  //-------------------------------------------------------------------------------------------------------
  bool ContainsNonDeterministicInstrs() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns true if SegmentLookup simulation is required to get the pattern count.
  //-------------------------------------------------------------------------------------------------------
  bool PatternCountNeedsSim()  const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the number of counts executed in this Load Variation. If the pattern
  // contains micro-instructions other than rpt and nop, the seglookup object will
  // be used to determine the pattern count.
  //-------------------------------------------------------------------------------------------------------
  int GetPatternCount(int vec_start = 0, int vec_stop = -1) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the pattern count by simulating the pattern between the start_vec and the stop_vec
  // (defaults to simulating the whole pattern).  Returns -1 if the pattern 
  // contains non-deterministic instructions, also returns flag that tells if the pattern
  // ended because of a stop  (Stop_Idle, Stop_Fail) micro-instruction, the endPattern, the
  // endVecOffset and duration (assuming the periods have been setup before calling this method).
  //-------------------------------------------------------------------------------------------------------
    int GetSimuatedPatternCount( int start_vec, 
				 int stop_vec, 
				 bool& endedByStop,
				 EVO_TIPattern*& endPattern,
				 int32 & endVecOffset,
				 int64& duration,
				 bool always_sim = true) const;

#endif // !defined(STAND_ALONE);


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  EV_HeaderId GetHeaderId(int vector_offset);


  //-------------------------------------------------------------------------------------------------------
  // Returns the user comment for a MultiState/MuxMode pattern. The vector_offset passed
  // in is the offset in terms of the user_vector, the method returns the VectorCommentData
  // for the specified user vector. If there is no comment at the specified location
  // NULL will be returned. The comment_newed parameter will be TRUE if the VectorCommentData
  // object was newed by this method.
  //-------------------------------------------------------------------------------------------------------
  VectorCommentData* GetUserComment(int vector_offset, int& comment_newed);

  //-------------------------------------------------------------------------------------------------------
  // returns the index into the label table the information for the specified label.
  // This method will return -1 if the label name is not a valid label in this pattern.
  //-------------------------------------------------------------------------------------------------------
  int GetLabelIndex(const char* label_name);

  //-------------------------------------------------------------------------------------------------------
  // Returns the information associated with the label at the specified index (label table index)
  // This method will return -1 if the label index is invalid.If tester_view is TRUE the counts
  // and addresses will be returned in terms of the tester count and address. Normally this will
  // be the same as the device, execept in the EFM patterns where the tester count/address is 1/2 the device.
  // If get_validation_data is TRUE the start_addr and end_addr will contain a bit used to determine if
  // the label is valid to be used as a start or stop label.
  //-------------------------------------------------------------------------------------------------------
  int GetLabelInfo (int index,
		    const char*& name,
		    int& start_addr,
		    int& start_count,
		    int& end_addr,
		    int& end_count,
		    int& lstats);

  //---------------------------------------------------------------------------------------------------
  // Returns the label address (offset from the begining of the pattern) for the specified label.
  // This method will return -1 if the label name is not a valid label in this pattern. The label
  // location is return in terms of the tester location if tester_view is TRUE (for VX250 DVM or
  // VX500 Cpm DVM patterns), for all other pattern types (SVM and HFM pattern types) the label
  // location is always in terms of the tester location (phase 0, is first phase, phase -1 is 
  // returned  if the label location is on the last phase of HFM patterns).
  //
  // If use_to_check_label is TRUE, the phase return value will be 0..NumStates*2, instead
  // of 0..NumStates. This is used to check to see if the location of the label is valid for
  // a start or end label. A start label is valid if phase = 0 (the first of the  user vectors
  // executed in the tester cycle), a end label is valid if the phase is equal to the last
  // of the user vectors in one tester cycle. For example, for an evX6 pattern, a phase value 
  // will be 3 with use_to_check_label and 0, with use_to_check_label equal to FALSE.
  //-------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------
  int GetLabelLoc (const char* label_name, 
		   int& phase, 
		   int tester_view = FALSE, 
		   EVL_PatLabelUsage label_type = EVL_UseAsStart,
		   int use_to_check_label = FALSE);

  //-------------------------------------------------------------------------------------------------------
  // Returns the repeat count for the specified vector if a rpt micro instruction is present, otherwise
  // this method will return 1. 
  //-------------------------------------------------------------------------------------------------------
  int GetRepeatCount(int vector_offset, boolean& rptp_flag);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  static void EVp_SetSectionIndexes (EVf_FlexVToc *VToc, int *SectIndexes);

  //-------------------------------------------------------------------------------------------------
  // Opens the flex file and retrieves the VToc pointer for the execution
  // mode specified by the pattern type passed in.
  //-------------------------------------------------------------------------------------------------
  EVf_FlexFile *EVp_OpenFileToBlocks (EVf_FlexVToc *& VToc, 
				      EVf_FlexToc *& WSToc, 
				      const EV_PatternType& pat_type,
				      UTL_SrcBlkType block_type = UTL_NormalBlk,
				      int data_ratio = 1);

  //-------------------------------------------------------------------------------------------------------
  // Returns the type of compression that was used for the pin data.
  //-------------------------------------------------------------------------------------------------------
  EVf_WriteMode GetPinCompressionType() { return EVf_ltxzipCompressed; }

  //-------------------------------------------------------------------------------------------------------
  // Returns the number of scan vectors that are contained by this pattern.
  //-------------------------------------------------------------------------------------------------------
  int GetNumScanVectors();

  void SetIndirectDataFlag()    { Flags.p.UseIndirectData = TRUE; }
  boolean GetIndirectDataFlag() { return Flags.p.UseIndirectData; }

  //-------------------------------------------------------------------------------------------------------
  // internal function used to Initialize Virtual Memory arrays prior to a vector compile or a
  // GetVectorData. This functions recreates memory for the virtual memory arrays (after the previous compile
  // the arrays memory was deleted, this is done to prevent problems with multiple processes trying to
  // access the same memory) and intializes their contents.
  //-------------------------------------------------------------------------------------------------------
  void InitializeVMArrays();


  //-------------------------------------------------------------------------------------------------------
  // Returns the "decompiled" ascii representation of the vector at specified location. 
  // The method will return 0 upon successful completion and -1 (non zero) if there is a error.
  //-------------------------------------------------------------------------------------------------------
  int GetVectorData(int vector_offset, char* vector_str, int vector_str_size, const char** waveform_ref, 
		    const char** header, int hide_scan_fills = 0, bool include_separators = true);

  //-------------------------------------------------------------------------------------------------------
  // returns vector data as above method, but the header id is returned instead of the header string, 
  // and a array of color indexes is also returned. 
  //-------------------------------------------------------------------------------------------------------
  int GetVectorData(int vector_offset, char* vector_str, int vector_str_size, const char** waveform_ref, 
		    const EV_HeaderId& header_id, char* colors, int hide_scan_fills = 0, bool include_separators = true,
		    bool cleanup_vm_arrasys = true);

  //-------------------------------------------------------------------------------------------------------
  // accepts an array of vector cell ids and a signal header and returns the vector data as a string
  // and a array of color indexes is also returned. 
  //-------------------------------------------------------------------------------------------------------
  int GetVectorDataString(char* vector_str, int vector_str_size, int16* vec_data,
			  EVO_SignalHeader* sh, char* colors, int hide_scan_fills = 0, 
			  bool include_separators = true);


  // -------------------------------------------------------------------------
  // Returns an array of cellids for a given pin and workspace block
  // The offset and size of vectors is also returned in the offset and size
  // arguments.
  // -------------------------------------------------------------------------
  int16* GetPinVectorBlock(int block_num, int pgid, int& start_loc, int& size);

  //-------------------------------------------------------------------------------------------------------
  // Get the alias character for a pin at the specified vector. 
  // The scan_bit_number is used only if the pattern is scan pattern.
  //-------------------------------------------------------------------------------------------------------
  char GetPinAlias(int vector_offset, int pgid, int scan_bit_number = -1);

  //-------------------------------------------------------------------------------------------------------
  // Returns the per vector WFTRefids for the pattern. This is needed when checking the domains in a tightly 
  // coupled domain group.  The return value will be false if there is an error.
  //-------------------------------------------------------------------------------------------------------
  bool GetWFRefIds(std::vector<int>& wftrefids);

  //-------------------------------------------------------------------------------------------------------
  // Returns the vector count for each vector the pattern. This is needed when checking the domains in a tightly 
  // coupled domain group.  The return value will be false if the pattern contains instructions other than
  // rpt and nop.
  //-------------------------------------------------------------------------------------------------------
    bool GetVecCounts(std::vector<int>& vec_counts);

  //-------------------------------------------------------------------------------------------------------
  // Returns the Ascii data for the specified pin_number in vector_str. The data_index parameter
  // returns the location in the array that the data was found at.
  //-------------------------------------------------------------------------------------------------------
    const char* GetDataForPin(int pin_number, const char* vector_str, int& data_index, EV_HeaderId& header_id, int targetDataRatioIndex);

  //---------------------------------------------------------------------------------
  // This method retrieves the background vector using the background_id.
  //---------------------------------------------------------------------------------
  const char* GetBackgroundVectorString(const char* background_id) const;

  //-------------------------------------------------------------------------------------------------------
  // Displays error message that the epf is corrupt.
  //-------------------------------------------------------------------------------------------------------
  void DisplayCorruptFileError(int action = EVP_CorruptFileContinue) const;

  //-------------------------------------------------------------------------------------------------------
  // returns the number of labels that are contained in the pattern.
  //-------------------------------------------------------------------------------------------------------
  int GetNumLabels () const;
                                
  //-----------------------------------------------------------------------------------
  // Returns a list of pins used for accessing scan pins on the reference DPM pattern.
  // This method is called on the CPM controlling pattern. It gets a list of pins that
  // use PatSelect set to scan and then validates the cellid is used in the CPM pattern.
  //-----------------------------------------------------------------------------------
  EV_Pgid GetScanPinList();


#if !defined(STAND_ALONE)
  //---------------------------------------------------------------------------------
  // This method assigns a background id to a specific vector
  // Return 0 if successful.
  //---------------------------------------------------------------------------------
  int SetVectorBackgroundId(int vector_offset, const char* background_id);

  //---------------------------------------------------------------------------------
  // Checks the background_id to see if it is currently defined.
  // Return 0 if successful.
  //---------------------------------------------------------------------------------
  boolean IsValidBackgroundId(const char* background_id);

  //-------------------------------------------------------------------------------------------------------
  // returns the "decompiled" ascii representation of the background vector specified in the index
  // the returned string needs to be freed.  This is only needed to generate the string with older EPF files.
  //-------------------------------------------------------------------------------------------------------
  const char* GetBackgroundVectorString(int16* vec_data);

  //=======================================================================================================
  //=======================================================================================================
  // PatternExec and PatternLoader Support methods
  //=======================================================================================================
  //=======================================================================================================
    
  //-------------------------------------------------------------------------------------------------------
  // Sets status bits for PatternLoading.
  //-------------------------------------------------------------------------------------------------------
  void SetLoaderStatus (int bits);

  //-------------------------------------------------------------------------------------------------------
  // Reset status bits for PatternLoading.
  //-------------------------------------------------------------------------------------------------------
  void ResetLoaderStatus (int bits);

  //-------------------------------------------------------------------------------------------------------
  // Get Status Loader Bits
  //------------------------------------------------------------------------------------------------------- 
  EVP_PatternLVStatus GetLoaderStatus ();



  //-------------------------------------------------------------------------------------------------------
  // Mark/Clear current pattern's reloading flags (Vector, UI, UIRef, WFRefs)
  //-------------------------------------------------------------------------------------------------------
  void SetForcePatternReload (boolean reload_flag, ev_SiteNumber site = ev_AllSites);

  //-------------------------------------------------------------------------------------------------------
  // Set the force_pattern_reload, which would enable loading of the current pattern.
  // This flag would override respective skip_loading flag.
  //-------------------------------------------------------------------------------------------------------
  void SetForcePatternReloadFlags (EVP_PatternLVStatus);

  //-------------------------------------------------------------------------------------------------------
  // Reset the force_pattern_reload, which would disable loading of the current pattern.
  // This flag would override respective skip_loading flag. 
  //-------------------------------------------------------------------------------------------------------
  void ResetForcePatternReloadFlags (EVP_PatternLVStatus);


  //-------------------------------------------------------------------------------------------------------
  // Check the respective force_pattern_reload flag, which indicates loading of the current pattern.
  //-------------------------------------------------------------------------------------------------------
  boolean CheckForcePatternReloadFlag (EVP_PatternLVStatus, EV_Cpgid groupid);
  //-------------------------------------------------------------------------------------------------------
  // Sets this patterns FromPattern, the pattern that was executed before this one.
  //-------------------------------------------------------------------------------------------------------
  void SetFromPattern (const PatternLV *) { /* UDIG, PENDING: Remove this API */ }
    
  //-------------------------------------------------------------------------------------------------------
  // Initializes this patterns FromPattern to NULL;
  //-------------------------------------------------------------------------------------------------------
  void SetFromPattern () { /* UDIG, PENDING: Remove this API */ }
    
  //-------------------------------------------------------------------------------------------------------
  // Return pointer to this Patterns FromPattern.
  //-------------------------------------------------------------------------------------------------------
  PatternLV *GetFromPattern () const { return NULL; /* UDIG, PENDING: Remove this API */ }
    
  //-------------------------------------------------------------------------------------------------------
  // Sets this patterns ToPattern, the pattern that follows this pattern in execution.
  //-------------------------------------------------------------------------------------------------------
  void SetToPattern (PatternLV *) { /* UDIG, PENDING: Remove this API */ }
    
  //-------------------------------------------------------------------------------------------------------
  // Initializes this patterns ToPattern to NULL.
  //-------------------------------------------------------------------------------------------------------
  void SetToPattern () { /* UDIG, PENDING: Remove this API */ }
    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to this patterns ToPattern
  //-------------------------------------------------------------------------------------------------------
  PatternLV *GetToPattern () const { return NULL; /* UDIG, PENDING: Remove this API */ }
    
  //-------------------------------------------------------------------------------------------------------
  // Returns this patterns Pmid (pattern memory id)
  //-------------------------------------------------------------------------------------------------------
  int GetPmid () const { return -1; /* UDIG, PENDING: Remove this API */ }
    
  //-------------------------------------------------------------------------------------------------------
  // Set the Pmid for this pattern, this is called by PSeq_loader.
  //-------------------------------------------------------------------------------------------------------
  void SetPmid (int) { /* UDIG, PENDING: Remove this API */ }
    
  //-------------------------------------------------------------------------------------------------------
  // Returns the offset, number of vectors into the PatternMemory were this pattern is located.
  //-------------------------------------------------------------------------------------------------------
  int GetPmidOffset () const { return 0; /* UDIG, PENDING: Remove this API */ }
    
  //-------------------------------------------------------------------------------------------------------
  // Sets the offset, number of vectors into the PatternMemory were this pattern is located.
  //-------------------------------------------------------------------------------------------------------
  void SetPmidOffset (int) { /* UDIG, PENDING: Remove this API */ }

  //-------------------------------------------------------------------------------------------------------
  // Returns the local VectorID for the specified global vectorid.
  // if vecid is not found in the LVectorIdToVectorId lookup, a new
  // entry will be made in it, and the signal header id will be checked
  // to see if it is new. If the signal header is new, and new entry 
  // will be made in the LSHidToSHid array.
  //-------------------------------------------------------------------------------------------------------
  int GetLVectorId( int vecid, int mark_file_dirty = TRUE);

  //-------------------------------------------------------------------------------------------------------
  // Returns the Local WFTRefid which represents the specified wftrefid.
  // If the wftrefd is new the LWFTRefIdToWFTRefID lookup array will be 
  // updated with a new entry. NOTE: this should only be used if the
  // file format is EPF. suppress_file_dirty is used for temporary changes
  // made when adding ka transition vector.
  //-------------------------------------------------------------------------------------------------------
  int GetLWFTRefID(WFTRefID& wftrefid, boolean suppress_file_dirty = FALSE);


  //=======================================================================================================
  //=======================================================================================================
  // Scan Pattern Load support Support methods
  //=======================================================================================================
  //=======================================================================================================


  //-------------------------------------------------------------------------------------------------------
  // loads the micro-instructions for scan patterns (DPM) by using the workspace for the original instructions
  // (rpts) and combining those instructions with the SHD information contained in scan_shd_info. This
  //-------------------------------------------------------------------------------------------------------
  int LoadScanMicroInstFromWS(int NumVecs, 
			  int Offset, 
			  int block, 
			  WSVectorDataStorage *ws_vptr, 
			  MicroInstParser *uTable, 
			  MicroInstTable *uData,
			  int scan_load_offset,
			  int num_load_vectors,
			  int* scan_shd_info) const;

  //-------------------------------------------------------------------------------------------------------
  // loads the micro-instructions for scan patterns (DPM) by reading the file for the original instructions
  // (rpts) and combining those instructions with the SHD information contained in scan_shd_info. This
  //-------------------------------------------------------------------------------------------------------
  int LoadScanMicroInstFromFile(EVf_FlexVToc* vtoc, 
				int section_index, 
				int addr_index, 
				int Offset, 
				MicroInstParser *uTable, 
				MicroInstTable *uData,
				int scan_load_offset,
				int num_load_vectors,
				int* scan_shd_info) const;
    

  //-------------------------------------------------------------------------------------------------------
  // Returns the number of scan pins that are contained in this pattern. This value is set
  // at the begining of pattern load, and thus is only valid for the pattern load etic.
  //-------------------------------------------------------------------------------------------------------
  int GetNumScanPins() { return GetNumScanPinsSubObj(); }
  

  //=======================================================================================================
  //=======================================================================================================
  // The following methods are for TimingValidate
  //=======================================================================================================
  //=======================================================================================================

  //--------------------------------------------------------------------------------
  // ReadCellTransitions: Reads the PatternLV CellTransition information from
  // the flex file. This should only be called when it is neccesary to have
  // the CellTransition data in memory (when doing a DebugDump and When doing
  // TimingValidate. When you are done using the data call RemoveCellTransitions
  // to remove the data from shared memory.
  //--------------------------------------------------------------------------------
  int ReadCellTransitions();


  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the CellTransitionTable for the specified pin.
  // If the pin is not a pin in the pattern NULL will be returned. This is an
  // inline method.
  //-------------------------------------------------------------------------------------------------------
  EV_IdTransitTbl* GetCellTransitionTable(int pin);

  //-------------------------------------------------------------------------------------------------------
  // EnableCellTransitionCache, Enables caching of virtual memory pointers to the
  // Cell Transition table. This method is used by Timing Validate to speed up the
  // reading of the cell transitions.
  //-------------------------------------------------------------------------------------------------------
  void EnableCellTransitionCache()  { CellTransitionTable.EnableCache(); }

  //-------------------------------------------------------------------------------------------------------
  // DisableCellTransitionCache, Disables caching of virtual memory pointers to the
  // Cell Transition table. This method is used by Timing Validate to speed up the
  // reading of the cell transitions.
  //-------------------------------------------------------------------------------------------------------
  void DisableCellTransitionCache() { CellTransitionTable.DisableCache(); }


  //--------------------------------------------------------------------------------
  // Remove the shared memory used by the CellTransition table, when the data is
  // no longer required.
  //--------------------------------------------------------------------------------
  void RemoveCellTransitions();

  
  //-------------------------------------------------------------------------------------------------------
  //  Returns the Location where the specified from_gcell->to_gcell transition first occurs in the pattern object.
  //  for the specified pin. This method loop through each block of data in the pattern and
  //  check to see if that block is in the workspace. If the data is in the workspace, the
  //  GetTransitionLocation() method will be called in the workspace to see if the transitions
  //  occurs in that block. If the block is not in the workspace, the vector data will be read
  //  from the flex file and checked for the specified transition. This process will continue
  //  on each block of the pattern until the transition is found. This method is used by
  //  Timing Validate to report the location of a timing error. If the transition is not found
  //  the return value will be -1.
  //-------------------------------------------------------------------------------------------------------
  int GetTransitionLocation (int pin, int from_gcell, int to_gcell);

  //=======================================================================================================
  //=======================================================================================================
  // The following methods are used by patternTool for incremental editing or creation
  // of the pattern object.
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Create Vectors in the work space. This functionwill create vectors (allocate space and set data
  // to 0 ) before the vector number specified. The method will return 0 upon successful completion and
  // -1 (non zero) if there is a error.
  // This method is called when creating a new pattern from scratch.
  //-------------------------------------------------------------------------------------------------------
  int CreateVector(int num_vectors, EV_HeaderId header_id, const char *wf_ref);

  //-------------------------------------------------------------------------------------------------------
  // Insert Vectors in the work space. This function will insert vectors (allocate space and set data 
  // to 0 ) before the vector number specified. The method will return 0 upon successful completion and
  // -1 (non zero) if there is a error.
  //-------------------------------------------------------------------------------------------------------
  int InsertVector(int vector_number, int num_vectors = 1);

  //-------------------------------------------------------------------------------------------------------
  // This methods deletes vectors in the work space starting at the specified vector number.
  // The method will return 0 upon successful completion and -1 (non zero) if there is a error.
  //-------------------------------------------------------------------------------------------------------
  int DeleteVector(int vector_number, int num_vectors = 1);

  //-------------------------------------------------------------------------------------------------------
  // This method is used to modify the vector data within the pattern. The header_index parameter specifies
  // the index of the header to be used to parse the vector data (e.g., if the vector has 3 headers, and
  // the header_index is 1, the 2nd header will be used to parse the vector data). This method can only be 
  // called in RANDOM mode.
  //-------------------------------------------------------------------------------------------------------
  int ChangeVectorData (int vector_offset, const char* vector_str, int header_index, 
			int translate_vector = TRUE, int overlay_care_pins = -1);

  //-------------------------------------------------------------------------------------------------------
  // this method is used to change the waveform ref on the specifed vector. The header_index parameter
  // specifies which waveform ref to change (if this vector only has one header the header_index should
  // be 0).  This method can only be called in RANDOM mode.
  //-------------------------------------------------------------------------------------------------------
  int ChangeWaveformRef (int vector_offset, const char* vector_str, const char* waveform_ref, 
			 int last_vector = FALSE, int new_vector = FALSE);

  //-------------------------------------------------------------------------------------------------------
  // This method checks micro instruction string for correct syntax, and returns TRUE if it can
  // be parsed successfully.
  //-------------------------------------------------------------------------------------------------------
  int ValidateMicroInst(const char *micro_inst);

  //-------------------------------------------------------------------------------------------------------
  // This method Parses the micro instruction at the specified vector. A pointer to the
  // micro instruction object is returned which contains "compiled" information for the 
  // micro instruction.
  //-------------------------------------------------------------------------------------------------------
  const MicroInstParser* ParseMicroInst (int vector_offset);

  //-------------------------------------------------------------------------------------------------------
  // Remove all the comment text associated with the specified vector.
  //-------------------------------------------------------------------------------------------------------
  int RemoveComment (int vector_offset);

  //-------------------------------------------------------------------------------------------------------
  // Remove a specific line of comment text of the specified vector. If the comment type is
  // EV_COMMENT_AT_VECTOR the comment will be removed from the vector and the reference to it will be
  // removed from the work space also.
  //-------------------------------------------------------------------------------------------------------
  int RemoveComment (int vector_offset, int occurance,
		     EV_VectorCommentType comment_type = EV_COMMENT_AT_VECTOR);


  //-------------------------------------------------------------------------------------------------------
  // Removes the specfied label from the pattern (removes from label table and work space, does
  // not update micro instructions that refer to this label. That will occur when the labels are
  // resolved again.
  // The method will return 0 upon successful completion and -1 (non zero) if there is a error.
  //-------------------------------------------------------------------------------------------------------
  int RemoveLabel (const char* label_name);

  //-------------------------------------------------------------------------------------------------------
  // Cleans up after reading a vector, this must be called after all operations are done that involve
  // Getting or Setting vector data (when the work space is in RANDOM mode). (GetVectorData, ChangeVectorData,
  // ChangeWaveformRef). This should be the last function call before the Tool (function) goes back to the
  // wait state.
  //-------------------------------------------------------------------------------------------------------
  void VectorOperationsComplete();


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  const char* GetHeaderName(int vector_offset);
    

  //-------------------------------------------------------------------------------------------------------
  // Returns the Waveform reference name for the specified vector and the specified header number.
  //-------------------------------------------------------------------------------------------------------
  const char* GetWaveformRef (int vector_offset);
    

  //-------------------------------------------------------------------------------------------------------
  // Returns all the comments for the specified vector. The comments parameter will be filled with the
  // comment text, the comment_types parameter will contain the comment_types for each of the comments.
  // The return value is the number of comments that are contained on the specified vector.
  //-------------------------------------------------------------------------------------------------------
  int GetComments (int vector_offset, ConstCharPtrArray& comments, VIntArray& comment_types);

  //-------------------------------------------------------------------------------------------------------
  // Returns the number of comment lines that are contained by the vector at the specified offset.
  //-------------------------------------------------------------------------------------------------------
  int GetNumComments(int vector_offset);
  //-------------------------------------------------------------------------------------------------------
  // Returns the comment text for the specified vector.
  //-------------------------------------------------------------------------------------------------------
  const char* GetComment (int vector_offset, EV_VectorCommentType *comment_type, int occurance =  0);


  //-------------------------------------------------------------------------------------------------------
  // This methods will substitute the all uses of the from_header to the to_header  in the specified 
  // range of vectors. For example, the call ChangeSignalHeader(0, 10, header0, header3) will cause
  // all vectors in the range of 0-10 that contain header0 to be changed to header3.
  //-------------------------------------------------------------------------------------------------------
  int ChangeSignalHeader (int start_vector, 
			  int num_vectors, 
			  const EV_HeaderId& from_header_id,
			  const EV_HeaderId& to_header_id); 
  //-------------------------------------------------------------------------------------------------------
  // Reads the edit support data from the file. This data includes data only required
  // while editting the pattern. This includes PatRefReqTable usage counts, etc.
  //-------------------------------------------------------------------------------------------------------
  int ReadEditSupportData();

  //-------------------------------------------------------------------------------------------------------
  // Returns True is edit support data has been paged into the object.
  //-------------------------------------------------------------------------------------------------------
  int EditSupportDataPagedIn() { return Flags.p.EditSupportPagedIn; }

  //=======================================================================================================
  //=======================================================================================================
  // Label access methods
  //=======================================================================================================
  //=======================================================================================================
        
  //-------------------------------------------------------------------------------------------------------
  // Returns the vector count between the start_addr and the stop_addr (including repeat on the 
  // start vector, but not the end vector, the repeat count of the end vector is return in the
  // repeat count parameter.
  //-------------------------------------------------------------------------------------------------------
  int GetVectorCount (int start_addr, int stop_addr, int &repeat_count, EVL_PatLabelUsage mode = EVL_UseAsStart);

  //-------------------------------------------------------------------------------------------------------
  // returns the LabelID for th specified label.
  // This method will return -1 if the label name is not a valid label in this pattern.
  //-------------------------------------------------------------------------------------------------------
  int GetLabelId(const char* label_name);


  //---------------------------------------------------------------------------------------------------
  // Returns the label address (offset from the begining of the pattern) for the specified labelid.
  // This method will return -1 if the labelid is not a valid label in this pattern. The label
  // location is return in terms of the tester location if tester_view is TRUE (for VX250 DVM or
  // VX500 Cpm DVM patterns), for all other pattern types (SVM and HFM pattern types) the label
  // location is always in terms of the tester location (the address of the DPM memory which 
  // contains upto 4 user vectors). phase 0, is first phase, phase -1 is  returned  if the label 
  // location is on the last phase of HFM patterns).
  //
  // If use_to_check_label is TRUE, the phase return value will be 0..NumStates*2, instead
  // of 0..NumStates. This is used to check to see if the location of the label is valid for
  // a start or end label. A start label is valid if phase = 0 (the first of the  user vectors
  // executed in the tester cycle), a end label is valid if the phase is equal to the last
  // of the user vectors in one tester cycle. For example, for an evX6 pattern, a phase value 
  // will be 3 with use_to_check_label and 0, with use_to_check_label equal to FALSE.
  //-------------------------------------------------------------------------------------------------------

  //---------------------------------------------------------------------------------------------------
  int GetLabelLoc (int labelid, 
		   int& phase, 
		   int tester_view = FALSE, 
		   EVL_PatLabelUsage label_type=EVL_UseAsStart,
		   int use_to_check_label = FALSE);
  
  //=======================================================================================================
  //=======================================================================================================
  // Methods to modify the PatternLV_Label Table
  //=======================================================================================================
  //=======================================================================================================
  

  //-------------------------------------------------------------------------------------------------------
  // Returns the index in the label table which contains the previous label (i.e., the label
  // that occurs imediately before the new label). If the label is the first label in the pattern
  // a value of -1 is returned. This method is used to help with calculating the start count of the
  // new label.
  //-------------------------------------------------------------------------------------------------------
  int GetPeviousLabelIndex (int loc);


  //-------------------------------------------------------------------------------------------------------
  // Returns the the label name of the label at the specified index in the label table.
  //-------------------------------------------------------------------------------------------------------
  const char* GetLabelName(int index);



  //=======================================================================================================
  //=======================================================================================================
  // scan pattern validation support methods
  //=======================================================================================================
  //=======================================================================================================
  //-----------------------------------------------------------------------------------
  // Returns TRUE if the background vectors in the pattern are consistent with respect
  // to scan pins.
  //-----------------------------------------------------------------------------------
  boolean ValidBackgroundVectors();

  int FindStringInField(const char* string, ev_FindInField field, int current_offset, int &alt_offset, int search_forward = 1, int case_sensitive = 1);
  //-----------------------------------------------------------------------------------
  // Returns the offset of the specified label in the pattern or -1 if it is not found.
  //-----------------------------------------------------------------------------------
  int FindLabelOffset(const char* label, int current_offset, int &alt_offset, int search_forward = 1, int case_sensitive = 1);

  //-----------------------------------------------------------------------------------
  // Returns the offset of the specified uinst in the pattern or -1 if it is not found.
  //-----------------------------------------------------------------------------------
  int FindMicroOffset(const char* uinst, int current_offset, int &alt_offset, int search_forward = 1, int case_sensitive = 1);

  //=======================================================================================================
  //=======================================================================================================
  // file support methods (write flex/evo)
  //=======================================================================================================
  //=======================================================================================================


  //-------------------------------------------------------------------------------------------------------
  // Returns true if the file needs to be updated. Also checks to make sure the .flex file and .cpg
  // file exist or not and have write rights. Prompts the user to save the changes. If user answers
  // do not save the changes or the pattern was not dirty, the function returns FALSE. If the 
  // check_translations_rights is TRUE, the method will check for file existance and right 
  // permission.
  //-------------------------------------------------------------------------------------------------------
  int FileUpdateRequired(int check_translations_rights = FALSE);


  //-------------------------------------------------------------------------------------------------------
  // Sets the LV File TransactionCount. Used to validate with TransactionCount stored in PatternGroup.
  //-------------------------------------------------------------------------------------------------------
  void SetLVFileTransactionCount (int count);
   
  //-------------------------------------------------------------------------------------------------------
  // Gets the LV File TransactionCount. Used to validate with TransactionCount stored in PatternGroup.
  //-------------------------------------------------------------------------------------------------------
  int GetLVFileTransactionCount () const;

  //-------------------------------------------------------------------------------------------------------
  // This method is called by TIPattern and evc_Pattern to save the PatternLV to the .epf file.
  // The return value is the status, 0 for success, non zero if there is an error. If change_overlay_path 
  // is TRUE and the pattern is Overlayed, the epf path will be set back to the original path when the epf 
  // data is writen.  
  //-------------------------------------------------------------------------------------------------------
  int SaveEpfFile (boolean change_overlay_path = TRUE);



  //=======================================================================================================
  //=======================================================================================================
  // Incremental Update methods
  //=======================================================================================================
  //=======================================================================================================
    
  //-------------------------------------------------------------------------------------------------------
  // notify other patternlv object of a change in label for example
  //-------------------------------------------------------------------------------------------------------
  virtual void SetAncChange__vtl (BaseStatusObj *descendent, const EVO_Status &des_status, EVO_StatusData *des_data);

  //-------------------------------------------------------------------------------------------------------
  // notify the thread object of a change in pattern
  //-------------------------------------------------------------------------------------------------------
  void UpdateThreadDependants(BaseSymbol *thread);
    
  //-------------------------------------------------------------------------------------------------------
  // Process changes to pattern information that was caused by other objects.
  //-------------------------------------------------------------------------------------------------------
  void ChangeNotify(EVP_PatternLVStatus status, EVP_PatternLVEvent change_type);


  //=======================================================================================================
  //=======================================================================================================
  // The following methods are used for the per pin dirty and period dirty flags
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Check to see if the specified gcell is part of this pattern, if it is mark the
  // specified pin dirty. This is done by checking the wftids that this pattern uses
  // to see if the gcell is used or not.
  //-------------------------------------------------------------------------------------------------------
  void CheckAndSetPinDirty(int pin, EVP_GCellID& gcell);

  //-------------------------------------------------------------------------------------------------------
  // Check all patterns to see if the speficied wftnameid is used and mark the period
  // corresponding to it dirty if it is used.
  //-------------------------------------------------------------------------------------------------------
  void CheckAndSetPeriodDirty(int wftidname);


  //=======================================================================================================
  //=======================================================================================================
  // Misc RunTime system support 
  //=======================================================================================================
  //=======================================================================================================
  //-------------------------------------------------------------------------------------------------
  // Initializes loader status TestProgram Cache
  //-------------------------------------------------------------------------------------------------
  virtual void InitTPCache__vtl(evc_prog_reset_t mode=EVCByPassTPA);

  //=======================================================================================================
  //=======================================================================================================
  // PatternTranslation support methods (run-time)
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // This method is used to send a message to Ev_exec to cause the specified vector to be translated
  // or queued up for translation depending on the change type.
  //-------------------------------------------------------------------------------------------------------
  int TranslateVector(UTL_TranslationType vec_type, int loc, int num_pins = 0, int16* vecdata=  NULL);

  //=======================================================================================================
  //=======================================================================================================
  // The following methods are used for Removable Pattern Management
  //=======================================================================================================
  //=======================================================================================================
    
  //-------------------------------------------------------------------------------------------------------
  // Returns the size (number of vectors) of the removable WorkSpace
  //-------------------------------------------------------------------------------------------------------
  int GetWSDataSize() const;
    
  //-------------------------------------------------------------------------------------------------------
  // Increments the WSDataSize PatternLV data member by the specified size.
  //-------------------------------------------------------------------------------------------------------
  void IncWSDataSize(int size);
    
  //-------------------------------------------------------------------------------------------------------
  // Sets the WSTransactionCount. This method is called TestProg and the PatternWorkSpace.  The WSTransactionCount
  // is used by the system to determine which removable workspace space should be paged out first. It keeps
  // track of the number of times
  //-------------------------------------------------------------------------------------------------------
  void SetWSTransactionCount(int count);

  //-------------------------------------------------------------------------------------------------------
  // Returns the translation count for this PatternLV. This is used to determine which
  // removable WorkSpace is the oldest.
  //-------------------------------------------------------------------------------------------------------
  unsigned32 GetWSTransactionCount() const;


    
    
  //=======================================================================================================
  //=======================================================================================================
  // Misc pattern object support methods
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void SetOverlayMode(int overlaying_lv);


  //=======================================================================================================
  //=======================================================================================================
  // PWTBase functions for PatternLV (These are not virtual methods in the new pattern object model,
  // a wrapper has been created for each method to access the __vtl function that contains the code).
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // indicates that this object can be cached or not
  //-------------------------------------------------------------------------------------------------------
  boolean CacheableObject__vtl();             
  boolean CacheableObject() { return CacheableObject__vtl(); }           

  //-------------------------------------------------------------------------------------------------------
  // Returns the Number of cycles (counts) for for the pattern object for the current context.
  //-------------------------------------------------------------------------------------------------------
  int NumCycles() const;
    
  //-----------------------------------------------------------------------------
  //  Returns the number of vectors to be loaded into the tester memory. This
  //  Method should only be used by methods in the PatternLoad process. 
  //
  //  Note: PatternLV has a method GetPatternSize() which returns the number of
  //        vectors that are contained in the user pattern (for scan patterns
  //        this number can be different than the number of vectors to load.
  //        Any method intereseted in the number of user vectors (i.e., pattern
  //        tool display methods should use the GetPatternSize() method of
  //        PatternLV.
  //-----------------------------------------------------------------------------
  int NumVectors() const;
    
  //-------------------------------------------------------------------------------------------------------
  // Returns the Number of Pins for for the pattern object for the current context.
  //-------------------------------------------------------------------------------------------------------
  int NumPins() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the GlobalID for the specified vector & pin of the pattern object in the current context.
  //-------------------------------------------------------------------------------------------------------
  EVP_GlobalID &GetGlobalID (int loc, int pin = -1);
    
  //-------------------------------------------------------------------------------------------------------
  // Returns the Number of labels for the specified vector of the pattern object in the current context.
  //-------------------------------------------------------------------------------------------------------
  int NumLabels(int loc);

  //-------------------------------------------------------------------------------------------------------
  // Returns the label for the specified vector of the pattern object in the current context.
  //-------------------------------------------------------------------------------------------------------
  const char* GetVectorLabel(int loc, int index);

  //=======================================================================================================
  //=======================================================================================================
  // Debug dump methods
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // display contents of MicroInstTable for debug purposes
  //-------------------------------------------------------------------------------------------------------
  void DumpMicroInstTable();

  //-------------------------------------------------------------------------------------------------------
  // display contents of MicroInstRefTable for debug purposes
  //-------------------------------------------------------------------------------------------------------
  void DumpMicroRefTable();




  //=======================================================================================================
  //=======================================================================================================
  // Misc Access methods
  //=======================================================================================================
  //=======================================================================================================


  //-------------------------------------------------------------------------------------------------------
  // Returns the CommonPatternGroupID for this load variation
  //-------------------------------------------------------------------------------------------------------
  EV_Cpgid GetCpgid() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns a reference to the WFTIDS for source load variation, if this is generic Lv
  //-------------------------------------------------------------------------------------------------------
  const EV_WFTidArray& GetWFTidArray() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns a reference to the WFTIDS for this load variation
  //-------------------------------------------------------------------------------------------------------
  const EV_WFTidArray& GetWFTidArrayI() const { return lv_wftids; }

  //-------------------------------------------------------------------------------------------------------
  // Returns EV_WFTNameId for given vector location
  //-------------------------------------------------------------------------------------------------------
  EV_WFTNameId GetWFTNameID (int vector_offset);    

  //-------------------------------------------------------------------------------------------------------
  // Returns the GCell for the specified pin and location. This method is used by the timing
  // validate software to create the GCell-> GCell Transition list. This is done by fist checking 
  // to see if the vector for the specified location is in the workspace. If it is the workspace 
  // the GetLevelData method is called to get the Cellid, if it is not in the workspace, the
  // vector data for that pin will be read from the .flex file. The cellid is then converted
  // to a gcellid and the value of that gcellid is returned.
  //-------------------------------------------------------------------------------------------------------
  int GetGCellID (EV_Pgid pin, int loc, int *scan_cell = NULL,int scan_element_num = -1);
      
  //-------------------------------------------------------------------------------------------------------
  // returns the string which repesents the pattern type for this load variation.
  //-------------------------------------------------------------------------------------------------------
  const char* GetPatternTypeName() const;

  //-------------------------------------------------------------------------------------------------------
  // returns the string which repesents the pattern exec mode for this load variation.
  //-------------------------------------------------------------------------------------------------------
  const char* GetPatternExecModeName() const;


  //-------------------------------------------------------------------------------------------------------
  //-----------------------------------------------------------------------------------------------------
  const IntArray* GetLtoGWftreIds() const { return (const IntArray*)&LWFTRefIdtoGWFTRefId; }

  //-------------------------------------------------------------------------------------------------------
  // Set the contents of the LWFTRefIdtoGWFTRefId lookup array. This is used for translations
  // of newly created MSDI patterns. When they are created the lookup is copied from the
  // generic patternlv object.
  //-----------------------------------------------------------------------------------------------------
  void SetLtoGWftreIds(IntArray* ltogwftrefids) { LWFTRefIdtoGWFTRefId = *ltogwftrefids; }

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  const int GetNumLocalWftreIds() const { return LWFTRefIdtoGWFTRefId.LargestDefined() +1; }

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  const EV_HeaderIdArray* GetLtoGSHIds() const { return  (const EV_HeaderIdArray*)&LSHIdtoGSHId; }

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to LtoGVectorIds.
  //-------------------------------------------------------------------------------------------------------
  const IntArray* GetLtoGVectorIds() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the a pointer to the LtoGCellIds.
  //-------------------------------------------------------------------------------------------------------
  const Int2dArray* GetLtoGCellIds() const;

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  const IntArray* GetLtoGWFTRefGroupIds() const { return (const IntArray*)&LWFTRefGroupIdtoGroupId; }


  //=======================================================================================================
  //=======================================================================================================
  // The following methods are public but should only be used with caution. 
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // This method initialize the decompile pattern cache. It is used if the 
  // calling programs needs to decompile a large number of vectors. It should
  // be called before any call to GetVectorData.
  //-------------------------------------------------------------------------------------------------------
  void InitPatternDecompile(int start_vector, int all_vectors = FALSE);

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the pattern decompile cache is enabled.
  //-------------------------------------------------------------------------------------------------------
  int DecompileCacheEnabled() { return Flags.p.CacheDecompileData; }
    
  //-------------------------------------------------------------------------------------------------------
  // This method cleans up the decompile pattern cache. It must be called when
  // all the decompiling is complete.
  //-------------------------------------------------------------------------------------------------------
  void EndPatternDecompile();

  //-------------------------------------------------------------------------------------------------------
  // SetArtSegmentTest
  //-------------------------------------------------------------------------------------------------------
  static void SetArtSegmentTest() { ArtSegmentTest = TRUE; }

  //-------------------------------------------------------------------------------------------------------
  // Returns PinDirtyBits array (used for translation by TranslationMethods only, DO NOT USE).
  //-------------------------------------------------------------------------------------------------------
  IntArray& GetPinDirtyBits() { return GetPinDirtyBitsSubObj(); }


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  int OverlayedPatternLV() { return Flags.p.OverlayedPat; }

    boolean ContainsExternalLabel() { return Flags.p.ContainsExternalLabel; }
  void SetExternalLabelFlag(boolean containsLabel) { Flags.p.ContainsExternalLabel = containsLabel; }

  //-------------------------------------------------------------------------------------------------------
  // Return the pointer to the TriggerReference object. For MSDI patterns 
  // the pattern can be used by multiple PatSetup objects. To get the correct
  // TriggerRefSet the groupid is used to determine which TriggreRefSet information
  // to return.  If the pattern is not an MSDI pattern NULL will be returned.
  //-------------------------------------------------------------------------------------------------------
  const ev_TriggerReferenceSet *GetMSDITriggerRefs () const;


  //-------------------------------------------------------------------------------------------------------
  // LastVecToUpdate is set by the patternTool and is used to determine which vectors
  // to do a partial translation on. When a vector is tranlated the whole vector group is
  // read from the workspace. The problem is if the user modified all the vector is the group
  // the changes for each vector needs to be sent to the workspace before the translation
  // is done. This will help the EndVectorData method determine which vectors the trsnslate
  // method needs to be called on.
  //-------------------------------------------------------------------------------------------------------
  void SetLastVecToUpdate(int srcvec) { LastVecToUpdate = srcvec; }

  int GetLastVecToUpdate() { return LastVecToUpdate; }

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  boolean ResolveUIRefs (std::vector<PatternLV*>& PatSet, const char* ThreadName, bool displayErrors) const;


#else


  // ------------------------------------------------------------------------------
  // Returns WFTRefIds used in the pattern.
  // ------------------------------------------------------------------------------
    std::set<int>& GetWFTRefids() { return lv_wftrefids; }


  // ------------------------------------------------------------------------------
  // Translates a user vector (source vector) at compile time.
  // ------------------------------------------------------------------------------
  int TranslateUserVector (int16* vector_data, 
			   int num_pins, 
			   const char* micro_instr, 
			   EVP_VectorID& vector_id);

  // ------------------------------------------------------------------------------
  // Translates a user label (source label) at compile time. Sets the LabelIndex
  // data member for the DestLV label, and returns the status.
  // ------------------------------------------------------------------------------
  int AddTranslatedLabel (const char* label_name);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void ClearCurrentMicroInstr() { CurrentMicroInstr = NULL; }

  void ClosePattern();

#endif // !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // Returns the number of pins that this load variation spans. This number is not the number of pins
  // in the pattern (there can be pins that are not used in this pattern, i.e., this pattern only uses
  // pins 20-39, the fisrt 20 pins are unused but the total pins this pattern spans is 40).
  //-------------------------------------------------------------------------------------------------------
  int GetTotalPins() const;        

  //-------------------------------------------------------------------------------------------------------
  // Returns the int array that contains the pin type info for pins in this load variation. Pins that
  // are not used will have a type of EV_WS_PIN_NOT_USED.
  //-------------------------------------------------------------------------------------------------------
  short* GetPinTypes() const;

  const MicroInstTable* GetMicroInstTable () const { return MicroInstDataPtr.dref(); }
  const MicroInstRefTable* GetMicroInstRefTable () const;


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void CleanupVectorData();

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void ResizeMulitAliasData(const EVO_SignalHeader* sh);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void DeleteMulitAliasData();


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void DisableCache();        // inline, disable caching ws_ptr and group_ptr



  //-------------------------------------------------------------------------------------------------------
  // Returns True if the pin is dirty, False if not
  //-------------------------------------------------------------------------------------------------------
  boolean PinDirty(int pgid) const;

  //-------------------------------------------------------------------------------------------------------
  // Sets the value of the PinDirty bit for the specified pin
  //-------------------------------------------------------------------------------------------------------
  void SetPinDirtyBit(int pgid, boolean value);


  //-------------------------------------------------------------------------------------------------------
  // Returns the VectorID for the specified vector.
  //-------------------------------------------------------------------------------------------------------
  EVP_VectorID GetVectorID(int vector_number, boolean DoPartial = FALSE);


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  int GetPatternLVID() const { return PatternLVID; }

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  int GetNumInvalidVectors() { return NumInvalidVectors; }

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the micro instruction parser for this patternlv object. If the parser
  // does not already exist it will be created and returned.
  //-------------------------------------------------------------------------------------------------------
  MicroInstParser* GetMicroInstParser() const;

  // ---------------------------------------------------------------------------
  // APIs for domain pattern select support (EVP_DomainPSelId)
  // ---------------------------------------------------------------------------

  // This method is used to return set of DomainPatSelId for the source pattern.
  // Use UTLDomainPatSelIdSupport to get per slice PatSelIds for given DomainPatSelId.
  // Returns empty set, for invalid source pattern or if pattern does not contain DomainPatSelId.
  void GetPatSelIdsByDomain(std::set<unsigned int>& domainPatSelIdSupport) const;

  // This method is used to return set of PatSelId for the given digital slice of the pattern.
  // Use UTLPatSelectSupport to get additional information for given PatSelId.
  // Returns empty set, for invalid source pattern, digital slice or if pattern does not contain PatSelId.
  void GetPatSelIdsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& patSelIdSupport) const;

  // ---------------------------------------------------------------------------
  // APIs for domain direction id support (EVP_DomainDirId)
  // ---------------------------------------------------------------------------

  // This method is used to return set of DomainDirId for the source pattern.
  // Use UTLDomainDirIdSupport to get per slice DirIds for given DomainDirId.
  // Returns empty set, for invalid source pattern or if pattern does not contain DomainDirId.
  void GetDirIdsByDomain (std::set<unsigned int>& domainDirIdSupport) const;

  // This method is used to return set of DirId for the given digital slice of the pattern.
  // Use UTLDirIdSupport object to get additional information for given DirId.
  // Returns empty set, for invalid source pattern, digital slice or if pattern does not contain DirId.
  void GetDirIdsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& diridSupport) const;

  // ---------------------------------------------------------------------------
  // APIs for domain global waveform id support (EVP_DomainGWID)
  // ---------------------------------------------------------------------------

  // This method is used to return set of DomainGWid for the source pattern.
  // Use UTLDomainGWidSupport to get per slice GWids for given DomainGWid.
  // Returns empty set, for invalid source pattern or if pattern does not contain DomainGWid.
  void GetGWidsByDomain (std::set<unsigned int>& domainGWidSupport) const;

  // This method is used to return set of GWid for the given digital slice of the pattern.
  // Use UTLGWidSupport object to get additional information for given GWid.
  // Returns empty set, for invalid source pattern, digital slice or if pattern does not contain GWid.
  void GetGWidsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& gwidSupport) const;

  //***************************************************************************
  // Get the global Dir Ids and usages.
  //***************************************************************************
  int GetDirIds(std::vector<int> &dirIds, std::vector<int> &usage) const;

  //--------------------------------------------------------------------------------
  // Used by the PatternToolApi unit test to verify the contents of the compiled
  // background vector and default vectors. Decompiles the data in vector_data using
  // the default signal header to create either the background vector or the 
  // default vector depending on whether the vector that created the vector_data cellids
  // was a scan or parallel vector.
  //--------------------------------------------------------------------------------
    bool GetDecompiledVectorAliases(std::string& vec_aliases);


  //--------------------------------------------------------------------------------
  // Returns a per pin list of the cellids for the default vector. Each pin will have
  // one or more cellids (1 if the pin is dataRatio 1, more if the pins dataRatio is
  // > 1)
  //--------------------------------------------------------------------------------
    std::vector<std::vector<short int>> GetDefaultVectorCellIds();  

protected:

  //=======================================================================================================
  //=======================================================================================================
  // Scan Pattern Compile support methods
  //=======================================================================================================
  //=======================================================================================================

  //--------------------------------------------------------------------------------
  // This method checks the signal header to see if this vector is a scan vector
  // or not. If it is a scan vector and the ScanChainLength has not been set yet 
  // (i.e., this is the fist scan vector in the pattern), the ScanChainLegnth data
  // member will also be set. Status is returned, 0 -> OK, non-zero error (incomaptible
  // scan header).
  //--------------------------------------------------------------------------------
  int SetVectorType (EVO_SignalHeader* sh);    

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the specified signal header is compatible with the ScanHeaders that
  // are already used by this program.
  //-------------------------------------------------------------------------------------------------------
  int SignalHeaderCompatible(EVO_SignalHeader* sh);

  //--------------------------------------------------------------------------------
  // Update the contents of the pin_types array in PatternLV and the WorkSpace. This
  // Method adds the ScanPin types to the pin_types array. status is returned (0 -> good,
  // non-zero->error).
  //--------------------------------------------------------------------------------
  int UpdatePinTypesForScan (EVO_SignalHeader* sh);    


  //=======================================================================================================
  //=======================================================================================================
  // The following methods are support methods for pattern compile.
  //=======================================================================================================
  //=======================================================================================================

#if !defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // destructor for the PatternLV object
  //-------------------------------------------------------------------------------------------------------
  ~PatternLV();
#endif // !defined(STAND_ALONE)

 
  //-------------------------------------------------------------------------------------------------------
  // This method fills in data for the vect_attrs and vector_data member elements
  // by converting the character into an EV_Attr and Data.
  //-------------------------------------------------------------------------------------------------------
  unsigned32* CondensedAsciiToInt(char* data, int num_pins, int radix, int pins_per_char, 
				  int &num_elements, int &num_bits_valid);


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  int AddBlockToFile ();


  //-------------------------------------------------------------------------------------------------------
  // This method converts an array unsigned32s to an Ascii string represented
  // in the specified radix.
  //-------------------------------------------------------------------------------------------------------
  void IntToCondensedAscii (unsigned32 *data, int num_pins, int num_elements, int radix, 
			    int pins_per_char, char* ascii_data);


  //-------------------------------------------------------------------------------------------------------
  // creates the micro instruction parser object
  //-------------------------------------------------------------------------------------------------------
  void    CreateMicroInstParser();

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void EnableCache();         // inline, enable caching ws_ptr and group_ptr
    

  //-------------------------------------------------------------------------------------------------------
  // Sets the PatternCount of the LoadVariation.
  // This method should only be called by pattern translators.
  //-------------------------------------------------------------------------------------------------------
  void SetPatternCount (int count) { PatternCount = count; }
  
  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void SetPatternType(const EV_PatternType& pattype) { Pattern_type = pattype; }
  


  //---------------------------------------------------------------------------------
  // This method gets the vector_data and VectorId for the specified vector.
  // It is used to preset these data members for compiles of partial vectors and
  // to read the vector data as part of the GetVectorData method.
  //---------------------------------------------------------------------------------
  int GetVectorInfo (EVP_PatternGroup* pg_ptr, 
		     int vector_offset, 
		     WSVectorDataStorage* ws_ptr, 
		     int read_only_processing = TRUE);


  //-------------------------------------------------------------------------------------------------------
  // Adds the label to the label table and updates the PatternWorkSpace with
  // the label id for this label. This method is called by ConvertVector and
  // AddLabel. The method will return 0 upon successful completion and -1 
  // (non zero) if there is a error.
  //-------------------------------------------------------------------------------------------------------
  int AddLabelInternal (int vector_offset, 
			 WSVectorDataStorage* ws_ptr,
			const char* label, 
			int start_count, 
			int stop_count);


#if !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // Returns the LocalLabelId for the specified global label. If the global label is
  // new, a new local label will be created.
  //-------------------------------------------------------------------------------------------------------
  int GetLocalLabelId(int glabelid);

  //-------------------------------------------------------------------------------------------------------
  // Returns the Global LabelId for the specified local label.
  //-------------------------------------------------------------------------------------------------------
  int GetGlobalLabelId(int llabelid);


  //=======================================================================================================
  //=======================================================================================================
  // Shared memory caching speedup methods
  //=======================================================================================================
  //=======================================================================================================


  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the specified generic micro-instruction is used in this pattern. The
  // format of the parameters is type = 1, 2, etc., inst = EVi_GENERIC_VLSI_REPEAT_CPU, etc.
  // instruction constants defined in GenericMicroInstr.h
  //-------------------------------------------------------------------------------------------------------
  boolean ContainsMicroInstr(int type, int inst_value) const;

  //-------------------------------------------------------------------------------------------------------
  // Check Conditional Recompile of the pattern
  //-------------------------------------------------------------------------------------------------------
  boolean CheckConditionalRecompile(double upf_file_rev);

  //-------------------------------------------------------------------------------------------------------
  // Reads the PatternLV data from the flex file specifed by the of the pat_name and file_name data members.
  // Return value = 0 is the method completed successfully, otherwise a number < 0 is returned. This function
  // reads the non translated pattern data for all pattern types. 
  //-------------------------------------------------------------------------------------------------------
  int ReadLoadVariationFromFile(int segment_index, int rec_instance);


  //=======================================================================================================
  //=======================================================================================================
  // The following methods are used to speed up pattern decompile by
  // caching data that is required.
  //=======================================================================================================
  //=======================================================================================================

     
  //-------------------------------------------------------------------------------------------------------
  // Initializes pattern workspace cache data for decompiling a vector.
  //-------------------------------------------------------------------------------------------------------
  void InitVectorDecompile(int vector_num);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void SetCPGPatternId(int cpgpatid) { CPGPatternId = cpgpatid; }

#endif // !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // This method is called before destructing a PatternLV that was created by spliting
  // a generic source. If the patternlv being destructed is a source pattern for an
  // evXn translation, this will remove those translations objects and destruct the
  // evXn PatternLV objects. This is only valid for Generic patterns and is called
  // by the Spilt translator.
  //-------------------------------------------------------------------------------------------------------
  void RemoveDependentTranslations();

  friend class UTL_BurstLoaderData;
  friend class EVP_PSeqLoader;
  friend class EVP_PSLData;
  friend class EVP_PatternExec;
  friend class WSVectorDataStorage;
  friend class EVA_PatternVec;
  friend class TranslationObj;
  friend class BaseTranslation;
  friend class BaseFdmTranslation;
  friend class EVO_TIPattern;
  friend class EVP_XnVectorGroup;
  friend class EV_RefSegmentLookup;
  friend class GenericTo_Split;
  friend class UTLPattern;
  friend class UTLPatternLV;
  friend class EVO_PatternMap;
  friend class UTLPatternSupport;
  friend class UTLSrcPatVarSupport;
  friend class UTLInstrPatVarSupport;
  friend bool  PatternContainsCpuInst(const EVO_TIPattern*);
  friend class UTLSureTestSupport;




  PatternLVFlags             Flags;

  int                        Size;                 // size of load variation
  int                        PatternCount;         // number of counts (RANDOM mode (only valid for DPM pats)
  EV_PatternType             Pattern_type;         // type of pattern (cpm, dpm, ...)


  EVf_OpenMode               file_open_mode;       // mode the file is opened for
  int                        work_space_mode;      // mode of operation for the work space (random or sequential) 
  EV_Pgid                    lv_pins;              // list of pins used in this load variation
  WordArray                  pin_types;            // list of pin types for all pins in this load variation
  int                        LVFileDirtyBits;      // dirty bits for PatternLV sections


  // The following data members are used for when compiling the
  // pattern vector data.

  int                        vec_offset;          // offset of the vector that the following data coresponds to
  VM_PinDataArray            vector_data;         // Data values for current vector
  
  static VM_PatDataPerDataRatio sm_AliasGroupIdContainer;  // contains per pin alias group id info for a single vector
  static VM_PatDataPerDataRatio sm_PSelIdContainer;        // contains per pin pattern select info for a single vector
  static VM_PatDataPerDataRatio sm_DirIdContainer;         // contains direction id info per-pin for a single vector

  // The following members are used for compiling default vector data

  EV_HeaderId            default_header_id;         // header id for the default vector
  EV_HeaderId            default_subset_header_id;  // header id for the default subset pins

#if defined(STAND_ALONE)
  WFTRefID               DefaultWFTName;          // nameid for default waveform reference
#else
  EV_WFTNameId           DefaultWFTName;          // nameid for default waveform reference
#endif // defined(STAND_ALONE)

  EVP_VectorID           VectorIDdata;            // contains  HeaderID/WftrefID pair
  int                    lvector_dir_id;          // temp storage for direction id which eventually goes into workspace
  int                    lvectorPSelId;           // temp storage for pattern select id which eventually goes into workspace
  EVP_DefaultVectorData  DefVectorData;           // contains a list of Default vectors compiled for different wftrefs

  sm_chrptr              DefaultVectorString;     // contains the default vector string if the default is used.
  EVP_ScanSupportDataPtr ScanSupportDataPtr;      // contains scan support data
  int                    CurrentBackgroundIndex;  // Current background index for storing in scan_offsets

  // the following members are used for pattern translation
    
  PatternEvoXrefPtr      EVOXref;                 // EVO line cross ref, used for translations to get source line given vector number
  int                    TranslationVec;          // vector to translate when doing partial translations.
  UTL_TranslationType     TranslationType;         // type of translation to perform.
  int                    TranslationStatus;       // Status of the last translation performed.
  EV_TranslationState    TranslationState;        // The state of the pattern translation, needs translating, in progress, done



  // the following data members are objects or pointers
  // to objects that are used by the pattern compiler
  
  TSLabelData              PatternLabels;        // contains the labels used by this pattern.
  MicroInstTablePtr        MicroInstDataPtr;     // pointer to  micro instruction table (data for  != NOP or RPT)
  MicroInstRefTablePtr     ReferenceTablePtr;    // pointer to the micro instruction reference class
  WSVectorDataStorageArray WorkSpaceArray;       // pointer to work space object (indexed by DataRatio)
  BaseSymbolPtr            TIPatternPtr;         // pointer to parrent TIPattern object
  PatternErrorObjectPtr       ErrorPtr;             // pointer to the pattern error object

  EVf_FlexFile*               cache_file_ptr;          // virtual pointer to flex file object for this Load Variation
  EVf_FlexToc*                cache_file_toc;          // virtual pointer to top level TOC for the flex file
  std::vector<EVf_FlexToc*>   *cache_ws_toc_array_ptr; // sbadalya 157754 05-20-2015
//   EVf_FlexToc*             cache_ws_toc;         // used in sequential mode, pointer to ws toc record
  WSVectorDataStorage*     cache_ws_ptr;         // virtual pointer to pattern work space, only use if valid
  static EVP_PatternGroup*    cache_pg_ptr;              // virtual pointer to the pattern group
  static PatternErrorObject*  cache_error_ptr;         // virtual pointer to the error object
  static MicroInstParser*     MicroInstParserArray[UTL_END_PATTERN_CONTENT_TYPES];    // pointer to the micro instruction parser

  VM_PinDataArray          PrevVectorData;       // Data values for previous vector (used for cell transitions)
  VM_PinDataArray          NextVectorData;       // Data values for next vector (used for cell transitions)
  DNT_CellTransitions         CellTransitionTable;     // contains list of cell to cell transitions that occured in this pattern

  // the following data members are used for compiling scan
  // patterns.

  static EVP_PerPinVecData    MultiAliasData;        // Temporary array for processing scan patterns and DataRatio > 1 (contains int16* (CellIds)) (accessed as [pin_index][vec_offset_index])
  static EVP_PerPinPatSelData MultiPatSelData;       // Temporary array for processing PatSelect data (accessed as [data_ratio_index][pin_index], Note: Different than MultiAliasData)
  static EVP_PerPinDirData    MultiDirData;          // Temporary array for processing Direction data (accessed as [data_ratio_index][pin_index], Note: Different than MultiAliasData)
  EVP_ScanDataPtr             ScanDataPtr;             // pointer to pattern scan data

  static int               VerboseTransValidate; // if TRUE, displays translation validation errors at compile time

  // The following data members are use to support the .epf format pattern file.
  // This format of pattern file contains the defintion of the signal header objects
  // and the AliasTable object. This is done so the patterns can be compiled completely
  // independent of the .eva file.
  
  boolean                  MicroCodeFirstFlag;

  EVP_TriggerRefDataPtr       TriggerRefDataPtr;

  // trigger ref data
  static std::string&      GetTriggerInstr();     // contains trigger instructions durring compile.
  static int               TriggerInstrLine;     // line number where the trigger string was found

  static VM_IntArray directionDirArray;   // temp array

  EVP_DspSupportDataPtr       DspSupportDataPtr;       // pointer to pattern Dsp Support data
  const char*              CurrentMicroInstr;

  EVP_IncrementalEditSupportPtr  IncrementalEditSupportPtr;

  static int16**           ScanIdToCellId;           // used to cache the scanid to cellid for pattern decompile
  int                      SegmentId;
  EV_Cpgid                 cpgid;          // id of the common pattern group that this pattern belongs to

#if !defined(STAND_ALONE)


  // The following data members are used to support reading patterns
  // that use the flex/cpg user model. These data members will be 
  // removed when the .epf user model is done.

  EV_WFTidArray              lv_wftids;      // List of wftids used in the load variation

  EVP_PatternLoadDataPtr      PatternLoadDataPtr;

  // The following data members are used for incremental editing of the
  // pattern object.


  static char**               CellIdToAlias;           // used to cache the cellid to alias for pattern decompile
  static char**               CellIdToColor;           // used to cache the cellid to color for pattern decompile.

  static int                  CachedCommentVectorNum;  // Vector number of cached comment data.
  static VectorCommentData*   CachedComment;           // Comment data cached for pattern tool display

  // The following data members are used to support incremental editting of the
  // pattern object for the .upf format pattern objects.

  IntArray             LWFTRefIdtoGWFTRefId;    // convert between local and global wftrefids
  EV_HeaderIdArray     LSHIdtoGSHId;            // convert between local and global signal header ids
  IntArray             LVectorIdtoVectorId;     // convert between local and global vectorids
  Int2dArray           LCellIdToCellId;         // convert between local cellid and cellid in the pattern group object.
  IntArray             LWFTRefGroupIdtoGroupId; // convert between local and global wftref groupids
  IntArray             LLabelIdToGLabelId;      // convert between local and global labelids

  int32                CPGPatternId;          // integer id for this pattern in the PatternGroup object.



  static int            ArtSegmentTest;    // TRUE if we are running the art_segement_lookup.test program
  EV_SegmentLookupPtr   SegmentLookup;     // Lookup used to convert between vectors/cycles/time

  int                   LastVecToUpdate;     // set by pattern tool when updating more than one vector
  static EV_Cpgid       ActiveCpgid;

#else
  static EVP_PatternGroup* cache_domain_pins_pg_ptr;  // virtual pointer to the pattern group for pins, MTD stand_alone compile
  std::set<int>         lv_wftrefids;
  VByteArray		SignalHeaderUsed;
  EV_HeaderIdArray      HeaderIdsUsedInPat;
  EV_SegmentLookup*     CachedSegmentLookup;  
#endif // !defined(STAND_ALONE)

  int                   NumInvalidVectors;   // keep track of invalid (empty) vectors in the pattern. The 
                                             // pattern cannot be saved if it contains invalid vectors.

  EVP_PinAliasMapSupportDataPtr PinAliasMapSupportDataPtr;    // pointer to PinAliasMap support object
  EVP_PinSupportDataPtr PinSupportDataPtr;    // pointer to Pin support object
  int                   PatternLVID;

  EVP_PerSliceIdSupport m_PSelIdSupport;        // Support object for PatSelect Id support.
  EVP_PerSliceIdSupport m_DirIdSupport;         // Support object for Direction Id support.
  EVP_PerSliceIdSupport m_GWIdSupport;          // Support object for Global Waveform Id support.
  EVP_PerSliceIdSupport m_DomainPSelIdSupport;  // Support object for Domain PatSelect Id support.
  EVP_PerSliceIdSupport m_DomainDirIdSupport;   // Support object for Domain Direction Id support.
  EVP_PerSliceIdSupport m_DomainGWIdSupport;    // Support object for Domain Global Waveform Id support.

#if !defined(STAND_ALONE)

//=============================================================================================
// Shared memory virtual functions (__vtl).
//=============================================================================================



  //-------------------------------------------------------------------------------------------------
  // Print out debug information about the PatternLV class
  //-------------------------------------------------------------------------------------------------
  virtual void TSDebugDump(FILE *file = stderr, unsigned int indent =0, const char* selector = NULL) const;


  //-------------------------------------------------------------------------------------------------------
  // Returns True if the period LTSA is dirty for the specified wftnameid, False if not
  //-------------------------------------------------------------------------------------------------------
  boolean PeriodLTSADirty(int wftnameid) const;

  //-------------------------------------------------------------------------------------------------------
  // Sets the value of the Period LTSA bit for the specified wftnameid
  //-------------------------------------------------------------------------------------------------------
  void SetPeriodLTSADirtyBit(int wftidname, boolean value);


  //=======================================================================================================
  //=======================================================================================================
  // Scan Pattern Load support methods
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Unsubmits the Cells that are used by this pattern from the pattern group. 
  // This method is when a pattern is being recompiled (user modifed the .evo when
  // an there was existing flex file), or if there is a fatal compile error.
  //-------------------------------------------------------------------------------------------------------
  void UnSubmitPatternCells();
  //-------------------------------------------------------------------------------------------------------
  // Adds the specified patrefid to the Wftid. If it does not already
  // exist the newid parameter will be set to TRUE.
  //-------------------------------------------------------------------------------------------------------
  void AddWFTid(const EV_WFTid& wftid, int& newid);

  //-------------------------------------------------------------------------------------------------------
  // Removes the specified patrefid from the PatReqIDList.
  //-------------------------------------------------------------------------------------------------------
  void RemoveWFTid(const EV_WFTid& wftid);


#endif // !defined(STAND_ALONE)

  //=======================================================================================================
  //=======================================================================================================
  // Sub Object access methods
  //=======================================================================================================
  //=======================================================================================================
  
  //------------------------------------------------------------------------------------------------------
  // Returns pointer to the ScanData sub object. If the object does not already exist it will be
  // created and then the pointer will be returned.
  //------------------------------------------------------------------------------------------------------
  EVP_ScanData* GetScanData() const;

  //------------------------------------------------------------------------------------------------------
  // Returns pointer to the IncrementalEditSupport sub object. If the object does not already exist it will be
  // created and then the pointer will be returned.
  //------------------------------------------------------------------------------------------------------
  EVP_IncrementalEditSupport* GetIncrementalEditSupport() const;

  //------------------------------------------------------------------------------------------------------
  // Returns pointer to the EVP_TriggerRefData sub object. If the object does not already exist it will be
  // created and then the pointer will be returned.
  //------------------------------------------------------------------------------------------------------
  EVP_TriggerRefData* GetTriggerRefData() const;

  //------------------------------------------------------------------------------------------------------
  // Returns pointer to the EVP_DspSupportData sub object. If the object does not already exist it will be
  // created and then the pointer will be returned.
  //------------------------------------------------------------------------------------------------------
  EVP_DspSupportData* GetDspSupportData() const;

#if !defined(STAND_ALONE)
  //------------------------------------------------------------------------------------------------------
  // Returns pointer to the EVP_PatternLoadData sub object. If the object does not already exist it will be
  // created and then the pointer will be returned.
  //------------------------------------------------------------------------------------------------------
  EVP_PatternLoadData* GetPatternLoadData() const;

#endif // !defined(STAND_ALONE)


  //================================================================================================================

public:
  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  EV_HeaderIdArray& GetScanHeaderIdsSubObj() const {return GetScanData()->GetScanHeaderIds(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  void GetSyncRefUsages (std::map<int, std::vector<std::pair<int,int> > > &sync_ref_usages) const;

  void AddSyncRefUsage (int syncrefid, int vector_offset);

  void RemoveSyncRefUsage (int syncrefid, int vector_offset);

protected:
  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  int& GetNumScanPinsSubObj() const {return GetScanData()->GetNumScanPins(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  IntArray& GetNumScanVectorsSubObj() const {return GetScanData()->GetNumScanVectors(); }

#if !defined(STAND_ALONE)

  //================================================================================================================

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  int& GetLVFileTransactionCountSubObj() const { return GetIncrementalEditSupport()->GetLVFileTransactionCount(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  IntArray& GetPinDirtyBitsSubObj() const { return GetIncrementalEditSupport()->GetPinDirtyBits(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  IntArray& GetPeriodLTSADirtyBitsSubObj() const { return GetIncrementalEditSupport()->GetPeriodLTSADirtyBits(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  int& GetWSDataSizeSubObj() const { return GetIncrementalEditSupport()->GetWSDataSize(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  unsigned32& GetWSTransactionCountSubObj() const { return GetIncrementalEditSupport()->GetWSTransactionCount(); }


#endif //!defined(STAND_ALONE)

  //================================================================================================================

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  IntArray& GetTriggerRefIdsSubObj() const { return GetTriggerRefData()->GetTriggerRefIds(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  Int2dArray& GetSyncRefUsagesSubObj() const { return GetTriggerRefData()->GetSyncRefUsages(); }

#if !defined(STAND_ALONE)
  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  ev_TriggerReferenceSet& GetTriggerRefSetSubObj() const { return GetTriggerRefData()->GetTriggerRefSet(); }

#endif // !defined(STAND_ALONE)

  //================================================================================================================


  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  IntArray& GetPinReferenceIdsSubObj() const { return GetDspSupportData()->GetPinReferenceIds(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  IntArray& GetPinReferenceIdTypesSubObj() const { return GetDspSupportData()->GetPinReferenceIdTypes(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  IntArray& GetPinReferencePinsSubObj() const { return GetDspSupportData()->GetPinReferencePins(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  ShmStringArray& GetPinReferencePinsStringSubObj() const { return GetDspSupportData()->GetPinReferencePinsString(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  IntArray& GetPinReferenceConflictsSubObj() const { return GetDspSupportData()->GetPinReferenceConflicts(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  bool GetPinReferenceConflictFlag() const { return GetDspSupportData()->GetDspConflictFlag(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  void SetPinReferenceConflictFlag(bool value) const { GetDspSupportData()->SetDspConflictFlag(value); }

#if !defined(STAND_ALONE)

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  EV_Pgid GetDspSendPinsSubObj() { return GetDspSupportData()->GetDspSendPins(); }

  //================================================================================================================

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  int32& GetLocationSubObj() const { return GetPatternLoadData()->GetLocation(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  int32& GetLoaderStatusSubObj() const { return GetPatternLoadData()->GetLoaderStatus(); }

  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  int32& Getcheck_skip_loadingSubObj() const { return GetPatternLoadData()->Getcheck_skip_loading(); }
  
  //------------------------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------------------------
  int32& Getforce_pattern_reloadSubObj() const { return GetPatternLoadData()->Getforce_pattern_reload(); }

  //================================================================================================================


  //================================================================================================================
#endif // !defined(STAND_ALONE)


  //================================================================================================================


private:
  //##################################################################################################
  // Private Member Functions 
  //##################################################################################################

  // Returns 24-bit domain_gwid_index upon success
  int AddGWIdToList(int vector_offset, int numPin, const char* background_id, int wft_nameid, 
                    const std::vector<unsigned int>& uniqueDataRatios,
                    const std::vector<EVP_PatRefReqTable*>& refreq_array);
  // Returns 24-bit domain_gwid_index upon success
    int ChangeVectorGWId(int vector_offset, int num_pins, const char*backgroundId, int wft_nameid, const std::vector<EVP_PatRefReqTable*>& refreq_array,
                         const std::vector<unsigned int>& uniqueDataRatios);

  // Returns 32-bit domain psel id, upon success
    int AddPSelIdToList(int vector_offset, int /* num_pins */, const char* background_id, const std::vector<unsigned int>& uniqueDataRatios);
  // Returns 32-bit domain psel id, upon success
  int ChangeVectorPSelId(int vector_offset, int /* numPin */, const char* backgroundId, const std::vector<unsigned int>& uniqueDataRatios);

  // Returns 32-bit domain direction id, upon success
int AddDirIdToList(int vector_offset, int num_pins, const char* background_id, const std::vector<unsigned int>& uniqueDataRatios);
  // Returns 32-bit domain direction id, upon success
  int ChangeVectorDirId(int vector_offset, int num_pins, const char*backgroundId, const std::vector<unsigned int>& uniqueDataRatios);

  //=======================================================================================================
  //=======================================================================================================
  // Pattern Compile Support methods.
  //=======================================================================================================
  //=======================================================================================================

#if !defined (STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // parses the data in vector_string using the specified signal header.
  // This method writes the aliasid for each pin in the vec_data array
  // that is passed in.
  //-------------------------------------------------------------------------------------------------------
  int ParseVector (EVO_SignalHeader* sh,
		   EVP_PatternGroup *pg_ptr,
		   const char* waveform_ref,
		   int wftrefidv,
		   std::vector<EVP_PatRefReqTable*>& refreq_array,
		   const char* vector_string,
		   int16* vec_data,
		   EVP_VecType vec_type,
		   int scan_chain_size_warning,
		   bool create_cellids_only = false,
		   int check_header = TRUE,
		   bool checkDriveOnly = false,
		   const char* old_waveform_ref = NULL);

#else // defined (STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // parses the data in vector_string using the specified signal header.
  // This method writes the aliasid for each pin in the vec_data array
  // that is passed in.
  //-------------------------------------------------------------------------------------------------------
  int ParseVector (EVO_SignalHeader* sh,
		   EVP_PatternGroup *pg_ptr,
                   int domain_index,
		   const char* waveform_ref,
		   int wftrefidv,
		   std::vector<EVP_PatRefReqTable*>& refreq_array,
		   const char* vector_string,
		   int16* vec_data,
		   EVP_VecType vec_type,
		   int scan_chain_size_warning,
		   bool create_cellids_only = false,
		   int check_header = TRUE,
		   bool checkDriveOnly = false,
		   const char* old_waveform_ref = NULL);


  //-------------------------------------------------------------------------------------------------------
  // initialize the header to parse the trigger data string.
  //-------------------------------------------------------------------------------------------------------
  void InitializeTriggerParsing(const char* triggers_data);
        
  //-------------------------------------------------------------------------------------------------------
  // Returns the Trigger instruction string for the next trigger instruction found
  // in the trigger_data. The trigger data is a comma separated list with TRIG, SYNC
  // or "," for each TriggerName contained in the SignalHeader. This method will return
  // NULL when the end of the list is found, otherwise it will return the trigger instruction
  // in the form or (EVTRIG or EVSYNC) TriggerRefName. The returned status will be 
  // 0 on success and non zero if there was a parse error.
  //-------------------------------------------------------------------------------------------------------
  const char* GetNextTrigInstr(int& status);

  //-------------------------------------------------------------------------------------------------------
  // Done parsing the TriggerRef instruction, Cleanup object for next parse.
  //-------------------------------------------------------------------------------------------------------
  void TriggerRefParsingComplete();

  //-------------------------------------------------------------------------------------------------------
  // Parse the Trigger Instructions at Compile Time. This will take a string in the
  // format of "TRIG,,SYNC" and compile the individual EVTRIG or EVSYNC instructions
  // to add them to the overall micro-instruction
  //-------------------------------------------------------------------------------------------------------
  int ParseTriggers (int vector_offset, 
		     WSVectorDataStorage* ws_ptr, 
		     EVO_SignalHeader* sh, 
		     int micro_id,
		     const char* trigger_string);

#endif // defined (STAND_ALONE)

  // -----------------------------------------------------------------------------
  // This method gets the micro instruction for the specified vector (including
  // trigger and dsp control info), and parses it if it contains triggers/dsp control. 
  // The return status will be 0 if there were no errors, and non zero if errors. 
  // -----------------------------------------------------------------------------
  int InitReferenceParseInternal(int vec);


//   // -----------------------------------------------------------------------------
//   // Returns maximum allowed trigger refs based on the tester type
//   // -----------------------------------------------------------------------------
//   static int GetMaximumTriggerRefs() { return 8; }

#if !defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Sets the alias id in the vec_data array for the specified pin. The input name
  // can contain a one or two characters. One character is the normal case (the alias
  // character). The two character case will occur for bus data. The second character
  // represents whether the data value for the alias character is a 0 or a 1 (Note
  // when data is expressed in hex notation, the first character must represent the
  // 0 data value).  I.e. if the waveform cell pairs A/B and the pattern data is  A21 
  // for an 8 pin bus, the data represented would be AABAAAAB. When the ParseVector 
  // parses A21 it is split up and sent to CompileCell as 8 calls with the name 
  // parameter set to  A0, A0, A1, A0, A0, A0, A0, A1. The data_index parameter specifies
  // where the cellid will be written to in the vector_data array.
  //-------------------------------------------------------------------------------------------------------
  int CompileCell  (EVP_PatRefReqTable* refreqs,
		    int wftid,
		    int wftrefid,
		    PerPinAliasMap& alias_map,
		    const char* name, 
		    int pin,
		    int pin_data_ratio,
		    int data_index,
		    EVP_PatternGroup* pg,
		    int16* vec_data, 
		    bool background_vec,
		    EVP_GCellType &gcell_type,
		    int bus_data = FALSE,
		    bool create_cellids_only = false,
		    int old_wftid = -1,
		    bool first_cell = false);
#else
  int CompileCell  (EVP_PatRefReqTable* refreqs,
		    int wftrefid,
		    PerPinAliasMap& alias_map,
		    const char* name, 
		    int pin,
		    int pin_data_ratio,
		    int data_index,
		    EVP_PatternGroup* pg,
		    int16* vec_data, 
		    bool background_vec,
		    EVP_GCellType &gcell_type,
		    int bus_data = FALSE);
#endif // !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // This method generates the VectorID for the new vector, updates the VectorTransitions and wftef for the PatternLV,
  // and writes the vector data to the work space at the specifed address. This method is used by PatternLV and
  // pattern translations to write the translated vector to the work space.
  //-------------------------------------------------------------------------------------------------------
  int EndVectorData(int vector_offset,
		    int16* vec_data,
		    int   translate_vector = TRUE);



  //---------------------------------------------------------------------------------
  // This method is used to compile the vector, and waveform_ref with the specified
  // signal and create the cellids into the vector_data data member of PatternLV. This
  // is used to translate vectors from one signal header to another without modifying 
  // the workspace.
  //---------------------------------------------------------------------------------
  int CreateCellIds(const char* vector_str, const char* waveform_ref, const EV_HeaderId& headerid);
  

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  

  //-------------------------------------------------------------------------------------------------------
  // This method performs all the processing needed to initialize the vector_data data
  // member with the compiled default vector for the specified wftrefid. The signal_header 
  // passed in is the signal header for the vector being compiled (not the default vector
  // signal header, this is used to determine which pins contents need to come from the
  // default vector and which pins will be filled in by the compile. The patten group pointer
  // is just passed in to so it does not have to be looked up again. The return value is the
  // return status; 0-> ok, non zero ->error.
  //-------------------------------------------------------------------------------------------------------
  int ProcessDefaultVector ( int wftrefid, EVP_PatternGroup* pg, EVO_SignalHeader* sh);


  //-------------------------------------------------------------------------------------------------------
  // ProcessScanCellTransitions - Increments/Decrements the CellTransition object for the 
  // from/to transition specified in the scan_chain. (from transition scan_chain[0]->scan_chain[1]
  //  is the first transition, the last transition is scan_chain[num_elements -2] -> scan_chain[num_elements -1].
  //-------------------------------------------------------------------------------------------------------
  void ProcessScanCellTransitions (int pin, int16* scan_chain, int num_elements, int usage, int increment);

  //-------------------------------------------------------------------------------------------------------
  // Process all the Cell to Cell transitions within the scan chains for all the
  // scan pin the signal header.
  //-------------------------------------------------------------------------------------------------------
  void ProcessScanTransitions(EVO_SignalHeader* sh,  int num_pins, int usage =1, int increment = TRUE);

  //-------------------------------------------------------------------------------------------------------
  // PrepareScanTransitions - Prepares the vector data arrays that are used with the ProcessCellTransitions
  // method so they contains the data to process the transitions between the last element of the
  // scan chain for the previous vector to the first element of the chain for the current vector.
  // The transitions in the scan chain are processed by the ProcessScanCellTransitions method. 
  // The sh prarameter is used to determine which pins are scan pins. The vector parameter is
  // an I/O parameter in which the contents for the scan pins will be updated. If the from_vector
  // parameter is TRUE, the method will copy the last element of the scan chain into the vector.
  // if the from_vector is FALSE, the method will copy the first element of the scan chain into
  // the vector.
  //-------------------------------------------------------------------------------------------------------
  void PrepareScanTransitions(EVO_SignalHeader* sh, int16* vector, int num_pins, int from_vector);


  //-------------------------------------------------------------------------------------------------------
  // Process all the Cell to Cell transitions within the pins that have DataRatio > 1
  //-------------------------------------------------------------------------------------------------------
  void ProcessMultiAliasDataTransitions(EVO_SignalHeader* sh,  int num_pins, int usage =1, int increment = TRUE);

  //-------------------------------------------------------------------------------------------------------
  // ProcessMultiAliasDataCellTransitions - Increments/Decrements the CellTransition object for the 
  // from/to transition specified in the MulitAliasData pin (DataRatio > 2). (from transition ma_vec_data[0]->ma_vec_data[1]
  // is the first transition, the last transition is ma_vec_data[data_ratio -2] -> ma_vec_data[data_ratio -1].
  //-------------------------------------------------------------------------------------------------------
  void ProcessMultiAliasDataCellTransitions (int pin, int16* ma_vec_data, int data_ratio, int usage, int increment);


  //-------------------------------------------------------------------------------------------------------
  // PrepareMulitAliasDataTransitions - Prepares the vector data arrays that are used with the ProcessCellTransitions
  // method so they contains the data to process the transitions between the last element of the
  // DataRatio for the previous vector to the first element of the DataRatio for the current vector.
  // The transitions in the pins which have DataRatio > 1 are processed by the ProcessDataRatioCellTransitions 
  // method.  The sh prarameter is used to determine which pins have DataRatio > 1. The vector parameter is
  // an I/O parameter in which the contents for the pins with DataRato > 1 will be updated. If the from_vector
  // parameter is TRUE, the method will copy the last element of the MultiAliasData into the vector.
  // if the from_vector is FALSE, the method will copy the first element of the MultiAliasData into
  // the vector.
  //-------------------------------------------------------------------------------------------------------
  void PrepareMultiAliasDataTransitions(EVO_SignalHeader* sh, int16* vector, int num_pins, int from_vector);


  //-------------------------------------------------------------------------------------------------------
  // Increments/Decrements the CellTransition object for the from/to cells specified.
  //-------------------------------------------------------------------------------------------------------
  void ProcessCellTransitions (int16* from_cell_ids, int16* to_cell_ids, int num_pins, int usage =1, 
			       int increment = TRUE, bool sllpins=true);


  //-------------------------------------------------------------------------------------------------------
  // Write the scan chains for the current vector (ScanData) to the workspace.
  //-------------------------------------------------------------------------------------------------------
  void WriteScanChainsToWS(int vector_offset, WSVectorDataStorage* ws_ptr, EVO_SignalHeader* sh,
			   int num_scan_elements);







  //-------------------------------------------------------------------------------------------------------
  // PatternLV copy constructor (clone an existing PatternLV object, NOT CURRENTLY IMPLEMENTED
  //-------------------------------------------------------------------------------------------------------
  PatternLV(const PatternLV& existing_obj);

    
  //-------------------------------------------------------------------------------------------------------
  // Set this object equal to another PatternLV object, NOT CURRENTLY IMPLEMENTED
  //-------------------------------------------------------------------------------------------------------
  PatternLV& operator=(PatternLV& existing_obj);  


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  int DefinePatternPinsI (const EV_HeaderId* header_ids, int num_headers, int create_pins);


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  PatternLV();                            // not implemented (do not use, not required)
    
    
  //-------------------------------------------------------------------------------------------------------
  // Sets the value of the Translated_LV data member
  //-------------------------------------------------------------------------------------------------------
  void SetTranslatedLV( int translated);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void ResetCachePtrs();     // inline, resets the cache ptrs to NULL

  void ResetCacheFilePtrs();  // inline, resets cache ptrs for files.

  //---------------------------------------------------------------------------------
  // Generates a reduced micro instruction used in the segment segment lookup.
  //---------------------------------------------------------------------------------
  unsigned64 GetReducedMicro(int vector_offset);

  //-------------------------------------------------------------------------------------------------------
  // GetWorkSpacePtr returns pointer to WS, if work space is not open and create_ws is
  // TRUE, it will create a ReadOnly work space which can be paged out by the system otherwise
  // the pointer returned will by NULL if the work space was not already opened
  //-------------------------------------------------------------------------------------------------------
  WSVectorDataStorage* GetWorkSpacePtr(bool& open_ws, 
                                       bool  create_ws, 
                                       bool disable_cache_pointers = false, 
                                       bool instr_specific = false,
                                       bool contains_pin_data = false,
                                       int  pin = -1);

  //-------------------------------------------------------------------------------------------------------
  // GetScanWorkSpacePtr returns pointer to Scan WS, if work space is not open and create_ws is
  // TRUE, it will create a ReadOnly work space which can be paged out by the system otherwise
  // the pointer returned will by NULL if the work space was not already opened
  //-------------------------------------------------------------------------------------------------------
  WSVectorDataStorage* GetScanWorkSpacePtr(bool& open_ws, bool  create_ws, bool disable_cache_pointers = false);

#if !defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Takes the WorkSpace for this PatternLV out of the removable workspace list (if it was removable)
  // and sets the Flag in the workspace to make it permanent.  This method is checks to see if the
  // Workspace is removable, if it is it calls TestProg_Stage2::MakeRemovableWSPermanent method to
  // make the workspace permanent.
  //-------------------------------------------------------------------------------------------------------
  void MakeWSPermanent();

  //-------------------------------------------------------------------------------------------------------
  // This method cleans up a load variation in preperation for retranslation. The contents of the 
  // patternlv are removed (lv_wftids, micro_instruction_table, label_table, workspace etc.
  // This is used by RemapPattern, and RecreateLV.  (unsubmit=TRUE, unsubmit pattern cells (RemapPattern))
  //-------------------------------------------------------------------------------------------------------
  void CleanLV(int unsubmit = FALSE);

  //-------------------------------------------------------------------------------------------------------
  // This method cleans up a load variation in preperation for retranslation. It will only be allowed
  // to be called if this load variatiion is a Translated_LV and the translation has been done already
  // at least once before (not a virtual function, if normal mode pattern returns 0 immediately).
  //-------------------------------------------------------------------------------------------------------
  int RecreateLV();

  //-------------------------------------------------------------------------------------------------------
  // Load from the Flexfile pattern vector data only those pins marked as "dirty"
  //-------------------------------------------------------------------------------------------------------
  boolean LoadDirtyPins (ev_SiteNumber site, 
			 int physical_addr_offset, 
			 boolean lCompositePattern = FALSE) const;

  //--------------------------------------------------------------------------------
  // fills in the parameters with extra information that is required to load
  // a scan pattern. Returns status == TRUE, if OK, FALSE if error.
  //--------------------------------------------------------------------------------
  int InitializeScanInfo( EVP_PatternGroup* dnt_pg_ptr, 
			   int  num_pins,
			   int* pin_list,
			   int  total_pins,
			   int& pins_to_shift,
			   eve_pat_scan_data& scan_data,
			   unsigned8*& period_ts,
			   MicroInstParser*& uTable,
			   MicroInstTable*& uData,
			   int complete_load);
  

  //-------------------------------------------------------------------------------------------------------
  // Load from the Flexfile pattern vector data for all pins
  //-------------------------------------------------------------------------------------------------------
  boolean LoadCompletePattern (ev_SiteNumber site, 
			       int physical_addr_offset, 
			       boolean lCompositePattern = FALSE) const;


  //-------------------------------------------------------------------------------------------------------
  // To remove warning PatternLV::Save hides the
  // function BaseStatusObj::Save(FILE*, int).
  //-------------------------------------------------------------------------------------------------------
  void Save(FILE * = stderr, int = 0){ EV_ASSERT0(FALSE ,"Method not defined"); }


  //-------------------------------------------------------------------------------------------------------
  // Increments/Decrements the CellTransition object for the from/to transition specified. the insert 
  // parameter specifies that this method is being called to insert the vectors. This is needed so
  // the method can properly adjust the transitions for ScanPins.
  //-------------------------------------------------------------------------------------------------------
  void ProcessCellTransitions (int from_vector, int to_vector, int usage =1, int increment = TRUE, int insert = FALSE);
    

  //-------------------------------------------------------------------------------------------------------
  // ProcessCellUsageChanges - updates the contents of the CellTable and WFTID for the specified
  //                           cellid and pin.
  //-------------------------------------------------------------------------------------------------------
  void ProcessCellUsageChanges(int pin, int cellid, int wftid,  EVP_PatternGroup* pg_ptr, 
			       EV_WFTData* wftdata, int usage, int delete_cell);

  //-------------------------------------------------------------------------------------------------------
  // Process changes in the CellTable and WFTID that are needed when a vector is
  // inserted or deleted.
  //-------------------------------------------------------------------------------------------------------
  void ProcessCellUsageChanges(int vector, int usage, int delete_cell);

    //DSP Send 3GL+ support
    //DSP Send data dirty flag
    boolean GetDspSendDataDirty();
    void    SetDspSendDataDirty(boolean dirty);

#endif // !defined(STAND_ALONE)
    


  //-------------------------------------------------------------------------------------------------------
  // Read the scan chains for the current vector from the workspace into ScanData.
  //-------------------------------------------------------------------------------------------------------
  void ReadScanChainsFromWS(int vector_offset, WSVectorDataStorage* ws_ptr, EVO_SignalHeader* sh, 
			    int num_scan_elements);

  //-------------------------------------------------------------------------------------------------------
  // Read the MultiAliasData for the current vector from the workspace.
  //-------------------------------------------------------------------------------------------------------
  void ReadMultiAliasDataFromWS(int vector_offset);


  //--------------------------------------------------------------------------------
  //  Mark all WFTDatas and its dependents dirty 
  //-------------------------------------------------------------------------------- 
  void SetWFTDataDirty();


public:

  //--------------------------------------------------------------------------------
  // Returns the Pin AliasMap support data object
  // Note: Returns NULL, if PinAliasMap support data object is not allocated.
  //       Use AllocatePinAliasMapSupportData() API once to allocate the support object.
  //-------------------------------------------------------------------------------- 
  EVP_PinAliasMapSupportData* GetPinAliasMapSupportData() const;

  //--------------------------------------------------------------------------------
  // Allocates and returns the Pin AliasMap support data object
  // Note: Returns NULL, if PinAliasMap support data object is not supported for current pattern variation.
  //       Only the source pattern variation is allowed to allocate Pin AliasMap support data object.
  //-------------------------------------------------------------------------------- 
  EVP_PinAliasMapSupportData* AllocatePinAliasMapSupportData();

  //--------------------------------------------------------------------------------
  // Returns the Pin support data object
  // Note: Returns NULL, if Pin support data object is not allocated.
  //       Use AllocatePinSupportData() API once to allocate the support object.
  //-------------------------------------------------------------------------------- 
  EVP_PinSupportData* GetPinSupportData() const;

  //--------------------------------------------------------------------------------
  // Allocates and returns the Pin support data object
  // Note: Returns NULL, if Pin support data object is not supported for current pattern variation.
  //       Only the source pattern variation is allowed to allocate Pin support data object.
  //-------------------------------------------------------------------------------- 
  EVP_PinSupportData* AllocatePinSupportData();

  //--------------------------------------------------------------------------------
  // Returns the ScanSupport data object
  // Note: Returns NULL, if ScanSupport data object is not allocated.
  //       Use AllocateScanSupportData() API once to allocate the support object.
  //-------------------------------------------------------------------------------- 
  EVP_ScanSupportData* GetScanSupportData() const;

  //--------------------------------------------------------------------------------
  // Allocates and returns the ScanSupport data object
  // Note: Returns NULL, if ScanSupport data object is not supported for current pattern variation.
  //       Only the source pattern variation is allowed to allocate ScanSupport data object.
  //-------------------------------------------------------------------------------- 
  EVP_ScanSupportData* AllocateScanSupportData();

  //--------------------------------------------------------------------------------
  // Returns the cache_scan_ws_ptr data member of the EVP_ScanData sub object.
  //--------------------------------------------------------------------------------
  WSVectorDataStorage* GetCachedScanWSPtr();

  //--------------------------------------------------------------------------------
  // Sets the cache_scan_ws_ptr data member of the EVP_ScanData sub object.
  //--------------------------------------------------------------------------------
  void  SetCachedScanWSPtr( WSVectorDataStorage* scan_ws_ptr);

  //--------------------------------------------------------------------------------
  // Returns the cache_scan_ws_toc data member of the EVP_ScanData sub object.
  //--------------------------------------------------------------------------------
  EVf_FlexToc* GetScanWSToc();

  //--------------------------------------------------------------------------------
  // Sets the cache_scan_ws_toc data member of the EVP_ScanData sub object.
  //--------------------------------------------------------------------------------
  void  SetScanWSToc( EVf_FlexToc* scan_ws_toc);


  // -----------------------------------------------------------------------------
  // Static method to return the number of the Radix names
  // -----------------------------------------------------------------------------
  static int GetNumRadixNames();

  // -----------------------------------------------------------------------------
  // Static method to return the radix name given the index
  // -----------------------------------------------------------------------------
  static const char* GetRadixNameByIndex(int index);

  // -----------------------------------------------------------------------------
  // Static method to return the radix name for given radix value
  // -----------------------------------------------------------------------------
  static const char* GetRadixNameByValue(int radix_value);

  // -----------------------------------------------------------------------------
  // Static method to return the radix value for the specified radix name
  // -----------------------------------------------------------------------------
  static int GetRadixValueByName(const char* radix_name);

  // -----------------------------------------------------------------------------
  // method to get/set the workspace TOC per data ratio.
  // -----------------------------------------------------------------------------
  EVf_FlexToc* GetCacheWSToc(int data_ratio);
  void SetCacheWSToc(int data_ratio, EVf_FlexToc* dr_toc);
};



inline int GetMicroIdRptCount(PatternLV* pat, micro_instr_id microid) 
{ 
  int rc = 1; if (microid.data == -1 || microid.id.inst_id == MICRO_ID_NOP) return 1;
  rc = pat->GetGenericRptCount(microid); 
  return rc;
}

// inline functions 


inline WSVectorDataStorage* PatternLV::
GetWSPtr(bool& opened_session, 
         bool create_ws, 
         bool disable_cache_pointers, 
         bool instr_specific)

{
  opened_session = FALSE;
  if (Flags.p.no_cache || cache_ws_ptr == NULL)
    cache_ws_ptr = GetWorkSpacePtr(opened_session, create_ws, disable_cache_pointers, instr_specific);
  return cache_ws_ptr;
}

inline WSVectorDataStorage* PatternLV::
GetScanWSPtr(bool& opened_session, bool create_ws, bool disable_cache_pointers)
{
  opened_session = FALSE;
  WSVectorDataStorage* cached_scan_ws_ptr = GetCachedScanWSPtr();
  if (Flags.p.no_cache || cached_scan_ws_ptr == NULL) {
    cached_scan_ws_ptr = GetScanWorkSpacePtr(opened_session, create_ws, disable_cache_pointers);
    SetCachedScanWSPtr(cached_scan_ws_ptr);
  }
  return cached_scan_ws_ptr;
}


inline void PatternLV::
SetFileDirtyBits (int bits)    { LVFileDirtyBits = LVFileDirtyBits | bits; }

inline const PatternErrorObject*
PatternLV::GetErrorPtr() const { return ErrorPtr.dref(); }

inline void PatternLV::
ClearFileDirtyBits (int bits)    { LVFileDirtyBits = LVFileDirtyBits & (~bits); }

inline int PatternLV::
FileDirtyBitSet (int bits)        { return (LVFileDirtyBits & bits); }

inline void PatternLV:: 
SetPatternSize(int size )  { Size = size; }


inline void PatternLV:: 
UpdatePatternCount(int count_offset)  { PatternCount += count_offset; }


inline const EV_Pgid &PatternLV::
GetLVPins () const                        { return lv_pins; };

inline void PatternLV::
SetTranslatedLV( int translated) { Flags.p.Translated_LV = translated; }

inline void PatternLV::
SetSourceLV(int source_lv) { Flags.p.SourceLV = source_lv; }

inline int PatternLV::
GetTranslatedLV() const { return Flags.p.Translated_LV; }

inline int PatternLV::
GetSourceLV() const { return Flags.p.SourceLV; }

inline void PatternLV::
SetTranslationState(EV_TranslationState trans_state) { TranslationState = trans_state; }

inline EV_TranslationState PatternLV::
GetTranslationState () { return TranslationState; }

inline int PatternLV::
GetTranslationVec() { return TranslationVec; }

inline void PatternLV::
SetupTranslation (UTL_TranslationType type, int loc)
{
  TranslationType = type;
  TranslationVec  = loc;
}

inline UTL_TranslationType PatternLV::
GetTranslationType()
{ return TranslationType; }

inline int PatternLV::
GetTranslationStatus() { return TranslationStatus; }

inline EV_HeaderId& PatternLV::
GetDefaultHeaderId() { return default_header_id; }

inline EV_HeaderId& PatternLV::
GetDefaultSubsetPinsHeaderId() { return default_subset_header_id; }

inline int PatternLV::
DefaultVectorUsed() { return Flags.p.using_default_vec; }

inline boolean PatternLV::
MicroInstrTableUsedI() const { return Flags.p.MicroInstTableUsed; }

inline boolean PatternLV::
ReferenceTableUsedI() const { return Flags.p.ReferenceTableUsed; }

inline void PatternLV::
EnableCache() { Flags.p.no_cache = FALSE; PatternLabels.EnableCache(); }

inline void PatternLV::
DisableCache() { ResetCachePtrs(); PatternLabels.DisableCache(); DisableTSCacheObjects(); }

inline void PatternLV::
ResetCachePtrs()
{
    // sbadalya 157754 05-20-2015
    delete cache_ws_toc_array_ptr;
    cache_ws_toc_array_ptr = NULL;

//   cache_ws_toc = NULL;   
  cache_ws_ptr = NULL;   
  PatternLV::cache_pg_ptr = NULL;   
  PatternLV::cache_error_ptr = NULL;
  Flags.p.no_cache = TRUE;      
    
}

inline void PatternLV::
ResetCacheFilePtrs()
{
  cache_file_ptr = NULL;
  cache_file_toc = NULL;
  
  // sbadalya 157754 05-20-2015
  delete cache_ws_toc_array_ptr;
  cache_ws_toc_array_ptr = NULL;
}


inline bool PatternLV::
GetGwidFlag() const { return Flags.p.EnableGWIDs; }

inline void PatternLV::
SetGwidFlag(bool val) { Flags.p.EnableGWIDs = val; }

inline bool PatternLV::
GetPSelIdFlag() const { return Flags.p.EnablePSELIds; }

inline void PatternLV::
SetPSelIdFlag(bool val) { Flags.p.EnablePSELIds = val; }

inline void PatternLV::
SetDirFlag(bool val) {Flags.p.EnableDirIds = val; }

inline bool PatternLV::
IsDirEnabled() const { return ( Flags.p.EnableDirIds == 1 ); }

inline bool PatternLV::
GetDataRatioAliasesDifferFlag() const { return (Flags.p.DataRatioAliasesDiffer == 1); }


inline EVP_PatternGroup* PatternLV::
GetPGPtr() { if (Flags.p.no_cache || cache_pg_ptr == NULL) cache_pg_ptr = cpgid.GetPatternGroup(); return cache_pg_ptr; }


inline EVP_PatternGroup* PatternLV::
#if !defined(STAND_ALONE)
GetPGDomainPinsPtr() { if (Flags.p.no_cache || cache_pg_ptr == NULL) cache_pg_ptr = cpgid.GetPatternGroup(); return cache_pg_ptr; }
#else
GetPGDomainPinsPtr() { if (Flags.p.no_cache || cache_domain_pins_pg_ptr == NULL) cache_domain_pins_pg_ptr = SAC_TestProg::GetPatternGroup(0); return cache_domain_pins_pg_ptr; }
#endif

inline int PatternLV:: 
GetPatternCountI()  const { return PatternCount; }

inline int PatternLV:: 
GetPatternSize() const 
{ return Size; }


inline int PatternLV:: 
GetPatternSizeInternal() const { return  Size; }



inline int PatternLV::
GetLabelIndex(const char* label_name)    { return PatternLabels.GetLabelIndex(label_name); }

inline     int PatternLV::
GetLabelInfo (int index, const char*& name, int& start_addr, int& start_count,
	      int& end_addr, int& end_count, int& lstats)

{
  return PatternLabels.GetLabelInfoI(index, name, start_addr, start_count, end_addr, end_count, lstats);
}

inline int PatternLV::GetLabelLoc (const char* label_name, 
				   int& phase, 
				   int tester_view, 
				   EVL_PatLabelUsage label_type,
				   int use_to_check_label)

{
  return PatternLabels.GetLabelLoc(label_name, phase, tester_view, label_type, use_to_check_label);
}


inline int PatternLV::
GetNumLabels() const            { return PatternLabels.GetNumLabels(); }

inline short* PatternLV::
GetPinTypes() const { return pin_types.GetArray(); }

inline int PatternLV::
GetTotalPins() const        { return pin_types.LargestDefined() +1; }


#if !defined(STAND_ALONE)



inline void  PatternLV::InitVectorDecompile(int vector_num)
{ if (DecompileCacheEnabled() && (cache_ws_ptr != NULL)) cache_ws_ptr->InitVectorDecompile(vector_num); }


inline EV_Cpgid PatternLV::
GetCpgid() const  { return cpgid; }    



inline int PatternLV::
GetLabelId(const char* label_name)    { return PatternLabels.GetLabelId(label_name); }




inline int PatternLV::
GetLabelLoc (int labelid, 
	     int& phase, 
	     int tester_view, 
	     EVL_PatLabelUsage label_type,
	     int use_to_check_label)

{
  return PatternLabels.GetLabelLoc(labelid, phase, tester_view, label_type, use_to_check_label);
}

inline int PatternLV::
GetPeviousLabelIndex (int loc)            { return PatternLabels.GetPreviousLabelIndex(loc); }

    
inline const char* PatternLV::
GetLabelName(int index)  { return PatternLabels.GetLabelNameI(index); }

inline int PatternLV::
GetWSDataSize() const { return GetWSDataSizeSubObj();}

inline void PatternLV::
IncWSDataSize(int size) { GetWSDataSizeSubObj() += size; }


inline unsigned32 PatternLV::
GetWSTransactionCount() const { return GetWSTransactionCountSubObj(); }

inline void PatternLV::
SetWSTransactionCount (int count) { GetWSTransactionCountSubObj() = count; }


inline void PatternLV::
VectorOperationsComplete() 
{ if (Flags.p.no_cache) 
  {
    CleanupVectorData(); 
  }
}

 
inline int PatternLV::
GetLVFileTransactionCount() const { return GetLVFileTransactionCountSubObj(); }
 
inline void PatternLV::
SetLVFileTransactionCount(int count) { GetLVFileTransactionCountSubObj() = count; }

//DSP Send dirty flag
inline boolean PatternLV::GetDspSendDataDirty()
    {
    return Flags.p.DspSendDirtyFlag;
    }

inline void PatternLV::SetDspSendDataDirty(boolean dirty)
    {
    Flags.p.DspSendDirtyFlag = dirty;
    }


#endif // !defined(STAND_ALONE)


#endif /* PATTERNLV_HXX */





// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:


