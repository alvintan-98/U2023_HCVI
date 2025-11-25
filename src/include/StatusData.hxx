#ifndef STATUSDATA_HXX
#define STATUSDATA_HXX

/* ***************************************************************************** */
/* File:	StatusData.hxx
   Purpose:	Declarations of EVO_Status derived ev_status communication classes.
   History:
	8-27-93		.MED.	Original file.
       05-05-99    RST    Move EVP_OverrideMode enum into
                          /vobs/ltx_mtp/mtplib/evx_typedefs.hxx so RPC can be used.
*/
/* ***************************************************************************** */

#ifndef BASE_STATUS_HXX
#include <BaseStatusObj.hxx>
#endif

#ifndef WAVEFORMTABLE_HXX
#include <WaveformTable.hxx>
#endif

#ifndef UTL_COMMON_PAT_TYPES_h
#include <dev/UTLCommonPatTypes.h>
#endif

/* ***************************************************************************** */
/* Status enumerations */


enum EVP_PatternLVStatus {
    EVP_Synced  =		0x0,	/* no reloading needed */
    EVP_StaleVectors  =		0x100011, /* Need servicing on vector loader */
    EVP_StaleUIRefs   =		0x22,	/* Need servicing on uinst loader */
    EVP_StaleUI   =		0x44,	/* Need servicing on uinst loader */
    EVP_StaleWFRefs   =		0x88,	/* Need servicing on WID loader */
    EVP_PatternStale  =		(EVP_StaleVectors | EVP_StaleUI | EVP_StaleUIRefs | EVP_StaleWFRefs),
    EVP_StaleWSVectors  =	0x10,	/* Need servicing on vector loader */
    EVP_StaleWSUIRefs   =	0x20,	/* Need servicing on uinst loader */
    EVP_StaleWSUI   =		0x40,	/* Need servicing on uinst loader */
    EVP_StaleWSWFRefs   =	0x80,	/* Need servicing on WID loader */
    EVP_PatternWSStale  =	(EVP_StaleWSVectors | EVP_StaleWSUI | EVP_StaleWSUIRefs | EVP_StaleWSWFRefs),

    EVP_PatternRefed  =		0x100,	/* Pattern is refered to by flow */
    EVP_PatternLoaded =		0x200,	/* Pattern is loaded into tester memory */
    EVP_LocalPinUsage =		0x400,	/* Pattern has local set of pins */
    EVP_ChangeLabel =		0x800,	/* Pattern has local set of pins */
    EVP_InitialLoad =           0x1000, /* This bit will be set if this is the initial pattern load */
    EVP_ScanMicroDirty =        0x2000, /* Scan pattern micro-instruction has been modified */
    EVP_DiagLocationSet = 	0x4000,	/* Diagnostic support has set the physical address */
    EVP_StaleAutoGen =          0x8000, /* Need servicing on AutoGen pattern */
    EVP_PatternVerify = 	0x10000,/* Pattern Verify has been requested */
    EVP_StaleTriggers =         0x20000, /* Need to resolve triggers/actions */
    EVP_StaleSyncRefNames =     0x40000,  /* Need to update the sync ref names in the clocking panel */
    EVP_ReloadEntirePin =       0x80000,  /* Force the whole pin to be reloaded, even if the block is not dirty */
    EVP_StaleExtraPinsData =    0x100000,  /* Need to reload extra pins data for MSDI patterns */
    EVP_UpdateScanLoadId   =    0x200000,  /* update the scan loadid on dependent threads/patterns. */
    EVP_CompositePattern   =    0x400000,  /* pattern is a composite, used to tell clear patterns not to dealloc */
    EVP_GwidOutOfSync      =    0x800000, /* gwids are out of sync */
    EVP_StalePinRefs       =    0x1000000,   /* dsp refs are dirty */
    EVP_Allocated          =    0x2000000,   /* drivers have been notified to allocate pattern */
    EVP_ContainsExtRefs    =    0x4000000,   /* contains references to extranl labels. */
    EVP_PatternGwidStale   =    (EVP_PatternStale | EVP_GwidOutOfSync)
};


