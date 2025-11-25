#ifndef TESTPROG_TRIL_HXX
#define TESTPROG_TRIL_HXX
/* *****************************************************************************
	Copyright (C) LTX 1993.  All rights reserved.

	File: TestProg_TRIL.hxx

	Created:  Don Organ, 8/18/93 - broke out from TestProg.hxx

	Purpose: Contains portions of the Test Program object that are
		specific to the Trillium tester architecture.

	Example:

	Performance:

	Bugs:

	Limitations and Side Effects:

	Coding and Maintenance Information:

	History:

   ***************************************************************************** */


#include <TestProg.hxx>
#include <ZipperTable.hxx>

#ifndef WFDATA_LOG_HXX
#include <WFDataLog.hxx>
#include <PrimitiveArrays.hxx>
#include <PWTBase.hxx>
#include <Pgid.hxx>
#endif

#ifndef EV_COMM_HXX
#include <EV_Comm.hxx>
#endif

#ifndef PATTERNLV_HXX
#include <PatternLV.hxx>
#endif

#ifndef PATTERN_LOAD_H
#include <pattern_load.h>
#endif

#ifndef DPRO_DOWNLOADNAME_HXX
#include <DPRO_DownloadName.hxx>
#endif

#include <EVP_IdLookup.hxx>

#include <array_typedefs.hxx>
#include <Segments.hxx>
#include <DspControlRefId.hxx>

class EVW_WFCapture; /* forward reference */
class PinReferenceId;  /* forward reference */
    
struct EV_HWSTATUS {
	boolean power;
	boolean selection;
};

enum EVt_ControlFlags {         /* General purpose configuration and control flags */
    EVt_CtrlFlagsNone            = 0x0,
    EVt_DisableSeamlessDPM       = 0x1,   	/* To be discontinued/removed from R10.10 onwards */
    EVt_DisableParallelSS        = 0x2,		/* Put in at r14.3.0 */
    EVt_RZ_RO_conversion         = 0x4,		/* To be discontinued/removed from R10.10 onwards */
    EVt_IgnoreConflictingIO      = 0x8,
    EVt_CtrlFlagsSpare5          = 0x10,
    EVt_DisableFLMYAlg           = 0x20,
    EVt_DisablePinGroupPinCheck  = 0x40,
    EVt_EnableRETCheck           = 0x80,
    EVt_DisableOSPowerFix        = 0x100,
    EVt_HW_Decompress            = 0x200,
    EVt_SW_Decompress            = 0x400,
    EVt_HW_DVM_Decompress        = 0x800,
    EVt_SW_DVM_Decompress        = 0x1000,
    EVt_DisableDataWaveFix       = 0x2000,
    EVt_EnableVirtualPer         = 0x4000,
    EVt_DisplayTranslationHeader = 0x8000,
    EVt_ContainsUserSegSupport   = 0x10000,
    EVt_FractionalBus            = 0x20000,
    EVt_SS_SW_Decompress         = 0x40000,
    EVt_EnableVariablePer        = 0x80000,
    EVt_SS_HW_Decompress         = 0x100000,
    EVt_EnableTestFloatMsg       = 0x200000,
    EVt_OldParamCheck            = 0x400000,
    EVt_DisableSiteSyncUp        = 0x800000,
    EVt_EnableGTOCompanion       = 0x1000000,
    EVt_DisableGlobalFailError   = 0x2000000,
    EVt_DisableDiscrepancyError  = 0x4000000,
    EVt_SW_MTO			 = 0x8000000,
    EVt_HW_MTO			 = 0x10000000,
    EVt_RevertMtoSort		 = 0x20000000,
    EVt_RevertGetIntValue	 = 0x40000000,
    EVt_DisableBinError     = 0x80000000
};

enum EVt_ControlFlags2 {         /* More General purpose configuration and control flags */
  EVt_CtrlFlagsNone2           = 0x0,
  EVt_NoRegCapFlmy             = 0x1,   // Force REGCAP FLMY method to not be used
  EVt_DisableHWBinError        = 0x2,
  EVt_ScanSWDecompress         = 0x4    // Force SW Decompression of scan patterns.
};

