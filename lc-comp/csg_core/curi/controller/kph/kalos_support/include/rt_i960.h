#ifndef rt_i960_DEFINED
#define rt_i960_DEFINED

/*
 * Direct access to Kalos hardware. This header file must be safe
 * to include for NT and i960 code. It defines the lowest level
 * of hardware access, direct access to tester registers.
 */

#include <ktypes.h>

/**********************************************************
 * SECTION NAMES
 *
 * The section names used in the runtime software
 * conflict with other names used in windows NT. There is
 * too much software written to change many of the names 
 * globally. Names which were new or not heavily used now
 * permanently use a K_ prefix. The controversial names 
 * remain as they were (TG0, ABC, etc), but the following 
 * macros let the developer change even them by defining
 * the macro K_NAME_PREFIX before #including rt_i960.h. 
 * For example to turn TG0 into K_TG0:
 *
 * #define K_NAME_PREFIX K_
 * #include <rt_i960.h>
 *
 * The default behavior is to have no prefix so TG0
 * remains TG0, etc.
 */

#ifndef K_NAME_PREFIX
#define KPfxName(name) name
#else
#define _ES_L2(pfx,name) pfx##name
#define _ES_L1(pfx,name) _ES_L2(pfx,name)
#define KPfxName(name) _ES_L1(K_NAME_PREFIX,name)
#endif

enum {
    /* individual asic enables */
    KPfxName(TG0)	   =  0,
    KPfxName(TG1)	   =  1,
    KPfxName(TG2)	   =  2,
    KPfxName(TG3)      =  3,
    KPfxName(TG4)      =  4,
    KPfxName(TG5)      =  5,
    KPfxName(TG6)	   =  6,
    KPfxName(TG7)	   =  7,
    KPfxName(TG8)	   =  8,
	KPfxName(TG9)      =  9,
	KPfxName(TG10)     = 10,
	KPfxName(TG11)     = 11,
	KPfxName(TG12)     = 12,
	KPfxName(TG13)     = 13,
	KPfxName(TG14)     = 14,
	KPfxName(TG15)     = 15,
	KPfxName(TG16)     = 16,
	KPfxName(TG17)     = 17,
    KPfxName(PG0)	   = 18,
    KPfxName(PG1)	   = 19,
    KPfxName(PG2)	   = 20,
    KPfxName(SRAM0)    = 21,
    KPfxName(SRAM1)    = 22,
    KPfxName(ANC)	   = 23,

	/* Analog Bus Controller */
    K_ABC              = 24,

    /* combined asic enables */
    KPfxName(ALL_PG)   = 25,
    KPfxName(ALL_TG)   = 26,
    KPfxName(ALL_ASIC) = 27,
    KPfxName(ALL_SRAM) = 28,

	/* Kalos 96 Master */
	K_ANC_M            = 29,
	K_PG0_M            = 30,
	K_PG1_M            = 31,
	K_PG2_M            = 32,
	K_SRAM0_M          = 33,
	K_SRAM1_M          = 34,
	K_ALL_PG_M         = 35,
	K_ALL_TG_M         = 36,
	K_ALL_ASIC_M       = 37,

	/* Kalos 96 Slave */
	K_ANC_S            = 38,
	K_PG0_S            = 39,
	K_PG1_S            = 40,
	K_PG2_S            = 41,
	K_SRAM0_S          = 42,
	K_SRAM1_S          = 43,
	K_ALL_PG_S         = 44,
	K_ALL_TG_S         = 45,
	K_ALL_ASIC_S       = 46,

	/* system monitor */
	K_SYSMON           = 47,

	/* i960 CPU memory */
	K_DRAM             = 48,
	K_SRAM             = 49,
	K_FLASH            = 50,

	/* Entire Address Space */
	K_GLOBAL           = 51,
	K_REGION0          = 52,
	K_REGION1          = 53,
	K_REGION2          = 54,
	K_REGION3          = 55,
	K_REGION4          = 56,
	K_REGION5          = 57,
	K_REGION6          = 58,
	K_REGION7          = 59,
	K_REGION8          = 60,
	K_REGION9          = 61,
	K_REGION10         = 62,
	K_REGION11         = 63,
	K_REGION12         = 64,
	K_REGION13         = 65,
	K_REGION14         = 66,
	K_REGION15         = 67,


	/* boundaries for error checking */
	K_MINSECTION       = 0,
	K_MAXSECTION       = 67,
	K_NUMSECTIONS      = 68
};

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
#define RtSectionCheck(s) (s>=K_MINSECTION && s<=K_MAXSECTION)
#endif

