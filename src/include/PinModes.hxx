/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#pragma once
#include <string>
#include <vector>
#include "VFlatArray.hxx"
#include "EV_DigitalBase.hxx" // for evPS_CellStatus
#include "Pgid.hxx" // for EV_Pgid
#include "sm_chrptr.hxx" // for sm_chrptr
#include "mtplib/ev_ExprDisplayMode.hxx" // for ev_ExprDisplayMode.hxx
#include "Chrptr1dArray.hxx" // for EV_ShmString2DArray

typedef std::vector<const char *> PMStrArray;

// PinMode Control enums
// WARNING: Any change made here should make corresponding change to pm_token_details_array[] defined in PinModes.cxx
enum evPM_pin_modes_col  // for pin modes panel
{
    EV_PM_FIRST,		// First column for the PinModes
    EV_PM_HASH_NAME = EV_PM_FIRST, // No expression under it (its only for UI to get the row #)
    EV_PM_BUSPIN,		
    EV_PM_DRIVE,		
    EV_PM_COMPARE,		
    EV_PM_TERMINATION,		
    EV_PM_MUX,			
    EV_PM_DIFF,			
    EV_PM_CLK_PIN,		// Deprecated
    EV_PM_CLK_SOURCE,		
    EV_PM_SS_CLK_PIN,           
    EV_PM_SS_CLK_SOURCE,
    EV_PM_IOTYPE,
    EV_PM_DEFAULT_DRV_FORMAT,
    EV_PM_DEFAULT_CMP_FORMAT,    
    EV_PM_INSTR_MODE,
    EV_PM_LAST
};

enum evPM_pm_row_status_t
{
    EVPMRow_Virgin = 0x0,
    EVPMRow_Dirty  = 0x1,
    EVPMRow_Bit2  = 0x2,
    EVPMRow_Bit3  = 0x4,
    EVPMRow_Bit4  = 0x8,
    EVPMRow_Bit5  = 0x10,
    EVPMRow_Bit6  = 0x20,
    EVPMRow_Bit7  = 0x40,
    EVPMRow_Bit8  = 0x80,
    EVPMRow_Bit9  = 0x100,	
    EVPMRow_Bit10 = 0x200,
    EVPMRow_AllDirtyBits = EVPMRow_Dirty
};

enum evPM_pin_mode_status_t
{
    EVPinMode_Virgin = 0x0,
    EVPinMode_Dirty  = 0x1,
    EVPinMode_DigitalOptionsDirty = 0x2,
    EVPinMode_Bit3  = 0x4,
    EVPinMode_Bit4  = 0x8,
    EVPinMode_Bit5  = 0x10,
    EVPinMode_Bit6  = 0x20,
    EVPinMode_RESOLVE_ERROR  = 0x40,
    EVPinMode_Bit8  = 0x80,
    EVPinMode_Bit9  = 0x100,	
    EVPinMode_Bit10 = 0x200,
    EVPinMode_AllDirtyBits = EVPinMode_Dirty
};

enum evPM_pin_mux_t {
    EVPM_MuxNone,               /* DEFAULT. mux mode disabled                       */
    EVPM_MuxDualPin,            /* mux mode controlled by user.                     */
    EVPM_MuxQuadPin,            /* four pin mux mode controlled by user (PEC-HS).   */
};

enum evPM_pin_diff_t {
    EVPM_DiffNorm,              /* DEFAULT. single ended or normal pin usage        */
    EVPM_DiffIn,                /* diff input only. input is diff, output single end*/
    EVPM_DiffOut,               /* diff output only. output is diff, input single end*/
    EVPM_DiffBidirect           /* diff bidirect. Both input and output is diff     */
};

enum evPM_pin_drive_t {
    EVPM_DriveNorm,              /* DEFAULT. normal drive selection                  */
    EVPM_DriveLow,               /* always force a drive low on the pin              */
    EVPM_DriveHigh,              /* always force a drive high on the pin             */
    EVPM_DriveOff,               /* always force a drive off on the pin              */
    EVPM_DriveOn                 /* always force a drive on on the pin               */
};