enum EVP_WFTableEvent {
	EVP_RelatePSIndex 	= 0x2,	/* Relate PS Index has been performed */	
	EVP_ChangeData 		= 0x4,	/* Relate data has been performed */	
	EVP_SectionChanged	= 0x8,	/* A section in the wf cell has changed */	
	EVP_TableChanged	= 0x10,	/* Waveform Table changed or the period modified */	
	EVP_ColorIdChanged	= 0x20, /* Color has changed .. used to notify PatternTools */
        EVP_DproCellPGChanged   = 0x40, /* A cell with DPRO 3GL+ data changed it's pin group */
        EVP_DspSendCellPGChanged= 0x80, /* A cell with DSP Send 3GL+ data changed it's pin group */
        EVP_PMLowSpeedChanged   = 0x100	/* Low Speed attribute changed in PinModes object */
};

// enum EVP_PatternLVEvent  Moved to dev/UTLCommonPatTypes.h

enum EVP_ThreadEvent {
	EVP_ThreadVirgin        = 0x0,  /* Do not update anything!! */
	EVP_ThreadMarkDirty 	= 0x2,	/* Update dirty flags of ancestors */	
	EVP_ThreadTranslate 	= 0x4,	/* Update dirty flags of ancestors */	
	EVP_ThreadSegmentSet 	= 0x8,	/* Update segment set id of ancestors */	
	EVP_ThreadExprChanged   = 0x10	/* Update related fields of ancestors */
};

enum EVP_PSeqEvent {
	EVP_PSeqGwidChanged 		= 0x2,	/* Gwid created or deleted */	
	EVP_PSeqGCellChanged 		= 0x2,	/* GCell created or deleted, overlay same bits with Gwid  */	

	EVP_PSeqWFTableExprValueChanged	= 0x4,	/* Pass on changes from wf table */
	EVP_PSeqWFCellSectionChanged	= 0x8,	/* Pass on changes from wf table */
	EVP_PSeqWFTableChanged		= 0x10, /* Pass on changes from wf table */
        EVP_PSeqDproCellPGChanged       = 0x20, /* some cell with DPRO 3GL+ changed pin group */
        EVP_PSeqDspSendCellPGChanged    = 0x40, /* some cell with DSP Send 3GL+ changed pin group */
	EVP_PSeqPinModesChanged		= 0x80,	/* Pass on changes from PinModes object */
	EVP_InstrumentRowChanged	= 0x100	/* Pass on changes from InstrumentRow object */
};

enum EVP_WFTidEvent {
	EVP_WFTidGwidChanged 	= 0x2	/* Gwid created or deleted */	
};

enum EVP_PatternLVEvent {
	EVP_PatLVMarkDirty 	   = 0x2,	/* Update dirty flags of ancestors */	
	EVP_MemoryDescriptorDirty  = 0x4,	/* Update dirty flags of ancestors */	
	EVP_PatDeallocated	   = 0x8,       /* Pattern reloaded */
        EVP_PatGwidChanged         = 0x10,      /* Gwid was changed */
        EVP_ChangePatternForReload = 0x20,      /* Pattern marked/cleared for Reload */
        EVP_CPMPatternOverlay      = 0x40,      /* Cpm Pattern overlay notification */
	EVP_AutoGenUpdate          = 0x80,
	EVP_MarkPatternForVerify   = 0x100,	/* Pattern marked for Verify */
	EVP_TriggersDirty          = 0x200      /* trigger/actions are dirty need to be resolved */
};


enum EVP_SignalHeaderStatus {
    EVP_SHSynced  =		0x0,	/* no updae needed */
    EVP_SHTriggerRefAdded  =	0x1,	/* TriggerRef has been added */
    EVP_SHTriggerRefChanged =	0x2,	/* TriggerRef has changed */
    EVP_SHTriggerRefDeleted =	0x4	/* TriggerRef deleted */
};

