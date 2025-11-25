// 11/25/05		goganesy 	FREmn10312: increase SW bin up to 99
// 03/20/09	sboyajya	FREmn09542:	Can not highlight test and plot Time Domain or Histogram.
// 03/20/09	sboyajya	FREmn09589:	Can not randomly select multiple lines to run chart, like 3D.
// 03/20/09	sboyajya	FREmn11255:	Time domain and histogram plot data should be separated by sites.
// 03/20/09	sboyajya	FREmn11076:	Time domain plot grouped all sites data into one plot.

#ifndef INC_SHAREDEF
#define INC_SHAREDEF

#ifndef USHORT
	typedef unsigned short USHORT;
#endif 

// BIN defs
#define MAX_SITES_NUMBER	256
#define MAX_SW_BINS         99 // goganesy FREmn10312
#define DEFAULT_SW_BINS    32
#define MIN_SW_BINS         1
#define MAX_HW_BINS         8
#define MAX_PASS_BINS       4
#define MAX_FAILING_BINS    (MAX_SW_BINS - MAX_PASS_BINS)  //PR#579

// This define is zero relative (set to one past the last pass bin)
#define DEFAULT_FAIL_BIN    MAX_PASS_BINS

// Bin_no array definitions
#define UNASSIGNED_BIN_NO   0xFF

enum Operator_override 
{
	NO_OVERRIDE,
	FORCE_SOT,
	ABORT
};

#define g_FINAL_TEST 0 // [QA RETEST]
#define g_QA_RETEST 1  // [QA RETEST]

#define SYSTEM_SETUP_FILE				    "SystemStatus.ini"
#define SYSTEM_SETUP_GENERAL_SECTION_NAME	"GENERAL"
#define SYSTEM_SETUP_SKIP_RESET_NAME		 "SKIP_SYSTEM_RESET"
#define SKIP_SYSTEM_RESET					"/SKIP_SYSTEM_RESET"

// Delays in seconds
#define DEFAULT_SECONDS_WAIT_OPEN_EVENTS    30
#define DEFAULT_SECONDS_WAIT_HW_INITIALIZED 30

#define SYSTEM_MONITOR_SECTION_NAME	"SYSTEM_MONITOR"
#define SECONDS_WAIT_OPEN_EVENTS_NAME    "SECONDS_WAIT_OPEN_EVENTS"
#define SECONDS_WAIT_HW_INITIALIZED_NAME "SECONDS_WAIT_HW_INITIALIZED"


#endif // INC_SHAREDEF