#define MAX_REMOVABLE_WS_BUFFER_SIZE  75497472  // maximum amount of memory used by ReadOnly PatternLVs


/* ***************************************************************************** */

class EV_GenericIDArray {
    public:
        EV_GenericIDArray (const ev_ShmDebugInfo &debugInfo, int step = 1, int start = 0);
        ~EV_GenericIDArray ();
        int Allocate (const BaseSharedObject &);
        int Replace (const BaseSharedObject &, int id); // replace List[id]
        int Find (const BaseSharedObject &) const;
        void Deallocate (int id);
        BaseSharedObject *GetCell (int id) const;
	int LargestDefined() { return List.LargestDefined(); }
    private:
        BaseSharedObjectArray List;
};


/* ***************************************************************************** */
// Note : EV_NUM_DEFAULT_SEGMENT_NAMES defines the number of default segment names used
//        At present there are two reserved names : __DFSEG__ and __ALLTESTERSEG__
#define EV_NUM_DEFAULT_SEGMENT_NAMES 2
#define EV_DEFAULT_SEGMENT "__DFSEG__"
#define EV_ALL_TESTER_SEGMENT "__ALLTESTERSEG__"

//==============================================================================================
// EV_SegmentObj - This object contains the pgids and user_to_mux pin lookup for
//                 the segment which is represented by the SegmentId. The SegmentUserAndMuxPins
//                 pgid will be used by the WFCompiler to get the list of pins used
//                 by this segment. The other fields in the object are used by the pattern
//                 system to support MultiState/MuxMode pattern compile and error checking.
//==============================================================================================
class EV_SegmentObj : public BaseSharedObject {

public:

  //--------------------------------------------------------------------
  // Create a Segment with the specified segment_id and pins.
  //--------------------------------------------------------------------
  EV_SegmentObj(int segment_id, const EV_Pgid& pins);

  //--------------------------------------------------------------------
  // Create a Segment with the specified segment_id
  //--------------------------------------------------------------------
  EV_SegmentObj(int segment_id);

  //--------------------------------------------------------------------
  // Destruct the SegmentId.
  //--------------------------------------------------------------------
  ~EV_SegmentObj();
  
  //--------------------------------------------------------------------
  // Returns the SegmentId for this segment
  //--------------------------------------------------------------------
  int GetSegmentId() const  { return SegmentId; }

  //--------------------------------------------------------------------
  // Returns the UserAndMuxPins for this segment
  //--------------------------------------------------------------------
  EV_Pgid GetSegmentPins() const    { return SegmentUserAndMuxPins; }


  //--------------------------------------------------------------------
  // Returns the Pgid that contains the list of user pins (this will be
  // the same as the UserAndMuxPins for non mux mode patterns). If pattern
  // is a mux mode pattern, the UserAndMuxPins will contain additional 
  // mux pins that are created by the pattern system.
  //--------------------------------------------------------------------
  EV_Pgid GetUserPins() const       { return SegmentUserPins; }

  //--------------------------------------------------------------------
  // Set the contents of the SegmentUserPins pgid
  //--------------------------------------------------------------------
  void SetUserPins(const EV_Pgid& user_pins) { SegmentUserPins = user_pins; }
  
  //--------------------------------------------------------------------
  // Set the contents of the SegmentUserAndMux pgid, and the UserPgidToMuxPgid
  // lookup array.
  //--------------------------------------------------------------------
  void SetUserAndMuxPins(const EV_Pgid& user_and_mux_pins, IntArray* user_to_mux_pgid);

  
  //--------------------------------------------------------------------
  // Add triggers to segments using segment config
  //--------------------------------------------------------------------
  void AddSegmentTriggerBrds(ev_SegmentConfig &config);
  //--------------------------------------------------------------------
  // Get TR channel resource
  //--------------------------------------------------------------------
  int32 GetTRChan();
 
//   //--------------------------------------------------------------------
//   // Get trigger channel give the trigger type
//   //--------------------------------------------------------------------
//   int32 GetTriggerChannel(evST_trigger_type_t trig_type);
 
