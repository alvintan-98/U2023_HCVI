/*-------------------------------------------------------------------------------------
FILE:		Handler.h

HISTORY:
02/04/04  jnr	FREmn08734: Don't accept SOT on an innactive site in the UI.
03/14/05  jnr   FREmn10056: Created GetStatusGEMActive() API.
06/04/05  RM    FREmn10338: new modeless dialog box ui_display_ui_info_waitbox() for usage in Handler.dll
                             ui_display_ui_info_waitbox() function internally calls EDisplayInfoWaitBox().
11/03/05  jnr	FREmn09853: fixed handlermanager.exe crash when looping on a bin signal
02/27/06  jnr   FREmn10015: Fixed suppression of NewLotID dialog box
01/12/09  jnr   FREmn12341: implement separate QARetest HW binning
----------------------------------------------------------------------------------------------------------*/

//The following #define is designed to allow CURI to determine the syntax of any API's that may have 
//changed from release to release. Each time an API changes, update this REV! I chose 100 as the starting
//value because there may need to be a similar define in the NT software which may differ (so NT 
//REV's should be numbered starting from 1 to 99).
#define HANDLER_REV_UPDATE 100 //initial version (includes QARetest HW binning)
						
#ifndef INC_HANDLER_H
#define INC_HANDLER_H
#include "sharedef.h"
#if defined(HANDLER_EXPORTS) || defined(HANDLERBUILDER_EXPORTS)
#include "userinfo.h"
#include "modaldialogdescription.h"
#endif

// The following ifdef block is the standard way of creating macros which make exporting 
// from a DLL simpler. All files within this DLL are compiled with the HANDLER_EXPORTS
// symbol defined on the command line. this symbol should not be defined on any project
// that uses this DLL. This way any other project whose source files include this file see 
// HANDLER_API functions as being imported from a DLL, wheras this DLL sees symbols
// defined with this macro as being exported.
#ifdef HANDLER_CLASS
#undef HANDLER_CLASS
#endif
#ifdef HANDLER_EXPORTS
#define HANDLER_API __declspec(dllexport)
#define HANDLER_DATA	extern __declspec(dllexport)
#define HANDLER_CLASS	__declspec(dllexport)
#else
#define HANDLER_API __declspec(dllimport)
#define HANDLER_DATA	extern __declspec(dllimport)
#define HANDLER_CLASS	__declspec(dllimport)
#endif

// Avoid warning C4251: 'hdlr_info' : class 'CAslHandler' needs to 
// have dll-interface to be used by clients of class 'Handler_virtual'
#pragma warning( disable : 4251 )
 
// This class is exported from the Handler.dll
class HANDLER_API CHandler {
public:
	CHandler(void);
	// TODO: add your methods here.
};

extern HANDLER_API int nHandler;

HANDLER_API int fnHandler(void);

#include "aslhandler.h"

class CMicroTimer;
class Op_override;

#ifdef HANDLERBUILDER_EXPORTS
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// some of the below definitions are also in datalog.h!!!!!!
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
struct standard_file
{
	unsigned char	translation[MAX_SW_BINS];
};

typedef char str_arr[30];
struct user_strings
{
	str_arr				string[10];
	str_arr				desc[10];		// Description of above strings
	char				handler_name[30];
	standard_file		trans;
};
#define MAX_MESSAGE_LENGTH 80
#define INFO_NOT_VALID	-1
void mem_error();
#endif

#ifdef HANDLER_EXPORTS
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// some of the below definitions are also in datalog.h!!!!!!
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
struct standard_file
{
	unsigned char	translation[MAX_SW_BINS];
};

typedef char str_arr[30];
struct user_strings
{
	str_arr				string[10];
	str_arr				desc[10];		// Description of above strings
	char				handler_name[30];
	standard_file		trans;
};
#define MAX_MESSAGE_LENGTH 80
#define INFO_NOT_VALID	-1

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// Constants below are also defined in Develop.h
#ifndef eOpenInfoBox
// 05/22/05  RM   FREmn10338
// These constants are used to define action for ui_display_ui_info_waitbox() function
/////////////////////////////////////////////////////////////////////////////
#define eOpenInfoBox  0
#define eUpdateInfo   1
#define eCloseInfoBox 2
/////////////////////////////////////////////////////////////////////////////
#endif // eOpenInfoBox
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

