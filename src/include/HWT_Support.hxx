//*************************************************************************************
//
//  History:
//      Date       Name       Description
//      04/01/99   VS         Added Pattern Verify (LTXun03158)
//      11/19/99   TSM        Added the Save() member function declarations to classes
//                            EVH_DisplayRow, EVH_TriggerRow and the Save__vtl() member
//                            function to class EVO_Hardware. This implementation was
//                            copied from Release 7.0 (branch LTXtr07658) by Prasad.
//      12/03/99   TSM        LTXtr07658 - added the EVH_DisplayRow utility function
//                            prototypes:
//                                    evh_memory evH_MemoryType()
//                                    evh_trigger_alg TriggerAlgorithmIndex()
//       05-25-00  vas        Revised for VX500 Scope Sync memory (LTXun10606)
//       06-04-01  eyy	      Added TRIGNT_LOG to the HWTool for the Action Bus (LTXun16803)
//
//*************************************************************************************

#ifndef HWT_SUPPORT_HXX
#define HWT_SUPPORT_HXX

#include <symtab.hxx>
#include <Chrptr1dArray.hxx>
#include <hwoint.hxx>
/* ***************************************************************************** */

/****************** cwl00 ******************/

/* If you change this enumeration, please update the routine below it in HWT_Support.cxx. */
enum HWT_subunit {
   EVH_HWT_CommandLine = 0,
   EVH_HWT_Display,
   EVH_HWT_Execute,
   EVH_HWT_ScopeTrigger,
   EVH_HWT_ObjUpdate,
   EVH_HWT_MAX 
};

const char *HWT_subunitName (HWT_subunit);

/************************************************************/
/************************************************************/
/**  All Hardware Tool subunit class will be derived from  **/
/**  this class.					   **/
/************************************************************/
/************************************************************/

class EVH_Setup : public BaseSharedObject  {
private:
	BaseSymbolPtr Parent;
	HWT_subunit type;
	unsigned status;

	EVH_Setup (const EVH_Setup &);
  
       //To remove warning Warning: EVH_Setup::DebugDump hides the function BaseSharedObject::DebugDump(FILE*, int) const.
        void DebugDump (FILE * = stderr, int = 0) const
        { EV_ASSERT0(FALSE,"Method not defined"); }

protected:
#if PHASE_XS_EXEC
        boolean ExecCommand();
#endif
	virtual void DebugDump__vtl (FILE *file=stderr, unsigned int indent=0, const char *selector="") const;
	void SetVPtr(int which) const;
public:
	EVH_Setup(BaseSymbol &obj, HWT_subunit index, unsigned state = 0);
	EVH_Setup(BaseSymbol &obj, const EVH_Setup &);
	~EVH_Setup();
	HWT_subunit GetType () const;
	unsigned GetStatus () const;

	BaseSymbol *GetParent () const;
	boolean Execute ();
	void Notify ();					/* will notify attached Tools of change to section */
	void DebugDump (FILE *file, unsigned int indent, const char *selector) const;
	friend class EVO_Hardware;
};
inline HWT_subunit EVH_Setup::GetType () const		{ return type; };
 
	
/************************************************************/
/************************************************************/
/** This class is used for command line section.           **/
/************************************************************/
/************************************************************/
#define EVh_CL_USE_NEXT 	-1
#define EVh_CL_USE_LAST 	-2
#define EVh_CL_DEF_DEPTH	128

class EVH_CommandLine : public EVH_Setup {
private:
	Chrptr1dArray Commands;			/* array of shmptrS to store strings in */
	int NextCommand;			/* pointer to next command to add */
	int From;				/* pointer to first command to execute */
	int To;					/* pointer to last command to execute */
	int CommandDepth;			/* depth of command array */

	boolean ValidIndex (int which) const;
	int GetActualIndex (int which) const;
#if PHASE_XS_EXEC
        boolean  Execute__vtl ();
#endif
	void DebugDump__vtl (FILE *file=stderr, unsigned int indent=0, const char *selector="") const;

	EVH_CommandLine (const EVH_CommandLine &);
public:
        EVH_CommandLine (BaseSymbol &parent);
	EVH_CommandLine (BaseSymbol &parent, const EVH_CommandLine &);
        ~EVH_CommandLine ();

