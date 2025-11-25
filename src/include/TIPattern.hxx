
#ifndef TIPATTERN_HXX
#define TIPATTERN_HXX
/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      EVO_TIPattern.hxx

   Created:
      3/10/93
      
   Purpose:
      Definition of the 4gl EVO_TIPattern object.  This object contains a list
      of the PatternLoadVariation objects. This object is a tester independent
      object that will be the users interface into the pattern system. It provides
      a wrapper around the PatternLV object functions. When one of the methods is
      called the wrapper will select the current PatternLV object to manipulate
      based on the current context.

   History:
     3/10/93     GLT   Created
     10/8/96     GLT   Modified to make it a true TesterIndependent Pattern Object.
     4/28/1997   HFZ   Added GetPhysicalAddr function wrapper declaration

 ***************************************************************************/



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
// The object is to be build for use in shared memory



#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif


#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

#ifndef CHRPTR_1D_ARRAY_HXX
#include <Chrptr1dArray.hxx>
#endif

#include <PinVars.h>

#endif // defined(STAND_ALONE)

#ifndef PATTERNLV_HXX
#include <PatternLV.hxx>
#endif

#ifndef PATTERN_ERROR_HANDLER_HXX
#include <PatternErrorHandler.hxx>
#endif

#ifndef PWT_BASE_HXX
#include <PWTBase.hxx>
#endif


#ifndef TRANSLATIONOBJ_HXX
#include <TranslationObj.hxx>
#endif


#include <string.h>
#include <stdio.h>


// Tool notification reason codes (passed as param2 of the window notify
// data, with EV_TI_PATTERN being param1)
enum EV_TIPAT_NOTIFY {
    EV_TIPAT_NT_MODIFY=1,   	    // Pattern was modified (note: the object
	    	    	    	    //   does not notify on modification, it
	    	    	    	    //   is up to the caller to signal this)
    EV_TIPAT_NT_DELETE,     	    // Pattern was deleted
    EV_TIPAT_NT_REMAP	    	    // Pattern was mapped to a different file
};


class PatternWS;                    // forward reference for PatternLVArray
  	

#if defined(STAND_ALONE)		 
#define NEW_BASESYM_OBJECT new
#define NEW_BASESHARED_OBJECT new
#define NEW_BASETYPED_OBJECT new
#else
#define NEW_BASESYM_OBJECT new(BASE_SYMBOL_SHMINFO)
#define NEW_BASESHARED_OBJECT new(BASE_SHMINFO)
#define NEW_BASETYPED_OBJECT new(BASE_TYPED_SHMINFO)
#endif


// ****************************************************************************
// LVEntryRec - contains information about a specific PatternLV object
// ****************************************************************************/

class LVEntryRec : public BaseSharedObject {
private:
  EV_PatternType    pat_type;
  int               lv_size;
  int               lv_count;
  int               translation_count;
  int               retranslation_aborted;
  PatternLVPtr      LVObjPtr;
  int               file_instance;

  LVEntryRec(const LVEntryRec& obj);         // not defined, do not use
  LVEntryRec& operator= (const LVEntryRec& obj);        // not defined, do not use

public:
  LVEntryRec(EV_PatternType pattern_type,
	     int size,
	     int count,
	     int trcount,
	     int retrans_aborted = FALSE);
      

  ~LVEntryRec() {}
  EV_PatternType     GetPatternType()                { return pat_type; }        
  void               SetPatternType(const EV_PatternType& pattype) { pat_type = pattype; }
  int                GetPatternSize()                { return lv_size; }
  void               SetPatternSize(int size)        { lv_size = size; }
  int                GetPatternCount()               { return lv_count; }
  void               SetPatternCount(int count)      { lv_count = count; }
  PatternLVPtr&      GetLVPtr()                      { return LVObjPtr; }

  void               SetLVPtr (const PatternLVPtr& lv_obj) { LVObjPtr = lv_obj; }

  int                GetTranslationCount()            { return translation_count; }
  void               SetTranslationCount(int trcount)   { translation_count = trcount; }
  int                RetranslationAborted()               { return retranslation_aborted; } 
  void               SetRetranslationAborted(int abort_retrans) { retranslation_aborted = abort_retrans; }
  void               SetFileInstance(int finstance) { file_instance = finstance; }
  int                GetFileInstance() { return file_instance; }
};


enum PatGenCheckFlagType {
  EVP_PatGenCheckNeeded = 0,
  EVP_PagGenCheckFailed,
  EVP_PatGenCheckPassed
};


// AliasMap data used for Creating the pattern
struct UPatAliasMapDefData {
   std::string Pins;
   std::string AlaisMapName;
};

// PinUsage data used for Creating the pattern
struct UPatPinUsageDefData {
   std::string Pins;
   std::string DigitalTypeName;
};


// Domain definition data used for Creating the pattern
struct UPatDomainDef {
   std::string        DomainName;
   int                DomainRatio;
   UTLPatternContent ContentType;
};


struct USubSetPinsDef {
    std::string  HeaderName;
    std::string  HeaderPins;
};

struct UBusDef {
    std::string HeaderName;
    std::string BusPins;
    int BusRadix;
};

struct UScanHeaderRec {
    std::string ScanPins;
    int ScanChainLen;
    int FillMode;
    std::string FillAlias;
};

struct UScanDef {
    std::string HeaderName;
    std::vector<UScanHeaderRec> ScanRecs;
};


// Pattern object data needed to create the pattern.
struct UPatDataDef {
    std::string patternPins;                     // string containing pattern pins expresison
    std::vector<USubSetPinsDef> subsetDefs;      // array of Subset pins SignalHeader definitions
    std::vector<UBusDef> busDefs;                // array of Bus Header defintions
    std::vector<UScanDef> scanDefs;              // array of Scan Header definitions.
    std::string defaultAliasMap;                 // string containing name of the default AliasMap
    std::vector<UPatPinUsageDefData> pinUsage;   // array of per pin PinUsage info 
    std::vector<UPatAliasMapDefData> aliasMaps;  // array of per pin AliasMap information
    std::string defaultAliases;                  // string containing default aliases for all the pattern pins,
                                                 // pins are in the order of the patternPins expression.
    std::string  defaultWaveformRef;             // string containing the Default WTFRef when creating a pattern.
    UPatDomainDef domainDef;                     // only required for MutiDomain patterns
    bool enablePatSelIds;                        // True if PatSelectIds are required.
    bool enableDirIds;                           // True if DirIds are required.
};


// DomainGroup definition data used for Creating the pattern
struct UPatDomainGroupDefData  {
    std::string DomainGroupName;
    int PeriodRatio;
    std::vector <UPatDomainDef> DomainData;
};


//typedef LVEntryRecPtr_array LVEntryRecArray;
class ev_ObjectDataTransport;	//Forward reference


class EVO_TIPattern : public EV_PWTBase {


	union TIPatternFlags {
		unsigned32 all;
		struct tipat_flags {
			BITFIELD13
			(
					unsigned32 ContainsGenericPat:1,          // TRUE -> if the this Pattern is a Generic pattern.
					unsigned32 EnableGwids:1,                 // TRUE if gwids are enabled for this pattern.
					unsigned32 PatGenCheckType:2,             // TRUE if patgen check has been done
					unsigned32 PatternTranslateState:2,       // tracks PatternLV translation state down in drivers
					unsigned32 PartialTranslationError :1, // TRUE if the pattern translation had an error, used to prevent saving bad patterns.
					unsigned32 PatternTranslationError :1, // TRUE if the pattern translation had an error, used to prevent saving bad patterns.
					unsigned32 SetupComplete :1,           // TRUE if SetupGenericPattern has been executed for the translation setup
					unsigned32 NewPattern :1,             // TRUE if cloned or newly created pattern
					unsigned32 EnablePSelIds:1,           // TRUE if pselids are enabled for this pattern.
					unsigned32 EnableDirIds:1,            // TRUE if direction ids are enabled for this pattern.
					unsigned32 PatternChanged:1,
					unsigned32 PerSiteExecution:1,
					unsigned32 SpareBits:19
			)
		} p;

		void Init() { all = 0; } // not generic and Digital defaults}
	};

public:

  //-------------------------------------------------------------------------------------------------
  // Constructor to create a name TIPattern object and provide the file name and pathname of the flex file
  //-------------------------------------------------------------------------------------------------
  EVO_TIPattern(const char* name);
    
    
  //-------------------------------------------------------------------------------------------------
  // copy constructor, used to clone a TIPattern object (this clone operation does not clone the flex file)
  // Currently this routine is not implemented. DO NOT USE.
  //-------------------------------------------------------------------------------------------------
  //        EVO_TIPattern(const EVO_TIPattern& existing_obj);
    
  //-------------------------------------------------------------------------------------------------
  // Destructor for the TIPattern object. This routine will destruct all load variation objects
  // contained in the TIPattern object and the TIPattern object itself.
  //-------------------------------------------------------------------------------------------------
  ~EVO_TIPattern();
    
   
  //-------------------------------------------------------------------------------------------------
  // Returns the path name to the directory that contains the epc file. If get_save_path
  // is TRUE and the pattern is overlayed (ie., the path has been changed to /tmp), the
  // path returned will be the path of the file befaore the overlay was done.
  //-------------------------------------------------------------------------------------------------
  const char* GetEpfPathName(boolean get_save_path = FALSE) const;


  //-------------------------------------------------------------------------------------------------
  // Returns the file name of the epf file
  //-------------------------------------------------------------------------------------------------
  const char* GetFileName() const;

  static std::string GetTmpUpfDir();
    static void RemoveTmpUpfDir();

#if !defined (STAND_ALONE)    


