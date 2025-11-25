#ifndef INC_SHAREDEF
#define INC_SHAREDEF

#ifndef USHORT
	typedef unsigned short USHORT;
#endif 

// BIN defs
#define MAX_SW_BINS         32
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

#endif