enum EVP_TimeSetEvent {
    EVP_TSSynced =		0x00000000,	/* no update needed */
    EVP_TS_T0_Changed =		0x00000001,	/* T0 user value changed */
    EVP_TS_C0_Changed =		0x00000002,	/* C0 user value changed */
    EVP_TS_Format_Changed =	0x00000004,	/* Format changed for Pin/PinGroup */
    EVP_TS_Timing_Changed =	0x00000008,	/* Timing Edge changed for Pin/PinGroup */
    EVP_TS_Pins_Changed =	0x00000010,	/* Pin/PinGroup changed for TimeSetRow */
    EVP_TS_Expr_Changed =	0x00000020,	/* Timing expression content has changed (e.g., Spec parameter) */
    EVP_TS_Row_Deleted =	0x00000040,	/* TimeSet Row has deleted */
    EVP_TS_RowName_Changed =    0x00000080,	/* TimeSet Row name was changed */
    EVP_TS_Row_Added =  	0x00000100,	/* TimeSet Row has added */
    EVP_TS_IOType_Changed =  	0x00000200,	// IOType changed
    EVP_TS_Alias_Changed =  	0x00000400,	// Alias changed
    EVP_TS_Timing_Label_Changed = 0x00000800,	// Timing label changed
    EVP_TS_Timing_Event_Changed = 0x00001000,	// Timing event type changed
    EVP_TS_Refresh_All =        0x80000000,     /* This enum can be used in conjunction with a field change
						   notification to inform the UI that the structure (number 
						   of rows, or number of columns) has changed. */

    /* These bits are used to call Notify to to inform the UI that the structure has changed. Note that
     * Notify() only retrieve SHORT INT, 16 bits only, anything beyound 0xffff should be splitted and handle with new changes
     */

    /* EVP_TS_TimingResolverEvents is a mask for all the events which the timing resolver cares about. When adding
     * events to EVP_TimeSetEvent, one should also update the EVP_TS_TimingResolverEvents mask when appropriate.
     */
    EVP_TS_TimingResolverEvents = ( EVP_TS_T0_Changed     | EVP_TS_C0_Changed     |  
				    EVP_TS_Format_Changed | EVP_TS_Timing_Changed | 
				    EVP_TS_Pins_Changed   | EVP_TS_Expr_Changed   | 
				    EVP_TS_Row_Deleted    | EVP_TS_IOType_Changed |
                                    EVP_TS_Alias_Changed  | EVP_TS_Timing_Label_Changed |
                                    EVP_TS_Timing_Event_Changed ),

    /* EVP_TS_UIToolEvents is a mask for all the events which the UI tool cares about. When adding events to
     * EVP_TS_UIToolEvents, one should also update the EVP_TS_TimingResolverEvents mask when appropriate.
     */
    EVP_TS_UIToolEvents =         ( EVP_TS_T0_Changed     | EVP_TS_C0_Changed      | 
				    EVP_TS_Format_Changed | EVP_TS_Timing_Changed  | 
				    EVP_TS_Pins_Changed   | EVP_TS_Expr_Changed    | 
				    EVP_TS_Row_Deleted    | EVP_TS_RowName_Changed |
				    EVP_TS_Row_Added      | EVP_TS_IOType_Changed  |
                                    EVP_TS_Alias_Changed  | EVP_TS_Timing_Label_Changed |
                                    EVP_TS_Timing_Event_Changed |
                                    EVP_TS_Refresh_All )
};

enum EVP_PatSetupEvent {
    EVP_PSSynced = 0,			/* no update needed */
    EVP_PS_PinM_Changed,	 	/* Pin/PinGroup changed for PinModeRow */
    EVP_PS_PinM_Row_Added,	 	/* Pin/PinGroup added for PinModeRow */
    EVP_PS_PinM_Row_Deleted,	 	/* Pin/PinGroup deleted for PinModeRow */
    EVP_PS_PatL_Changed ,	 	/* Pattern list changed */
    EVP_PS_PatL_Row_Added,	 	/* Pattern list added */
    EVP_PS_PatL_Row_Deleted,		/* Pattern list deleted */
    EVP_PS_Clocking_Changed,	 	/* TimeSet Setting changed within Pattern Setup Object*/
    EVP_PS_Clocking_Added,	 	/* TimeSet Setting added within Pattern Setup Object*/
    EVP_PS_Clocking_Deleted,	 	/* TimeSet Setting deleted within Pattern Setup Object*/
    EVP_PS_SyncTime_Changed,	 	/* SyncTime Setting changed within Pattern Setup Object*/
    EVP_PS_Display_Changed,	 	/* Clocking display mode setting changed, i.e. freq. or period mode */
    EVP_PS_AutoBase_Changed,	 	/* AutoComputeBasePeriod setting changed */
    EVP_PS_AliasMap_Changed	 	/* Alias map changed within the PatternSetup object */