  //-------------------------------------------------------------------------------------------------
  // Create an empty New SingleDomainPattern. This method is used to create a pattern with a single domain from
  // the tool. If the namespace already exists, defaultAliasMap and digitalType can be passed as empty
  // and the new pattern will be created with the same defaultAliasMap and PinUsage as the first pattern
  // in the namespace. IF the defaultAliasMap or digitalType are empty and no patterns are in the namespace
  // CreateNewPattern will fail and return false.
  //-------------------------------------------------------------------------------------------------
  static bool CreateNewPattern(const std::string patternType,
			       const std::string& patternName,
			       const std::string& sourcePath,
			       const std::string& binaryPath,
			       const std::string& patNameSpace,
			       const std::string& pinList,
			       const std::string& defaultAliasMap,
			       const std::string& digitalType);
      


  //-------------------------------------------------------------------------------------------------
  // Create a SingleDomainPattern. This method is used to create a pattern with a single domain from
  // the tool. It contains all the information needed to create a pattern that has 10 vector with the
  // default alias values, and the default WaveformRef for one Domain. It create the TIPattern object
  // and the Generic PatternLV for it.
  //-------------------------------------------------------------------------------------------------
  static bool CreateSingleDomainPattern(UTLPatternContent contentType,
					const std::string& patternName,
					const std::string& sourcePath,
					const std::string& binaryPath,
					const std::string& patNameSpace,
					const UPatDataDef& patDefData,
					bool createVectors = false,
					bool createWS = true);
      


  //-------------------------------------------------------------------------------------------------
  // Create a MultiTimeDomainPattern. This method is used to create a pattern with a Multiple Time Domains from
  // the tool. It contains all the information needed to create a pattern for each domain that have 10 vectors
  //  with the default alias values, and the default WaveformRefs. This creates the TIPattern object,
  // and Generic PatternLV objects for each domain.
  //-------------------------------------------------------------------------------------------------
  static bool CreateMultiDomainPattern(const std::string& patternName,
				       const std::string& sourcePath,
				       const std::string& binaryPath,
				       const std::string& patNameSpace,
				       const std::vector<UPatDomainGroupDefData>& domainGroups,
				       const std::vector<UPatDataDef>& domainPatDefData,
				       bool createVectors = false,
				       bool createWS = true);

  //-------------------------------------------------------------------------------------------------
  // Create a new pattern based on the attibutes of the specified pattern (copies PinList, PinUsage
  // AliasMaps, DataRatio, Domains etc., and creates a pattern based on these. The new pattern will
  // be created with 1 vector cloned from the source pattern.
  //-------------------------------------------------------------------------------------------------
    static bool  CreatePattern(const char* src_pattern, const char* patternType, const char* new_pattern, bool createWS = true);

  //-------------------------------------------------------------------------------------------------
  // Clone the specified pattern with the new name. Returns true if the pattern was cloned successfuly
  // and false if there were any errors.
  //-------------------------------------------------------------------------------------------------
    static bool  ClonePattern(const char* src_pattern, const char* new_pattern);


  //-------------------------------------------------------------------------------------------------
  // Revert the Pattern object back to the contents of the upf file.
  //-------------------------------------------------------------------------------------------------
  bool RevertPattern();

  //-------------------------------------------------------------------------------------------------
  // Returns a UTL::PinML which contains the combined list of pins for all the Domains of this pattern.
  //-------------------------------------------------------------------------------------------------
  UTL::PinML GetPatternPins() const;

  //-------------------------------------------------------------------------------------------------
  // Returns the AliasMap for the specifed pgid.
  //-------------------------------------------------------------------------------------------------
  const UNO_AliasMap* GetAliasMap(int pgid);

  //-------------------------------------------------------------------------------------------------
  // Returns the path name to the directory that contains the evo file
  //-------------------------------------------------------------------------------------------------
  const char* GetEvoPathName() const;

  //-------------------------------------------------------------------------------------------------
  // Returns the path name to the directory that contains the epc file.
  // This is the pathname before the pattern was overlayed.
  //-------------------------------------------------------------------------------------------------
  const char* GetOrigEpfPathName() const;


  //-------------------------------------------------------------------------------------------------
  // Sets the Path for the epf file for the specified segement
  //-------------------------------------------------------------------------------------------------
  void SetEpfPathName (const char* filename);
  //-------------------------------------------------------------------------------------------------
  // The pattern is no longer in overlay mode, clear the overlay flags.
  //-------------------------------------------------------------------------------------------------
  void ClearOverlayFlags();
    

  //-------------------------------------------------------------------------------------------------
  // Reads the user defined ID number
  //-------------------------------------------------------------------------------------------------
  int GetIDNumber () const;

  //-------------------------------------------------------------------------------------------------
  // Returns the PatternType name of this pattern object. This string will include the
  // execmode if include_exec_mode is TRUE (i.e., "Cpm X2").
  //-------------------------------------------------------------------------------------------------
  const char*  GetPatternTypeName(boolean include_exec_mode = FALSE);

  boolean LoadPattern () const;

  //-------------------------------------------------------------------------------------------------
  // Returns names of valid pattern types that can be created as new patterns in the pattern tool.
  //-------------------------------------------------------------------------------------------------
  static std::vector<std::string> GetSupportedCreatePatternTypes();

  //-------------------------------------------------------------------------------------------------
  // Returns the names of the registered digital types.
  //-------------------------------------------------------------------------------------------------
  static std::vector<std::string> GetSupportedDigitalTypes();

  //-------------------------------------------------------------------------------------------------------
  // notify change from other objects, currently the AliasMap is the only object that will send
  // a change to TIPattern.
  //-------------------------------------------------------------------------------------------------------
  virtual void SetAncChange__vtl (BaseStatusObj *descendent, const EVO_Status &des_status, EVO_StatusData *des_data);

#endif // !defined(STAND_ALONE)
 
  //-------------------------------------------------------------------------------------------------
  // Returns true if the pattern has been modified and has not been saved. Returns false if the pattern
  // has not been modified or has been saved since the last save.
  //-------------------------------------------------------------------------------------------------
  bool PatternDirty() { return Flags.p.PatternChanged; }
    
  void SetPatternDirty(bool flag) { Flags.p.PatternChanged = flag; }

  bool GetPerSiteExecutionFlag() { return Flags.p.PerSiteExecution; }
  void SetPerSiteExecutionFlag(bool perSite) { Flags.p.PerSiteExecution = perSite; }

    //-------------------------------------------------------------------------------------------------
  // Enable the Error handling object which logs the current error and creates a user
  // oriented error message. The max_errors parameter is used to specify the maximum number of
  // messages to display for a given execution. The save_errors parameter enables a log that
  // will record upto max_errors, this can be examined after the fact so the Pattern tool could
  // scope to the next error.
  //-------------------------------------------------------------------------------------------------
  void EnableErrorLog (int max_errors = 15, int save_errors = FALSE);
    
    
  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the pattern error object
  //-------------------------------------------------------------------------------------------------
  const PatternErrorObject* GetErrorObject() const;
    
    
  //-------------------------------------------------------------------------------------------------
  // Initialize the TIPattern object. This method will search the cache directory
  // for flex files for all the possible execution modes. A LVEntryRec will be created
  // for each flex file type that is found.
  //-------------------------------------------------------------------------------------------------
  int Initialize(char*& dmsd_aliasmap_name, boolean* err_flag = NULL);    // Initialize object



  //-------------------------------------------------------------------------------------------------
  // Generic Patterns can be split into multiple PatternLVs depending of whether CPM/DPM or KAP
  // patterns exist in the Generic pattern. This method returns the number of PatternLVs that
  // are created when the Generic Pattern is split.
  //-------------------------------------------------------------------------------------------------
  int GetNumPatternLVs (int data_ratio, int segment_index =0);
  
  //-------------------------------------------------------------------------------------------------
  // Returns the instance number for the specified patlv object. Generic patterns can be split
  // into multiple patternlv objects. These patternlvs are store in the load_variations 2d array
  // the second dimension of the array is the instance number. This method returns that value
  // for the given patternlv object.
  //-------------------------------------------------------------------------------------------------
  int GetPatternLVInstance(int segment_index, const PatternLV* patlv, int& file_instance) const;



  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the load variation object specified. If the Load variation has not already 
  // been created NULL will be returned. This method does not read the load variation from the file.
  // Use this method when a specific instance is required, such as looping through all instances.
  //-------------------------------------------------------------------------------------------------
  PatternLV* GetLoadVariationI (int segment_index, 
				EV_PatternType pat_type, 
				int instance = 0) const;

  //-------------------------------------------------------------------------------------------------
  // Returns pointer to specified LV. If the Load variation has not already been created NULL will
  // be returned. This method does not read the load variation from the file.
  //-------------------------------------------------------------------------------------------------
  PatternLV* GetLoadVariationI (int segment_index,
				int data_ratio,
				int instance = 0) const;

  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the load variation object specified. If the Load variation has not already 
  // been created NULL will be returned. This method does not read the load variation from the file.
  // Use this method when an instance type of load variation is known but not the instance value. If
  // only_digid is true, the pattern_content will not be used in the find, otherwise the pattern 
  // must match data_ratio, digitalid, and pattern content to be found. The instance_loc where the
  // PatternLV was found is also returned.
  //-------------------------------------------------------------------------------------------------
  PatternLV* FindLoadVariationI (int segment_index, 
  				 EV_PatternType pat_type, 
				 int &instance_loc,
				 bool only_digid = false) const;


  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the load variation object specified. If the Load variation has not already 
  // been created NULL will be returned. This method does not read the load variation from the file.
  // Use this method when an instance type of load variation is known but not the instance value. If
  // only_digid is true, the pattern_content will not be used in the find, otherwise the pattern 
  // must match data_ratio, digitalid, and pattern content to be found. The instance_loc where the
  // PatternLV was found is also returned.
  //-------------------------------------------------------------------------------------------------
  PatternLV* FindLoadVariation (int segment_id, 
  				EV_PatternType pat_type, 
  				int &instance_loc,
				bool only_digid = false) const;