enum evPM_pin_compare_t {
    EVPM_CompareNorm,            /* DEFAULT. normal compare selection strobe both    */
                                 /* action and float as defined in wforms            */
    EVPM_SourceSyncDDR,          /* enable as source sync data; Dual Data Rate       */
    EVPM_SourceSyncSDR_Rise,     /* enable as source sync data; Single Data Rate     */
    EVPM_SourceSyncSDR_Fall,     /* enable as source sync data; Single Data Rate     */
    EVPM_CompareMask             /* disable strobing on this pin                     */
};

enum evPM_pin_termination_t {
    EVPM_TerminationLoadOff,     /* disable termination of output                    */
    EVPM_TerminationActiveLoad,      /* DEFAULT. normal termination to load circuits     */
    EVPM_TerminationVTT,	 /* enable VTT Level through 50 ohms.		     */
    EVPM_TerminationHVTT,        /* Enable High Voltage level                        */
    EVPM_TerminationRLV          /* Enable Resistor Load                             */
};

enum evPM_pin_clock_source {
    EVPM_T0_Clock,		/* DEFAULT. Use T0 as clock */
    EVPM_C0_Slave,		/* Sync clock (reclock at every T0) */
    EVPM_C0_FreeRun, 	        /* Sync clock (free running) */
    EVPM_C1_Slave,		/* Sync clock (reclock at every T0) */
    EVPM_C1_FreeRun, 	        /* Sync clock (free running) */
    EVPM_C2_Slave,		/* Sync clock (reclock at every T0) */
    EVPM_C2_FreeRun,	        /* Sync clock (free running) */
    EVPM_C3_Slave,		/* Sync clock (reclock at every T0) */
    EVPM_C3_FreeRun	        /* Sync clock (free running) */
};

// Default IOType for setting the Bidirect input/output edge usage
enum evPM_pin_iotype_t {
    EVPM_IOTypeNone,            // DEFAULT, No default I/O Type
    EVPM_IOTypeBidirect,        // Default I/O Type is bidirectional
    EVPM_IOTypeInput,           // Default I/O Type is input
    EVPM_IOTypeOutput,          // Default I/O Type is output

};

enum EVp_DigitalOptions {
    EVp_OptionsVirgin       = 0x00000000,
    EVp_OptionsValid        = 0x00000001,
    EVp_ZRTD                = 0x00000002,
    EVp_SourceSync          = 0x00000004,
    EVp_OptionVTT           = 0x00000008,
    EVp_OptionLoad          = 0x00000010,
    EVp_LowVoltageMode      = 0x00000020,
    EVp_eHFM                = 0x00000040,   /* enhanced HFM, XORDrive and compare ReClock */
    EVp_Differential        = 0x00000080,
    EVp_OptionPullTerm      = 0x00000100,
    EVp_OptionAlwaysLoad    = 0x00000200,
    EVp_DO_AnySyncClock     = 0x00000400,
    EVp_DO_FreeRunSyncClock = 0x00000800,
    EVp_ContinousSyncClock  = 0x00001000,
    EVp_OptionHVTT          = 0x00002000,
    EVp_ResistiveLoad       = 0x00004000,
    EVp_IOType              = 0x00008000,
    EVp_DO_C0SyncClock      = 0x00010000,
    EVp_DO_C1SyncClock      = 0x00020000,
    EVp_DO_C2SyncClock      = 0x00040000,
    EVp_DO_C3SyncClock      = 0x00080000
};
#define EVs_NULL_ROW		-1
#define EVs_NULL_THREAD		-1
#define EVs_DRIVE_NAME          "Drv"
#define EVs_COMPARE_NAME        "Cmp"
#define EVs_DIFF_NAME           "Diff"
#define EVs_DIRECTION_NAME      "Dir"
#define EVs_TIMING_MODE_NAME    "TmgMd"
#define EVs_MUX_NAME            "Mux"
#define EVs_TERMINATION_NAME    "Term"
#define EVs_CLOCK_NAME          "Clk"
#define EVs_IOTYPE_NAME         "IOType"
#define EVs_IO_FORMATS_NAME      "IOFmt"
#define EVs_DRIVE_FORMATS_NAME   "DrvFmt"
#define EVs_COMPARE_FORMATS_NAME "CmpFmt"
#define EV_INVALID_PMRID        -1