  //--------------------------------------------------------------------
  // Returns the SegmentConfig object for current Segment
  // Use AddSegmentTriggerBrds () to define the SegmentConfig object
  //--------------------------------------------------------------------
  const ev_SegmentConfig &GetSegmentConfig () const;

private:
  int       SegmentId;
  EV_Pgid   SegmentUserPins;
  EV_Pgid   SegmentUserAndMuxPins;
  IntArray  UserPgidToMuxPgid;
  ev_SegmentTrigObj SegmentTriggers;
  ev_SegmentConfig SegmentConfig;
};


/* ***************************************************************************** */

class EV_CompressedCountArray {
    public:
        EV_CompressedCountArray();
        EV_CompressedCountArray(const EV_CompressedCountArray &);
        ~EV_CompressedCountArray();

        EV_CompressedCountArray &operator = (const EV_CompressedCountArray &);

                /* clear all counts on all sites, reset back to beginning. */
        void ClearCounts();

                /* Get the information back out */
        int NumCounts() const;
        int GetMajor(int index) const;
        int GetMinor(int index) const;
        int32 GetCounts(int index, ev_SiteNumber site) const;
    private:
        int NumIds;
        int Size;
        IntArray Arr;

        void Init();
};

class EV_CompressedBaseSymbolArray {
    public:
	EV_CompressedBaseSymbolArray();
	EV_CompressedBaseSymbolArray(const EV_CompressedBaseSymbolArray &);
	~EV_CompressedBaseSymbolArray();

	EV_CompressedBaseSymbolArray &operator = (const EV_CompressedBaseSymbolArray &);

	int FindHandle(int handle) const;
	int NumHandles(int handle) const;
	int NumEntries() const;
	BaseSymbol *GetEntry(int handle, int which = 0) const;
	BaseSymbol *GetEntryInfo(int index, int &handle) const;
    private:
 	int NumObjs;
	IntArray Handles;
	BaseSymbolArray Objs;
};

/* ***************************************************************************** */


class EV_TestProg_Stage2 : public BaseSharedObject {
private:

        struct EV_HWSTATUS TesterHw;
        struct EV_HWSTATUS Analog;
        struct EV_HWSTATUS Head_1;
        struct EV_HWSTATUS Head_2;
        struct EV_HWSTATUS Quad_1;
        struct EV_HWSTATUS Quad_2;
        struct EV_HWSTATUS Quad_3;
        struct EV_HWSTATUS Quad_4;

        IntArray        DeadPIDs;       /* abandoned pattern IDs */
        IntArray        DeadPMIDs;      /* abandoned PMIDs */

  
        /******* WFT id array ***********************/

        EV_WFTDataArray  WFT_list;
        EV_WFTNameArray  WFTNames;
	EVt_ControlFlags ControlFlags;
        EVt_ControlFlags2 ControlFlags2;
        EV_GenericIDArray HeaderList;
        EV_GenericIDArray PatternGroupList;
        EVD_SymbolLookup WFTNameLookup;
        Int2dArray WFTNameMatrix;
	
	/******* Global WFDataLog Object **********/
	EVW_WFDataLogPtr WFDataLogPtr;
	EVW_WFCapturePtr WFCapturePtr;
	EV_CommPtr PatCommPtr;         /* For spawning PatternTool */
        EV_CommPtr WfcCommPtr;         /* For spawning CaptureTool */

            /******* DNT Pattern support, WFTRefID lookup */

        int UpdatePatternGroup;
        int UpdatePGTransCount;
	EVP_IDLookupTable GlobalCellIDTable[EVP_END_EXECUTE_MODE];
	EVP_IDLookupTable GlobalVectorIDTable;
	EVP_IDLookupTable GlobalAliasGroupIDTable;
	EVP_IDLookupTable GlobalIdGWIDTable;
	EVP_IDLookupTable GlobalPSELIdTable;
	EVP_IDLookupTable GlobalIdDirTable;
	EVP_IDLookupTable GlobalDomainGWIdTable;
	EVP_IDLookupTable GlobalDomainPSelIdTable;
	EVP_IDLookupTable GlobalDomainDirIdTable;
	EVP_IDLookupTable GlobalDomainIdTable;

