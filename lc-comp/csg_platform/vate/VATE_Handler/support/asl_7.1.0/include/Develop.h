/*--------------------------------------------------------------------------------
File:		DEVELOP.H

09/20/06  jnr  added MemErrorOccurred(char *) API
01/05/09  jnr  FREmn12541: implement debug glitch framework.
--------------------------------------------------------------------------------*/		

#ifndef INC_DEVELOP
#define INC_DEVELOP


// NOTE:
// If the project using this .H file is the .DLL itself,
// then declare all function prototypes as exports by defining
// DEVELOP_DLL under Build+Settings+C/C++ Preprocessor Definitions 
// All users of the .DLL must declare these function prototypes as
// imports, link to the .LIB file and NOT use preprocessor definition.
#ifdef DEVELOP_DLL
#define DEVELOP_API		__declspec(dllexport)
#define DEVELOP_DATA	extern __declspec(dllexport)
#define DEVELOP_CLASS	__declspec(dllexport)
#else
#define DEVELOP_API		__declspec(dllimport)
#define DEVELOP_DATA	extern __declspec(dllimport)
#define DEVELOP_CLASS	__declspec(dllimport)
#endif

#ifdef UTILITIES_DLL
#define UTILITIES_API		__declspec(dllexport)
#define UTILITIES_DATA	extern __declspec(dllexport)
#define UTILITIES_CLASS	__declspec(dllexport)
#else
#define UTILITIES_API		__declspec(dllimport)
#define UTILITIES_DATA	extern __declspec(dllimport)
#define UTILITIES_CLASS	__declspec(dllimport)
#endif

#ifndef MC_PLUGIN
    #include <windows.h>
#endif

#include <sys/timeb.h>
#include <time.h>
#include "reqdef.h"
#include "sharedef.h"
#include "mapmem.h"


// *************************************************************************
// Basic definitions for DEVELOP.DLL

// SYS_TCK default starting value (came from Bonnie Yoshikawa's computer)	//PSG 1-13-03
#define SYS_TCK_DEFAULT_VALUE	1.325e-7									//PSG 1-13-03

// Max size of a file name (full path)
#define MAX_FILENAME_LENGTH	(_MAX_PATH)

// Max message used in Text_box to UI
#define MAX_MESSAGE_LENGTH 80

// Basic return values
#define GOOD_RETURN	TRUE
#define BAD_RETURN	FALSE

// machine configurations - ASL1000 0r ASL2000
// 03/09/04 Vlad: or ASL3000
//#define UNKNOWN_ASL_TYPE -1
//#define ASL_CFG_1000	0
//#define ASL_CFG_2000	1
//#define ASL_CFG_3000	2
//#define ASL_CFG_X		3

// error log dialog option values
#define ERRORLOG_DEFAULT 0
#define ERRORLOG_OPEN	 1
#define ERRORLOG_CLOSE	 2

//extern char (*display_yes_no)(char *errstr);
//extern void (*display_errormsg)(char *errstr);

#ifndef dos_ftime_defined
#define dos_ftime_defined

// Associate the union do_ftime to the ftime for TMT
// We need to make ftime compatible with DOS so NVRAM will be correct under both OS
union dos_ftime
{
	struct
	{
		WORD dos_time;
		WORD dos_date;
	};
	DWORD time;
};

//Pointer to the DVI_MAIN_get_high_voltage_status() function of DVI Plugin.
__declspec(selectany ) HINSTANCE g_hLocalPluginLib;//DVI_MAIN.dll

typedef bool (*PGet_High_Voltage_Status)(bool&);

__declspec(selectany )PGet_High_Voltage_Status g_pGet_High_Voltage_Status = NULL;
//

#endif // dos_ftime_defined

#ifndef ftime
#define ftime dos_ftime 
#endif

#define fileno		_fileno


DEVELOP_CLASS BOOL  DetectPowerOnASLX(void);
DEVELOP_CLASS BOOL  DetectDUTPowerOnASLX(void);
DEVELOP_CLASS USHORT ReadRegister(UINT address, BOOL doPreRead = TRUE);
DEVELOP_CLASS unsigned char ReadRegisterByte(UINT address, BOOL doPreRead = TRUE);
DEVELOP_CLASS void WriteRegister(UINT address, USHORT data);
DEVELOP_CLASS void WriteRegisterByte(UINT address, unsigned char data);
DEVELOP_CLASS BOOL LoadIDriver();
DEVELOP_CLASS void PassiveConnectToDX(BOOL bOffLine = TRUE);
DEVELOP_CLASS void DetermineTesterTypePassive();
DEVELOP_CLASS void SetXSubsystemOffline();
DEVELOP_CLASS int GetTesterFamily_for_PLUGIN_AGENT(void);
DEVELOP_CLASS BOOL IsHighVoltageEnabled(HV_INTERLOCK_STATUS_e& status);