		/* UI interface methods */
	void SetCommandDepth (int new_depth);
	int GetCommandDepth () const;
										/* Will return FALSE on error */
	boolean SetCommand (const char *str, int which = EVh_CL_USE_NEXT);	/* Can be used to do a replace */
	const char *GetCommand (int which = EVh_CL_USE_LAST) const;
	boolean DeleteCommand (int which);					/* Used to do a Squeeze */
	boolean SetExecRange (int from = EVh_CL_USE_LAST, int to = EVh_CL_USE_LAST);
	friend class EVH_Setup;
};
inline boolean EVH_CommandLine::ValidIndex (int num) const	{ return (((num >= 0) && (num < CommandDepth)) ? TRUE : FALSE); };

/************************************************************/
/************************************************************/
/** This class is used for display section.                **/
/************************************************************/
/************************************************************/

enum evh_resp_log {
   EVH_RESP_LOG_CHARS = 0,
   EVH_RESP_LOG_BITS
};

enum evh_pin_group {
   EVH_MAIN_PIN_GROUP = 0,
   EVH_DPS_PIN_GROUP,
   EVH_CBITS_PIN_GROUP,
   EVH_MAX_PIN_GROUP
};

enum evh_memory_selection {
   EVH_FIRST_DATA = 0,
   EVH_SECOND_DATA,
   EVH_MAX_SELECTION_ENTRY
};

/* If you change this enumeration, please update the routines below it in HWT_Support.cxx. */
enum evh_memory{
   EVH_PATTERN,
   EVH_TSSM,
   EVH_WCM,
   EVH_RESPONSE_LOG,
   EVH_PATTERN_LOG,
   EVH_MARKERS,
   EVH_COMMAND_LINE,
   EVH_PIN_SETUP,
   EVH_SEQ,
   EVH_CPM,
   EVH_DPM,
   EVH_PATTERN_SELECT,
   EVH_ACTION_LOG,
   EVH_EFM,
   EVH_APG,
   EVH_APG_ALOG,
   EVH_APG_TOP_SCRM,
   EVH_APG_SHADOW,
   EVH_APG_MAXTRIX,
   EVH_LEVELS,
   EVH_PIN_STATE,
   EVH_PMU,
   EVH_PPMU,
   EVH_DPS,
   EVH_ASPU_HR,
   EVH_CBIT,
   EVH_SS_MARKERS,
   EVH_HSIO_SDRAM,
   EVH_HSIO_BRAM,
   EVH_HSIO_TX_SEQUENCER,
   EVH_HSIO_RX_SEQUENCER,
   EVH_HSIO_SEQUENCER,
   EVH_MAX_MEMORY_ENTRY
};

const char *evH_MemoryName (evh_memory);		/* name for displays, etc. */
const char *evH_MemoryToken (evh_memory);		/* token name to pass to command line */
const char *evH_MemoryPreToken (evh_memory);		/* some need a preceeding token to regular token */
boolean evH_StartStop (evh_memory);			/* Is the start and stop entries needed for this display? */
boolean evH_MemoryValid (evh_memory);			/* Should this memory be displayed on this tester? */

evh_memory evH_MemoryType(char *memory_name);           /* Look up the display type using the display name. */
                                                        // LTXtr07658                            TSM (12/3/99)

class EVH_Display;

class EVH_DisplayRow : public BaseSharedObject {
private:
	EVH_DisplayPtr Parent;
	evh_memory MemType;
	ExprPtr PinGroup;
	ExprPtr Start;
	ExprPtr Stop;

	EVH_DisplayRow ();
	EVH_DisplayRow (const EVH_DisplayRow &);
public:
	EVH_DisplayRow (EVH_Display &Parent);
	EVH_DisplayRow (EVH_Display &Parent, const EVH_DisplayRow &);
	~EVH_DisplayRow ();

	EVH_Display *GetParent () const;

			/* UI methods */
	boolean StartValid () const;			/* if FALSE, Start column should be grayed out */
	boolean StopValid () const;			/* if FALSE, Stop column should be grayed out */

	evh_memory GetMemType () const;
	void SetMemType (evh_memory);

	const Expr *GetPinExpr () const;		/* won't create Expr */
	Expr *ObtainPinExpr ();				/* will create Expr is it doesn't exist */