  //	EVP_IDLookupTable GlobalPairIDTable;
  //	EVP_IDLookupTable GlobalGroupIDTable;

            /******* Read only PatternLV memory manager ****/

        PatternLVArray RemovableWSs; /* pointers to read only PatternLVs            */
	int TotalRemovableWSSize;	/* total size used by all read only PatternLVs */

	unsigned32 WSTransCount;       /* count used to determine the most out of data PatternLV */
                                        /* this counter is incremented whenever data is accessed  */
					/* by a read only PatternLV				  */

    	int MaximumRemovableWSSize;    	/* contains the maximum allowed size for the total of all*/
				      	/* RemovableWS data. If a removable work space needs to  */
					/* be accessed and the max size  is allocated, then the  */
  					/* least recently used removableWS will be paged out.    */

	evH_StatusCacheRecPtr HWStatus;  /* HardwareTool support */
	int StatusTC;			/* Status data transaction count */
	int HardwareTC;			/* Hardware state transaction count */
	EVO_HardwareArray HWObjs;	/* List of active Hardware objects */
	BaseSharedObjectArray AnalogObjs;	/* List of support data structures used for DPRO support */
	Int2dArray ActionArray;		/* List of indexes into support structures for DPRO support */
	BaseSharedObjectArray SearchInfo;	/* Array of classes used by Parallel search */

 	ev_DPROIntfPtr DPROInfo;		/* pointer to global DPRO interface information */
	ev_DSPCalcSetupArray DPROSetups;	/* List of dpro setup data structures, indexed by ColumnHandle */

	IntArray ColumnHandle;		/* Used to make a 1d array from 2d array */
	Int2dArray TestColumnHandles;	/* 1d array index sorted by FlowNodeID by column number */
	BaseSharedObjectArray ThreadHandles;	/* 1d array of unique pattern exec objects */
	PatternLVArray FLMPatterns;	/* Used to get FLM memory patterns a unique ID */
	BaseSymbolArray BitMapIds;	/* Used to get BitMap objects a unique ID */
	BaseSymbolArray MemDescIds;	/* Used to get MemoryDecriptor objects a unique ID */
        ShmptrNamePool PatternNamePool;  /* Pattern name for the Action Symbol */
        ShmptrNamePool ActionSymbolPool; /* Action Symbol per pattern */
        IntArray       VectorNumberArr;  /* Vector number in the pattern */
        ShmptrNamePool TmInfoPool;       /* TM info, includes pin and sequence */
        int            ActionNumber;     /* Global action numbers */
        IntArray       ActionNumberArr;  /* Stores the global action numbers */
        Int2dArray     ActionRefChans;   /* Stores the referencing tm's channels */
	ExprShallowArray     ConfigExprs;	 /* Storage for configuration related expressions */
        BaseSymbolArray GdtIds; 	 /* Used to get GDT objects a unique ID, 107227 */


	EVP_IDLookupTable GlobalCellPairIDTable;
	EVP_IDLookupTable GlobalWFTRefPairIDTable;
	EVP_IDLookupTable GlobalWFTRefGroupIDTable;


        EVD_SymbolLookup    DomainNameLookup;
        IntArray            DomainIdToDomainLoc;
        EV_SegmentObjArray  SegmentObjs;
	BaseSharedObjectArray ParamSearchInfo;	/* Array of classes used by parallel Parameter search */
	EV_CompressedCountArray FailingPatCounts;
	EV_CompressedBaseSymbolArray PatNumberLookup;
	boolean PatNumbersDirty;
        EVD_SymbolLookup TriggerRefNameLookup;
	IntArray         SyncRefIdToDomainId;
        EVD_SymbolLookup PinReferenceNameLookup;
        EVD_SymbolLookup DigitalIdLookup;
        IntArray         DigitalIdsInstalled;

        Int2dArray            GlobalPinReferencePins;
        Int2dArray            GlobalPinReferenceTypes;
        Int2dArray            GlobalPinReferenceUsageCnt;

	void CheckEnvironment ();       /* Transfer environment variables to ControlFlags */