  //-------------------------------------------------------------------------------------------------
  // Creates a Pattern Load Variation of the specified type for the specified segment. The segment
  // parameter contains either a relative index, or a segment id. The contents of the segment 
  // parameter is interpretted based on the id_is_index flag.  If the instance is -1 the LVEntryRec
  // will be added at the next avaliable instance location, if the instance is > 0 the LVEntryRec
  // will be set to that instance.
  //-------------------------------------------------------------------------------------------------
#if !defined(STAND_ALONE)
  PatternLV* AddLoadVariationI (EVf_OpenMode file_mode, int segment_index, EV_PatternType pattern_type, 
				EV_Cpgid& lcpgid, int instance = -1);
#else
  PatternLV* AddLoadVariationI (EVf_OpenMode file_mode, int segment_index, EV_PatternType pattern_type, 
				int lcpgid, int instance = -1);
#endif



  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the Generic PatternLV object.  This is currently only valid
  // for MSDI patterns, if this is called for a VLSI pattern NULL will be returned.
  //-------------------------------------------------------------------------------------------------
  PatternLV* GetGenericPatternLV(int domain_id) const;

  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the Generic PatternLV object.  This is currently only valid
  // for MSDI patterns, if this is called for a VLSI pattern NULL will be returned.
  //-------------------------------------------------------------------------------------------------
  PatternLV* GetGenericPatternLVI(int domain_index = 0) const;

  //-------------------------------------------------------------------------------------------------
  // Returns the Largest DataRatio used for the specified domain.
  //-------------------------------------------------------------------------------------------------
  int GetLargestDataRatio (int domain_index);


  //--------------------------------------------------------------------------------------------------
  // Creates the PatternLVs for the generic PatternLV that uses the specified cpgid.
  // This method creates the Generic PatLV and all the patternlvs that the generic
  // pattern is split into. The return value is a pointer to the generic PatternLV.
  //--------------------------------------------------------------------------------------------------
#if !defined(STAND_ALONE)
    bool CreateGenericLoadVariations(EV_PatternType& pattern_type, EV_Cpgid& cpgid, bool& displayedErrMsg);
#endif


#if !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------
  //  Adds a Domain Entry for the specified domain_name in the pattern. This will map the
  //  DomainId (determined from the TestProg) and the domian_index.  The return value is 
  //  the domain_index for this domain.   This must be called before calling AddLoadVaration
  //  for the new domain.
  //-------------------------------------------------------------------------------------------------
    int AddDomain(const char* domain_name,  int domain_ratio, bool& new_domain);

#else

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    void AddDomain(const char* domain_name, int domain_ratio, int domain_id);

#endif

  //-------------------------------------------------------------------------------------------------
  // Adds the sepcified pattern to the list for this TIPattern object.
  // This method adds an the filename, source_path, and binary path to the 
  // TIPattern objects lists. The segment_index is a relative index for the 
  // TIPattern object. If insert_segment is set, the  segment will be inserted
  // in at specified segment_index and all remaining segments will be moved.
  //-------------------------------------------------------------------------------------------------
  void AddSegment (int segment_index,
		   int insert_segment = FALSE);

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    int GetPeriodRatio(int domain_group_index) const;

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    int GetDomainRatio(int domain_index) const;

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    const char* GetDomainName(int domain_index) const;

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
  ShmStringArray* GetDomainNames() {return &DomainNames; }
  ShmStringArray* GetDomainGroupNames() {return &DomainGroupNames; }
  IntArray* GetDomainRatios() {  return &DomainRatios; }
  IntArray* GetPeriodRatios() { return &DomainGroupPeriodRatios; }
  Int2dArray* GetDomainGroupDomainIndexes() { return &DomainGroupDomainIndexes; }

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    int GetNumDomainGroups() const;

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    const char* GetDomainGroupName(int domain_group_index) const;

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    int GetNumDomainGroupDomains(int domain_group_index) const;

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    int GetDomainGroupPeriodRatio(int domain_group_index) const;

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    const char* GetDomainGroupDomainName(int domain_group_index, int sub_index) const;

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    int GetDomainGroupDomainIndex(int domain_group_index, int sub_index) const;

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
    int GetDomainGroupDomainRatio(int domain_group_index, int sub_index) const;

  //-------------------------------------------------------------------------------------------------
  // Returns the index of the DomainGroup with contains the specified DomainId.
  //-------------------------------------------------------------------------------------------------
  int GetDomainGroupIndex(int domainId) const;

  //-------------------------------------------------------------------------------------------------
  // Returns the index of the DomainGroup with contains the specified DomainId.
  //-------------------------------------------------------------------------------------------------
  int GetDomainGroupIndex(const char* domainGroupName) const;

  //-------------------------------------------------------------------------------------------------
  // Adds a DomainGroup defintion to the TIattern object. The informatin to define a DomainGroup
  // includes the DomainGroupName, PeriodRatio and all the Domains contained in it. The domains are
  // represented by the DomainIndex for that Domain within the TIPattern object.
  //-------------------------------------------------------------------------------------------------
  void AddDomainGroup(const char* domain_group_name, int period_ratio, const std::vector<int>& domain_indexes);
    


  //-------------------------------------------------------------------------------------------------
  // Returns the number of segments used in the pattern object
  //-------------------------------------------------------------------------------------------------
  int GetNumDomains() const { return (DomainIndexToDomainId.LargestDefined()+1); }

  //-------------------------------------------------------------------------------------------------
  // Get the segment index (index in the TIPattern where this segments info is stored)
  // given the segmentid (virtual segment id).
  //-------------------------------------------------------------------------------------------------
  int GetDomainId (int domain_index) const { return (domain_index >= 0) ? DomainIndexToDomainId[domain_index] : -1; }

  //-------------------------------------------------------------------------------------------------
  // Get the segment index (index in the TIPattern where this segments info is stored)
  // given the segmentid (virtual segment id).
  //-------------------------------------------------------------------------------------------------
  int GetSegmentIndex (int segment_id) const { return (segment_id >= 0) ? SegmentIdToSegIndex[segment_id] : -1; }

  //-------------------------------------------------------------------------------------------------
  // Get the segment index (index in the TIPattern where this segments info is stored)
  // given the segmentid (virtual segment id).
  //-------------------------------------------------------------------------------------------------
  int GetDomainIndex (int domain_id) const { return (domain_id >= 0) ? SegmentIdToSegIndex[domain_id] : -1; }


  //-------------------------------------------------------------------------------------------------
  // Update the SegmentIdToIndex lookup array when a pattern is created by enVision.
  //-------------------------------------------------------------------------------------------------
    void UpdateSegmentIdToIndex(int segment_index, int segmentid) { if (segmentid >= 0) { SegmentIdToSegIndex[segmentid] = segment_index; DomainIndexToDomainId[segment_index] = segmentid;} }
  
  //-------------------------------------------------------------------------------------------------
  // Get the segment id given the segment index (index in the TIPattern where this segments info is stored)
  // returns virtual segment id.
  //-------------------------------------------------------------------------------------------------
  int GetSegmentId (int segment_index ) const { return SegmentIdToSegIndex.FindValue(segment_index); }

  //-------------------------------------------------------------------------------------------------
  // UDIG Remove when change to Domains is complete
  // Returns the number of segments used in the pattern object
  //-------------------------------------------------------------------------------------------------
  int GetNumSegments() const { return (SegmentIdToSegIndex.LargestDefined()+1); }


  //-------------------------------------------------------------------------------------------------------
  // Updates the value for the SendPipeline. This value is based on the largest value for all digital
  // types that are in the PinUsage statement. This is computed at pattern compile time and saved in
  // the upf file.
  //-------------------------------------------------------------------------------------------------------
  void UpdateSendPipeline(int32 sendPipeline);

  //-------------------------------------------------------------------------------------------------------
  // Updates the value for the MatchPipeline. This value is based on the largest value for all digital
  // types that are in the PinUsage statement. This is computed at pattern compile time and saved in
  // the upf file.
  //-------------------------------------------------------------------------------------------------------
  void UpdateMatchPipeline(int32 matchPipeline);

  //-------------------------------------------------------------------------------------------------------
  // Returns the maximum value for the SendPipleline for all installed digital types. This will
  // need to be modified when multiple digital types in the tester. UOP
  //-------------------------------------------------------------------------------------------------------
  int32 GetSystemSendPipeline();

  //-------------------------------------------------------------------------------------------------------
  // Returns the maximum value for the MatchPipleline for all installed digital types. This will
  // need to be modified when multiple digital types in the tester. UOP
  //-------------------------------------------------------------------------------------------------------
  int32 GetSystemMatchPipeline();



#if defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------
  // Set the file name information in the TIPattern object.
  //-------------------------------------------------------------------------------------------------
  void SetFileNames (const char* filename, 
		     const char* binary_path);

#else

  //---------------------------------------------------------------------------------
  // Returns the offset in the generic pattern where the vector is that has the
  // specified CPM and DPM offsets.  If cpm or dpm is not used, the offset
  // for that memory should be set to -1. If check_offsets is TRUE, the method
  // which check offsets of -1 to see if there are patternlvs associated with them.
  // This will make it possible to pass -1 for dpm_offset, to get the value of
  // a cpm label in the generic pattern.
  //---------------------------------------------------------------------------------
  int GetGenericPatternAddrOffset (int cpm_offset, int dpm_offset, boolean check_offsets = TRUE);

  
  //-------------------------------------------------------------------------------------------------
  // Returns the SegmentName for the specified seg_index
  //-------------------------------------------------------------------------------------------------
  const char* GetSegmentName(int seg_index) const;


  //-------------------------------------------------------------------------------------------------
  // Sets the SegmentSetId. This number represents the SegmentId usage for this TIPattern. This
  // number is used to verify the segment alignment/usage between TIPatterns. The actual data of this
  // id is stored in TestProg.
  //-------------------------------------------------------------------------------------------------
  void SetSegmentSetId (int segment_set_id) { SegmentSetId = (segment_set_id >= 0) ? segment_set_id : -1; }