#include "misc.h"

// explicit dll function pointer links
// the below function pointers are globals for this dll which point
// to routines in test.exe, develop.dll and board.dll which are all
// part of Visual ATE and must be resident to run.
extern BOOL (*AppendLotSummaryComment) (STRING &comment); // Appends the comment to the end of the Lot Summary. Will return false unless there is an active program. Must set comment before calling.
extern BOOL (*SetTesterType) (STRING &testertype); // Sets tester type to testertype. Must set testertype before calling.
extern BOOL (*SetResultTypeID) (const char *id_name, short site_i); // Sets the ResultTypeID for the current device result equal to id_name. Must set id_name before calling.
extern BOOL (*GetProgramName) (STRING &program_name); // This function gets the name of the program from Visual ATE into program_name.
extern BOOL (*SetProgramName) (STRING &program_name); // This function sets the name of the program in Visual ATE with program_name. Must set program_name before calling.
extern BOOL (*SendErrorMessage)(STRING &smessage); // This function sends a string to the UI to be displayed in the error log dialog. Must set smessage before calling.
extern BOOL (*SetAutoLoading)(); // This function enables automatic wafer handling for M310 handler
extern BOOL (*ClearAutoLoading)(); // This function disables automatic wafer handling for M310 handler
extern BOOL (*GetLimitSetName) (STRING &limitset_name); // This function gets the name of the limit set from Visual ATE into limitset_name.
extern BOOL (*SetLimitSetName) (STRING &limitset_name); // This function sets the name of the limit set in Visual ATE equal to limitset_name. Must set limitset_name before calling.
extern BOOL (*RunModalDialog) (ModalDialogDescription *mdd); // Displays a modal dialog in the UI window. ModalDialogDescription object allows you to describe the dialog and to retrieve user input to the dialog. Set md before calling.
extern BOOL (*GetUserInfoObject) (UserInfo *user_info);
extern BOOL (*ClearLotSummaryComments) (void); // Clears Lot Summary Comments. Will return false unless there is an active program.
extern BOOL (*GetSerialNum) (STRING &serialno); // Gets the current serial number
extern BOOL (*SetSerialNum) (STRING &serialno); // Sets the current serial number.
extern BOOL (*GetLotIDName)(STRING &name); // Gets the current lot ID name.
extern BOOL (*SetLotIDName)(STRING &name); // Sets the current lot ID name.
extern BOOL (*RunProgram) (void);
extern BOOL (*StopProgram) (void);
extern void (*GetHandlerInfo)(char *ipaddress, char *start_pulse, char *stop_pulse, bool *auto_wafer);
extern BOOL (*SendCommStatus)(STRING &name);
extern BOOL (*SetLotIDName)(STRING &name);
extern BOOL (*NewLot)(void);
extern void (*GetProgramLotID)(STRING &lotid);
extern void (*SetProgramLotID)(STRING &lotid);
extern unsigned long (*GetProgramTotalPass)(void);
extern unsigned long (*GetProgramTotalFail)(void);
extern char (*GetProgramAbortAutoRun)(void);
extern void (*SetProgramAbortAutoRun)(char abortflag);
extern void (*Delay)(unsigned long);
extern void (*delay_10_us)(unsigned int);
extern char (*display_yes_no)(char *errstr);
extern BOOL (*UserLoggedOnAsEngineer)(void);
extern BOOL (*UserLoggedOnAsOperator)(void);
extern BOOL (*GetUserStringsStruct) (user_strings *us);
extern BOOL (*GetStatusGEMActive) (void);
extern BOOL (*GetStatusRunningSingleShot) (void);
extern BOOL (*GetStatusRunningContinuous) (void);
extern BOOL (*GetStatusUserWantsToAbortMaintenanceProcedure)(void); // Returns TRUE if the user has hit the abort button during a maintenance procedure.
extern FARPROC (*GetEhandlerUserCode)(void);

