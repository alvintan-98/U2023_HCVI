#ifndef _HWCONF_H
#define _HWCONF_H

#ifdef __cplusplus
extern "C" {
#endif

#include <ktypes.h>
#include <assert.h>
#include <kspec.h>

/*
 * DLL Import/Export control. Three cases
 *   1. Inside NVM (export)
 *   2. Outside NVM (import)
 *   3. i960 (empty macro
 */
//##ModelId=3FCF75A7001D
#ifndef NVM_API
#ifdef Kalos_NT
#if !defined(_inside_NVMDLL)
#define NVM_API _declspec(dllimport)
#else
#define NVM_API _declspec(dllexport)
#endif
#else
#define NVM_API
#endif
#endif

/*************************************************************************
 *                                                                       *
 *      This header file describes the user interface to the NVM         *
 *      Identification devices present on the Kalos motherboard and      *
 *      its plug-in boards                                               *
 *                                                                       *
 *************************************************************************
 *                                                                       *
 *  There are three types of identifiers for NVM identification:         *
 *                                                                       *
 *  1. NvmModuleType                                                     *
 *  2. NvmFormatType (internal)                                          *
 *  3. NvmBoardType                                                      *
 *                                                                       *
 *  Each identifier has subtle differences between the others that       *
 *  can be explained. NvmModuleType represents the physical connector    *
 *  on the Kalos motherboard. At any one time there can be at most       *
 *  one board plugged into a module. For each module type there          *
 *  is exactly one format of NVM data. This format is identified         *
 *  by NvmFormatType. In addition, all boards that plug into a           *
 *  particular module must have the same type and size of NVM device.    *
 *  It is permitted for modules to share the same format type.           *
 *  For example, the sram0 and sram1 modules have the same NVM format.   *
 *  Finally, A module may accept more than one kind of daughter card     *
 *  (hardware limited). Each type of daughter card is identified by its  *
 *  board type (NvmBoardType). Within a particular board type there      *
 *  may be further subdivisions identified by particular fields          *
 *  in its NVM data structure.                                           *
 *                                                                       *
 *************************************************************************/

/*
 * Identifiers for each module type
 */
enum NvmModuleType
{
	NV_KALOS     = 0,
	NV_PMU       = 1,
	NV_DPS       = 2,
	NV_EMU       = 3,
	NV_TCON      = 4,
	NV_BACKPLANE = 5,

	NV_NumModuleTypes
};

/*
 * Identifiers for each memory type
 */
//##ModelId=3FCF75A60397
enum NvmMemoryType
{
	NV_SRAM0     = 0,
	NV_SRAM1     = 1,
	NV_DRAM      = 2,

	NV_NumMemoryTypes
};

/*
 * Identifiers for each board type
 */
//##ModelId=3FCF75A601DE
enum NvmBoardType
{
	NV_BD_KALOS     = 0,
	NV_BD_PMU       = 1, /* K1 Compat */
	NV_BD_DPS       = 2, /* K1 Compat */
	NV_BD_EMU       = 3,
	NV_BD_TCON      = 4,
	NV_BD_BACKPLANE = 5,

	NV_NumBoardTypes
};

/*
 * Names for each module and board type
 */
extern NVM_API const char* NvmModuleNames[NV_NumModuleTypes+1];
extern NVM_API const char* NvmBoardNames[NV_NumBoardTypes+1];

/*
 * Struct to hold a range of values
 */
//##ModelId=3FCF75A701AD
struct NvmRange
{
    //##ModelId=3FCF75C301D6
	UINT16 min;
    //##ModelId=3FCF75C3024E
	UINT16 max;
};

/* 
 * choose which slice the get functions will read
 * (Only used for NT)
 */
NVM_API BOOL
NvmSelectSlice(int slice);
NVM_API int
NvmGetCurrentSlice(void);
NVM_API BOOL
NvmSelectSlot(int slot);
NVM_API int
NvmGetCurrentSlot(void);

/*
 * Identify the slice
 */
NVM_API STATUS NvmSliceName(int slice, char* pBuf);
NVM_API int NvmSlice2Offset(int slice);
NVM_API STATUS NvmSlotName(int slot, char* pBuf);

/*
 * Determine if the hardware supports a
 * type of hardware
 */
NVM_API BOOL
RtIsHardwareSupported(enum NvmModuleType _module);

/*
 * Determine if a board is present
 */
NVM_API BOOL
RtIsHardwarePresent(enum NvmModuleType _module);

/*
 * Determine if the backplane can be read
 */
NVM_API BOOL NvmIsBackplaneMaster(void);

/*
 * Lengths (in number of characters) of text fields in the NVM
 */
//##ModelId=3FCF75A70212
enum NvmTextLengths
{
	NVM_PART_LEN    = 16,   /* part number       */
	NVM_SERIAL_LEN  = 12,   /* serial number     */
	NVM_LOT_LEN     = 12,   /* lot number        */
	NVM_HWREV_LEN   = 2,    /* hardware revision */
	NVM_ECO_LEN     = 5,    /* ECO level         */
	NVM_SYSTEM_LEN  = 12    /* system name       */
};

/*
 * Retrieval of NVM contents
 */
NVM_API int
NvmGetPartNumber(enum NvmModuleType _module, char* _pBuf);
/* returns number of characters written to the buffer */

NVM_API int
NvmGetHwRevision(enum NvmModuleType _module, char* _pBuf);
/* returns number of characters written to the buffer */

NVM_API int
NvmGetEcoLevel(enum NvmModuleType _module, char* _pBuf);
/* returns number of characters written to the buffer */

NVM_API int
NvmGetSerialNumber(enum NvmModuleType _module, char* _pBuf);
/* returns number of characters written to the buffer */

NVM_API int
NvmGetLotNumber(enum NvmModuleType _module, char* _pBuf);
/* returns number of characters written to the buffer */

NVM_API enum NvmBoardType
NvmGetBoardType(enum NvmModuleType _module);

/* returns compatibility level of hardware */
NVM_API int
NvmGetCompatibilityLevel(enum NvmModuleType _module);

/* return compatibility level of software */
NVM_API struct NvmRange
RtGetCompatibilityLevel(enum NvmModuleType _module);

/* return function level of hardware */
NVM_API int
NvmGetFunctionLevel(enum NvmModuleType _module);

/* Supported Function Levels */
#define REV_ANY_ORIGINAL    (0)
#define REV_DPS_100MA       (1)   /* DPS 01-AG */
#define REV_DPS_N12V        (2)   /* DPS 02-AG */

/* EMU Ram sizes */
NVM_API int
NvmGetEmuRamSize(enum NvmMemoryType _module);
NVM_API int
NvmGetPgSramSize(enum NvmMemoryType _module); /* obs */

/*
 * Revision format for FPGAs
 * 0xMMNN
 * MM is the major rev. Values less than 64 are considered
 * numeric revisions. Values >=64 are considered letter
 * revisions and represent an ASCII code.
 * NN is the minor rev. If MM is numeric NN is numeric
 * If MM is a letter NN is an ascii code.
 * Numeric revisions are input/output as mm.nn
 * Letter revisions are input/output as MN or just M
 * in which case the lower 8 bits of the value are 0.
 *
 * Examples:
 *   2.14 (numeric) 0x020E
 *   A (letter) 0x4100
 *   A2 (letter) 0x4132
 */

NVM_API int
NvmGetBifRevision();

NVM_API int
NvmGetAncRevision();

/* Kalos Motherboard type */
//##ModelId=3FCF75A6033D
enum NvmMBtype
{
	NV_MB_UNKNOWN = -1,
	NV_MB_STD     =  0,
};
NVM_API enum NvmMBtype
NvmGetKalosMbType();

//##ModelId=3FCF75A700E5
enum NvmOmniRevType
{
	NV_TG_UNKNOWN = -1,
	NV_OMNI_REVA    = 0,
};
NVM_API int
NvmGetOmniRevision();

NVM_API int
NvmGetOnyxRevision();

#define NvmGetMajorRev(v) (((v)>>8)&0xFF)
#define NvmGetMinorRev(v) ((v)&0xFF)
#define NvmMakeRevPair(a,b) ((a<<8) | b)

NVM_API int
NvmGetTconDramSize();

NVM_API int
NvmGetCalFlashSize();

/* PMU calibration */
//##ModelId=3FCF75A7013F
enum NvmPmuCalType
{
	/* Voltages */
	NV_PMU_VOLT_FIRST=0,
	NV_PMU_5V=NV_PMU_VOLT_FIRST,
	NV_PMU_VOLT_LAST=NV_PMU_5V,

	/* Current ranges */
	NV_PMU_IRNG_FIRST,
	NV_PMU_2D5UA=NV_PMU_IRNG_FIRST,
	NV_PMU_25UA,
	NV_PMU_250UA,
	NV_PMU_2D5MA,
	NV_PMU_25MA,
	NV_PMU_IRNG_LAST=NV_PMU_25MA,

	NV_NumPmuCalTypes
};
NVM_API UINT16 NvmGetPmuCal(enum NvmPmuCalType _type);

/*
 * Asic Date Codes
 */
//##ModelId=3FCF75A60238
enum NvmDateCodes
{
	NVDC_OMNI_FIRST=0,
	NVDC_OMNI_LAST=NVDC_OMNI_FIRST,
	NVDC_LVL_FIRST,
	NVDC_LVL_LAST=NVDC_LVL_FIRST+N_LVL_ASICS-1,
	NVDC_PE_FIRST,
	NVDC_PE_LAST=NVDC_PE_FIRST+N_PE_ASICS-1,

	NVDC_NumEntries
};

/*
 * year=bits31:16, week=bits16:0 (0-51)
 * Example of representing week 5 in the year 2003
 * #define WW0305 (2003<<16 | 5)
 */
NVM_API unsigned NvmGetAsicDatecode(enum NvmDateCodes _asic);

/*
 * System Configuration API
 */
//##ModelId=3FCF75A30107
#define CFG_UNKNOWN 0
enum CfgModelType     { CFG_KALOS=1,    CFG_TRITON,      CFG_PERSONAL, CFG_SBTS };
//##ModelId=3FCF75A300A3
enum CfgInterfaceType { CFG_HANDLER=1,  CFG_PROBER,      CFG_NOIF               };
//##ModelId=3FCF75A301D0
enum CfgStyleType     { CFG_KALOS1=1,   CFG_FINALTEST                           };
//##ModelId=3FCF75A3016C
enum CfgSpeed         { CFG_100MHZ=0                                            };

NVM_API const char* CfgGetSystemName(char* buf); /* can be NULL */
NVM_API int CfgGetPgSramSize(int id); /* (obs) 0 for NV_SRAM0, 1 for NV_SRAM1 */
NVM_API int CfgGetEmuRamSize(enum NvmMemoryType _module);
NVM_API enum CfgSpeed CfgGetSystemSpeed();
NVM_API TVAL CfgGetMinPeriod();
NVM_API BOOL CfgReady();
NVM_API BOOL CfgIsXW();
NVM_API BOOL CfgGetMaxSlices();
NVM_API BOOL CfgGetMaxSlots();

//##ModelId=3FCF75A30085
enum CfgInfoType
{
	CFG_REVISION,
	CFG_MODEL,
	CFG_INTERFACE,
	CFG_STYLE,
	CFG_BACKPLANECOUNT,
	CFG_CHANNELCOUNT,
	CFG_SYSTEMSPEED,
	CFG_LINEVOLTAGE,
	CFG_LINEFREQUENCY,
	CFG_EMU_SRAM0SIZE,
	CFG_EMU_SRAM1SIZE,
	CFG_EMU_DRAMSIZE,
	CFG_MAXSLOTS,
	CFG_MAXSLICES=CFG_MAXSLOTS,
	CFG_ISXW,
	CFG_FROMIDROM,
	CFG_OMNICOUNT,
	CFG_EMUCOUNT,
	CFG_KSIMACTIVE,
	CFG_KSIMBIF,
	CFG_KSIMANC,
	CFG_PG1_RAMSIZE,
	CFG_PG2_RAMSIZE,
	CFG_KSIMOMNICOUNT,
	CFG_KSIMEMUCOUNT,
	CFG_KSIMETXCOUNT,
	CFG_KSIMCHNLCOUNT,
	CFG_KSIMGATETG,
	CFG_KSIMGATETYPE,
	CFG_KSIMKWRITETYPE,
	CFG_NUMITEMS
};
NVM_API int CfgGetSysInfo(int nIndex);

BOOL rtboot_nvm();

/* NVM Notify codes used when sending config data from NT to I960 */
//##ModelId=3FCF75A70081
enum NvmNotifyCodes
{
	NVM_SendBackplane=0x1442,
	NVM_SendSysConfig=0x3D40,
	NVM_ReadDIB=0x4206,
	NVM_SendDIB=0x4245,
	NVM_WriteDIB=0x305A,
	NVM_SliceMode_1=0x0122,
	NVM_SliceMode_2=0x0123
};
NVM_API int SendNvmCommand(int slice, int cmd, void* pData);

/* Interface for KSIM to change the configuration */
//##ModelId=3FCF75A5029B
enum KsimGateType
{
	KS_BEHAVIORAL=0,
	KS_OMNIMIN=1,
	KS_OMNIMAX=2,
	KS_EMUPRELAYOUT=3,
	KS_EMUMIN=4,
	KS_EMUMAX=5
};

//##ModelId=3FCF75A502F5
enum KsimKwriteType
{
	KS_FAST=0,
	KS_ACCURATE=1
};
//##ModelId=3FCF75A50237
struct KsimConfig
{
    //##ModelId=3FCF75C10377
	int bActive;
    //##ModelId=3FCF75C1038B
	int n_channels;
    //##ModelId=3FCF75C103A9
	int n_omni;
    //##ModelId=3FCF75C103BD
	int n_emu;
    //##ModelId=3FCF75C103DB
	BOOL bBIFInSimulation;
    //##ModelId=3FCF75C20007
	BOOL bANCInSimulation;
    //##ModelId=3FCF75C2001B
	BOOL bGateTG;
    //##ModelId=3FCF75C2003A
	enum KsimGateType gate_type;
    //##ModelId=3FCF75C2009D
	int n_etx;
    //##ModelId=3FCF75C200BC
	enum KsimKwriteType kwrite_type;
};
NVM_API void CfgSetKsimConfig(struct KsimConfig* pConfig);

/* Interface for KNET to revise sysconfig when slice mode changes */
NVM_API void OverrideSysconfig(UINT num_slices, UINT num_emu);

#ifdef __cplusplus
}