//
// 
/* ***************************************************************************** */
/* EVM_PinModes and its support classes */
/* ***************************************************************************** */
class EVM_PinModesRowArray : public EVM_PinModesRowBaseArray // array class for row 
{
public:
    EVM_PinModesRowArray (const ev_ShmDebugInfo &debugInfo) : EVM_PinModesRowBaseArray (debugInfo, 16) { }
    ~EVM_PinModesRowArray () { Zap(); }
    void Zap ();
private:
    void Zap (int);
};

class EVM_PinModesRow : public BaseSharedObject
{
public:
    EVM_PinModesRow (const EVM_PinModes *parent, int row_index, int parent_row_index = -1);
    EVM_PinModesRow (const EVM_PinModesRow &other, const EVM_PinModes *parent); // Copy constructor
    EVM_PinModesRow &operator= (const EVM_PinModesRow &); // Assignment operator
    ~EVM_PinModesRow ();
    void Destruct (); // Call Destuct () instead of delete

    // Basic class methods
    int                         GetPMRId () const { return PMRId; } ;
    EVM_PinModes *		GetParent ();
    const EVM_PinModes *	GetParent () const;
    const EV_DigitalBase *	GetParentDigitalBase () const;
    int				NumSubRows () const;
    boolean                     ContainsPinGroup () const;
    EVM_PinModesRow *		GetSubRow (int);
    const EVM_PinModesRow *	GetSubRow (int) const;
    void			ChangeNotify (evPM_pin_modes_col column = EV_PM_LAST);
    void                        SetRowIndex (int row);
    int                         GetRowIndex () const;
    void			SetParentRowIndex (int parent_row);
    int                         GetParentRowIndex () const;
    const EVM_PinModesRow *     GetParentRow () const;
    EVM_PinModesRow *           GetParentRow ();
    void			Save (FILE *obj_file_ptr, int indent) const;
    void 			DebugDump (FILE *fout = stderr, unsigned int indent= 0) const;

    // Status access methods
    evPM_pm_row_status_t	GetStatus () const;