        //-------------------------------------------------------------
        // Returns the Segment name of the specified virtual segment id
        //-------------------------------------------------------------
        const char* GetDomainName(int domain_name_id) const;

        friend class EVP_DomainId;
public:
	EV_TestProg_Stage2();
	~EV_TestProg_Stage2();
        void DebugDump(FILE *fout, unsigned indent, const char* section) const;

        //Solve of hiding the base class method with the new compiler workshop 6
        void DebugDump(FILE *fout=stderr, int indent=0) const {
            DebugDump (fout, indent, NULL); }


       /******* Control Flags ***********************/
       /* Original Control Flags */
        void SetControlFlags (int bits)         { ControlFlags = EVt_ControlFlags (ControlFlags | bits); }
        void ResetControlFlags (int bits)       { ControlFlags = EVt_ControlFlags (ControlFlags & (~bits)); }
        EVt_ControlFlags GetControlFlags () const       { return ControlFlags; }

       /* Control Flags, set 2 */
        void SetControlFlags2 (int bits)        { ControlFlags2 = EVt_ControlFlags2 (ControlFlags2 | bits); }
        void ResetControlFlags2 (int bits)      { ControlFlags2 = EVt_ControlFlags2 (ControlFlags2 & (~bits)); }
        EVt_ControlFlags2 GetControlFlags2 () const       { return ControlFlags2; }

       /******* WFT id array ***********************/

        EV_WFTid FindWFT(const char *wft_name, EV_Cpgid &super, BaseStatusObj *parent, EVP_ExecutionMode mode);
        EV_WFTData *GetWFTData(int which)       { return (which >= 0) ? (EV_WFTData *)WFT_list[which].dref() : NULL; }
        EV_WFTid AllocateWFT(EV_WFTData &data);
        void DeallocateWFT(EV_WFTData &data);
        int     GetNumWFTids()                  { return WFT_list.LargestDefined () + 1; }

        EV_WFTNameId FindWFTName(const char *wft_name, const EV_Cpgid &super);
        EV_WFTName *GetWFTName(int which)   ;
        EV_WFTNameId AllocateWFTName(EV_WFTName &data);
        void DeallocateWFTName(EV_WFTName &data);
        int     GetNumWFTNames()                { return WFTNames.LargestDefined () + 1; }

        IntArray & GetDeadPIDs ()               { return DeadPIDs; };
        IntArray & GetDeadPMIDs ()               { return DeadPMIDs; };
        EV_GenericIDArray &GetHeaderList ()             { return HeaderList; };
        EV_GenericIDArray &GetPatternGroupList ()       { return PatternGroupList; };
    /*     	                   */
    /*  	                   */
    /*  Global WFDatalog Functions */
    /*  	                   */
    /*  	                   */
    void SetDataLog (EVW_WFDataLog *Dlog)   { WFDataLogPtr = Dlog; };
    EVW_WFDataLog *GetDataLog () const;
    void SetPatComm (EV_Comm *c)            { PatCommPtr = *c; };
    EV_Comm *GetPatComm () const	    { return PatCommPtr.dref (); };
    /*     	                   */
    /*  	                   */
    /*  Global WFCapture Functions */
    /*  	                   */
    /*  	                   */
    void SetWfcComm (EV_Comm *c)            { WfcCommPtr = *c; };
    EV_Comm *GetWfcComm () const	    { return WfcCommPtr.dref (); };

    	/****** Removable pattern work space  memory management functions ******/

    int RemoveRemovableWS (const PatternLV* lv); // Remove the PatternLV from the list of Removable work spaces and
                                                  // destruct the removable workspace.

    void MakeRemovableWSPermanent(const PatternLV* lv); // Removes the workspace from the removable list, and makes it
                                                        // Permanent. All (envision) workspaces will be opened as removable
                                                        // and then will be made permanent when/if they are modified.
    