	const Expr *GetStartExpr () const;		/* won't create Expr */
	Expr *ObtainStartExpr ();				/* will create Expr is it doesn't exist */

	const Expr *GetStopExpr () const;		/* won't create Expr */
	Expr *ObtainStopExpr ();			/* will create Expr is it doesn't exist */

	void Notify ();

	boolean Execute ();				/* use this instead of EVH_Display Execute () */

	void DebugDump (FILE *fp, int indent) const;

                          // LTXtr07658: wrapper functions for class EVH_TriggeRrow to 
                          // implement file read/write of Hardware objects.This code is
                          // copied from branch LTXtr07658 of Release 7.0 by Prasad.
                          //                                             TSM - 11/19/99 
        void Save(FILE* ObjfilePtr, int indent);
};

#define EVH_MAX_EXEC_BUFF	16

class EVH_Display : public EVH_Setup {
private:
	ExprPtr DefPins;
	EVH_DisplayRowArray DRows;
	int ExecBuffer[EVH_MAX_EXEC_BUFF];
	int WritePtr;
	int ReadPtr; 
#if PHASE_XS_EXEC
        boolean  Execute__vtl();
#endif
	void DebugDump__vtl(FILE *file=stderr, unsigned int indent=0, const char *selector="") const;
	int FindRow (const EVH_DisplayRow *) const;

	EVH_Display(const EVH_Display &);
public:  
	friend class EVH_DisplayRow;

	EVH_Display(BaseSymbol &parent);
	EVH_Display(BaseSymbol &parent, const EVH_Display &);
	~EVH_Display();

			/* UI methods */
						/* default pin group, gets used if row pin group is not valid  */
	const Expr *GetDefPinExpr () const;		/* won't create Expr */
	Expr *ObtainDefPinExpr ();			/* will create Expr is it doesn't exist */

	const EVH_DisplayRow *GetRow (int which = 0) const;
        EVH_DisplayRow *GetRow (int which = 0);

	EVH_DisplayRow *ObtainRow (int which = 0);
	void ClearRow (int which = 0);				/* will delete Row object but maintain position in array */
	void DeleteRow (int which = 0);				/* will delete Row and squeeze it out */
	void InsertRow (int which = 0);				/* will do a skootch, but leave an empty hole */

	int NumRows () const;
	boolean ValidRow (int which) const;
	friend class EVH_Setup;
};
inline boolean EVH_Display::ValidRow (int row) const	{ return ((row >= 0) && (row < DRows.GetSize ())) ? TRUE : FALSE; };

/************************************************************/
/************************************************************/
/** This class is used for pattern execution section.      **/
/************************************************************/

enum evh_exec_state {
    EVH_ExecPat,			/* normal pattern execution */
    EVH_LoopPat,			/* start hardware loop of pattern */
    EVH_ContinuePat,			/* continue continuous pattern, only valid if status is Continuous */
    EVH_Halt,				/* halt execution, loop, or continuous loop */
    EVH_Refresh,			/* Just update the status variables */
    EVH_SetExecControl,			/* Update the execution control */
    EVH_PatVerify                       /* Verify the selected Thread's loaded patterns */
};
const char *ExecStateName (evh_exec_state);

/* 
 * MultiPass is to run the pattern multiple times, each time advancing the IFC to the last test count
 * that caused the fail. On D50, this is the default mode of collecting fails without modifying users setup
 * (such as IFC, IFA etc). There is no ability to mask fail globally on D50. By so doing, it does not only
 * mask fail, but also inhibit logging of failing test counts along the way.
 * SinglePass is to run the pattern one time, and collect all the fails that had occured after the fact.
 * In D50, the only way it can be done is to alter IFC/IFA setups. Under this mode, The user model expects 
 * the users to alter these setups and rerun the test. 
 * For DNT, there is a global mask fail bit on the TSINT which will mask all fails and yet log the fail
 * counts. However, we choose to keep the D50 user model in the HardwareTool just to provide us with
 * a differernt visibility in the workings of fail masking on the hardware. 
 */
enum evh_datalog_control {
    EVH_NoLogging,
    EVH_MultiPass,
    EVH_SinglePass,
    EVH_InvalidDatalogControlName
};
const char *DatalogControlName (evh_datalog_control);
evh_datalog_control DatalogControlNameIndex(char*);
#define EVH_MAX_DATALOG_CONTROL_INDEX      2