/* C++ Only from here on */

//##ModelId=3FCF75B70337
/* lisa
#if defined(Kalos_Tester) && defined(__cplusplus)
*/
#include <CString.h>
/* lisa
#endif
*/

/*
 * testhead configuration - C++ definitions
 * Global inline functions cause compilation of files which
 * do not use the functions to display warnings when compiled 
 * using GNU C++ with the -Wall flag. The warning message is:
 *    warning: `int func()' defined but not used
 * inline static member functions do not display warnings. 
 */
class ThConf
{
public:
    //##ModelId=3FCF75CA021B
	static int FirstInGroup(int slice) { return slice & ~31; }
    //##ModelId=3FCF75CA0239
	static int LastInGroup(int slice) { return FirstInGroup(slice)+(N_SLICE_BPL-1); }
    //##ModelId=3FCF75CA0257
	static int Slice2Group(int slice) { return (unsigned)slice >> 5; }
    //##ModelId=3FCF75CA0275
	static int Group2Slice(int group) { return group*32; }
    //##ModelId=3FCF75CA0293
	static int FirstSlice() { return 0; }
    //##ModelId=3FCF75CA029E
	static int LastSlice() { return LastInGroup(32*(N_BPL-1)); }
    //##ModelId=3FCF75CA02B1
	static int Slice2Offset(int slice) { return slice&31; }
    //##ModelId=3FCF75CA02CF
	static int NextSlice(int slice)
	{
		slice++;
		if (slice%32 >= N_SLICE_BPL)
			slice=FirstInGroup(slice+32);
		return slice;
	}
    //##ModelId=3FCF75CA02ED
	static CString SliceName(int slice)
	{
		CString s;
		s.Format("%c%02d", 'A'+((slice>>5)&0xF), slice&0x1F);
		return s;
	}

    //##ModelId=3FCF75CA0316
	static CString SlotName(int slot)
	{
		CString s;
		s.Format("%c%1d", 'A'+((slot/N_SLOT_BPL)&0x3), slot%N_SLOT_BPL);
		return s;
	}
};

/*
 * Convert a slice number to a name for log messages
 * Formatted as A00 with leading zeros so all slice
 * names are the same width and can be sorted numerically
 * by a simple text sort.
 */
NVM_API CString
NvmSliceName(int slice);

NVM_API CString
NvmSlotName(int slot);


#endif
#endif