    // Generic set/get access method, which calls respective Get/Set methods
    boolean 			SetCell (evPM_pin_modes_col, const char *);	// set values in string form
    const char * 		GetCellChar (evPM_pin_modes_col column) const;	// return value in string format
    const char * 		GetCellCharWithoutPrefix (evPM_pin_modes_col column) const;	// return value in string format
    const Expr * 		GetCellExpr (evPM_pin_modes_col column, boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;
    const Expr * 		GetCellExprDefault (evPM_pin_modes_col column) const;	// return default expr for column
    void	                UpdateCellStatus (evPM_pin_modes_col column);
    evPS_CellStatus	        GetCellStatus (evPM_pin_modes_col column) const;

    // Methods to set information
    boolean 			SetPins (EV_Pgid &);
    boolean 			SetPins (const char *, bool forced = false);
    boolean 			SetMux (const char *);
    boolean 			SetDiff (const char *);
    boolean 			SetDrive (const char *);
    boolean 			SetCompare (const char *);
    boolean 			SetTermination (const char *);
    boolean 			SetPhase (const char *);
    boolean 			SetBitCell (const char *);
    boolean 			SetClockSource (const char *);
    boolean             SetSourceSyncClkPin (const char *);

    // Methods to get the expressions, returns expression (could return NULL, if expr is not created)
    const Expr *		GetPinExpr (boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;
    const Expr *		GetMuxExpr (boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;
    const Expr *		GetDiffExpr (boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;
    const Expr *		GetDriveExpr (boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;
    const Expr *		GetCompareExpr (boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;
    const Expr *		GetTerminationExpr (boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;
    const Expr *		GetPhaseExpr (boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;
    const Expr *		GetBitCellExpr (boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;
    const Expr *		GetClockSourceExpr (boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;
    const Expr *        GetSourceSyncClkPinExpr (boolean CreateIfNotFound = FALSE, boolean defaultIfNotFound = TRUE) const;

    // Methods to access information for a column
    EV_Pgid			GetPgid () const;
    evPM_pin_mux_t		GetMux() const;			// return value in evPM_pin_mux_t format
    evPM_pin_diff_t 		GetDiff() const;		// return value in evPM_pin_diff_t format
    evPM_pin_drive_t		GetDrive() const;		// return value in evPM_pin_drive_t format
    evPM_pin_compare_t		GetCompare() const;		// return value in evPM_pin_compare_t format
    evPM_pin_termination_t	GetTermination() const;		// return value in evPM_pin_termination_t format
    evPM_pin_clock_source	GetClockSource() const;		// return value in evPM_pin_clock_source format
    EV_Pgid                     GetSourceSyncClkPin() const;    // return source sync clock pgid
    void                        PutRowInCache(int rowIndex);
    void                        PopulateRowFromCache(EV_Pgid pinId, evPM_pin_modes_col column);
    bool                        HasValidValue (evPM_pin_modes_col col, bool printError = true) const;

    //// Instrument Mode support

    // get/set a string of comma separated <instrument>:<field>:<value>
    const char *GetInstrModes(ev_ExprDisplayMode dispMode = ev_ShowValue) const;
    void        SetInstrModes(const std::string &modes);
    const char *GetInstrModesExprStr() const;

    // for GUI dialog box support
    void        GetInstrModeArray(PMStrArray &modes) const;

    // for ObjectProcessor
    int         GetNumInstrModeLocalExprs() const { return instrModes.LargestDefined() + 1; }
    Expr       *GetInstrModeLocalExpr(int modeIdx) const;
    Expr       *FindInstrModeExpr(const char *exprStr);

    // for Model support
    // return <instrument>:<field>:<value> for valid <instrument>:<field>, empty otherwise
    std::string GetInstrModeValue(const std::string &instrField) const;

    // return value index if valid, -1 otherwise
    int         GetInstrModeValue(int hwType, int fieldId) const;

    void operator delete(void* ptr) { // Should never be called directly - use Destruct() instead.
	BaseSharedObject::operator delete(ptr);
    }

protected:
    int                         PMRId;          // Unique ID across the entire program for this PinModesRow
    evPS_CellStatus             cellStatus[EV_PM_LAST];
    boolean			SetCellExpr (evPM_pin_modes_col, const ExprPtr &);
    void			JamToDefaultValue (evPM_pin_modes_col, bool update = true);
    const char *		GetPinModeRowHashName () const;
    Expr *			GenLocalColumnExprs (evPM_pin_modes_col col, boolean NamedExpr = TRUE);
    void 			GenAllLocalExprs ();
    void			UpdateAllJammedDefaultValue ();

private:
    EVM_PinModesPtr            	Parent;
    evPM_pm_row_status_t  	ObjStatus;
    int                         RowIndex;             // the row number of the pinmodes object
    ExprPtr               	pins;		      // Pin/PinGroup
    ExprPtr		  	mux;		      // stores an Expr for Pin mux mode
    ExprPtr		  	diff;		      // stores an Expr for Differential mode control
    ExprPtr		  	drive;	              // stores an Expr for Drive mode selection of input drive channel
    ExprPtr		  	compare;	      // stores an Expr for Compare mode selection of output compare channel
    ExprPtr		  	termination;          // stores an Expr for Output termination selection
    ExprPtr                     source_sync_clk_pin;  // stores an Expr for Source Sync Clock pin

    ExprPtr timing_mode;	                      // stores an Expr for timing mode selection
    ExprPtr clock_source;	                      // stores an Expr for clock source selection
public:
    EVM_PinModesRowArray SubRows;
private:
    int ParentRowIndex;		                      // the row number of the parent pinmodesrow object
    ExprShallowArray instrModes;                      // instrument specific modes

    // Private methods
    void DebugDump (FILE *fout, int indent) const { DebugDump (fout, (unsigned int) indent); }
    void DerivedDebugDump (FILE *fout, unsigned int indent) const;

    boolean SetPinExpr (const ExprPtr &);
    boolean SetMuxExpr (const ExprPtr &);
    boolean SetDiffExpr (const ExprPtr &);
    boolean SetDriveExpr (const ExprPtr &);
    boolean SetCompareExpr (const ExprPtr &);
    boolean SetTerminationExpr (const ExprPtr &);
    boolean SetPhaseExpr (const ExprPtr &);
    boolean SetBitCellExpr (const ExprPtr &);
    boolean SetClockSourceExpr (const ExprPtr &);
    boolean SetSourceSyncClkPinExpr (const ExprPtr &);

    void CopyRow(const EVM_PinModesRow &other);
    void CopyColumns(const EVM_PinModesRow &other);

    bool IsSubRow() const { return (ParentRowIndex >= 0); }
    void RenameExpr(evPM_pin_modes_col column, const EV_DigitalBase &base);

    int         GetNumInstrModes(bool validOnly = true) const;
    Expr       *GetInstrModeExpr(int modeIdx) const;
    const char *GetInstrModeFullStr(int modeIdx) const; // return <instrument>:<field>:<value>
    void        SetInstrMode(Expr *expr, const std::string &str, bool setDfltFlag = false);

    void        GenInstrModeExprs();
    void        JamInstrModeDefaultValues(bool clear, bool setDfltFlag);
    bool        HasUserDefinedInstrMode() const;
    bool        InstrModesJammed() const;
    void        CopyInstrModes(const EVM_PinModesRow &other);
    void        RenameInstrModeExprs();

    Expr       *AllocInstrModeExpr(int modeIdx, const Expr *src = 0);
    Expr       *CreateInstrModeExpr(int modeIdx);
    void        CreateInstrModeSubRowExprs();
    void        ClearInstrModes();
};



class EVM_PinModes : public BaseSharedObject 
{
public:
    EVM_PinModes (const EV_DigitalBase *parent );
    EVM_PinModes (const EVM_PinModes &other, const EV_DigitalBase *parent );	// Copy constuctor
    ~EVM_PinModes ();  
    EVM_PinModes &operator= (const EVM_PinModes &);			// Assignment operator (Not implemented correctly)

    // Static methods of the class
    static void			InitializeEnum ();
    static int                  GetNumTokens (evPM_pin_modes_col col);
    static const char *         GetPrefixTokenString (evPM_pin_modes_col col);
    static const char *         GetTokenString (evPM_pin_modes_col col, int token_index);
    static const char *		GetIOTypeStringToDisplay (int token_index); 
    static const char *         ConvertValueToToken (evPM_pin_modes_col col, int token_value);
    static bool                 IsValidValue (evPM_pin_modes_col col, int token_value);
    static const char *         GetValidSettings (evPM_pin_modes_col col);
    static const char *		GetPMColumnName (evPM_pin_modes_col col);


    static const char *		GetPMMuxToName (evPM_pin_mux_t, boolean prefix = FALSE);
    static const char *		GetPMDiffToName (evPM_pin_diff_t, boolean prefix = FALSE);
    static const char *		GetPMDriveToName (evPM_pin_drive_t, boolean prefix = FALSE);
    static const char *		GetPMCompareToName (evPM_pin_compare_t, boolean prefix = FALSE);
    static const char *		GetPMTerminationToName (evPM_pin_termination_t, boolean prefix = FALSE);
    static const char *		GetPMClockToName (evPM_pin_clock_source, boolean prefix = FALSE);

    // Basic class methods
    int 			NumRows () const;
    int 			NumSubRows (int row) const;
    boolean                     ContainsPinGroup (int row) const;
    const EV_DigitalBase *	GetParent () const;
    void 			Save (FILE *, int);
    void 			DebugDump (FILE *fout = stderr, unsigned int indent= 0, const char *stor=NULL) const;

    // Status access methods
    evPM_pin_mode_status_t 	GetStatus () const;
    void 			SetStatus (evPM_pin_mode_status_t);
    void 			ResetStatus (evPM_pin_mode_status_t);
    void			ChangeNotify (evPM_pin_modes_col column = EV_PM_LAST);
    void	                UpdateAllCellStatus (evPM_pin_modes_col column);
    // Object modification methods
    void 			InsertRow (int);	// Create a new PinModesRow object and inserts at position
    void 			AppendRow (int);	// Create a new PinModesRow object and appends at position
    void 			DeleteRow (int);	// Deletes the PinModesRow at position
    boolean 			SetRowCell (int row, evPM_pin_modes_col column, const char *); // set values in string form
    boolean 			SetRowCell (int row, int sub_row_index, evPM_pin_modes_col column, const char *); // set values in string form

    const EVM_PinModesRow *	GetRow (int row_index, int sub_row_index = -1) const;	// get row for read operation
    EVM_PinModesRow *		GetRow (int row_index, int sub_row_index = -1);		// get row for write operation (could return NULL, if row does not exist)
    EVM_PinModesRow *		ObtainRow (int row_index, int sub_row_index = -1);	// same as get (except it creates row if it does not exist, except that it does not create sub_row if it does not exist)
    const EVM_PinModesRow *	FindRow (const EV_Pgid pgid, int &row_index, boolean SearchForward = TRUE) const;	// get row which contains at least one pin of Pgid passed in and return that row position (start the find from 'row_index')
    const EVM_PinModesRow *	FindSubRow (const EV_Pgid pgid, int &row_index, int &sub_row_index, boolean SearchForward = TRUE) const;	// get row which contains at least one pin of Pgid passed in and return that row position (start the find from 'row_index')

    // Methods to access information from given row and column
    const char *                GetRowCell (int row_index, int sub_row_index, evPM_pin_modes_col column, ev_ExprDisplayMode mode) const;
    const char *		GetRowCellChar (int row, int sub_row_index, evPM_pin_modes_col column, evPS_CellStatus *statusPtr = NULL) const;
    const char *		GetRowCellCharWithoutPrefix (int row, int sub_row_index, evPM_pin_modes_col column, evPS_CellStatus *statusPtr = NULL) const;
    const Expr *		GetRowPhaseExpr (int row_index, int sub_row_index = -1) const;	// returns expression (could return NULL, if expr is not created)
    const Expr *		GetRowBitCellExpr (int row_index, int sub_row_index = -1) const;	// returns expression (could return NULL, if expr is not created)

    const EVM_PinModesRow *     FindPinModesRow (const EV_Pgid pgid) const;    // returns the row in which the given pgid is defined
    int                         FindPinModesRowId (const EV_Pgid pin) const;  // returns the PinModeRowID in which the given pin is defined
    void                        FindPinModesRow (int pmrId, int &main_row, int &sub_row) const;    // set main_row and sub_row in which PMRID is matched with pmrId

    void                        PutRowInCache(EVM_PinModesRow *row);
    int                         SearchCacheForRow(const char *pinsField);
    const char *                GetCacheEntry(int cacheIndex, int columnIndex);
    bool                        CacheValuesAreHomogeneous ( EV_Pgid pinId, int column );

    EVp_DigitalOptions          GetDigitalOptions () const; // Returns various digital option setting used for getting overall usage information
    bool                        ValidatePinModesValues() const;

    // Instrument Mode support
    bool GetInstrModeArray(int rowIdx, int subrowIdx, PMStrArray &modes) const;
    bool GetInstrModeFieldTooltips(PMStrArray &tooltips) const;
    bool GetInstrModeValOptions(int modeIdx, PMStrArray &options) const;
    bool GetInstrModeValTooltips(int modeIdx, PMStrArray &tooltips) const;

private:
    EV_DigitalPtr		Parent;
    evPM_pin_mode_status_t	ObjStatus;
    EVM_PinModesRowArray	Rows;
    EV_ShmString2DArray         DeletedRowCache;
    EVp_DigitalOptions          DigitalOptions;

    // Private methods
    void                        CheckPinDefinitionDuplication();
    void                        UpdateDigitalOptions (); // Updates the DigitalOptions from its Rows and SubRows
    void DebugDump(FILE*, int) const;
};