BOOL PassiveInitASLX();

// *************************************************************************
// Exported function prototypes for DEVELOP.DLL

// Functions to map/unmap hardware I/O registers to process virtual address space
DEVELOP_API int  HWMapMemory();
DEVELOP_API int  X_HWMapMemory();
DEVELOP_API int  HWUnmapMemory();
// Function to determine type of interface card present
DEVELOP_API int	 HWGetInterfaceType(unsigned long *interface_type);
// Functions to map/unmap non-paged pool to process virtual address space
DEVELOP_API MAPMEM_STATUS HWMapNPMemory(void **pVAddr, LONG num_desired_bytes, LONG *num_actual_bytes);
DEVELOP_API MAPMEM_STATUS HWUnmapNPMemory(void *pVAddr);

//PSG PCI FIX 2/23/02 Add these new functions
DEVELOP_API int HWConfigureInterfaceCard(BOOL *isConfigured);
DEVELOP_API int HWIsPCIInterfaceCard(BOOL *isPCICard);

DEVELOP_API void			GetAddressOfDviFunction();
DEVELOP_API void			FreePlgLib();

// DOS functions we're replacing
UTILITIES_API int getftime(int filenumber, ftime* filetime);
UTILITIES_API int setftime(int filenumber, ftime* filetime);

// DOS function we're creating
UTILITIES_API int get_current_time(ftime *current_time);

// Miscellaneous functions
UTILITIES_API void mem_error(void);
UTILITIES_API BOOL MemErrorOccurred(char *message);

// Dispatch interface function pointer, E means external, actual function defined in other DLL
extern UTILITIES_API void (*EDisplayForceSOT) (long force_sot_timeout, unsigned char *p_active_sites, long no_of_sites);
extern UTILITIES_API void (*ELoadSitesToForceSOT) (Operator_override *operator_action, unsigned char* sites_to_force, long num_of_sites);
extern UTILITIES_API void (*EDisplayUIWaitBox) (long timeout, const char * display_string);
extern UTILITIES_API void (*ECheckUserOverride) (Operator_override &override);
// 06/04/2005  RM  FREmn10338: new modeless dialog box (EDisplayInfoWaitBox) implemented .
extern UTILITIES_API void (*EEDisplayInfoWaitBox) (long action, const char * info_string, int CurPos, int StartRange, int EndRange);
UTILITIES_API void EDisplayInfoWaitBox(long action, const char * info_string = NULL, int CurPos = 0, int StartRange = 0, int EndRange = 100);
// 05/19/2005  vs  FREmn10051 - user cannot change text in "wait for operator" dialog box
// Structure used in DisplayUIWaitBox function
#define MAX_WAITBOX_STRING 256
struct TWaitBox
{
	int  n;
	char s[MAX_WAITBOX_STRING];
};

// Structure used in EDisplayInfoWaitBox function
struct TInfoBox
{
	int  action;
	int StartRange;
	int EndRange;
	int CurrPos;
	char text[MAX_WAITBOX_STRING];
};

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// Constants below are also defined in Handler.h
#ifndef eOpenInfoBox
/////////////////////////////////////////////////////////////////////////////
#define eOpenInfoBox  0
#define eUpdateInfo   1
#define eCloseInfoBox 2
/////////////////////////////////////////////////////////////////////////////
#endif // eOpenInfoBox
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

// user defined handler function pointer
extern DEVELOP_API FARPROC Ehandler_user_code;

// Functions used to communicate with the User Interface (UI)

class CMicroTimer;

// *************************************************************************
// Exported class definitions

// ******* VB 4-21-98 *** This class created for DOS compatibility ****
class UTILITIES_CLASS Time_calc
{
public:
    Time_calc (void);
    ~Time_calc (void);

    void start (void);
    double stop_and_calculate (void);

private:

    CMicroTimer *m_micro_timer;
};

// Values returned from Text_box::get_response()
#define VALID_RESPONSE		1
#define INVALID_RESPONSE	0

//class DEVELOP_CLASS Datalog;
#ifndef INC_DATALOG
#include "datalog.h"
#endif

// class DEVELOP_CLASS CMicroTimer
#ifndef INC_MICROTIMER_H
#include "microtim.h"
#endif

// class StoredObject
#ifndef INC_MISC
#include "misc.h"
#endif

#include "tcpip.h"

#ifndef INC_GLITCHDEBUG_H
#include "GlitchDebug.h"
#endif

// ************************************************************************
// Exported data from DEVELOP.DLL - all process global data

// Root path and all associated data file names
DEVELOP_DATA char *data_path;
DEVELOP_DATA char *g_config_path;
DEVELOP_DATA char *g_bin_path;
DEVELOP_DATA char *g_interface_card_ttf_file;
DEVELOP_DATA char *g_systck_file;