enum evh_datalog_output {
    EVH_OutputToExec,
    EVH_OutputToPatTool,
    EVH_InvalidDatalogOutputName
};
const char *DatalogOutputName (evh_datalog_output);
evh_datalog_output DatalogOutputNameIndex(char*);
#define EVH_MAX_DATALOG_OUTPUT_INDEX      1

enum evh_pattern_status_type {

    EVH_SeqStartAbs,
    EVH_SeqStopAbs,
    EVH_SegName,
    EVH_NumSegs,
    EVH_SegId,
    EVH_VSegId,
    EVH_CpmStartLabel,
    EVH_CpmStartAbs,
    EVH_DpmStartLabel,
    EVH_DpmStartAbs,
    EVH_CpmStopLabel,
    EVH_CpmStopAbs,
    EVH_DpmStopLabel,
    EVH_DpmStopAbs,
    EVH_ApgStopLabel,
    EVH_ApgStopAbs,
    EVH_StopCountAct,
    EVH_StopCountUser,
    EVH_FailStatus,
    EVH_NumPatStatus			/* Array end identifier */
};

const char *PatStatusName (evh_pattern_status_type);

enum evh_execute_control {
    EVH_Normal,
    EVH_X2Both,
    EVH_X2APass,
    EVH_X2BPass,
    EVH_InvalidExecuteControlName
};
const char *ExecuteControlName (evh_execute_control);
evh_execute_control ExecuteControlNameIndex(char*);
#define EVH_MAX_EXECUTE_CONTROL_INDEX      3

enum evh_pat_setup_type {
    EVH_FailLimit,
    EVH_PatternStart,
    EVH_StopOnAddress,
    EVH_ABDivisor,
    EVH_StopOnCount,
    EVH_IgnoreAddress,
    EVH_IgnoreCount,
    EVH_IgnoreFails,
    EVH_NumPatSetups			/* Array end identifier */
};
const char *PatSetupName (evh_pat_setup_type);

enum evh_execution_status {
    EVH_Pass,				/* Last pattern execution Passed */
    EVH_Fail,				/* Last pattern execution Failed */
    EVH_Continuous,			/* Last pattern execution went into continuous loop */
    EVH_Looping,			/* Lass pattern execution was a hardware loop */
    EVH_Running				/* Pattern execution in progress */
};
const char *PatternStatusName (evh_execution_status);

class EVH_Execute : public EVH_Setup {
private:
				/* Execution button portion */
	evh_exec_state ExecState;
	evh_execution_status ExecStatus;
				/* Execution status portion */
	Chrptr1dArray StatusStr;		/* indexed by evh_pattern_status_type enum */
				/* Datalog control portion */
	evh_datalog_control DLControl;
	evh_datalog_output DLOutput;
				/* Execution setup portion */
	ExprShallowArray Setups;		/* indexed by evh_pat_setup_type enum */
	int StatusTC;		/* Local transaction count */
	evh_execute_control ExecControl;
	evh_execute_control ExecMode;
        int segen_data;       /* local copy of SEGEN register. */
  	int segment_display;  /* which segment to display */

	void UpdateStatusStrs ( boolean update = FALSE );
#if PHASE_XS_EXEC
        boolean  Execute__vtl();
	boolean Looping () const;
	void ProcessSetups ();
	void ExecPattern ();
	void StartLoop ();
	void ContinuePat ();
	void StopPat ();
	void VerifyPat ();
	boolean BusyLoop ();
 	void UpdateExecState ();
	void UpdateStatus ();
	boolean NeedDatalog () const;
	void ProcessDatalog ();
	int ProcessOneDatalog (int fail_num = 0, int Count = -1);
  	int GetNumberOfSegments ();
  	int WriteVSegEn (int segment);
  	void StoreSegEn ();
  	void WriteSegEn ();
  	int GetSegEn ();
        boolean GetSegmentFailTime (double &failTime);
	
#endif
	void DebugDump__vtl(FILE *file=stderr, unsigned int indent=0, const char *selector="") const;
#define ExecStrMaxSize	256
	void SetExecStr (evh_pattern_status_type, const char *);
	void SetExecStr (evh_pattern_status_type, int);