    void AddRemovableWS (const PatternLV* lv);	// add a load variation to the list of Removable work spaces
    unsigned32 IncRemovableWSTransCount();	// (inline) increment the WSTrasnsCount
    int RemovableWSBufferFull();		// (inline) check to see if the space for Removable work spaces is full
    int FlushRemovableWSBuffer(const PatternLV* lv);	// Create more RemovableWS space by flushing least recently used work spaces (execpt for lv, do not flush current ws)
    void UpdateRemovableWSBufferSize();		// Recalculate the total size of Removable PatternLV work spaces
    void SetMaxRemovableWSSize(int max_size);  // sets the maximum amount of memory to use for removable work spaces
    int GetTotalRemovableWSSize();		// returns the current total of RemovableWS sizes
    int GetMaxRemovableWSSize ();		// returns the maximum amount of memory to use for removable work spaces

    /*	reload the pattern, timing, and waveform, could be in response to a loaded site change	*/
    void ReloadAllTesterData ();

    evH_StatusCacheRecPtr &GetHWStatus () const;		/* HardwareTool Support */
    EVO_HardwareArray &GetHWObjs () const;
    void SetStatusTC (int count);
    int GetStatusTC () const;
    int GetHardwareTC () const;
    void IncHardwareTC ();
    boolean HWStatusOutOfDate () const;

    BaseSharedObjectArray &GetAnalogObjs () const;	/* Analog support storage */
    Int2dArray &GetActionArray () const;
    ev_DSPCalcSetupArray &GetDPROSetups () const;
    BaseSharedObjectArray &GetSearchInfo () const;
    BaseSharedObjectArray &GetParamSearchInfo () const;

    int GetFNCol (int handle, int &column) const;
    void DeleteFNCol (int fnid);

    EVD_SymbolLookup& GetWFTNameLookup() { return WFTNameLookup; }
    EVD_SymbolLookup& GetTriggerRefNameLookup() { return TriggerRefNameLookup; }
    int GetSyncRefDomainId(int syncrefid) { return SyncRefIdToDomainId[syncrefid]; }
    void SetSyncRefDomainId(int syncrefid, int domain_id) { SyncRefIdToDomainId[syncrefid] = domain_id; }
    EVD_SymbolLookup& GetPinReferenceNameLookup() { return PinReferenceNameLookup; }
    EVD_SymbolLookup& GetDigitalIdLookup() { return DigitalIdLookup; }
    bool IsDriverInstalled(int digtalTypeId) { return (digtalTypeId <0) ? false : (DigitalIdsInstalled[digtalTypeId] == TRUE); }
    void SetDriverInstalled(int digtalTypeId)  { if (digtalTypeId >= 0) DigitalIdsInstalled[digtalTypeId] = TRUE; };
    void MarkDriverUninstalled(int digtalTypeId) { if (digtalTypeId >=0) DigitalIdsInstalled[digtalTypeId] = FALSE; }

    void GetTriggerRefNames(ConstCharPtrArray& trigger_refs_names);

    Expr *GetConfigExpr (int num) ;
    void SetConfigExpr (int num, Expr *ee);

   // GlobalCell Table access methods.

  EVP_IDLookupTable& GetGCellTable(EVP_ExecutionMode mode) { return GlobalCellIDTable[mode]; }
  EVP_IDLookupTable& GetVectorIDTable() { return GlobalVectorIDTable; }

  EVP_IDLookupTable& GetAliasGroupIDTable() { return GlobalAliasGroupIDTable; }
  EVP_IDLookupTable& GetIdGWIDTable() { return GlobalIdGWIDTable; }
  EVP_IDLookupTable& GetDomainGwIdTable() { return GlobalDomainGWIdTable; }

  EVP_IDLookupTable& GetPSELIdTable() { return GlobalPSELIdTable; }
  EVP_IDLookupTable& GetDomainPSelIdTable() { return GlobalDomainPSelIdTable; }

  EVP_IDLookupTable& GetCellIdPairTable()  { return GlobalCellPairIDTable; }
  EVP_IDLookupTable& GetWFTRefIdPairTable()  { return GlobalWFTRefPairIDTable; }

  EVP_IDLookupTable& GetIdDirTable() { return GlobalIdDirTable; }
  EVP_IDLookupTable& GetDomainDirIdTable() { return GlobalDomainDirIdTable; }
  EVP_IDLookupTable& GetDomainIdTable() { return GlobalDomainIdTable; }