    /* These bits are used to call Notify to to inform the UI that the structure has changed. Note that
     * Notify() only retrieve SHORT INT, 16 bits only, anything beyound 0xffff should be splitted and handle with new changes
     */

};

// The enum EVP_OverideMode has moved to /vobs/ltx_mtp/mtplib/evx_typedefs.hxx

/* ***************************************************************************** */
/* EVO_WFTable */

class EVO_WFTableStatusData : public EVO_StatusData {
    public:
	EVO_WFTableStatusData ();
	EVO_WFTableStatusData (EVW_WFCTagHandle handle, int old_symb, int new_symb, int old_data = -1, int new_data = -1);
	~EVO_WFTableStatusData ();

	void SetWFTableEvent(EVP_WFTableEvent status);
	EVP_WFTableEvent GetWFTableEvent() const;

	void SetCellHandle (int handle);
	int GetCellHandle () const;
	void SetOldPSIndex (int data);
	int GetOldPSIndex () const;
	void SetNewPSIndex (int data); 
	int GetNewPSIndex () const;
	void SetOldDataValue (int data);
	int GetOldDataValue () const;
	void SetNewDataValue (int data); 
	int GetNewDataValue () const;


    private:
	EVP_WFTableEvent	WftStatus;
	EVW_WFCTagHandle	Handle;
	int			NewData;
	int			OldData;
	int			NewSymbol;
	int			OldSymbol;
};

inline EVO_WFTableStatusData::EVO_WFTableStatusData (EVW_WFCTagHandle handle, int old_symb, int new_symb, int old_data, int new_data)
 : EVO_StatusData(EVO_StatusData::WFTableStatusData),
   Handle(handle),
   NewData(new_data),
   OldData(old_data),
   NewSymbol(new_symb),
   OldSymbol(old_symb)
{
};

inline void EVO_WFTableStatusData::SetWFTableEvent(EVP_WFTableEvent status) { WftStatus = status; };
inline EVP_WFTableEvent EVO_WFTableStatusData::GetWFTableEvent() const { return WftStatus; };
inline void EVO_WFTableStatusData::SetCellHandle (int handle)		{ Handle = handle; };
inline void EVO_WFTableStatusData::SetOldPSIndex (int data)		{ OldSymbol = data; };
inline void EVO_WFTableStatusData::SetNewPSIndex (int data)		{ NewSymbol = data; };
inline void EVO_WFTableStatusData::SetNewDataValue (int data)		{ NewData = data; };
inline void EVO_WFTableStatusData::SetOldDataValue (int data)		{ OldData = data; };
inline int  EVO_WFTableStatusData::GetNewDataValue () const		{ return NewData; };

/* ***************************************************************************** */
/* PatternLV */

class PatternLVStatusData : public EVO_StatusData {
    public:
	PatternLVStatusData ();
	~PatternLVStatusData ();

	EVP_PatternLVEvent GetPatternLVEvent() const;
	void SetPatternLVEvent(EVP_PatternLVEvent evt);

	EVP_PatternLVStatus GetPatternLVStatus() const;
	void SetPatternLVStatus(EVP_PatternLVStatus status);
  
      
        int GetScanLoadId() const { return new_scan_load_id; }
        void SetScanLoadId(int scan_load_id) { new_scan_load_id = scan_load_id; }

        int  GetMaxShiftCount()  const { return max_shift_count; }
        void SetMaxShiftCount(int max_shiftcount) { max_shift_count = max_shiftcount; }
       

    private:
	EVP_PatternLVEvent	lv_evt;
        EVP_PatternLVStatus 	lv_status;
        int                     new_scan_load_id;
        int                     max_shift_count;
};