  //-------------------------------------------------------------------------------------------------
  // Returns the SegmentSetId. This number represents the SegmentId usage for this TIPattern. This
  // number is used to verify the segment alignment/usage between TIPatterns. The actual data of this
  // id is stored in TestProg.
  //-------------------------------------------------------------------------------------------------
  int GetSegmentSetId () const { return SegmentSetId; }

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
  // Set the file name information in the TIPattern object.
  //-------------------------------------------------------------------------------------------------
  void SetFileNames (const char* filename, 
		     const char* source_path, 
		     const char* binary_path,
		     const char* pattern_group);
  //-------------------------------------------------------------------------------------------------
  // Returns Segment index for the next segement to be added to the TIPattern.
  //-------------------------------------------------------------------------------------------------
  int GetNextSegmentIndex(int data_ratio);

#endif



  //-------------------------------------------------------------------------------------------------
  // Returns the number of global labels in the pattern
  //-------------------------------------------------------------------------------------------------
  int GetNumGlobalLabels(int domain_group_index = 0) const;

  //-------------------------------------------------------------------------------------------------
  // Returns the Global label name for the specified global_label_index.
  //-------------------------------------------------------------------------------------------------
  const char* GetGlobalLabelName(int global_label_index, int domain_group_index = 0) const;

  //-------------------------------------------------------------------------------------------------
  // Returns true if the specified label name is a  Global label.
  //-------------------------------------------------------------------------------------------------
  bool IsGlobalLabel(const char* labelName, int domain_group_index = 0) const;

  //-------------------------------------------------------------------------------------------------
  // Returns true if the specified label name is a  Global label.
  //-------------------------------------------------------------------------------------------------
  bool IsGlobalLabel(const char* labelName, const char* domainGroupName) const;

  //-------------------------------------------------------------------------------------------------
  // Returns pointer to GenericLabelData. This method is used by the PatLabelVariationTable object
  //-------------------------------------------------------------------------------------------------
  GenericLabelData* GetLabelTable();



  //-------------------------------------------------------------------------------------------------
  // Resolves the label references for the sepecified patterns in the burst.
  // The return value will be true  if no errors occurred.
  //-------------------------------------------------------------------------------------------------
    static bool ResolveRefs(std::vector<EVO_TIPattern*>& tipatlist, const char* thread_name, bool displayErrors);

  //-------------------------------------------------------------------------------------------------
  // Returns the Path to the epf file given the specified segment index. Trys epf path
  // then evo path, then GetAIODefaultPath.
  //-------------------------------------------------------------------------------------------------
  const char* GetEpfPath();


  //-------------------------------------------------------------------------------------------------
  // Opens the flex file for the specified pattern type.
  //-------------------------------------------------------------------------------------------------
  EVf_FlexFile* OpenFlexFile(EVf_OpenMode open_mode, 
			     const char* digital_type_name,
			     const char* file_extension, 
			     EVf_FlexToc*& file_toc,
			     int,
			     boolean report_errors = TRUE,
			     int seg_is_id = TRUE);


  //-------------------------------------------------------------------------------------------------------
  // Set the File Architecture type for this file if it is being created.
  //-------------------------------------------------------------------------------------------------------
  void SetFileArch(EVf_FileArch file_arch) { FileArch = file_arch; }

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the translation object to use for the pattern translation to a pattern
  // of the specified type. (INLINE)
  //-------------------------------------------------------------------------------------------------------
  TranslationObj* GetTranslationObj(EV_PatternType pat_type, int segment_index);
  

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the Source Pattern LoadVariation for the pattern based on
  // the current context. The instance parameter is only used for MSDI patterns. If
  // it is -1, the Generic PatternLV will be returned, if it is >0 zero, the source
  // pattern of the current contexts will be returned.
  //-------------------------------------------------------------------------------------------------------
  PatternLV* GetSourcePatternLV(int instance);

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the Source Pattern LoadVariation for the pattern based on
  // the current context. The instance parameter is only used for MSDI patterns. If
  // it is -1, the Generic PatternLV will be returned, if it is >0 zero, the source
  // pattern of the current contexts will be returned.
  //-------------------------------------------------------------------------------------------------------
  PatternLV* GetSourcePatternLVI (int segment_index, int instance);

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the Source Pattern LoadVariation for the pattern based on
  // the current context. The instance parameter is only used for MSDI patterns. If
  // it is -1, the Generic PatternLV will be returned, if it is >0 zero, the source
  // pattern of the current contexts will be returned.
  //-------------------------------------------------------------------------------------------------------
  PatternLV* GetSourcePatternLV (int segment_id, int instance);
    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the Source Pattern LoadVariation for the pattern with the specified
  // type. Note: only the tester type and data_ratio fields are used out of the pattern type.
  //  The instance parameter is only used for MSDI patterns. If it is -1, the Generic PatternLV 
  // will be returned, if it is >0 zero, the source pattern of the specified pat_type will be returned.
  //-------------------------------------------------------------------------------------------------------
  PatternLV* GetSourcePatternLVI (EV_PatternType pat_type, int segment_index, int instance);

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the Source Pattern LoadVariation for the pattern with the specified
  // type. Note: only the tester type and data_ratio fields are used out of the pattern type.
  //  The instance parameter is only used for MSDI patterns. If it is -1, the Generic PatternLV 
  // will be returned, if it is >0 zero, the source pattern of the specified pat_type will be reaturned.
  //-------------------------------------------------------------------------------------------------------
  PatternLV* GetSourcePatternLV (EV_PatternType pat_type, int segment_id, int instance);


  //==========================================================================================================
  //==========================================================================================================
  // The following methods are used to enable sharing the same flex file between pattern load variations
  // This should only be used for pattern translations that place both the normal and ExecuteX2 patterns 
  // in the same flex file.
  //==========================================================================================================
  //==========================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // This method enables sharing the flex file object between load variations. This is
  // only used for pattern translations that place both the normal and ExecuteX2 patterns in the same flex file.
  // Note: USE WITH EXTREME CAUTION
  //-------------------------------------------------------------------------------------------------------
  void EnableFlexFileSharing();

  //-------------------------------------------------------------------------------------------------------
  // This method disables sharing the flex file object between load variations. The SharingFlexFile
  // parameter is set to false and the FlexFilePtr  is set to NULL.
  //-------------------------------------------------------------------------------------------------------
  void DisableFlexFileSharing();


  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if flex file sharing is enabled, FALSE if it is not.
  //-------------------------------------------------------------------------------------------------------
    int FlexFileShared();

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the shared flex file. This is used only for pattern translations that
  // place both the normal and ExecuteX2 patterns in the same flex file.
  // Note: USE WITH EXTREME CAUTION
  //-------------------------------------------------------------------------------------------------------
  EVf_FlexFile* GetSharedFlexFile();

  //-------------------------------------------------------------------------------------------------
  // Returns TRUE if this pattern object contains any High Frequency mode
  // patterns (i.e., AutoMux or MultiState).
  //-------------------------------------------------------------------------------------------------
  int ContainsHighFreqPatternI(int segment_index) const;

  //-------------------------------------------------------------------------------------------------
  // This method does checking between the domains of the same DomainGroup to verify the following
  // rules have been satisified:  
  //   1. All vectors in a frame have the same WFTRef for each of the domains in the group.
  //   2. The WFTRef for a frame is the same accross all Domains the group.
  //   3. All domains in the group end on the same frame.
  //
  // The method will display errors for any rule that is not met and the return status will be
  // false if there were errors.
  //-------------------------------------------------------------------------------------------------
  bool ValidateTightlyCoupledDomains();

  //-------------------------------------------------------------------------------------------------
  // This method checks to make sure the WFTRefs used in the domains for one domain group are
  // multually exclusive of the WFTRefs used in the domains of a different DomainGroup.  The method
  // will give an error message if any problems are found and the return status will be false.
  //-------------------------------------------------------------------------------------------------
  bool ValidateLooselyCoupledDomains();


  //-------------------------------------------------------------------------------------------------
  // Validates the pins for all the domains in the pattern are multually exclusive.  The method
  // will give an error message if any problems are found and the return status will be false.
  //-------------------------------------------------------------------------------------------------
  bool ValidateDomainPins();



  //-------------------------------------------------------------------------------------------------
  // Initializes PatternLVs required and hooks up the TranslationObjs.
  //-------------------------------------------------------------------------------------------------
  int TranslateGenericPattern ();

  //-------------------------------------------------------------------------------------------------
  //  Creates Load Variations based on the current context.
  //-------------------------------------------------------------------------------------------------
  int Translate ();
    
#if defined (PHASE_EXEC_LIB) || defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------
  // Creates the needed PatternLV objects and the translation objects required. 
  // Returns a list of translation ids.
  //-------------------------------------------------------------------------------------------------
  UTL_PatternTranslationStatus SetupGenericTranslation (const UTLDigitalSlice& digSlice, 
			       const std::vector<UTLPatternType>& pattern_types,
			       bool  translate_vector_aliases,
			       bool& initial_translation,
			       int&  translation_id);

  //-------------------------------------------------------------------------------------------------
  // Updates the TranslationStatus for the currentl translation. This method is called by each
  // of the digital types to update the status of their UTL_SetupPatternTranslation or UTL_TranslatePattern
  // method calls. The method will merge the status from all the digitial types to determine if
  // a translation is required or an error has occured.
  //-------------------------------------------------------------------------------------------------
  void SetTranslationStatus(UTL_PatternTranslationStatus status);

#endif

#if !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // This method returns the number of loaded patterns
  //-------------------------------------------------------------------------------------------------------
  static int GetNumLoadedPatterns();

  //-------------------------------------------------------------------------------------------------------
  // This method gets the loaded patterns
  //-------------------------------------------------------------------------------------------------------
  static void GetLoadedPatterns(int num_loaded_pats, char **loaded_pats);

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the evo was compressed before the program was loaded
  //-------------------------------------------------------------------------------------------------------
  boolean GetEVOCompress() const; 

  //-------------------------------------------------------------------------------------------------------
  // Set a flag which says the .evo file was compressed or not before the test program was
  // loaded. This is used to make sure the evo gets compressed if you modify the pattern 
  // in the patternTool then save the changes.
  //-------------------------------------------------------------------------------------------------------
  void SetEVOCompress(boolean evo_compress); 