	EVH_Execute(const EVH_Execute &);
public:
	EVH_Execute(BaseSymbol &parent);
	EVH_Execute(BaseSymbol &parent, const EVH_Execute &);
	~EVH_Execute();

			/* UI methods */
				/* Execution button portion, call Execute () for normal execute */
	boolean Loop ();		/* execute hardare loop */
	boolean Continue ();		/* continue from continuous pattern */
	boolean Halt ();		/* stop whatever is going on */
	boolean Verify ();		/* Verify the selected Thread's loaded patterns */
	evh_execution_status GetExecStatus () const;
				/* Execution status portion */
	const char *GetStatusStr (evh_pattern_status_type) const;
				/* Datalog control portion */
	evh_datalog_control GetDLControl () const;
	void SetDLControl (evh_datalog_control);

	evh_execute_control GetExecuteControl () const;
	void SetExecuteControl (evh_execute_control);

	evh_datalog_output GetDLOutput () const;
	void SetDLOutput (evh_datalog_output);

				/* Execution setup portion */
	const Expr *GetSetupExpr (evh_pat_setup_type) const;

	Expr *ObtainSetupExpr (evh_pat_setup_type);
	friend class EVH_Setup;
};

/************************************************************/
/************************************************************/
/** This class is used for scope trigger section           **/
/************************************************************/
/************************************************************/

enum evh_trigger_alg {
    EVH_HWT_Trigger,
    EVH_HWT_Toggle,
    EVH_HWT_Clear,
    EVH_HWT_MAX_Trigger_Algorithm
};
const char *TriggerAlgName (evh_trigger_alg);

enum evh_trigger_index {
    EVH_TriggerAddr,
    EVH_TriggerCount,
    EVH_TimePhase,
    EVH_TriggerTCNum,
    EVH_NumTriggerIndex
};

const char *TriggerIndexName (evh_trigger_index);
evh_trigger_alg TriggerAlgorithmIndex(char*);


class EVH_ScopeTrigger;

class EVH_TriggerRow : public BaseSharedObject {
private:
  	EVH_ScopeTriggerPtr Parent;
	sm_chrptr Name;
	evh_trigger_alg Algorithm;
	ExprShallowArray TInfo;
	int TPin;
  	int VSegmentId;

	EVH_TriggerRow ();
	EVH_TriggerRow (const EVH_TriggerRow &);
public:
	EVH_TriggerRow (EVH_ScopeTrigger &parent, const char *name = NULL);
	EVH_TriggerRow (EVH_ScopeTrigger &parent, const EVH_TriggerRow &);
	~EVH_TriggerRow ();

	EVH_ScopeTrigger *GetParent () const;

		/* UI methods */
	void Rename (const char *name);
	const char *GetName () const;

	void SetAlgorithm (evh_trigger_alg);
	evh_trigger_alg GetAlgorithm () const;

    	void SetVSegmentId (int vsegid);
        int GetVSegmentId () const;
    	int GetNumberOfSegments () const;
    	void GetSegmentData (int seg_ui,  int &seg_id, int &vseg_id, char* seg_name) const;
    	boolean CheckVSegmentIdValid (boolean show_error = FALSE);

	const Expr *GetInfoExpr (evh_trigger_index) const;
	Expr *ObtainInfoExpr (evh_trigger_index);

	void Notify ();

	boolean Execute ();
	void  DebugDump (FILE *fp = stderr, unsigned int indent = 0) const;

        //Solve of hiding the base class method with the new compiler workshop 6
        void DebugDump(FILE *fout, int indent) const {
          BaseSharedObject::DebugDump( fout, indent); };

                          // LTXtr07658: wrapper functions for class EVH_TriggeRrow to 
                          // implement file read/write of Hardware objects.This code is
                          // copied from branch LTXtr07658 of Release 7.0 by Prasad.
                          //                                             TSM - 11/19/99 
        void Save(FILE* ObjfilePtr, int indent);
};
	
#define EVH_ST_GET_NEXT	-1

class EVH_ScopeTrigger : public EVH_Setup {
private:
	int ActiveTrigger;			/* Index into trigger list */
	EVH_TriggerRowArray TriggerList;
	int TriggerToExec;			/* used by execute only, -1 means exec all */
#if PHASE_XS_EXEC
        boolean Execute__vtl();
#endif
	void DebugDump__vtl (FILE *file=stderr, unsigned int indent=0, const char *selector="") const;
	friend class EVH_TriggerRow;