/*
 * Lookup information about a section
 */
#define RtGetSectionName(x)    (rtSectionInfo[x].name)
#define RtGetMasterSection(x)  (rtSectionInfo[x].master_section)
#define RtGetSlaveSection(x)   (rtSectionInfo[x].slave_section)
#define RtGetBroadSection(x)   (rtSectionInfo[x].broadcast_section)

struct s_sectionInfo
{
	const char* name;
	int section;
	int master_section;
	int slave_section;
	int broadcast_section;
};

extern const struct s_sectionInfo rtSectionInfo[K_NUMSECTIONS];

/*
 * vplist style list of TG asics for master
 * and slave. These lists change with the
 * mode as follows:
 *   rt_master   both lists are TG0 thru TG8
 *   rt_slave    both lists are TG0 thru TG8
 *   rt_dual     g_master_tglist are master TGs,
 *               g_slave_tglist are slave TGs
 */
extern const UINT* g_master_tglist;
extern const UINT* g_slave_tglist;


/***************************************************************
 * sram module macros
 *
 * the sram addressing between CPU and ASIC BUS is as following:
 *      I960            ASIC
 *  ------------------------------
 *      I[1:0]
 *      I[24:2]         A[22:0}
 *                      A[23]=0
 *      I[25]           A[24]
 *      I[27:26]        A[26:25]
 *      I[31:28]        A[30:27]
 *                      A[31]=0
 * 
 * sram is accessed through the ASIC bus. It use A[26:25] to decode
 * the segment, A[24] to decode the bank, A[23:0] to address the 
 * location for a specific segment and bank (i.e. the offset).
 *
 * the macros listed below are used for I960 Ksram read/write. Note it
 * shift right 2 bits to step on the integer boundary.
 */

/* for segment */
#define	SRAM_BIT_0_31   (0x00000000 >> 2)
#define	SRAM_BIT_32_63  (0x04000000 >> 2)
#define	SRAM_BIT_64_71  (0x08000000 >> 2)

/* for bank */
#define	SRAM_BANK_A     (0x00000000 >> 2)
#define	SRAM_BANK_B     (0x02000000 >> 2)

/* masks for the fields */
#define SRAM_SEG_MASK     (0x0C000000 >> 2)
#define SRAM_BANK_MASK    (0x02000000 >> 2)
#define SRAM_OFFSET_MASK  (0x01FFFFFC >> 2)

/********************************************************************
 * Kread/Kwrite
 *
 * prototypes for Kread and Kwrite functions. On NT these functions
 * are wrappers for network requests to perform the operation on the
 * i960. NT users must first call KselectModule() to select a module
 * to access.
 */

#ifdef __cplusplus
extern "C" {
#endif

/* separately define these prototypes for i960 and NT (knet) */
#ifdef Kalos_i960

/* registers */
void KmodifyWrite(UINT section, UINT address, UINT mask, UINT data);
void KmaskWrite(UINT section, UINT address, UINT mask, UINT data);
UINT KmaskRead(UINT section, UINT address, UINT mask);
void Kwrite(UINT section, UINT address, UINT data);
UINT Kread(UINT section, UINT address);

/* PG sram */
UINT KsramRead(UINT section, UINT bank, UINT segment, UINT addr);
void KsramWrite(UINT section, UINT bank, UINT segment, UINT addr, UINT data);
UINT KsramBurstRead(UINT section, UINT bank, UINT segment, UINT offset, UINT nElements, int incr, UINT* pData);

#endif

/* select which module to access. Does nothing for i960 code */
BOOL KselectModule(unsigned module);
unsigned KgetModule(void);


/******************************************************************
 * Modes of the Run-Time software 
 */

enum RtKalosMode
{
	RT_MASTER=0,
	RT_SLAVE=1,
	RT_DUAL=2,
	RT_NUMKALOSMODES
};
extern const BOOL rt_master;
extern const BOOL rt_slave;
extern const BOOL rt_dual;
extern const enum RtKalosMode rt_mode;
STATUS rt_rwi_set_mode(enum RtKalosMode mode);
STATUS rt_rwi_set_simulation(BOOL bEnable);
STATUS rt_rwi_set_trace(BOOL bEnable);

/* runtime (hw exists) flag */
extern BOOL g_tester_mapped;

/* Trace enables for register write and read */
/* (also declared in kmos/coresoft.h)*/
extern BOOL g_kwriteTrace;
extern BOOL g_kreadTrace;

#ifdef __cplusplus
}
#endif

#endif