  //-------------------------------------------------------------------------------------------------
  // This method is used by the ObjectProcessor to save the PatternLV file to the .evo file
  // The method is defined in aio_patternlv.cxx
  //-------------------------------------------------------------------------------------------------
  void SavePattern (std::unique_ptr<std::ostream> const & out_file, int indent);


  //-------------------------------------------------------------------------------------------------
  // Default constructor, creates an annonymous object in the symbol table
  //-------------------------------------------------------------------------------------------------
  EVO_TIPattern();


  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the load variation based on the current context.
  //-------------------------------------------------------------------------------------------------
  PatternLV* GetLoadVariation () const;

  //-------------------------------------------------------------------------------------------------
  // returns the CommonPatternGroupID (cpgid), this id points to the EVP_PatternGroup object.
  //-------------------------------------------------------------------------------------------------
  EV_Cpgid GetCpgid();


  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the DMSD AliasMap if this Pattern is a MixedSignal pattern.
  //-------------------------------------------------------------------------------------------------
  UNO_AliasMap* GetDefaultAliasMap() const;

  //-------------------------------------------------------------------------------------------------------
  // notify other patternlv object of a change in label for example
  //-------------------------------------------------------------------------------------------------------
  void NotifyThread (EVP_PatternLVEvent change_type,
		     EVP_PatternLVStatus Loader_status,
		     const EVO_Status& status,
		     EVO_StatusData& status_data);

  //-------------------------------------------------------------------------------------------------------
  // This method obtains the SegmentIds and their corresponding ExecMode from the provided 
  // ev_SegmentExecModes. It then calls the respective PatternLV SetForcePatternReload(reload_flag) 
  // method. In case the ev_SegmentExecModes does not contain valid data or Force is TRUE then all 
  // the LoadVariations (regardless of segment assignment nor ExecMode) are marked for reload.
  //-------------------------------------------------------------------------------------------------------
  void SetForcePatternReload (const ev_SegmentExecModes &exec_modes, boolean reload_flag, boolean Force = FALSE, ev_SiteNumber site = ev_AllSites);

  //-------------------------------------------------------------------------------------------------------
  // This method obtains the active pattern map, find matched TIPattern object and get Remap flag.
  // In case that such pattern is not in the active pattern map, it will search all Pattern Maps to 
  // get matched TIPattern and get remap flag
  // Note that this pattern must be compiled as mixed signal pattern, otherwise FALSE will be returned
  //-------------------------------------------------------------------------------------------------------
  boolean GetMsdiPatternRemapFlag ();

  //-------------------------------------------------------------------------------------------------------
  // Remaps the contents of this TIPattern object to the specified pattern file.
  // Note: the file name is the name without the extension.
  //-------------------------------------------------------------------------------------------------------
  int RemapPattern(const char* evo_path, 
	       const char* bin_path, 
	       const char* filename, 
	       const char* pattern_group,
	       int segmentid);


  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to a WFTIdReqArray which contains the wftid requirements for
  // the generic pattern contained in this TIPattern object.
  //-------------------------------------------------------------------------------------------------------
  EV_WFTidReqArray* GetGenericWFTReqArray();

  void UpdateTimeStamp(); // update loaded binary file timestamp
  bool NewTimeStamp();    // return true if binary file is newer than loaded timestmap

#endif // !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------
  // Translation is done cleanup the translation object (delete the TranslationMethod objects
  // used for the translation and clear pointers in the Translation objects.)
  //-------------------------------------------------------------------------------------------------
  void ParallelTranslationComplete();



  //-------------------------------------------------------------------------------------------------------
  // Returns at pointer to the PatternLV object for this pattern based on the current execution mode.
  // If not_found_normal is TRUE, and this pattern does not have a load variation for this execution mode, the pattern is returned
  // for the normal execution mode, otherwise NULL will be returned if it is not found.
  //-------------------------------------------------------------------------------------------------------
  PatternLV* GetPatternLV(int not_found_normal = TRUE) const;
    
  //=======================================================================================================
  //=======================================================================================================
  // General Access Methods
  //=======================================================================================================
  //=======================================================================================================


  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the PatternGroup object
  //-------------------------------------------------------------------------------------------------------
  EVP_PatternGroup* GetPGPtr();

    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the PatternErrorObject.
  //-------------------------------------------------------------------------------------------------------
  PatternErrorObject* GetErrorPtr();
    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the pattern error object
  //-------------------------------------------------------------------------------------------------------
  const PatternErrorObject* GetErrorPtr() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the TIPattern parent object
  //-------------------------------------------------------------------------------------------------------
  EVO_TIPattern* GetParentObj();
  
  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if this pattern is a scan pattern.
  //-------------------------------------------------------------------------------------------------------
  int IsScanPattern() const;


  //-------------------------------------------------------------------------------------------------------
  // Clears the Flex file dirty bits
  //-------------------------------------------------------------------------------------------------------
  void ClearFileDirtyBits (int bits);


  //=======================================================================================================
  // Vector Compilation  methods
  //=======================================================================================================



    
    
  //-------------------------------------------------------------------------------------------------------
  // returns a pointer to the pattern label table used by this load variation. This method should only
  // be used by the work space for the function of writing the labels data to the flex file.
  //-------------------------------------------------------------------------------------------------------
  PatLabelVariationTable& GetLabelTable() const;




  //=======================================================================================================
  //=======================================================================================================
  // Pattern Tool support methods
  //=======================================================================================================
  //=======================================================================================================

    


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
  // Returns the current translation type. This is used by the translators to determine
  // how to do the translation.
  //-------------------------------------------------------------------------------------------------------
  UTL_TranslationType GetTranslationType();
    
  //-------------------------------------------------------------------------------------------------------
  // Sets the Memory Descriptor for this pattern.
  //-------------------------------------------------------------------------------------------------------
  void i_SetMemoryDescriptor (EV_MemoryDescriptor *mem_des = NULL);
    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the Memory Descriptor for this pattern.
  //-------------------------------------------------------------------------------------------------------
  EV_MemoryDescriptor *GetMemoryDescriptor ();

  //=======================================================================================================
  //=======================================================================================================
  // Misc. PatternLV methods
  //=======================================================================================================
  //=======================================================================================================


  //=======================================================================================================
  //=======================================================================================================
  // PWTBase functions for PatternLV (These are not virtual methods in the new pattern object model,
  // a wrapper has been created for each method to access the __vtl function that contains the code).
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Returns the EV_PatternType for the object for the current context.
  //-------------------------------------------------------------------------------------------------------
  EV_PatternType GetPatternType__vtl () const;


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




#if !defined(STAND_ALONE)
  //=======================================================================================================
  //=======================================================================================================
  // PatternExec and PatternLoader Support methods
  //=======================================================================================================
  //=======================================================================================================
    

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  static void EVp_SetSectionIndexes (EVf_FlexVToc *VToc, int *SectIndexes);

  //-------------------------------------------------------------------------------------------------------
  // Sets status bits (of type enum EVP_PatternLVStatus) for PatternLoading
  //-------------------------------------------------------------------------------------------------------
  void SetLoaderStatus(int bits, int domain_index = -1);

  //-------------------------------------------------------------------------------------------------------
  // Reset status bits (of type enum EVP_PatternLVStatus) for PatternLoading
  //-------------------------------------------------------------------------------------------------------
  void ResetLoaderStatus(int bits, int domain_index = -1);

  //-------------------------------------------------------------------------------------------------------
  // Get the status bits (of type enum EVP_PatternLVStatus) for PatternLoading
  //-------------------------------------------------------------------------------------------------------
  EVP_PatternLVStatus GetLoaderStatus(int domain_index = -1) const;

  //=======================================================================================================
  //=======================================================================================================
  // Scan Pattern Load support Support methods
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  // Returns an float which is the percentage of compression for the pattern because
  // of the pattern being a scan pattern.
  //-------------------------------------------------------------------------------------------------------
  float GetScanCompression() const;


  //-------------------------------------------------------------------------------------------------------
  // loads the micro-instructions for scan patterns (DPM) by using the workspace for the orignal instructions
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
  // loads the micro-instructions for scan patterns (DPM) by reading the file for the orignal instructions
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

  //------------------------------------------------------------------------
  // returns the MaxPinsToShift data parameter.
  //------------------------------------------------------------------------
  int GetMaxPinsToShift();
  
  //------------------------------------------------------------------------
  // Sets the MaxPinsToShift data member to the specified value.
  //------------------------------------------------------------------------
  void SetMaxPinsToShift(int pins_to_shift);


  //=======================================================================================================
  //=======================================================================================================
  // The following methods are used by patternTool for incremental editing or creation
  // of the pattern object.
  //=======================================================================================================
  //=======================================================================================================


  //-------------------------------------------------------------------------------------------------------
  // This method checks micro instruction string for correct syntax, and returns TRUE if it can
  // be parsed successfully.
  //-------------------------------------------------------------------------------------------------------
  int ValidateMicroInst(const char *micro_inst);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  EV_HeaderId GetHeaderId__vtl(int vector_offset);

  //-------------------------------------------------------------------------------------------------------
  // Returns counts of comment lines of each specific type
  //-------------------------------------------------------------------------------------------------------
  int GetNumCommentTypes(int vector_offset, int& num_on_vector, int &num_before_vector,
                         int &num_after_vector);

    
  //=======================================================================================================
  //=======================================================================================================
  // Label access methods
  //=======================================================================================================
  //=======================================================================================================
        
  //-------------------------------------------------------------------------------------------------------
  // returns the number of labels that are contained in the pattern.
  //-------------------------------------------------------------------------------------------------------
  int GetNumLabels () const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the label string for the specified vector. The label_index parameter is used to 
  // to specfy which label to return if the vector has more than one label on it.
  // If this method is called on a vector that does not contain a label it will return NULL.
  //-------------------------------------------------------------------------------------------------------
  const char* GetLabel (int vector_offset, int label_index = 0);