//FREmn08159
extern BOOL (*Get_lot_id)(STRING &lot_id);
extern BOOL (*Set_lot_id)(STRING &lot_id);
extern BOOL (*Get_wafer_id)(STRING &wafer_id);
extern BOOL (*Get_sublot_name)(STRING &sublot_name);
extern BOOL (*Set_sublot_name)(STRING &sublot_name);

extern CMicroTimer sotTimer;
#endif

// ************************************************************************
// Handler classes
// ************************************************************************
// ************************************************************************
// Handler Library Export Information Class definition

// This class is the base class that all handlers are derived from
class HANDLER_CLASS Handler_virtual
{
public:
    long				hdlr_category;		// CORE or CUSTOM handler
    long				hdlr_cat_index;		// 0-N, index into list of CORE or CUSTOM handlers
    char			    hdlr_type;			// Manual, ManualCont, Interface, MCT...
	unsigned char		*active_sites;
	unsigned char		*active_sites_ui;   // Active sites in UI
    
	// Output Port Contents
	unsigned short      handler_op[2];

    CAslHandler			hdlr_info;
    CAslHandler			*info;              // Left over from DOS - keep to reduce mods

	unsigned char		*retest_active;		// Active Flag 21st Jan 1998	
	char				sot_hit,eow_hit;	// required by scan_latched_input
	char				sync_sot_hit, eow_set;

	bool				DebugUsingHandlerMgr;
	BOOL				SuppressLotIDBox;

    standard_file		contents;           // Bin translation table
	standard_file		contents_qa;
	char				start_of_run, eow, eol, setup_sites, first_test;
	char				step_to_next_die, display_status;
	short				this_site;
	short				min_bin,max_bin;
	unsigned char		bin_result[256];

	// Wafer Handler Info

	short				wafer_no;			// Our Wafer Number (0 based)
	short				wafer_no_passed;	// Came from M310
	float			    avg_power;
	short				AutoLoading;		// Sometimes used to return the number
										    // of bad dies skipped at start of
	// From old Handler_graphics class
    char			    hits[10];		    // Used to tell which site had sot (Gordons)
										    // wafer.
    long                device_test_time;   // time it took to test a part
    long                handler_down_time;  // time we spent waiting on the handler
	
	long				ui_force_sot_timeout;	// seconds before the force SOT box appears
	BOOL				ui_force_sot_display_up;	// TRUE=force SOT box up
	char				hdlr_port_address[60];
	char				hdlr_start_pulse;
	char				hdlr_stop_pulse;
	short				x_pos;
	short				y_pos;		// Die Position On Wafer
protected:
	short				*x_coord;
	short				*y_coord;		// x, y coordinates for multi-sites
	Operator_override	m_op_override;	//PSG 10-3-03

public:
						Handler_virtual(void *asl_ui);
	virtual				~Handler_virtual();

	Operator_override	check_operator_override(void);	//PSG 10-3-03
	short 				check_force_sot(BOOL& force_sot);
	virtual short 		check_for_next_die(void);
	virtual short		get_lot_id(char *str);
	virtual short 		load_handler_program(char old_load);
	virtual void		teardown(void);
	virtual short		setup(void);
	virtual short		remote_lot_id(char& hit);	
							// Return TRUE, if can get LOT ID from handler
							// Return FALSE, otherwise
	virtual short		initial_setup (char *path);
	virtual short		wait_sot (char query_new_wafer = FALSE);
	// The following function must be called for ALL sites.
	virtual short		bin_device (unsigned short bin_num);
    virtual short		get_eow (void);
	virtual void		reset_translation_table (void);
	virtual short		initialize_on_load (void);
	virtual void		get_default_handler_info(CAslHandler *handler_defaults);
	virtual BOOL		update_site_info(unsigned int sites_n);
	virtual short		stop(void);
	virtual short		start(void);