inline EVP_PatternLVEvent PatternLVStatusData::GetPatternLVEvent () const { return lv_evt; }
inline void PatternLVStatusData::SetPatternLVEvent (EVP_PatternLVEvent evt) { lv_evt = evt; }
inline EVP_PatternLVStatus PatternLVStatusData::GetPatternLVStatus () const { return lv_status; }
inline void PatternLVStatusData::SetPatternLVStatus (EVP_PatternLVStatus status) { lv_status = (EVP_PatternLVStatus) (lv_status | status); }

/* ***************************************************************************** */
/* EVP_PatternGroup */

class EVP_PatGroupStatusData : public EVO_StatusData {
    public:
	EVP_PatGroupStatusData ();
	~EVP_PatGroupStatusData ();
    private:
};

inline EVP_PatGroupStatusData::EVP_PatGroupStatusData () : EVO_StatusData (EVO_StatusData::PatGroupStatusData)	{ };

/* ***************************************************************************** */
/* EVO_Thread */

class EVO_ThreadStatusData : public EVO_StatusData {
    public:
	EVO_ThreadStatusData ();
	~EVO_ThreadStatusData ();

	EVP_ThreadEvent GetThreadEvent() const;
	void SetThreadEvent(EVP_ThreadEvent evt);

	int GetThreadStatus() const;
	void SetThreadStatus(int status);

    private:
	EVP_ThreadEvent	thread_evt;
	int 		thread_status;
};

inline EVP_ThreadEvent EVO_ThreadStatusData::GetThreadEvent () const { return thread_evt; }
inline void EVO_ThreadStatusData::SetThreadEvent (EVP_ThreadEvent evt) { thread_evt = evt; }
inline int EVO_ThreadStatusData::GetThreadStatus () const { return thread_status; }
inline void EVO_ThreadStatusData::SetThreadStatus (int status) { thread_status = status; }

/* ***************************************************************************** */
/* EVO_PSeq */

class EVO_PSeqStatusData : public EVO_StatusData {
    public:
	EVO_PSeqStatusData ();
	EVO_PSeqStatusData (const EVO_WFTable *wf_tbl);
	~EVO_PSeqStatusData ();

	void SetPSeqEvent(EVP_PSeqEvent evt);
	EVP_PSeqEvent GetPSeqEvent() const;

	void SetStatusFlag (int flag);
	int GetStatusFlag () const;

	const EVO_WFTable *GetWFTable() const;

    private:
	const EVO_WFTable 	*wf_table;
	EVP_PSeqEvent		pseq_evt;
	int 			status_flag;
};

inline EVP_PSeqEvent EVO_PSeqStatusData::GetPSeqEvent () const { return pseq_evt; }
inline void EVO_PSeqStatusData::SetPSeqEvent (EVP_PSeqEvent evt) { pseq_evt = evt; }
inline void EVO_PSeqStatusData::SetStatusFlag (int flag) { status_flag = flag; }
inline int EVO_PSeqStatusData::GetStatusFlag () const { return status_flag; }
inline const EVO_WFTable *EVO_PSeqStatusData::GetWFTable () const	{ return wf_table; }

/* ***************************************************************************** */

/* ***************************************************************************** */
/* Expr */

class Expr;

class ExprStatusData : public EVO_StatusData {
    public:
	enum ExprSDChangeType	{ TypeChange, ValueChange, NoChange };

	ExprStatusData ();
	ExprStatusData (ExprSDChangeType, const Expr *);
	~ExprStatusData ();

	void SetExpr (const Expr *);
	const Expr *GetExpr () const;

	void SetChangeType (ExprSDChangeType);
	ExprSDChangeType GetChangeType () const;
    private:
	const Expr *expr;
	ExprSDChangeType ChangeType;
};

inline ExprStatusData::ExprStatusData () : EVO_StatusData (EVO_StatusData::ExpressionStatusData), expr (NULL), ChangeType (NoChange)	{ };
inline ExprStatusData::ExprStatusData (ExprStatusData::ExprSDChangeType ctype, const Expr *ee) : EVO_StatusData (EVO_StatusData::ExpressionStatusData), expr (ee), ChangeType (ctype)	{ };
inline void ExprStatusData::SetExpr (const Expr *ee)					{ expr = ee; };
inline void ExprStatusData::SetChangeType (ExprStatusData::ExprSDChangeType type)	{ ChangeType = type; };
inline ExprStatusData::ExprSDChangeType ExprStatusData::GetChangeType () const		{ return ChangeType; };