  //-------------------------------------------------------------------------------------------------------
  // returns the LabelID for th specified label.
  // This method will return -1 if the label name is not a valid label in this pattern.
  //-------------------------------------------------------------------------------------------------------
  int GetLabelId(const char* label_name);
  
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


  //-------------------------------------------------------------------------------------------------------
  // Sets the start label invalid, this is done by setting the label start count to -1. This method should only
  // be called by the pattern translators.
  //-------------------------------------------------------------------------------------------------------
  void InvalidateStartLabel(int label_index);
   
  //-------------------------------------------------------------------------------------------------------
  // Sets the stop label invalid, this is done by setting the label stop count to -1. This method should only
  // be called by the pattern translators.
  //-------------------------------------------------------------------------------------------------------
  void InvalidateStopLabel(int label_index);

  //-------------------------------------------------------------------------------------------------------
  // Returns the the label name of the label at the specified index in the label table.
  //-------------------------------------------------------------------------------------------------------
  const char* GetLabelName(int index);








  //=======================================================================================================
  //=======================================================================================================
  // file support methods (write flex/evo)
  //=======================================================================================================
  //=======================================================================================================


  //-------------------------------------------------------------------------------------------------------
  // Sets the LV File TransactionCount. Used to validate with TransactionCount stored in PatternGroup.
  //-------------------------------------------------------------------------------------------------------
  void SetLVFileTransactionCount (int count);
   
  //-------------------------------------------------------------------------------------------------------
  // Gets the LV File TransactionCount. Used to validate with TransactionCount stored in PatternGroup.
  //-------------------------------------------------------------------------------------------------------
  int GetLVFileTransactionCount () const;
   
  //-------------------------------------------------------------------------------------------------------
  // Increment the LV File TransactionCount. Used to validate with TransactionCount stored in PatternGroup.
  //-------------------------------------------------------------------------------------------------------
  void IncLVFileTransactionCount ();


  //=======================================================================================================
  //=======================================================================================================
  // Incremental Update methods
  //=======================================================================================================
  //=======================================================================================================
    

  //-------------------------------------------------------------------------------------------------------
  // notify the thread object of a change in pattern
  //-------------------------------------------------------------------------------------------------------
  void UpdateThreadDependants(BaseSymbol *thread);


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
  // Check to see if this is a hfm pattern, if it is mark the specified pin dirty.
  //-------------------------------------------------------------------------------------------------------
  void HFMCheckAndSetPinDirty(int pin);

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

  //-------------------------------------------------------------------------------------------------------
  // Parses the current Pattern to see if there exist any LCn or LCRn micro-instructions
  //-------------------------------------------------------------------------------------------------------
  void CheckForLCn_LCRn_MicroInstr(boolean &lHasLC_MicroInstr, boolean &lHasLCR_MicroInstr);

  //-------------------------------------------------------------------------------------------------------
  // This method would return TRUE if it finds RET micro-instruction at the 
  // specified offset vector. If not micro-instruction is found, it returns FALSE.
  //-------------------------------------------------------------------------------------------------------
  boolean HasReturnInstruction (int vector_offset);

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
  // Given the offset in the pattern (in the tester), this method returns the
  // bit number of the first scan element of the vector. Also returned is the
  // scan chain length.  This is used to calculate how far into a scan chain
  // the specified tester offset is. The Capture Utility can then determine the
  // bit position of the element in question by backing up until there is an address
  // change, counting the number of bits backed up, then adding that to the value
  // returned by this method.   NOTE: this method should only be called if the
  // tester_offset vector is in a scan chain (if it is not, the return value may
  // be incorrect).
  //-------------------------------------------------------------------------------------------------------
  int GetScanOffset (int tester_offset, int& chain_length);

    

  //=======================================================================================================
  //=======================================================================================================
  // Misc pattern object support methods
  //=======================================================================================================
  //=======================================================================================================

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  void SetOverlayMode(int overlaying_lv);

  //-------------------------------------------------------------------------------------------------------
  // Remove the PatternGroup data that was used by this load variation
  //-------------------------------------------------------------------------------------------------------
  int RemoveDataFromGroup(const char* file_ext, const char* objname);

  //-------------------------------------------------------------------------------------------------------
  // change the name of the file, do not use, only called by TIPattern
  //-------------------------------------------------------------------------------------------------------
  void ChangeFileName (const char* filename);

  //-------------------------------------------------------------------------------------------------------
  // change the path name to the file and inform the work space of the change. Do not use
  // used only by TIPattern.
  //-------------------------------------------------------------------------------------------------------
  void ChangePathName (const char* new_path);

  //-------------------------------------------------------------------------------------------------------
  // Disables TesterSpecific cache objects
  //-------------------------------------------------------------------------------------------------------
  void DisableTSCacheObjects();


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

  //-------------------------------------------------------------------------------------------------------
  // Returns the Number of cycles (counts) for for the pattern object for the current context.
  //-------------------------------------------------------------------------------------------------------
  int NumCycles__vtl () const;
    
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
  int NumVectors__vtl () const;
    
  //-------------------------------------------------------------------------------------------------------
  // Returns the Number of Pins for for the pattern object for the current context.
  //-------------------------------------------------------------------------------------------------------
  int NumPins__vtl () const;
    
  //-------------------------------------------------------------------------------------------------------
  // Returns the GlobalID for the specified vector & pin of the pattern object in the current context.
  //-------------------------------------------------------------------------------------------------------
  EVP_GlobalID &GetGlobalID__vtl (int loc, int pin = -1);
    
    
  //-------------------------------------------------------------------------------------------------------
  // Returns the 0/1 level data for the specified vector and pin, of the pattern object in the current context.
  //-------------------------------------------------------------------------------------------------------
  int GetLevel__vtl (int loc, const EV_Pgid& pin) const;
    
  //-------------------------------------------------------------------------------------------------------
  // Returns the Number of labels for the specified vector of the pattern object in the current context.
  //-------------------------------------------------------------------------------------------------------
  int NumLabels__vtl(int loc);

  //-------------------------------------------------------------------------------------------------------
  // Returns the label for the specified vector of the pattern object in the current context.
  //-------------------------------------------------------------------------------------------------------
  const char* GetVectorLabel__vtl(int loc, int index);

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the TIPattern object which is the pervious pattern in the execution.
  //-------------------------------------------------------------------------------------------------------
  EV_PWTBase* GetPreviousContiguousPattern__vtl() const;
    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the TIPattern object which is the next pattern in the execution.
  //-------------------------------------------------------------------------------------------------------
  EV_PWTBase* GetNextContiguousPattern__vtl() const;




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
  // Returns a refernce to the WFTIDS for this load variation
  //-------------------------------------------------------------------------------------------------------
  const EV_WFTidArray& GetWFTidArray() const;


  //-------------------------------------------------------------------------------------------------------
  // function called by the GetGCell wrapper method.
  //-------------------------------------------------------------------------------------------------------
  virtual int GetGCellID__vtl (EV_Pgid pin, int loc, int *scan_cell,int scan_element_num ) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the number of vectors contained in this Load Variation. This number is
  // the number of vectors that are contained in the user pattern. For ScanPatterns
  // a user pattern can have a different number of user vectors, than the number of
  // vectors that are loaded to the tester. To get the number of vectors loaded to
  // the tester used the NumVectors() method.
  //-------------------------------------------------------------------------------------------------------
  int GetPatternSize();
#endif // !defined(STAND_ALONE)

protected:


#if !defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------
  // Creates a PLid object and hooks it up to the TIPattern object, so label information can be
  // obtained by other parts of enVision via the PLid or Label Expression.
  //-------------------------------------------------------------------------------------------------
  virtual ExprPtr ExLookup__vtl(const char *, const char *, const char *, const char *, const char *);

  virtual void CustomAction__vtl(ev_ObjectDataTransport &obdt);


#endif // !defined(STAND_ALONE)


public:    

  //=======================================================================================================
  //=======================================================================================================
  // The Following methods are public but should only be used by PatternLV and its decendents. DO NOT
  // USE The methods unless you know what you are doing
  //=======================================================================================================
  //=======================================================================================================


#if !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------
  // Sets the CommonPatternGroupID (cpgid), this id points to the EVP_PatternGroup object.
  //-------------------------------------------------------------------------------------------------
  void SetCpgid(EV_Cpgid CPGid);

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
  virtual EV_WFTNameId GetWFTNameID__vtl (int loc) const;

  //-------------------------------------------------------------------------------------------------
  // Sets the contents of a Temporary member used when saving a segment
  // from a TIPattern object. This method tells the Save method (called by
  // saving_evisions_objects) the segment to save.
  //-------------------------------------------------------------------------------------------------
  void SetSaveSegment(int segment_index) { SaveSegmentId = GetSegmentId(segment_index); }

  //-------------------------------------------------------------------------------------------------
  // Sets SaveSegmentId back to -1 which is the initialization value.  SPR141848
  //-------------------------------------------------------------------------------------------------
  void ResetSaveSegment() { SaveSegmentId = -1; }

  //-------------------------------------------------------------------------------------------------
  // Returns the SavedSegmentId, this was set in the SaveFile, save_pattern_files method.
  // It is used by saving_envision_objects, and TIPattern::Save__vtl.
  //-------------------------------------------------------------------------------------------------
  int  GetSavedSegmentId () { return SaveSegmentId; }

  //-------------------------------------------------------------------------------------------------
  // Returns TRUE if the PatternLV at the specified segment index is dirty.This method is
  // only called by SavePattern after the SaveSegmentID has been set.
  //-------------------------------------------------------------------------------------------------
  int PatternSegmentDirty();

  //-------------------------------------------------------------------------------------------------
  // Returns TRUE if the PatternLV at the SaveSegmentID is dirty. This method is
  // only called by SavePattern after the SaveSegmentID has been set.
  //-------------------------------------------------------------------------------------------------
  int PatternSegmentUpdateRequired();

