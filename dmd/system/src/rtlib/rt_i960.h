#ifndef rt_i960_DEFINED
#define rt_i960_DEFINED

/*
 * Direct access to Kalos hardware. This header file must be safe
 * to include for NT and i960 code. It defines the lowest level
 * of hardware access, direct access to tester registers.
 */

#include "ktypes.h"
#include "assert.h"
#include "ktypes_64.h"
#include "iomanip"
#include "core/testerbus/instrument/InstrumentInfo.h"
//
// DLL Import/Export control. Three cases
//   1. Inside ELC (export)
//   2. Outside ELC (import)
//   3. i960 (empty macro
//
#ifndef ELCAPI
#ifdef Kalos_NT
#if !defined(_insideELC_)
#define ELCAPI _declspec(dllimport)
#else
#define ELCAPI _declspec(dllexport)
#endif
#else
#define ELCAPI
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**********************************************************
 * Typedefs
 */
//##ModelId=3FCF75A9000C
//typedef void* RtAddress; /* type of tester register specification */
/**********************************************************
 * SECTION NAMES
 */

/* move to rt_i960_def.h
enum {
    // individual asic enables 
    OMNI0	   =  0,
    OMNI1	   =  1,
    OMNI2	   =  2,
    OMNI3	   =  3,
    OMNI4	   =  4,
    OMNI5	   =  5,
    OMNI6	   =  6,
    OMNI7	   =  7,
    OMNI8	   =  8,
    OMNI9	   =  9,
    OMNI10	   = 10,
    OMNI11	   = 11,
    OMNI12	   = 12,
    OMNI13	   = 13,
    OMNI14	   = 14,
    OMNI15	   = 15,
	OMNI16     = 16,
	OMNI17     = 17,

    EMU0       = 18,
    EMU1       = 19,
    EMU2       = 20,
    EMU3       = 21,
    EMU4       = 22,
    EMU5       = 23,
    EMU6       = 24,
    EMU7       = 25,
    EMU8       = 26,
    EMU9       = 27,
    EMU10      = 28,
    EMU11      = 29,
    EMU12      = 30,
    EMU13      = 31,
    EMU14      = 32,
    EMU15      = 33,
	EMU16      = 34,
	EMU17      = 35,

	ANC0       = 36,
	ANC1       = 37,
	ANC2       = 38,
	ANC3       = 39,
	ANC4       = 40,
	ANC5       = 41,
	ANC6       = 42,
	ANC7       = 43,
	ANC8       = 44,
	ANC9       = 45,
	ANC10      = 46,
	ANC11      = 47,
	ANC12      = 48,
	ANC13      = 49,
	ANC14      = 50,
	ANC15      = 51,
	ANC16      = 52,
	ANC17      = 53,

    // BIF 
	BIF0       = 54,
	BIF1       = 55,
	BIF2       = 56,
	BIF3       = 57,
	BIF4       = 58,
	BIF5       = 59,
	BIF6       = 60,
	BIF7       = 61,
	BIF8       = 62,
	BIF9       = 63,
	BIF10      = 64,
	BIF11      = 65,
	BIF12      = 66,
	BIF13      = 67,
	BIF14      = 68,
	BIF15      = 69,
	BIF16      = 70,
	BIF17      = 71,

	// combined asic enables 
    OMNI       = 72,
    EMU        = 73,
    ANC	       = 74,
	BIF        = 75,
    ASICS      = 76,

	// multicast 
	OMNI_MCAST = 77,
	EMU_MCAST  = 78,
	ANC_MCAST  = 79,
	BIF_MCAST  = 80,

	// Kalos 96 Compatibility 
	K_ANC_M    = 81,
	K_ANC_S    = 82,

	// system monitor 
	K_SYSMON   = 83,

	// CPU Address Space 
	K_GLOBAL   = 84,

	// boundaries for error checking
	K_MINSECTION    = 0,
	K_MAXSECTION    = 84,
	K_NUMSECTIONS   = 85
};
*/
      
/*
 * For compatibility
 */
/* move to rt_i960_def.h

#define ALL_ASIC ASICS
#define ALL_OMNI OMNI
#define ALL_EMU EMU
#define K_BIF BIF0
#define K_ABC K_BIF
*/

/*
 * Verify that a section id is valid
 */
#if defined(__cplusplus) && defined(_WANT_INLINES_)
inline int 
RtSectionCheck(int s)
{
	return (s>=K_MINSECTION && s<=K_MAXSECTION);
}
#else
#define RtSectionCheck(s) ((unsigned)(s)<=K_MAXSECTION)
#endif

/*
 * Lookup information about a section
 */
ELCAPI const char* RtGetSectionName(UINT section);
ELCAPI UINT RtIsOmniSection(UINT section);


