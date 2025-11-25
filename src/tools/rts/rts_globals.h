#ifndef RTS_GLOBALS_H
#define RTS_GLOBALS_H

#define RTS_REV					1.80

//~ static bool ENABLE_STDF_DEBUG; // = false;

//~ #define SHOW_PLOT_TIME	if(false)			// Display time of each plotting step
//~ #define RT_DEBUG		if(false)			// Debug the real-time engine
//~ #define SORT_DEBUG 		if(SORT_PRINT)
//~ #define JAMES_DEBUG 	if(ENABLE_STDF_DEBUG)
//~ #define NEW_DEBUG 		if(false)
//~ #define PMR_DEBUG 		if(false)
//~ #define MPR_DEBUG 		if(false)
//~ #define MIR_DEBUG 		if(false)

//#define VERBOSE false //CHANGE THIS TO TRUE to print a bunch of stuff. Make sure you pipe the output to a file
#define SORT_PRINT FALSE

#define SHOW_PROGRESS_BAR		true		///< Set to 'false' to avoid having wx dependencies
#define ALL_SITES_SITE_NUM 		65535
#define MAX_CP_CPK				9999.999

// STDF Constants
#define MAX_STRING_SZ 256
#define STS_OK 0
#define FILE_READ_ERROR  -1
#define DATA_ENTRY_ERROR -2
#define RECORD_TOO_SMALL -3
#define SITE_NOT_FOUND   -4
#define PRR_INVALID_WAFER -32768
#define PRR_INVALID_BIN  65535

// STDF STUFF.
static const int endianchecker = 1;
#define is_bigendian() ( (*(char*)&endianchecker) == 0 )

#define BIG_ENDIAN_FLAG 1
#define LITTLE_ENDIAN_FLAG 0

#define CPU_SUN 1
#define CPU_x86 2

#define IN_MASK 0x02
#define RES_SCALE_MASK 0x01
#define LO_SPEC_MASK 0x04
#define HI_SPEC_MASK 0x08
#define LLIM_MASK !(data->opt_flag & 0x10)||!(data->opt_flag & 0x40)
#define HLIM_MASK !(data->opt_flag & 0x80)||!(data->opt_flag & 0x20)
 
#ifndef	TRUE
#define TRUE 1
#endif

#ifndef	FALSE
#define FALSE 0
#endif

/*
 * Column IDs
 */
enum {COL_NONE=-1, COL_INDEX, COL_TNUM, COL_LLIM, COL_HLIM, COL_MIN, COL_MEAN, COL_MAX,
	  COL_RANGE, COL_STD, COL_CP, COL_CPK, COL_RUNS, COL_FAILS, COL_UNITS, COL_TNAME, NUM_COLS};

enum sort_direction {SORT_UP, SORT_DOWN};

enum {FLAG_MEAN=0, FLAG_STD, FLAG_CP, FLAG_CPK, FLAG_FAILS};	///< Index locations for the statistics red flag

// Bottom status bar message style
enum {SB_MESSAGE=0, SB_WARNING, SB_ERROR};

// Progress bar
enum {START_PULSE = -1, STOP_PULSE = -2};

//#define MPR_PHYSICAL		1		//LTXC
//#define MPR_LOGICAL			2		//Teradyne
//#define MPR_CHANNEL			3		//Verigy

enum mpr_type {MPR_PHYSICAL=0, MPR_LOGICAL, MPR_CHANNEL};

#endif /*RTS_GLOBALS_H*/