  //------------------------------------------------------------
  // Call back from the expression when it changes. Used to update
  // the DMSD PinList and the pattern pins if a change occurs in
  // the PinGroups used in the PinList.
  //------------------------------------------------------------
  virtual void SetExprChange__vtl(const EVO_Status &, const Expr *expr=NULL);

  //-------------------------------------------------------------------------------------------------------
  // Notify PatSetup object, sub object is changed
  //-------------------------------------------------------------------------------------------------------
  void ChangeNotify();

  //-------------------------------------------------------------------------------------------------------
  // Sets this patterns FromPattern, the pattern that was executed before this one.
  //-------------------------------------------------------------------------------------------------------
  void SetFromPattern(const EVO_TIPattern* pat = NULL);
    
  //-------------------------------------------------------------------------------------------------------
  // Return pointer to this Patterns FromPattern.
  //-------------------------------------------------------------------------------------------------------
  EVO_TIPattern* GetFromPattern() const;
    
  //-------------------------------------------------------------------------------------------------------
  // Sets this patterns ToPattern, the pattern that follows this pattern in execution.
  //-------------------------------------------------------------------------------------------------------
  void SetToPattern(EVO_TIPattern* pat = NULL);
    
  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to this patterns ToPattern
  //-------------------------------------------------------------------------------------------------------
  EVO_TIPattern* GetToPattern() const;
    
  //-------------------------------------------------------------------------------------------------------
  // Set the Pmid for this pattern. Used by the PatternLoader.
  //-------------------------------------------------------------------------------------------------------
  void SetPmid(int pmid = -1);
    
  //-------------------------------------------------------------------------------------------------------
  // Returns this patterns Pmid (contigous pattern memory id)
  //-------------------------------------------------------------------------------------------------------
  int GetPmid() const;

  //-------------------------------------------------------------------------------------------------------
  // This method is used to send a message to Ev_exec to cause the specified vector to be translated
  // or queued up for translation depending on the change type. Returns 0 if there were no errors,
  // and non zero if there are errors.
  //-------------------------------------------------------------------------------------------------------
  int TranslateVector(UTL_TranslationType vec_type, int loc, int segmentid);

  //-------------------------------------------------------------------------------------------------------
  // Returns true if a pattern load is required for this pattern. This will happen if the pattern
  // has not been loaded, or the pattern is dirty and needs to be loaded.
  //-------------------------------------------------------------------------------------------------------
  bool PatternLoadRequired() {  return LoadRequired; }

  //-------------------------------------------------------------------------------------------------------
  // This method buffers up data to be written to the .evo file and writes the data
  // when the data_buffer is full, the user_buffer is NULL or if force_file_write is true.
  // This method is being used to speed up the write time for the pattern evo file.
  //-------------------------------------------------------------------------------------------------------
  void collective_print (const char* user_buffer, FILE* file, boolean force_file_write = FALSE);

  //-------------------------------------------------------------------------------------------------------
  // This method write the contents of this PatternLV object to the .uno file that is passed
  // in as an input parameter. The normal use of this is by the ObjectProcessor, which opens
  // the .uno file.
  //-------------------------------------------------------------------------------------------------------
  void WriteUNOFile (std::unique_ptr<std::ostream> const & evo_file_ptr, int indent);


  //-------------------------------------------------------------------------------------------------------
  // Returns the translation count for this PatternLV. This is used by the system PatternExec/PatternLoad
  // to determine when a pattern needs to be loaded, etc. (using domain_id)
  //-------------------------------------------------------------------------------------------------------
    unsigned32 GetTransactionCount() const { return TransactionCount; }

  //-------------------------------------------------------------------------------------------------------
  // Returns the translation count for this PatternLV. This is used by the system PatternExec/PatternLoad
  // to determine when a pattern needs to be loaded, etc.  (using domain_index)
  //-------------------------------------------------------------------------------------------------------
  void IncTransactionCount() { TransactionCount++; }

  //-------------------------------------------------------------------------------------------------
  // Verify the pattern is loaded correctly in the hardware by reading the file using software decompression
  // and comparing the timesets that would be loaded versus the timesets in the hardware.
  //-------------------------------------------------------------------------------------------------
  bool VerifyPattern();


#endif // !defined(STAND_ALONE)


  //-------------------------------------------------------------------------------------------------------
  // Returns number of times this pattern has been translated. Used to determine if the pattern needes
  // to be recompiled because not all digital types were translated.
  //-------------------------------------------------------------------------------------------------------
  int GetTranslationCount()            { return TranslationCount; }

  //-------------------------------------------------------------------------------------------------------
  // Increments the translation count. Used to determine if the pattern needes
  // to be recompiled because not all digital types were translated.
  //-------------------------------------------------------------------------------------------------------
  void IncTranslationCount()            { TranslationCount++; }

  //-------------------------------------------------------------------------------------------------------
  // Set the translation count. Used to determine if the pattern needes
  // to be recompiled because not all digital types were translated.
  //-------------------------------------------------------------------------------------------------------
  void SetTranslationCount(int trcount)            { TranslationCount = trcount; }

  //-------------------------------------------------------------------------------------------------
  // Get the flag which is used to make sure the PatGen error checks only happen once
  // per user pattern. The MSDI patterns can have multiple instances (one per PatSetup)
  // that they are part of. This flag is used to make sure only one instance of the 
  // user pattern is checked for PatGen 4x mux compare errors.
  //-------------------------------------------------------------------------------------------------
  PatGenCheckFlagType GetPatGenCheckType() { return (PatGenCheckFlagType)Flags.p.PatGenCheckType; };

  //-------------------------------------------------------------------------------------------------
  // Set the PatGenErrorCheckFalg to the specified value. This is used in DsmdLoader
  // to set the flag after the check is done, and by incremental edits of aliases or
  // micro instructions.
  //-------------------------------------------------------------------------------------------------
  void SetPatGenCheckType(PatGenCheckFlagType value) {Flags.p.PatGenCheckType = value; }

  int GetTIPatternID() const		{ return TIPatternID; }

  //-------------------------------------------------------------------------------------------------
  // Keeps track of the translation state from runtime translation when we don't have access to the 
  // PatternLV translation state such as down in the UOD driver.
  //-------------------------------------------------------------------------------------------------
  void SetPatternTranslateState(int flag) { Flags.p.PatternTranslateState = flag; }

  //-------------------------------------------------------------------------------------------------
  // Returns the translation state from runtime translation when we don't have access to the 
  // PatternLV translation state such as down in the UOD driver.
  //-------------------------------------------------------------------------------------------------
  int GetPatternTranslateState(int flag) { return Flags.p.PatternTranslateState; }

  //-------------------------------------------------------------------------------------------------
  // Set the translation error flag to the specified value;
  //-------------------------------------------------------------------------------------------------
  void SetTranslationErrorFlag(bool flag) { Flags.p.PatternTranslationError = flag; }

  bool GetTranslationErrorFlag() { return Flags.p.PatternTranslationError; }

  //-------------------------------------------------------------------------------------------------
  // Sets the Generic Pattern Flag
  //-------------------------------------------------------------------------------------------------
  void SetGenericPatternFlag(int flag) { Flags.p.ContainsGenericPat = flag; }

  //-------------------------------------------------------------------------------------------------
  // Returns the Generic Pattern Flag
  //-------------------------------------------------------------------------------------------------
  boolean GetGenericPatternFlag() const { return Flags.p.ContainsGenericPat; }

  //-------------------------------------------------------------------------------------------------
  // Sets PartialTranslationError flag, used to prevent saving invalid pattern.
  //-------------------------------------------------------------------------------------------------
  void SetParialTranslationError(boolean flag) { Flags.p.PartialTranslationError = flag; }

  //-------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------
  boolean GetPartialTranslationErrorFlag() { return Flags.p.PartialTranslationError; }

  //-------------------------------------------------------------------------------------------------
  // Returns the SetupComplete Flag
  //-------------------------------------------------------------------------------------------------
  boolean GetSetupCompleteFlag() const { return Flags.p.SetupComplete; }

  //-------------------------------------------------------------------------------------------------
  // Returns the NewPatternStatus Flag 
  //-------------------------------------------------------------------------------------------------
  void SetNewPatternFlag(boolean flag) { Flags.p.NewPattern = flag; }

  //-------------------------------------------------------------------------------------------------
  // Returns the NewPatternStatus Flag 
  //-------------------------------------------------------------------------------------------------
  boolean GetNewPatternFlag() const { return Flags.p.NewPattern; }
  
  //-------------------------------------------------------------------------------------------------
  // Returns the GwidsEnabled flag.
  //-------------------------------------------------------------------------------------------------
    bool GwidsEnabled() const { return (bool)Flags.p.EnableGwids; }

  //-------------------------------------------------------------------------------------------------
  // Sets the Gwids enabled flag
  //-------------------------------------------------------------------------------------------------
    void SetGwidFlag(bool gwid_flag) { Flags.p.EnableGwids = gwid_flag; }

  //-------------------------------------------------------------------------------------------------
  // Returns the Direction Ids flag.
  //-------------------------------------------------------------------------------------------------
    bool DirIdsEnabled() const { return (bool)Flags.p.EnableDirIds; }

  //-------------------------------------------------------------------------------------------------
  // Sets the Direction Ids enable flag
  //-------------------------------------------------------------------------------------------------
    void SetDirFlag(bool dir_flag) { Flags.p.EnableDirIds = dir_flag; }

    //-------------------------------------------------------------------------------------------------
    // Returns the EnablePSelIds flag.
    //-------------------------------------------------------------------------------------------------
    bool PSelIdEnabled() const { return (bool)Flags.p.EnablePSelIds; }