//////////////////////////////////////////////////////////////////////////
// VB 3/16/98
// 
//  Encountered this global flag while porting DOS programs to NT
//
// engeering_run_init [sic] - Set TRUE if this is the initial pass through
// the functions and the program was loaded by a user with the ENGINEERING 
// priv.  
// 
// I have set this to FALSE here, but ultimately we need to pass in something
// on the LOAD_PROGRAM event that indicated whether or not the user has
// ENGINEERING priv so that we can properly set this flag.
DEVELOP_DATA BOOL engeering_run_init; /* = FALSE; */

// Miscellaneous data
DEVELOP_DATA unsigned char	g_our_list_number;
DEVELOP_DATA unsigned int	hide_error_message;
DEVELOP_DATA unsigned int NUMBER_OF_SLOTS;	//single testhead=22, dual testhead=32
DEVELOP_DATA unsigned short g_dual_test_head ;	//0=single test head, 1=dual 11 slot test head
DEVELOP_DATA unsigned short g_test_head_num;
DEVELOP_DATA unsigned short g_max_slots;

//DEVELOP_DATA unsigned char *pass_bins;
DEVELOP_DATA unsigned char *pass_bins_ft;
DEVELOP_DATA unsigned char *pass_bins_qa_retest;

//DEVELOP_DATA unsigned char **pass_bins_array;
DEVELOP_DATA unsigned char **pass_bins_array_ft;
DEVELOP_DATA unsigned char **pass_bins_array_qa_retest;

// new data for determining whether system is ASL1000 or ASL 2000
DEVELOP_DATA int g_tester_type;
DEVELOP_DATA int g_tester_family;

// Vlad 12/17/2003 {
DEVELOP_DATA unsigned long g_detect_hw_interface_type;
DEVELOP_DATA BOOL g_detect_hw_interface_detected;
// Vlad }

/*
#ifndef COMPILING_INIT_EXE
BOARD_DATA Short_delay wait;
#endif
*/

// User error message strings
DEVELOP_DATA char *g_cal_file_error;
DEVELOP_DATA char *default_values;
DEVELOP_DATA char *no_find_config;
DEVELOP_DATA char *table_corrupt;

// Maintenance flags used for Checkers, Calibration and Verify programs
DEVELOP_DATA unsigned char  g_program_type;			// USER_PROGRAM, CHECKER_PROGRAM, etc.
DEVELOP_DATA BOOL			g_verify_new_cal_table;	// this is a verify following a calibration

// Variables available to user functions
DEVELOP_DATA BOOL			g_passed_tests;			// passed all tests in function
DEVELOP_DATA BOOL			g_abort;				// abort tests
//DEVELOP_DATA BOOL			g_escape_pressed;		// escape key hit
DEVELOP_DATA BOOL			g_continue_on_fail;		// continue testing after failing a test

/* PSG FIX 2/11/02
// Memory mapping information
extern "C" DEVELOP_DATA unsigned char	*pVirtMemAddr;
extern "C" DEVELOP_DATA char			g_hw_memory_mapped;		// Board memory already mapped into process
extern "C" DEVELOP_DATA char			g_hardware_present;		// TMT hardware is connected
*/

//DEVELOP_DATA Tcp_ip *global_tcpip;

extern DEVELOP_API int (*Get_Detected_Board_Type)(unsigned short sSlot);

extern DEVELOP_API int DetermineCalFileLocation(const char* const boardName, const unsigned short loc, const bool verifiedData,
                                                const unsigned short bufLength, char* const calFileLoc);



class CHWDatabase;

/////////////////////////////////////////////////////////////////////////////

class DEVELOP_CLASS CHardwareConfiguration
{
public:
	CHardwareConfiguration();
	~CHardwareConfiguration();

	BOOL Init();
	void Done(); // IMPORTANT: should be called BEFORE DLL detach

	//Location info
	int	GetLocationBaseAddressUINT(int iLocationIndex);	
	// ASL Tester information

	int Tester_GetType() const;
	int	         Tester_GetSlotCount() const;

	// Instruments SW information ///////////////////////////////////////////

	int   Instrument_GetCount() const;
	int   Instrument_GetType(int iter) const;

	int   Instrument_GetKind(int type) const;

	// Legacy Boards (plugins software installed) ///////////////////////////

	BOOL  Board_GetNameByType(int type, PSTR name) const;
	int   LegacyBoard_GetTypeByName(PCSTR name) const;

	PCSTR LegacyBoard_GetDescription(int type) const;

	CHWDatabase* GetHWDatabase() const; 

private:
	CHWDatabase* m_pHWDatabase;

};

DEVELOP_CLASS CHardwareConfiguration *GetHWConfigurationPtr(void);


#endif INC_DEVELOP