/* ***************************************************************************** */
/* TIPattern */

class TIPatternStatusData : public EVO_StatusData {
    public:
	TIPatternStatusData ();
	~TIPatternStatusData ();
    private:
};

inline TIPatternStatusData::TIPatternStatusData () : EVO_StatusData (EVO_StatusData::TIPatStatusData)	{ };

/* ***************************************************************************** */

class EVO_WFTidStatusData : public EVO_StatusData {
    public:
	EVO_WFTidStatusData ();
	~EVO_WFTidStatusData () {};

	void SetWFTidEvent(EVP_WFTidEvent status);
	EVP_WFTidEvent GetWFTidEvent() const;

    private:
	EVP_WFTidEvent		WFTidStatus;
};

inline EVO_WFTidStatusData::EVO_WFTidStatusData () : EVO_StatusData (EVO_StatusData::WFTidStatusData)	{ };
inline void EVO_WFTidStatusData::SetWFTidEvent(EVP_WFTidEvent status) { WFTidStatus = status; }
inline EVP_WFTidEvent EVO_WFTidStatusData::GetWFTidEvent() const { return WFTidStatus; }

/* ***************************************************************************** */
/*
 *	This class implements the data packet used for notifying objects of cache path changes.
 */
class EVO_ObjPathChangeData : public EVO_StatusData {
  private:
    const char *OldPath;
    const char *NewPath;
  public:
    EVO_ObjPathChangeData(const char *old_path,
			 const char *new_path);
    ~EVO_ObjPathChangeData() {}
};

/* ***************************************************************************** */
/* PatternLV */

class MemoryDescriptorStatusData : public EVO_StatusData {
    public:
	enum EVP_MD_Status {
		UpToDate = 0,
		BusDescriptorDirty = 0x1,
			// Field characters usages/semantics changed.
		IncNumMemoryDescriptor = 0x2,
		DecNumMemoryDescriptor = 0x4,
			// These are to let the thread be able to keep
			// track of how many memory descriptor objects
			// are being referenced.
		MemoryDescriptorSwapped = BusDescriptorDirty
			// A new memory descriptor object has been 
			// assigned to the patternlv object.
	};	
	MemoryDescriptorStatusData ();
	~MemoryDescriptorStatusData ();

	EVP_MD_Status GetStatus() const;
	void SetStatus(EVP_MD_Status status);

    private:
	EVP_MD_Status 	md_status;
};

inline MemoryDescriptorStatusData::EVP_MD_Status 
MemoryDescriptorStatusData::GetStatus () const 
	{ return md_status; }
inline void 
MemoryDescriptorStatusData::SetStatus (MemoryDescriptorStatusData::EVP_MD_Status status) 
	{ md_status = (EVP_MD_Status) (md_status | status); }



/* ***************************************************************************** */
/* SignalHeader */

class SignalHeaderStatusData : public EVO_StatusData {
    public:
	SignalHeaderStatusData ();
	~SignalHeaderStatusData ();

    private:
	EVP_SignalHeaderStatus 	sh_status;
};


/* ***************************************************************************** */
/* AliasMap */

class AliasMapStatusData : public EVO_StatusData {
    public:
	AliasMapStatusData ();
	~AliasMapStatusData ();

    private:
};

/* ***************************************************************************** */
/* TimeSetStatusData */

class TimeSetStatusData : public EVO_StatusData {
public:
    TimeSetStatusData ();
    ~TimeSetStatusData ();

    void SetTimeSetEvent (EVP_TimeSetEvent event);
    void SetGenericData1 (int data);
    void SetGenericData2 (int data);

    EVP_TimeSetEvent GetTimeSetEvent () const;
private:
    EVP_TimeSetEvent ts_event;
    int              generic_data1;
    int              generic_data2;

    TimeSetStatusData (const TimeSetStatusData &other);	// Copy constructor (Not implemented)
    TimeSetStatusData &operator= (const TimeSetStatusData &other); // Assignment operator (Not implemented)
};

#endif