    //-------------------------------------------------------------------------------------------------
    // Sets the Gwids enabled flag
    //-------------------------------------------------------------------------------------------------
    void SetPSelIdFlag(bool psid_flag) { Flags.p.EnablePSelIds = psid_flag; }

  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the LVEntry rec for the specified pattern type and segmentid.
  // This method first converts the segmentid to a segment_index then gets the LVEntryRec.
  //-------------------------------------------------------------------------------------------------
  LVEntryRec* GetLVEntryRec(int data_ratio, int segmentid, int instance = 0);

  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the LVEntry rec for the specified pattern type and segment_index.
  //-------------------------------------------------------------------------------------------------
  LVEntryRec* GetLVEntryRecI(int data_ratio, int segment_index, int instance = 0);

  
  //-------------------------------------------------------------------------------------------------
  // Returns a pointer to the LVEntry rec for the specified pattern type and segment_index.
  // Use these calls when the instance is unknown and we use the pattern content to find the right one.
  //-------------------------------------------------------------------------------------------------
  LVEntryRec* FindLVEntryRecI(int segment_index, EV_PatternType pattype, int& instance);

   LVEntryRecArray* GetLoadVariationsForDomain(int domain_index);
   TranslationObj2dArray* GetTranslationObjsForDomain(int domain_index);

  //-------------------------------------------------------------------------------------------------------
  //  Define the pattern pins for the translated PatternLV object.
  //-------------------------------------------------------------------------------------------------------
  std::vector<int> GetPinUsageSlicePins(const UTLDigitalSlice& digSlice, int digital_type, int* pin_usage, int num_pin_usage_pins);
    
  //-------------------------------------------------------------------------------------------------------
  // Set comment for the domain_index pattern domain.
  //-------------------------------------------------------------------------------------------------------
  void SetDomainComment(int domain_index, const char* comment);

  //-------------------------------------------------------------------------------------------------------
  // Get comment for the domain_index pattern domain.
  //-------------------------------------------------------------------------------------------------------
  const char* GetDomainComment(int domain_index) const;

  //-------------------------------------------------------------------------------------------------------
  // Return RevNumber for TS PatternLV objects, used for unit test checking revision numbers.
  //-------------------------------------------------------------------------------------------------------
  int GetUnitTestRevCheckValue() { return UnitTestRevCheckValue; }

  //-------------------------------------------------------------------------------------------------------
  // set RevNumber for TS PatternLV objects, used for unit test checking revision numbers.
  //-------------------------------------------------------------------------------------------------------
  void SetUnitTestRevCheckValue (int revCheckValue) { UnitTestRevCheckValue = revCheckValue; }

private:

  
  LVEntryRecArrayList     load_variations;      // list of load variations for this pattern
  PatternErrorObjectPtr   ErrorPtr;            // pointer to the pattern error object

  TranslationObj2dArrayList translation_objs;  // array of 2d array of TranslationObjPtrs to the translation objects needed 
                                               // to setup the translations required for this TIPattern object. This array is
                                               // first index by domain_index, then the remaining 2dArray is index by data ratio.
                                               // The last dimension is the instance, Generic patterns can be translated
                                               // into muliple PatternLV objects, each of these will be a differnt instance.
  
  GenericLabelData LabelTable;                 // pattern labels, GenericLabelData


  // The following data members are used for translation of DNT patterns to
  // Vx250 patterns. This type of translation places both patterns in the same flex
  // file, this both PatternLV objects need access to the same flex file during translation.
  
  bool                    SharingFlexFile;         // If this is set to TRUE, the FlexFilePtr is valid and 
                                                   // is shared between the load variations. 

  EVf_FlexFile*           FlexFilePtr;             // Pointer to the flex file object

  sm_chrptr               epf_path;
  sm_chrptr               file_name;
  EVf_FileArch            FileArch;            // File Type this pattern is write as (BigEndian or LittleEndian).
  TIPatternFlags          Flags;               // contains all flags used by TIPattern.
  int                     TIPatternID;
  IntArray                DomainIndexToDomainId; // Translate from DomainIndex to DomainID.
  IntArray                SegmentIdToSegIndex; // Translate from SegmentId to segment index
  UTL_PatternTranslationStatus TranslationStatus; // status of current translation.
   
  // Domain defintion data
  ShmStringArray          DomainNames;
  IntArray                DomainRatios;

  // DomainGroup Defintion data
  ShmStringArray          DomainGroupNames;           // Names of DomainGroups
  IntArray                DomainGroupPeriodRatios;    // PeriodRatios for DomainGroups
  Int2dArray              DomainGroupDomainIndexes;   // Array of Domains per domain group stored as the index to the Domain
  int                     SystemSendPipeline;  
  int                     SystemMatchPipeline;  

  unsigned32              TranslationCount;           // Translation count, incremented each time Translate is called.
  int                     UnitTestRevCheckValue;      // value used to test revison number for TS PatternLV objects.
#if !defined(STAND_ALONE)
  sm_chrptr               evo_path;
  boolean	          evo_compress;	       // flag to store the value whether evo file is created from compressed evo file.

  int                     cpgid;               // id of the common pattern group that this pattern belongs to
    
  int                     SegmentSetId;        // An id which represents the segment usage
  sm_chrptr               orig_epf_path;       // PathName before overlay

  int                     SaveSegmentId;       // segment id to save (temporary var set by saved_patterns method of SaveFile.cxx)
  int                     UserIDNumber;        // user defined id number for pattern, passed from pattern map.

  EVO_TIPatternPtr        FromPat;
  EVO_TIPatternPtr        ToPat;
  int                     Pmid;

  time_t                  timestamp;           // timestamp of loaded upf file
  bool                    LoadRequired;
  unsigned32              TransactionCount;    // Transaction count incremented with pattern is modified
                                               // Used to determine is some LV were not translated because of digital type that were loaded
  int                     PatternPinsPgid;
  EV_WFTidReqArray        WftidReqs;              // pattern requirements for wftref/alias

//   int32         LoaderStatus;
//   int32         check_skip_loading;    // Contains bits for respective Pattern loader skip flags.
//   int32         force_pattern_reload;  // Contains bits for respective ForcePatternReload flags.

#endif // !defined(STAND_ALONE)
    
  //-------------------------------------------------------------------------------------------------
  // internal method to add load variation entry to the TIPattern LVEntry list.  If the instance 
  // is -1 the LVEntryRec  will be added at the next avaliable instance location, if the instance 
  // is >= 0 the LVEntryRec will be set to that instance.
  //-------------------------------------------------------------------------------------------------
  int AddLVEntry (EV_PatternType pattern_type,
		  int segment_index,
		  int size,
		  int count,
		  int trcount,
		  int finstance);

  //-------------------------------------------------------------------------------------------------
  // Destructs the LVEntryRec if this PatternLV is the last one in the 
  // LVEntryRec (DMSD patterns can have more than one PatternLV for the same
  // pattern object, one per PatternSetup object) for this object. This is called 
  // by PatternLV when it destructs.
  //-------------------------------------------------------------------------------------------------
  void ClearLoadVariationPtr (int, int segmentid, PatternLV* patlv);

  //-------------------------------------------------------------------------------------------------
  // This method creates the TranslationExec object needed to translate the sourcelv into the
  // new pattern type in the destlv. The translation setup object will also be hooked up to
  // the source and dest PatternLVs.  The translate method on the destlv will cause the PatternExec
  // object to excute and translate the source into the destlv.
  //-------------------------------------------------------------------------------------------------
  int CreateTranslationObj (PatternLV* sourcelv, int num_destlvs, PatternLV** destlv);


  //-------------------------------------------------------------------------------------------------------
  // This method closes the shared flex file. It is used for MSDI run time translations.
  //-------------------------------------------------------------------------------------------------------
  void ForceCloseSharedFlexFile();


  friend class PatternLV;
  friend class BaseTranslation;
  friend class EvfTIPaternFlexFilePtrCache;




#if !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------
  // Print out debug information about the TIPattern class
  //-------------------------------------------------------------------------------------------------
  virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent =0, const char* selector = NULL) const;

  //-------------------------------------------------------------------------------------------------------
  // Creates a space in the arrays for the specified segment index, this is done by moving
  // all entries after the segment index down 1 element (ie, insert at 1, moves 1 to 2, 2 to 3
  // etc. This method also updates the SegmentIdToSegIndex arrary. This method is called by
  // AddSegment when the insert parameter is set TRUE, which is called by the PatternMap object
  // when a segment is inserted. This keeps the PatternMap object segment index in sync with
  // the TIPattern segment index.
  //-------------------------------------------------------------------------------------------------------
  void InsertSegment(int segment_index);

  //-------------------------------------------------------------------------------------------------------
  // Removes the PatternLabelData and Exprs for all PatternLabels that have expressions. This
  // is called by the Destructor of the Object.
  //-------------------------------------------------------------------------------------------------------
  void RemoveLabelExprData();

  //-------------------------------------------------------------------------------------------------------
  // Updates the PatternMap object to remove PatternLV objects that correspond to this Pattern.
  // This method is called by the destructor of the TIPattern object.
  //-------------------------------------------------------------------------------------------------------
  void RemovePatternFromPatternMap();

  const char *GetFullBinaryFileName();

    //-------------------------------------------------------------------------------------------------
    // Create the GenericPatternLV for the specified DomainName. This is used by the CreatePattern
    // Method of the PatternSetup tool only. Do not use this directly it is called by the 
    // CreateSingleDomainPattern and CreateMultiDomainPattern methods.
    //-------------------------------------------------------------------------------------------------
  static bool CreateDomainGenericPatternLV (UTLPatternContent contentType,
					    EVO_TIPattern* pattern, 
					    const char* DomainName, 
					    int  DomainIndex,
					    bool NewDomain,
					    const UPatDataDef& patDefData,
					    bool createVectors,
					    bool createWS = true);

  //-------------------------------------------------------------------------------------------------------
  // Set the PatternLoadRequired flag, called by TranslateVector after the pattern has been modified.
  // and by LoadPattern when the pattern has been loaded.
  //-------------------------------------------------------------------------------------------------------
  void SetPatternLoadRequiredFlag( bool load_required) { LoadRequired = load_required; }


#endif // !defined(STAND_ALONE)


};




#endif /* TIPATTERN_HXX */