//##ModelId=3FCF75BB029C
// Move to rt_i960_def.h
/*
struct s_sectionInfo
{
    //##ModelId=3FCF75D0021A
	const char* name;
    //##ModelId=3FCF75D00238
	int section;
    //##ModelId=3FCF75D0024C
	int broadcast_section;
    //##ModelId=3FCF75D0026A
	int iterate_section;
    //##ModelId=3FCF75D0027E
	BOOL bIncludesOmni;
};

extern const struct s_sectionInfo rtSectionInfo[K_NUMSECTIONS];

*/
/*
 * Lookup information about a register
 */
ELCAPI const char* RtGetRegName(RtAddress _reg);
ELCAPI UINT RtGetRegAddress(RtAddress _reg);
ELCAPI UINT RtGetRegMask(RtAddress _reg);
ELCAPI void RtSetRegMask(RtAddress _reg, UINT mask);
ELCAPI UINT RtGetRegSize(RtAddress _reg);
ELCAPI UINT RtGetRegMaskWidth(RtAddress _reg);
/********************************************************************
 * Kread/Kwrite
 */

#ifdef Kalos_Tester

extern STATUS rt_set_device_driver(LTXC::Core::InstrumentInfo const * instInfo);

/* traditional kalos interface */
void KmodifyWrite(UINT section, UINT address, UINT mask, UINT data);
void Kwrite(UINT section, UINT address, UINT data);
UINT Kread(UINT section, UINT address);

/* kalos2 interface */
void K2write(UINT section, RtAddress reg, UINT data);
void K2writeOffset(UINT section, RtAddress reg, UINT offset, UINT data);
UINT K2read(UINT section, RtAddress reg);
UINT K2readOffset(UINT section, RtAddress reg, UINT offset);
UINT K2maskRead(UINT section, RtAddress reg, UINT mask);
/* burst mode (kalos 2 only) */
void K2burstwrite(UINT section, RtAddress reg, UINT offset, UINT nElements, UINT* pData);
void K2burstread(UINT section, RtAddress reg, UINT offset, UINT nElements, UINT* pResult);

/* dummy reads - for vector generation */
void KdummyRead(UINT section, UINT address);
void K2dummyReadOffset(UINT section, RtAddress reg, UINT offset);

/* for ksim only */
extern UINT64 ksim_last_read_time;

/* startup/shutdown */
void rt_init_krw();
void rt_fini_krw();

#endif

/********************************************************************
 * Interface to the EMU memories
 */

//##ModelId=3FCF75A401DB
/* move to rt_lib_def.h
typedef enum
{
 EMU_SRAM0 = 0,
 EMU_SRAM1 = 1,
 EMU_SRAM  = 2,
 EMU_DRAM  = 3,
 N_EMU_RAM_TYPE
} EmuRamId;
#define EMU_RAM_WIDTH (288)   // data width of the emu memory 
#define EMU_RAM_NELEM (9)     // number of UINTs needed to hold one word 
*/

//* move 
//typedef UINT EmuRamData[EMU_RAM_NELEM];


/*
 * These functions are available on NT and the tester controller
 *
 * read/write a hardware image stored in CPU memory
 */
ELCAPI UINT K2memread(void* pData, RtAddress reg);
ELCAPI void K2memwrite(void* pData, RtAddress reg, uintptr_t value);		// 32_to_64_porting


/******************************************************************
 * Modes of the Run-Time software (for compatibility with
 * shared KalosI/KalosII code). RT for KalosII always runs
 * in master mode.
 */

//##ModelId=3FCF75AD03BF
/*
enum RtKalosMode
{
	RT_MASTER = 0,
	RT_SLAVE  = 1,
	RT_DUAL   = 2,
	RT_NUMKALOSMODES,
};
*/

#ifdef Kalos_Tester
STATUS rt_rwi_set_simulation(BOOL bEnable);
STATUS rt_rwi_set_trace(BOOL bEnable);
void UpdateKsimMap();
STATUS rt_rwi_set_mode_1(UINT num_slices, UINT num_emu, BOOL bFake2ETX);
STATUS rt_bif_init();
BOOL rt_bif_validate_mode(UINT num_slices);
STATUS rt_bif_set_slice_cfg(UINT num_slices);
STATUS rt_bif_set_mcast(UINT* pSliceList);
STATUS rt_bif_get_mcast(UINT* pSliceList);

/* for K1 legacy code until ported */
#define rt_mode   (RT_MASTER)
#define rt_dual   (FALSE)

/* runtime (hw exists) flag */
extern BOOL g_tester_mapped;

/* Trace enables for register write and read */
/* (also declared in kmos/coresoft.h)*/
extern BOOL g_kwriteTrace;
extern BOOL g_kreadTrace;

/* Test Vector Generation */
BOOL vector_open(const char* basename);
BOOL vector_close();
void vector_log(const char* fmt, ...);

#endif

#ifdef __cplusplus
}
#endif

#endif