  EVP_IDLookupTable& GetWFTRefIdGroupTable() { return GlobalWFTRefGroupIDTable; }


  void           EnablePGDirtyUpdate()     { UpdatePatternGroup = TRUE; }
  void           DisablePGDirtyUpdate()    { UpdatePatternGroup = FALSE; }
  int            PGDirtyEnabled()          { return UpdatePatternGroup; }
  void           EnablePGTransCountUpdate()  { UpdatePGTransCount = TRUE; }
  void           DisablePGTransCountUpdate() { UpdatePGTransCount = FALSE; }
  int            PGTransCountEnabled()       { return UpdatePGTransCount; }

  ev_DPROIntfPtr& GetDPROInfo () const	   { return ((EV_TestProg_Stage2 *) this) -> DPROInfo; }
  BaseSharedObjectArray & GetThreadHandles () const { return ((EV_TestProg_Stage2 *) this) -> ThreadHandles; }
  void		DeleteFLMPattern (const PatternLV &);

  int		GetBitMapId (const BaseSymbol &);
  void		DeleteBitMapId (int id);

  int		GetMemDescriptorId (const BaseSymbol &);
  void		DeleteMemDescriptorId (int id);
  int           GetActionNumber(const char* PatternName, const char* ActionSymbol,
				int VectorNumber, const char* TmInfo, short* Chans);
  int           PrintActionBusTable(FILE *fout = stderr, unsigned int indent=0) const;
  int           PrintActionBusTableDebug(FILE *fout = stderr, unsigned int indent=0) const;


    EV_CompressedCountArray &GetPatFails();
    EV_CompressedBaseSymbolArray &GetPatNumbers();
    void FailingPatDisplay(FILE *fp, int indent = 0) const;
    void PatNumberDisplay(FILE *fp, int indent = 0) const;
  //==========================================================================================
  // The following methods support FractionalBus Segments
  //==========================================================================================

  //-------------------------------------------------------------
  // Return the number of segment ids used by this test program.
  //-------------------------------------------------------------
  int GetNumSegmentIds () const;

  //-------------------------------------------------------------
  // Return the domain id given the domain name and cpgid, if the domain
  // does not exist yet -1, is returned.
  //-------------------------------------------------------------
  int GetDomainId (const char* segment_name, int cpgid) const;

  //-------------------------------------------------------------
  // Adds a Domain for the sepecified Domain name , and domain
  // pins. Returns the corresponding domain id. If an error occurrs
  // creating the Domain the id will be returned as -1. An error
  // can occur if the domain_pins are the same as an existing
  // domain object.
  //-------------------------------------------------------------
    int AddDomain(const char* domain_name, int cpgid, 
		  const EV_Pgid& domain_pins, char*& error_message);

  //-------------------------------------------------------------
  // Adds a Domain for the sepecified domain name. Returns the 
  // corresponding domain id.
  //-------------------------------------------------------------
    int AddDomain(const char* domain_name, int cpgid, boolean create_default_doamin = FALSE);

  //-------------------------------------------------------------
  // Returns the pgid which represents the specified segment. If
  // the Pattern is a MultiState/MuxMode pattern, the pgid will 
  // contain the user pins and the mux pins.
  //-------------------------------------------------------------
  EV_Pgid GetSegmentPins(int segment_id) const;

  //-------------------------------------------------------------
  // Returns the UserPins for the specified segment
  //-------------------------------------------------------------
  EV_Pgid GetSegmentUserPins (int segment_id) const;

  //-------------------------------------------------------------
  // Returns a pointer to the specified Segment Object given a
  // virtual segment id.
  //-------------------------------------------------------------
  EV_SegmentObj* GetSegmentObj(int segment_id, boolean get_default_seg = FALSE) const;

  //-------------------------------------------------------------
  // Returns TRUE if the tester type supports user segements
  //-------------------------------------------------------------
  boolean UserSegmentsSupported() const;

  //-------------------------------------------------------------
  // Set the control flag for UserSegmentsSupported
  //-------------------------------------------------------------
  void SetSupportsUserSegments(boolean flag);
  //-------------------------------------------------------------
  // Setup for fractionalbus
  //-------------------------------------------------------------
  void SetUserSegmentMode();