	EVH_ScopeTrigger (const EVH_ScopeTrigger &);
public :
	EVH_ScopeTrigger (BaseSymbol &parent);
	EVH_ScopeTrigger (BaseSymbol &parent, const EVH_ScopeTrigger &);
	~EVH_ScopeTrigger ();

		/* UI interface methods */
	int NumRows () const;			/* number of trigger rows */

	const EVH_TriggerRow *GetRow (int) const;
             // LTXtr07658 - New EVH_ScopeTrigger::GetRow() method to return non-constant
             // value so non-constant methods may be invoked 
             //                                                      TSM (11/19/99)    
	EVH_TriggerRow *GetRow(int);
	EVH_TriggerRow *ObtainRow (int which = EVH_ST_GET_NEXT);	/* can be used to replace row */

	void DeleteRow (int);
	int FindRow (const EVH_TriggerRow &row) const;			/* will return -1 if not found */
	int FindRow (const char *name) const;				/* will return -1 if not found */

	void SetActiveTrigger (int);
	int GetActiveTrigger () const;

	boolean ExecuteAll ();						/* will execute all trigger rows */
	friend class EVH_Setup;
};

/************************************************************/
/************************************************************/
/** This class is used for object update section           **/
/************************************************************/
/************************************************************/

enum evh_obj_update_sel {
    EVH_UDLevels,
    EVH_UDPatSeq,
    EVH_UDThread,
    EVH_UDAll,
    EVH_NumUpdates
};
const char *UpdateSelectName (evh_obj_update_sel);

class EVH_ObjectUpdate : public EVH_Setup {
private:
    BaseSymbolPtr FN;					/* pointer to last active flow_node */
    LevelsArray Obj;				/* pointer to objects that we care about */
    boolean NeedUpdate[EVH_NumUpdates];
    evh_obj_update_sel ExecObj;			/* used to communicate to Ev_exec what to do */
    int ThreadIndex;

#if PHASE_XS_EXEC
	void UpdateLevels ();
        boolean Execute__vtl();
#endif
	void DebugDump__vtl (FILE *file=stderr, unsigned int indent=0, const char *selector="") const;

	EVH_ObjectUpdate (const EVH_ObjectUpdate &);
public:
	EVH_ObjectUpdate (BaseSymbol &);
	EVH_ObjectUpdate (BaseSymbol &parent, const EVH_ObjectUpdate &);
	~EVH_ObjectUpdate ();

	void Resync () const;			/* Resync to present conditions */

		/* UI interface methods */
	boolean NeedsUpdate (evh_obj_update_sel) const;
	boolean DoUpdate (evh_obj_update_sel);
	friend class EVH_Setup;
};


/************************************************************/
/************************************************************/
/** This is the main class for Hardware Tool.              **/
/************************************************************/
/************************************************************/

class EVO_Hardware : public BaseSymbol
{
private:
	EVH_SetupArray HWT_unit;
	int which_unit;
        int HardwareID;

#if PHASE_EXEC_LIB
	virtual boolean Execute__vtl ();
#endif
	EVH_Setup *ObtainSetup (HWT_subunit setup_num, const EVH_Setup *other = NULL);
	void DebugDump__vtl (FILE *file=stderr, unsigned int indent=0, const char *selector="") const;
public:
	EVO_Hardware (const char *name);
	EVO_Hardware ();
	EVO_Hardware (const EVO_Hardware &);
	~EVO_Hardware ();
	EVH_Setup *GetSetup (HWT_subunit setup_num);
	const EVH_Setup *GetSetup (HWT_subunit setup_num) const;
	void set_which_unit (HWT_subunit which) { which_unit = (int)which; }

	static void NotifyAll (int16 message);
                          // LTXtr07658: wrapper functions for class EVO_Hardware to 
                          // implement file read/write of Hardware objects.This code is
                          // copied from branch LTXtr07658 of Release 7.0 by Prasad.
                          //                                           TSM - 11/23/99 
#if PHASE_XS_EXEC
        boolean ExecCommands ();
#endif
};


#endif				  /* ifndef HWT_SUPPORT_HXX */