	BOOL				enable_site(unsigned site_no);
	BOOL				disable_site(unsigned site_no);
	BOOL				setxy (short site_number, short xpos, short ypos);
	BOOL				getxy (short site_number, short *xpos, short *ypos);
	BOOL				ui_display_force_sot (unsigned long force_sot_timeout, unsigned char *p_active_sites, unsigned long no_of_sites);
	BOOL				ui_check_force_sot (Operator_override *operator_action, unsigned char *p_active_sites, unsigned long no_of_sites);
	void				ui_display_ui_waitbox (long timeout, const char * display_string);
	void				ui_display_ui_info_waitbox (long action, const char * info_string = NULL, int CurPos = 0, int StartRange = 0, int EndRange = 100);
	bool				ui_check_user_override ();
};

// ************************************************************************
class HANDLER_CLASS CHandlerLibExport
{
private:
	long				m_num_core_handlers;
	long				m_num_custom_handlers;
	core_handler_def	*m_core_handlers;
	core_handler_def	*m_custom_handlers;
	CAslHandler			*m_custom_handler_info;
	CAslHandler			*m_core_handler_info;

private:
	BOOL CheckParameters (long category, long cat_index);
	Handler_virtual *CreateHandler (char handler_type);

public:
	CHandlerLibExport ();
	~CHandlerLibExport ();

	BOOL GetNumOfHandlers (long category, long& num_handlers);

	BOOL GetHandlerCatIndex (long category, char *handler_name, long& cat_index);
	BOOL GetHandlerName (long category, long cat_index, char *handler_name, long sizeHandlerName);
	BOOL GetHandlerType (long category, long cat_index, char& handler_type);

	BOOL GetHandlerInfo (long category, long cat_index, CAslHandler& handler_def);
	BOOL SetHandlerInfo (long category, long cat_index, CAslHandler& handler_def);
	
	BOOL GetBinXlationTable (long category, long cat_index, standard_file& , bool ForQARetest = FALSE);
	BOOL SetBinXlationTable (long category, long cat_index, standard_file& , bool ForQARetest = FALSE);
	
	BOOL GetForceSOTTimeout (long category, long cat_index, long& force_sot_timeout);
	BOOL SetForceSOTTimeout (long category, long cat_index, long& force_sot_timeout);

	BOOL FindHandler (long category, char *handler_name,
					  long& cat_index, char& handler_type, CAslHandler& handler_info_data,
					  standard_file& bin_xlation_table, long& force_sot_timeout,
					  standard_file& bin_xlation_table_qa);
};

// ************************************************************************
// Contains a pointer to the "real" handler object that's created based on
// handler_category and handler_cat_index that's passed in when the
// constructor is called.
//
// This handler class is what the user creates and accesses. 

class HANDLER_CLASS Handler_actual
{
public:
    Handler_virtual		*current;
    long				handler_category;		// CORE or CUSTOM handler 
    long		        handler_cat_index;		// 0-N, index into list of CORE or CUSTOM handlers
	char				handler_type;			// Manual, ManualCont, Interface, MCT...

						Handler_actual(void *asl_ui,
									   unsigned long handler_category,
                                       char *handler_name);
						~Handler_actual();

	short				binning (unsigned char bin_num);
    BOOL                set_site_info (unsigned char max_sites, unsigned char *active_sites, unsigned char *active_sites_ui);
    void                set_bin_table (standard_file *bin_xlate_table, bool ForQARetest = FALSE);
	void				set_timeout (long force_sot_timeout);

private:

	BOOL				load_handler(CHandlerLibExport *handler_lib_export);
};

//#ifndef HANDLER_DLL
// Only define these if it's NOT the HANDLER.DLL

// ************************************************************************
// Handler global data
HANDLER_DATA Handler_actual *our_handler;

// NOTE:	These CMicroTimer instances should be in Handler_virtual but they won't
//			work when they are contained in any of the handler classes. The NT calls
//			to QueryPerformanceFrequency() and QueryPerformanceCounter() fail. Making
//			them global works but is a kludge until we find the problem.
HANDLER_DATA CMicroTimer handlerTimer;
HANDLER_DATA void *g_program;
//#ifdef HANDLER_EXPORTS
//HANDLER_DATA char *g_config_path;	// root directory
//#endif
//#endif


#endif INC_HANDLER_H