    /* DSP Send 3GL+ supoort */
    IntArray	&GetDspSendSelSegments() ;		// return array of DSP Send segment PIDs



  //--------------------------------------------------------------
  // Global DspSend support
  //--------------------------------------------------------------
  PatternObjErrors AddGlobalPinReference(const char* pinname, int reftype, int pgid, int& pinrefid, int namespace_id, CharPtrArray& error_msg);

  int GetGlobalPinReferenceType(int refid, int namespace_id);
  EV_Pgid GetGlobalPinReferencePins(int refid, int namespace_id);

  const char* GetGlobalPinReferencePinName(int refid, int namespace_id);
  const char* GetGlobalPinReferenceTypeName(int type);
  const char* GetPinReferencePinNameInError(int pgid);

  boolean CompareGlobalPinRefIdType(int index, int type, int namespace_id);
  boolean CompareGlobalPinReferencePins(int index, int pgid, int namespace_id);


  void ClearPinReferences(int namespace_id);

  // Dump Routine - access from digital setup object
  void DumpDebugControlRefs(FILE *file, int indent, int namespace_id ) const;

  // Incremental changes
  //int DeleteGlobalPinReferenceName(const char *pinname);
  //PatternObjErrors ModifyGlobalPinRef(const char *oldname, const char *newname, int reftype, int pgidv, int& pinrefid, bool needToDelete, CharPtrArray& error_msg);



}; /* EV_TestProg_Stage2 */


inline evH_StatusCacheRecPtr &EV_TestProg_Stage2::GetHWStatus () const	{ return ((EV_TestProg_Stage2 *) this) -> HWStatus; };
inline EVO_HardwareArray &EV_TestProg_Stage2::GetHWObjs () const	{ return ((EV_TestProg_Stage2 *) this) -> HWObjs; };
inline BaseSharedObjectArray &EV_TestProg_Stage2::GetAnalogObjs () const	{ return ((EV_TestProg_Stage2 *) this) -> AnalogObjs; };
inline ev_DSPCalcSetupArray &EV_TestProg_Stage2::GetDPROSetups () const	{ return ((EV_TestProg_Stage2 *) this) -> DPROSetups; };
inline BaseSharedObjectArray &EV_TestProg_Stage2::GetSearchInfo () const { return ((EV_TestProg_Stage2 *) this) -> SearchInfo; };
inline BaseSharedObjectArray &EV_TestProg_Stage2::GetParamSearchInfo () const { return ((EV_TestProg_Stage2 *) this) -> ParamSearchInfo; };
inline Int2dArray &EV_TestProg_Stage2::GetActionArray () const	{ return ((EV_TestProg_Stage2 *) this) -> ActionArray; };
inline void EV_TestProg_Stage2::SetStatusTC (int count)		{ StatusTC = count; };
inline int EV_TestProg_Stage2::GetStatusTC () const		{ return StatusTC; };
inline int EV_TestProg_Stage2::GetHardwareTC () const		{ return HardwareTC; };
inline void EV_TestProg_Stage2::IncHardwareTC ()		{ if (HardwareTC <= StatusTC) HardwareTC++; };
inline boolean EV_TestProg_Stage2::HWStatusOutOfDate () const	{ return boolean (HardwareTC > StatusTC); };
inline int EV_TestProg_Stage2::GetNumSegmentIds () const        { return SegmentObjs.LargestDefined()+1; }

inline unsigned32  EV_TestProg_Stage2::
IncRemovableWSTransCount()
{
	return ++WSTransCount;
}

inline int  EV_TestProg_Stage2::
RemovableWSBufferFull()
{
	return (TotalRemovableWSSize >= MaximumRemovableWSSize);
}

inline void EV_TestProg_Stage2::
SetMaxRemovableWSSize( int size)
{
 	MaximumRemovableWSSize = size;
}

inline int EV_TestProg_Stage2::
GetMaxRemovableWSSize()
{
    return MaximumRemovableWSSize;
}

#endif  /* ifndef TESTPROG_TRIL_HXX */
