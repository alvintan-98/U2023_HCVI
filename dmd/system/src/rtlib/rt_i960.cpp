/* Copyright (c) 1996, Credence Memory Systems -*- C -*-
 * 
 * hardware interface (kread/write functions)
 */

#ifdef Kalos_Tester
//#include <vxworks.h> //cko
//#include <sockLib.h> //cko
//#include <stdioLib.h> //cko
#include <stdio.h>
//#include <strLib.h>	//cko
//#include <ioLib.h>	//cko
//#include <taskLib.h>	//cko
//#include <fioLib.h>	//cko
#include <stdlib.h>
#include <string.h>
#include <hwconf.h>		//cko
#endif

#include <rt_i960.h>
#include <dmd_addr_impl.h>

#include <iomanip>
#include <fstream>
#include <iostream>

#define _KTYPES_I960_H
#define _DSIM_CROSS_H
#include "dmdInterface.h"

#ifdef Kalos_Tester

#define CLOSESOCKET(fd) \
{ \
    if (fd != -1) \
    { \
      close(fd); \
      fd = -1; \
    } \
}

using namespace LTXC;

/* local defintions */
static Core::InstrumentInfo const * gInstInfo;

STATUS
rt_set_device_driver(Core::InstrumentInfo const * instInfo){
    gInstInfo = instInfo;
    return 0; 
}

//static FILE* pVectorFile=NULL;  //cko
/*
 * for connecting to a verilog similation
 */
extern int g_sim_socket;

void SetupBifBurst();
void TeardownBifBurst();
void DMABurst(volatile UINT* pci_address, volatile UINT* etx_address, UINT nElements, BOOL bRead);
int fioRead(int socket, char *pBuf, int pktsiz); 

/* BIF burst controls to simplify board debug */
int g_bif_burst_rden=1;
int g_bif_burst_wren=1;
int g_bif_burst_gerald=0;  // disables emu burst read on hardware

/* Flag indicating if the active vpin has channels enabled */
/* Initially disabled until manipulated by rt_vp_set_vp */
UINT g_rwi_chnls_active=0;

BOOL g_tester_mapped=FALSE;

#endif

#if Kalos_Tester

/*******************************************************************
 *
 * KALOS ADDRESS TABLES
 * Availability: target
 *
 */

/*
 * The active address map
 */
static UINT* KALOS_ADDRESS[K_NUMSECTIONS]=
{
	(UINT*) (0X40000000),   /* OMNI0     */
	(UINT*) (0X44000000),   /* OMNI1     */
	(UINT*) (0X48000000),   /* OMNI2     */
	(UINT*) (0X4C000000),   /* OMNI3     */
	(UINT*) (0X50000000),   /* OMNI4     */
	(UINT*) (0X54000000),   /* OMNI5     */
	(UINT*) (0X58000000),   /* OMNI6     */
	(UINT*) (0X5C000000),   /* OMNI7     */
	(UINT*) (0X60000000),   /* OMNI8     */
	(UINT*) (0X64000000),   /* OMNI9     */
	(UINT*) (0X68000000),   /* OMNI10    */
	(UINT*) (0X6C000000),   /* OMNI11    */
	(UINT*) (0X70000000),   /* OMNI12    */
	(UINT*) (0X74000000),   /* OMNI13    */
	(UINT*) (0X78000000),   /* OMNI14    */
	(UINT*) (0X7C000000),   /* OMNI15    */
	(UINT*) (0X80000000),   /* OMNI16    */
	(UINT*) (0X84000000),   /* OMNI17    */
	(UINT*) (0X41000000),   /* MCFPGA0   */
	(UINT*) (0X45000000),   /* MCFPGA1   */
	(UINT*) (0X49000000),   /* MCFPGA2   */
	(UINT*) (0X4D000000),   /* MCFPGA3   */
	(UINT*) (0X51000000),   /* MCFPGA4   */
	(UINT*) (0X55000000),   /* MCFPGA5   */
	(UINT*) (0X59000000),   /* MCFPGA6   */
	(UINT*) (0X5D000000),   /* MCFPGA7   */
	(UINT*) (0X61000000),   /* MCFPGA8   */
	(UINT*) (0X65000000),   /* MCFPGA9   */
	(UINT*) (0X69000000),   /* MCFPGA10  */
	(UINT*) (0X6D000000),   /* MCFPGA11  */
	(UINT*) (0X71000000),   /* MCFPGA12  */
	(UINT*) (0X75000000),   /* MCFPGA13  */
	(UINT*) (0X79000000),   /* MCFPGA14  */
	(UINT*) (0X7D000000),   /* MCFPGA15  */
	(UINT*) (0X81000000),   /* MCFPGA16  */
	(UINT*) (0X85000000),   /* MCFPGA17  */
	(UINT*) (0X40800000),   /* IC0       */
	(UINT*) (0X44800000),   /* IC1       */
	(UINT*) (0X48800000),   /* IC2       */
	(UINT*) (0X4C800000),   /* IC3       */
	(UINT*) (0X50800000),   /* IC4       */
	(UINT*) (0X54800000),   /* IC5       */
	(UINT*) (0X58800000),   /* IC6       */
	(UINT*) (0X5C800000),   /* IC7       */
	(UINT*) (0X60800000),   /* IC8       */
	(UINT*) (0X64800000),   /* IC9       */
	(UINT*) (0X68800000),   /* IC10      */
	(UINT*) (0X6C800000),   /* IC11      */
	(UINT*) (0X70800000),   /* IC12      */
	(UINT*) (0X74800000),   /* IC13      */
	(UINT*) (0X78800000),   /* IC14      */
	(UINT*) (0X7C800000),   /* IC15      */
	(UINT*) (0X80800000),   /* IC16      */
	(UINT*) (0X84800000),   /* IC17      */
	(UINT*) (0X41800000),   /* BIF0      */
	(UINT*) (0X45800000),   /* BIF1      */
	(UINT*) (0X49800000),   /* BIF2      */
	(UINT*) (0X4D800000),   /* BIF3      */
	(UINT*) (0X51800000),   /* BIF4      */
	(UINT*) (0X55800000),   /* BIF5      */
	(UINT*) (0X59800000),   /* BIF6      */
	(UINT*) (0X5D800000),   /* BIF7      */
	(UINT*) (0X61800000),   /* BIF8      */
	(UINT*) (0X65800000),   /* BIF9      */
	(UINT*) (0X69800000),   /* BIF10     */
	(UINT*) (0X6D800000),   /* BIF11     */
	(UINT*) (0X71800000),   /* BIF12     */
	(UINT*) (0X75800000),   /* BIF13     */
	(UINT*) (0X79800000),   /* BIF14     */
	(UINT*) (0X7D800000),   /* BIF15     */
	(UINT*) (0X81800000),   /* BIF16     */
	(UINT*) (0X85800000),   /* BIF17     */
	(UINT*) (0XBC000000),   /* OMNI      */
	(UINT*) (0XBD000000),   /* EMU       */
	(UINT*) (0XBC800000),   /* ANC       */
	(UINT*) (0XBD800000),   /* BIF       */
	(UINT*) (0XBF800000),   /* ASICS     */
	(UINT*) (0XB8000000),   /* OMNI_MCAST*/
	(UINT*) (0XB9000000),   /* EMU_MCAST */
	(UINT*) (0XB8800000),   /* ANC_MCAST */
	(UINT*) (0XB9800000),   /* BIF_MCAST */
	(UINT*) (0X40800000),   /* K_ANC_M   */
	(UINT*) (0X44800000),   /* K_ANC_S   */
	(UINT*) (0X00000000),   /* K_SYSMON  */
	(UINT*) (0X00000000),   /* K_GLOBAL  */
};

#endif

//static const struct s_sectionInfo rtSectionInfo[K_NUMSECTIONS] =
// cko rt_i960.h declara as "extern const struct s_sectionInfo"
//

const struct s_sectionInfo rtSectionInfo[K_NUMSECTIONS]=
{
	/*   name       section   b'cast    iterate   incl omni*/
	{   	"OMNI0",    OMNI0,    OMNI,     OMNI0,      TRUE     },
	{	"OMNI1",    OMNI1,    OMNI,     OMNI0,      TRUE     },
	{	"OMNI2",    OMNI2,    OMNI,     OMNI0,      TRUE     },
	{	"OMNI3",    OMNI3,    OMNI,     OMNI0,      TRUE     },
	{	"OMNI4",    OMNI4,    OMNI,     OMNI0,      TRUE     },
	{	"OMNI5",    OMNI5,    OMNI,     OMNI0,      TRUE     },
	{	"OMNI6",    OMNI6,    OMNI,     OMNI0,      TRUE     },
	{	"OMNI7",    OMNI7,    OMNI,     OMNI0,      TRUE     },
	{	"OMNI8",    OMNI8,    OMNI,     OMNI0,      TRUE     },
	{	"OMNI9",    OMNI9,    OMNI,     OMNI0,      TRUE     },
	{	"OMNI10",   OMNI10,   OMNI,     OMNI0,      TRUE     },
	{	"OMNI11",   OMNI11,   OMNI,     OMNI0,      TRUE     },
	{	"OMNI12",   OMNI12,   OMNI,     OMNI0,      TRUE     },
	{	"OMNI13",   OMNI13,   OMNI,     OMNI0,      TRUE     },
	{	"OMNI14",   OMNI14,   OMNI,     OMNI0,      TRUE     },
	{	"OMNI15",   OMNI15,   OMNI,     OMNI0,      TRUE     },
	{	"OMNI16",   OMNI16,   OMNI,     OMNI0,      TRUE     },
	{	"OMNI17",   OMNI17,   OMNI,     OMNI0,      TRUE     },

	{   "MCFPGA0",     MCFPGA0,     MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA1",     MCFPGA1,     MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA2",     MCFPGA2,     MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA3",     MCFPGA3,     MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA4",     MCFPGA4,     MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA5",     MCFPGA5,     MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA6",     MCFPGA6,     MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA7",     MCFPGA7,     MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA8",     MCFPGA8,     MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA9",     MCFPGA9,     MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA10",    MCFPGA10,    MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA11",    MCFPGA11,    MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA12",    MCFPGA12,    MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA13",    MCFPGA13,    MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA14",    MCFPGA14,    MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA15",    MCFPGA15,    MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA16",    MCFPGA16,    MCFPGA,      MCFPGA0,       FALSE    },
	{	"MCFPGA17",    MCFPGA17,    MCFPGA,      MCFPGA0,       FALSE    },

	{   "IC0",     IC0,     IC,      IC0,       FALSE    },
	{	"IC1",     IC1,     IC,      IC0,       FALSE    },
	{	"IC2",     IC2,     IC,      IC0,       FALSE    },
	{	"IC3",     IC3,     IC,      IC0,       FALSE    },
	{	"IC4",     IC4,     IC,      IC0,       FALSE    },
	{	"IC5",     IC5,     IC,      IC0,       FALSE    },
	{	"IC6",     IC6,     IC,      IC0,       FALSE    },
	{	"IC7",     IC7,     IC,      IC0,       FALSE    },
	{	"IC8",     IC8,     IC,      IC0,       FALSE    },
	{	"IC9",     IC9,     IC,      IC0,       FALSE    },
	{	"IC10",    IC10,    IC,      IC0,       FALSE    },
	{	"IC11",    IC11,    IC,      IC0,       FALSE    },
	{	"IC12",    IC12,    IC,      IC0,       FALSE    },
	{	"IC13",    IC13,    IC,      IC0,       FALSE    },
	{	"IC14",    IC14,    IC,      IC0,       FALSE    },
	{	"IC15",    IC15,    IC,      IC0,       FALSE    },
	{	"IC16",    IC16,    IC,      IC0,       FALSE    },
	{	"IC17",    IC17,    IC,      IC0,       FALSE    },

	{	"BIF0",     BIF0,     BIF,      BIF0,       FALSE    },
	{	"BIF1",     BIF1,     BIF,      BIF0,       FALSE    },
	{	"BIF2",     BIF2,     BIF,      BIF0,       FALSE    },
	{	"BIF3",     BIF3,     BIF,      BIF0,       FALSE    },
	{	"BIF4",     BIF4,     BIF,      BIF0,       FALSE    },
	{	"BIF5",     BIF5,     BIF,      BIF0,       FALSE    },
	{	"BIF6",     BIF6,     BIF,      BIF0,       FALSE    },
	{	"BIF7",     BIF7,     BIF,      BIF0,       FALSE    },
	{	"BIF8",     BIF8,     BIF,      BIF0,       FALSE    },
	{	"BIF9",     BIF9,     BIF,      BIF0,       FALSE    },
	{	"BIF10",    BIF10,    BIF,      BIF0,       FALSE    },
	{	"BIF11",    BIF11,    BIF,      BIF0,       FALSE    },
	{	"BIF12",    BIF12,    BIF,      BIF0,       FALSE    },
	{	"BIF13",    BIF13,    BIF,      BIF0,       FALSE    },
	{	"BIF14",    BIF14,    BIF,      BIF0,       FALSE    },
	{	"BIF15",    BIF15,    BIF,      BIF0,       FALSE    },
	{	"BIF16",    BIF16,    BIF,      BIF0,       FALSE    },
	{	"BIF17",    BIF17,    BIF,      BIF0,       FALSE    },
	
	{	"OMNI",     OMNI,     OMNI,     OMNI0,      TRUE     },
	{	"MCFPGA",      MCFPGA,      MCFPGA,      MCFPGA0,       FALSE    },
	{	"IC",      IC,      IC,      IC0,       FALSE    },
	{	"BIF",      BIF,      BIF,      BIF0,       FALSE    },
	{	"ASICS",    ASICS,    ASICS,    OMNI0,      TRUE     },

	{	"OMNI_MCAST", OMNI_MCAST, OMNI, OMNI0,      TRUE     },
	{	"MCFPGA_MCAST",  MCFPGA_MCAST,  MCFPGA,  MCFPGA0,       FALSE    },
	{	"IC_MCAST",  IC_MCAST,  IC,  IC0,       FALSE    },
	{	"BIF_MCAST",  BIF_MCAST,  BIF,  BIF0,       FALSE    },

	{	"K_IC_M",  K_IC_M,  IC,      IC0,       FALSE    },
	{	"K_IC_S",  K_IC_S,  IC,      IC0,       FALSE    },
	{	"K_SYSMON", K_SYSMON, K_SYSMON, K_SYSMON,   FALSE    },
	{	"K_GLOBAL", K_GLOBAL, K_GLOBAL, K_GLOBAL,   FALSE    }
};

const char* 
RtGetSectionName(UINT section)
{
	ASSERT(RtSectionCheck(section));
	return rtSectionInfo[section].name;
}
UINT
RtIsOmniSection(UINT section)
{
	ASSERT(RtSectionCheck(section));
	return rtSectionInfo[section].bIncludesOmni;
}

/*
 * Identification of the kalos product line
 * For legacy code until ported
 */
int bKalos48=TRUE;
int bKalos96=FALSE;

/*******************************************************************
 *
 * Lookup information about a register
 * Availability: target, NT
 *
 */

const char* 
RtGetRegName(RtAddress _reg)
{
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting
	ASSERT(reg<NUM_RtAddress);
	return datamap[reg].name;
}
UINT 
RtGetRegAddress(RtAddress _reg)
{
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting
	ASSERT(reg<NUM_RtAddress);
	return datamap[reg].address;
}

UINT 
RtGetRegMask(RtAddress _reg)
{
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting
	ASSERT(reg<NUM_RtAddress);
	return datamap[reg].mask;
}

void
RtSetRegMask(RtAddress _reg, UINT mask)
{
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting
	ASSERT(reg<NUM_RtAddress);
	datamap[reg].mask = mask;
}

UINT 
RtGetRegSize(RtAddress _reg)
{
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting
	ASSERT(reg<NUM_RtAddress);
	return datamap[reg].size;
}

UINT 
RtGetRegMaskWidth(RtAddress _reg)
{
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting
	ASSERT(reg<NUM_RtAddress);
	return datamap[reg].nBits;
}

#ifdef Kalos_Tester

/*******************************************************************
 *
 * Runtime Mode
 * Availability: target
 *
 * RunTime RWI Mode control
 */

//STATUS 
//rt_rwi_set_mode_1(UINT num_slices, UINT num_emu, BOOL bFake2ETX)
//{
//	static UINT last_mode_start=0;
//	static UINT last_util_start=N_CHNL;
//	UINT this_slice;
//
//	printf("rt_rwi_set_mode_1 called num_slices=%d\n",num_slices);
//
//	/*
//	 * Validate the parameter before changing the hardware 
//	 */
//	if (rt_bif_validate_mode(num_slices)==FALSE)
//	{
//		printf("RT_ERROR > rt_rwi_set_mode_1: invalid mode %d\n",num_slices);
//		return ERROR;
//	}
//
//	if (bFake2ETX==FALSE)
//	{
//		/*
//		 * This is the typical operation
//		 *
//		 * Go into 1-slice mode so we can access our local hardware 
//		 */
//		if (rt_bif_set_slice_cfg(1)!=OK)
//			return ERROR;
//		OverrideSysconfig(1,1);

//		/*
//		 * Prepare the hardware for the new mode. All slices do this in parallel.
//		 * First zero out the previous config's region of VPRAM. Then set 
//		 * the new config's region with a diagonal. For KSIM applications, the
//		 * number of channels may be less than 48. By now we are in X1 mode so
//		 * n_chnl will be 48 or less. Broadcast vpins (RT_VP_SYS_CH,RT_VP_UTIL_ALL,etc)
//		 * are not affected. They are initialized at mapinit and adjust automaticaly
//		 * as the broadcast sections are remapped (by the BIF). Broadcast read
//		 * is not supported by RT for these vpins.
//		 */
//		this_slice = TPEGetModuleId() % num_slices;
//		if (rt_vp_clear(last_mode_start,last_mode_start+N_OMNI_CHNL-1)!=OK)
//			return ERROR;
//		if (rt_vp_clear(last_util_start,last_util_start+N_OMNI_UTCHNL-1)!=OK)
//			return ERROR;
//		last_mode_start=N_OMNI_CHNL*this_slice;
//		last_util_start=N_CHNL+(N_OMNI_UTCHNL*this_slice);
//		if (rt_vp_set_chans(0,n_chnl-1,last_mode_start)!=OK)
//			return ERROR;
//		if (rt_vp_set_chans(RT_VP_UTIL_0,RT_VP_UTIL_0+N_OMNI_UTCHNL-1,N_OMNI_UTCHNL*this_slice)!=OK)
//			return ERROR;

//		/*
//		 * Go into the new mode
//		 */
//		if (rt_bif_set_slice_cfg(num_slices)!=OK)
//			return ERROR;
//		OverrideSysconfig(num_slices,num_emu);
//	}
//	else
//	{
//		/*
//		 * This is for simulation with only 1 ETX. Both the std simulation
//		 * and ksim support 2 omnis, but there is only 1 ETX. The typical
//		 * approach (above) doesn't work because there is no 2nd ETX to perform
//		 * the phase 1 mode switch. The trick done here is to remap the
//		 * broadcast sections (OMNI, EMU, etc) in X1 mode to only access
//		 * one asic. Only X1 and Xall modes are supported. The hardware
//		 * configuration is left unchanged (BIF, vpram, etc). For std
//		 * simulation n_omni is used so OverrideSysconfig is all that's
//		 * needed. For KSIM we need to adjust its map from section to
//		 * slide/type/id.
//		 */
//		OverrideSysconfig(num_slices,num_emu);
//		UpdateKsimMap();
//	}
//
//	return OK;
//}
//void rt_init_krw(void)
//{
//	SetupBifBurst();
//}

//void rt_fini_krw(void)
//{
//	TeardownBifBurst();
//}

#endif


#if Kalos_Tester

/*******************************************************************
 *
 * Kread/Kwrite Primitives
 * Availability: target
 */


void cleanup_sim(); /* knet960 routine */
static UINT* addrList[100];
static struct RegisterDesc* pReg = 0;
enum { MAX_KSIM_BURST=2048 };

/*
 *	Kread - read.
 */

UINT64 ksim_last_read_time=0;
static BOOL bDummyRead=FALSE;

void
KdummyRead(UINT section, UINT offset)
{
	bDummyRead=TRUE;
	Kread(section,offset);
	bDummyRead=FALSE;
}

UINT 
Kread(UINT section, UINT offset)
{
    // 32_to_64_porting
	UINT rdval;	                /* data read from hardware */
        Cmd_Read(section, offset, (unsigned int *) &rdval, sizeof(DWORD), gInstInfo); 
	return rdval;
}

UINT
K2read(UINT section, RtAddress _reg)
{
	UINT value;
	struct RegisterDesc* pOldReg=pReg;
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting

	ASSERT(reg<NUM_RtAddress);
	pReg = &datamap[reg];
	value = Kread(section,pReg->address);
	if (pReg->bitfield)
		value = (value&(pReg->mask)) >> (pReg->lsb);
	else
		/* ze'ev may want this mask omitted */
		value = value&(pReg->mask);

#ifdef OLD_DEBUG
	if (g_kreadTrace)
	{
		/* example: read OMNI0:history_ram = 0x15330 */
		printf("read %s:%s = 0x%X\n",
			RtGetSectionName(section),
			pReg->name,
			value
		);
	}
#endif

	pReg=pOldReg;
	return value;
}

void
K2dummyReadOffset(UINT section, RtAddress _reg, UINT offset)
{
	bDummyRead=TRUE;
	K2readOffset(section,_reg,offset);
	bDummyRead=FALSE;
}

UINT
K2readOffset(UINT section, RtAddress _reg, UINT offset)
{
	UINT value;
	struct RegisterDesc* pOldReg=pReg;
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting

	ASSERT(reg<NUM_RtAddress);
	pReg = &datamap[reg];
	ASSERT(offset<pReg->size);

	value = Kread(section,pReg->address+(offset<<DB_TO_PCI_ADDR));
	if (pReg->bitfield)
		value = (value&(pReg->mask)) >> (pReg->lsb);
	else
		/* ze'ev may want this mask omitted */
		value = value&(pReg->mask);

#ifdef OLD_DEBUG
	if (g_kreadTrace)
	{
		/* example: read OMNI0:history_ram+3 = 0x15330 */
		printf("read %s:%s+%d = 0x%X\n",
			RtGetSectionName(section),
			pReg->name,
			offset,
			value
		);
	}
#endif

	pReg=pOldReg;
	return value;
}

/*
 * K2burstread
 */

void 
K2burstread(UINT section, RtAddress _reg, UINT offset, UINT nElements, UINT* pResult)
{
	int i;
	FILE *pSave;
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting;
	struct RegisterDesc* pOldReg=pReg;

	ASSERT(RtSectionCheck(section));
	ASSERT(reg<NUM_RtAddress);
	pReg = &datamap[reg];
	ASSERT(offset+nElements<=pReg->size);

	/*
	 * Short sequences or registers which don't support burst read
	 * default back to K2readOffset
	 */
	if (nElements<2 || pReg->noburstread)
	{
		for (i=0; i<nElements; i++)
			pResult[i] = K2readOffset(section,_reg,offset+i);
		pReg=pOldReg;
		return;
	} else {
                Cmd_BurstRead(section, pReg->address+(offset<<DB_TO_PCI_ADDR), nElements, pResult, gInstInfo);
	        for (i=0; i<nElements; i++)
	                pResult[i] &= pReg->mask;
        }

#if 0 
	/*
	 * Tester Mapped
	 */

	if (g_tester_mapped)
	{
		volatile UINT* pci_address;
		pci_address = KALOS_ADDRESS[section] + pReg->address + offset;
		if (g_bif_burst_rden)
			DMABurst(pci_address,(volatile UINT*)pResult,nElements,1);
		else
			bcopyLongs((char*)pci_address,(char*)pResult,nElements);
#ifdef OLD_DEBUG
		if (g_kreadTrace)
			goto trace;
#endif
		for (i=0; i<nElements; i++)
			pResult[i] &= pReg->mask;
		pReg=pOldReg;
		return;
	}
        
	/*
	 * Network simulation
	 */

	while (g_sim_socket!=ERROR)
	{
		int nElemRead=0;
		int nElemLeft=nElements;
		int blkSize=MAX_KSIM_BURST;
		struct acc_command cmd;
		struct acr_readreply reply;

		if (setup_ksim_cmd(&cmd,section,CMD_BURSTREAD)==FALSE)
			break;

		while (nElemLeft>0)
		{
			if (nElemLeft<MAX_KSIM_BURST)
				blkSize=nElemLeft;
			cmd.offset = pReg->address + offset + nElemRead;
			cmd.data=blkSize;
			if (send(g_sim_socket,(char*)&cmd,sizeof(cmd),0)==ERROR)
			{
				printf("send failed\n");
				cleanup_sim();
				break;
			}
			fioRead(g_sim_socket,(char*)&reply,sizeof(reply));
			ksim_last_read_time = (((UINT64)reply.time_hi)<<32) | reply.time_lo;
			fioRead(g_sim_socket,(char*)(pResult+nElemRead),blkSize*sizeof(pResult[0]));
			nElemRead+=blkSize;
			nElemLeft-=blkSize;
		}
		if (g_sim_socket!=ERROR)
		{
			if (g_kreadTrace)
				goto trace;
			for (i=0; i<nElements; i++)
				pResult[i] &= pReg->mask;
			pReg=pOldReg;
			return;
		}
	}

	/*
	 * Local Simulation
	 */

	pSave = pVectorFile; // Disable vector trace for Kread
	pVectorFile=NULL;
	for (i=0; i<nElements; i++)
		pResult[i] = Kread(section,pReg->address+offset+i);
	pVectorFile=pSave;
	if (g_kreadTrace)
		goto trace;
	for (i=0; i<nElements; i++)
		pResult[i] &= pReg->mask;
	pReg=pOldReg;

	return;

trace:
//#ifdef DEBUG
#ifdef NODEBUG
	if (pVectorFile!=NULL)
	{
		vector_log("#BL %d\r\n",nElements);
		for (i=0; i<nElements; i++)
			vector_log_access("br",section,pReg->address+offset+i,pResult[i]);
	}
	/*
	 * Mask out the unused register bits AFTER the vector_log so
	 * the test vectors have the sim data for all bits. Test vectors
	 * always test all 32 bits. Critical for inverse readback tests.
	 */
	for (i=0; i<nElements; i++)
		pResult[i] &= pReg->mask;
	if (g_kreadTrace)
	{
		for (i=0; i<nElements; i++)
			printf("burstread %s:%s+%d = 0x%X\n",
				RtGetSectionName(section), 
				pReg->name,
				offset+i,
				pResult[i]
			);
	}
#endif
#endif 

	pReg=pOldReg;
}

/*
 *	Kwrite - write.
 */

void
Kwrite(UINT section, UINT offset, UINT data)
{
	volatile UINT* address;
	int count;
	int i;

	/*
	 * Get the tester address
	 */
	ASSERT(RtSectionCheck(section));
	address = KALOS_ADDRESS[section] + offset;

	/*
	 * Workaround for the 2p5 write enable glitch:
	 * If the current vpin has channels enabled then all omni registers
	 * must be read before being written. If not some 2p5 registers
	 * may become corrupted. Their write enable lines will glitch
	 * during the write latching in data. Which registers are corrupted
	 * varies from die to die. Depends on the process, layout, and skew
	 * between the clocks.
	 */
	if (g_rwi_chnls_active && RtIsOmniSection(section))
	{
		struct RegisterDesc* pOldReg=pReg;
		pReg = 0;
		KdummyRead(section,offset);
		pReg=pOldReg;
	}

	Cmd_Write(section, offset, ((DWORD) data), sizeof(DWORD), gInstInfo);
	return;
}

void
K2write(UINT section, RtAddress _reg, UINT data)
{
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting;
	struct RegisterDesc* pOldReg=pReg;
	ASSERT(reg<NUM_RtAddress);
	pReg = &datamap[reg];
	if (pReg->bitfield)
		KmodifyWrite(section,pReg->address,pReg->mask,data<<(pReg->lsb));
	else
		Kwrite(section,pReg->address,data);

#ifdef OLD_DEBUG
	if (g_kwriteTrace)
	{
		/* example: read OMNI0:history_ram = 0x15330 */
		printf("write %s:%s = 0x%X\n",
			RtGetSectionName(section),
			pReg->name,
			data
		);
	}
#endif

	pReg=pOldReg;
}

void
K2writeOffset(UINT section, RtAddress _reg, UINT offset, UINT data)
{
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting;
	struct RegisterDesc* pOldReg=pReg;
	ASSERT(reg<NUM_RtAddress);
	pReg = &datamap[reg];
	ASSERT(offset<pReg->size);

	if (pReg->bitfield)
		KmodifyWrite(section,pReg->address+(offset<<DB_TO_PCI_ADDR),pReg->mask,data<<(pReg->lsb));
	else
		Kwrite(section,pReg->address+(offset<<DB_TO_PCI_ADDR),data);

#ifdef OLD_DEBUG
	if (g_kwriteTrace)
	{
		/* example: read OMNI0:history_ram+3 = 0x15330 */
		printf("write %s:%s+%d = 0x%X\n",
			RtGetSectionName(section),
			pReg->name,
			offset,
			data
		);
	}
#endif

	pReg=pOldReg;
}

/*
 * K2burstwrite
 */
void 
K2burstwrite(UINT section, RtAddress _reg, UINT offset, UINT nElements, UINT* pData)
{
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting;
	int i;
	struct RegisterDesc* pOldReg=pReg;

	ASSERT(RtSectionCheck(section));
	ASSERT(reg<NUM_RtAddress);
	pReg = &datamap[reg];
	ASSERT(offset+nElements<=pReg->size);

	/*
	 * Short sequences or registers which don't support burst write
	 * default back to K2writeOffset.
	 */
	if (nElements<2 || pReg->noburstwrite)
	{
		for (i=0; i<nElements; i++)
			K2writeOffset(section,_reg,offset+i,pData[i]);
		pReg=pOldReg;
		return;
	}

	/*
	 * Workaround for Omni 2p5 write enable glitch:
	 * If writing to the omni and the active vpin enables one or more
	 * channels then a read must be done the write. If the address being written 
	 * is a central register a read is needed before the burst. For channel
	 * registers a read is needed before each write. This makes a burst
	 * impossible.
	 */
	if (g_rwi_chnls_active && RtIsOmniSection(section))
	{
		if (pReg->chnl)
		{
			for (i=0; i<nElements; i++)
				K2writeOffset(section,_reg,offset+i,pData[i]);
			pReg=pOldReg;
			return;
		}
		else
		{
			/* read before the burst */
			K2dummyReadOffset(section,_reg,offset);
		}
	}

        Cmd_BurstWrite(section, pReg->address+(offset<<DB_TO_PCI_ADDR), nElements, pData, gInstInfo);

#if 0 
	/*
	 * Tester Mapped
	 */
	if (g_tester_mapped)
	{
		volatile UINT* pci_address;
		pci_address = KALOS_ADDRESS[section] + pReg->address + offset;
		if (g_bif_burst_wren)
			DMABurst(pci_address,(volatile UINT*)pData,nElements,0);
		else
			bcopyLongs((char*)pData,(char*)pci_address,nElements);
#ifdef OLD_DEBUG
		if (g_kwriteTrace)
			goto trace;
#endif
		pReg=pOldReg;
		return;
	}

	/*
	 * Network simulation
	 */

	while (g_sim_socket!=ERROR)
	{
		int nElemSent=0;
		int nElemLeft=nElements;
		int blkSize=MAX_KSIM_BURST;
		struct acc_command cmd;

		if (setup_ksim_cmd(&cmd,section,CMD_BURSTWRITE)==FALSE)
			break;

		while (nElemLeft>0)
		{
			if (nElemLeft<MAX_KSIM_BURST)
				blkSize=nElemLeft;
			cmd.offset = pReg->address + offset + nElemSent;
			cmd.data=blkSize;
			if (send(g_sim_socket,(char*)&cmd,sizeof(cmd),0)==ERROR)
			{
				printf("send failed\n");
				cleanup_sim();
				break;
			}
			if (send(g_sim_socket,(char*)(pData+nElemSent),blkSize*sizeof(pData[0]),0)==ERROR)
			{
				printf("send failed\n");
				cleanup_sim();
				break;
			}
			nElemSent+=blkSize;
			nElemLeft-=blkSize;
		}
		if (g_sim_socket!=ERROR)
		{
			if (g_kwriteTrace)
				goto trace;
			pReg=pOldReg;
			return;
		}
	}

	/*
	 * Local Simulation
	 * 
	 * Kwrite is not called as a shortcut because there's no way
	 * to disable the "read-before-write" trace output when
	 * KWrite calls Kread.
	 */
	for (i=0; i<nElements; i++)
	{
		int a_idx;
		int count;
		count = resolveSection(section,pReg->address+offset+i,addrList);
		for (a_idx=0; a_idx<count; a_idx++)
		{
			UINT* simaddr=addrList[a_idx];
			*simaddr = pData[i];   
		}
	}
	if (g_kwriteTrace)
		goto trace;
	pReg=pOldReg;
	return;

trace:
//#ifdef DEBUG
#ifdef NODEBUG
	if (pVectorFile!=NULL)
	{
		vector_log("#BL %d\r\n",nElements);
		for (i=0; i<nElements; i++)
			vector_log_access("bw",section,pReg->address+offset+i,pData[i]);
	}

	if (g_kwriteTrace)
	{
		int i;
		for (i=0; i<nElements; i++)
			printf("burstwrite %s:%s+%d = 0x%X\n",
				RtGetSectionName(section), 
				pReg->name,
				offset+i,
				pData[i]
			);
	}
#endif
#endif

	pReg=pOldReg;
}

UINT
K2maskRead(UINT section, RtAddress reg, UINT mask)
{
	return K2read(section,reg)&mask;
}
/*
 *  KmodifyWrite - read modify write with a mask
 */

void 
KmodifyWrite(UINT section, UINT offset, UINT mask, UINT data)
{
	volatile UINT* address;  /* address to access */
	UINT wrval=0;            /* data written */
	int count;
	int i;

	/*
	 * Get the tester address
	 */
	ASSERT(RtSectionCheck(section));
	address = KALOS_ADDRESS[section] + offset;

	Cmd_RMWrite(section, offset, mask, &data, gInstInfo);
	return;
}

#endif

/*******************************************************************
 *
 * Kread/Kwrite Primitives
 * Availability: target, NT
 */

/*
 * Read a hardware image stored in CPU memory
 */

UINT
K2memread(void* pData, RtAddress _reg)
{
	UINT value;
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting;
	struct RegisterDesc* pReg;

	ASSERT(reg<NUM_RtAddress);
	pReg = &datamap[reg];
	value = *((UINT*)pData+pReg->memoffset);
	if (pReg->bitfield)
		value = (value&(pReg->mask)) >> (pReg->lsb);
	else
		/* ze'ev may want this mask omitted */
		value = value&(pReg->mask);

	return value;
}


/*
 * Write a hardware image stored in CPU memory
 */

void
K2memwrite(void* pData, RtAddress _reg, uintptr_t value)		// 32_to_64_porting
{
	uintptr_t reg = reinterpret_cast<uintptr_t>(_reg);	// 32_to_64_porting;
	struct RegisterDesc* pReg;
	UINT* address;

	ASSERT(reg<NUM_RtAddress);
	pReg = &datamap[reg];
	address = (UINT*)pData + pReg->memoffset;
	if (pReg->bitfield)
		*address = (*address & ~pReg->mask) | ((((UINT)value)<<pReg->lsb) & pReg->mask);	// 32_to_64_porting
	else
		*address = (UINT)value;
}


#if Kalos_Tester

/*******************************************************************
 *
 * EMU Ram Read/Write
 * Availability: target
 *
 */

enum { E_NO_SEL=0xFF };
//##ModelId=3FCF75B90040
typedef struct
{
	RtAddress addr_min;
	RtAddress addr_max;
	RtAddress wr_data;
	RtAddress rd_data;
	RtAddress min_latch;
	BYTE sel;
} ram_info;

static ram_info reg[N_EMU_RAM_TYPE] =
{
	/* SRAM 0 */
	{
		R_MC_SM_ADD_MIN,
		R_MC_SM_ADD_MAX,
		R_MC_SM_WR_DAT, 
		R_MC_SM_RD_DAT,  
		R_MC_SM_ADD_MIN_LD,
		0
	},
	/* SRAM 1 */
	{ 
		R_MC_SM_ADD_MIN,
		R_MC_SM_ADD_MAX,
		R_MC_SM_WR_DAT, 
		R_MC_SM_RD_DAT,  
		R_MC_SM_ADD_MIN_LD,
		1
	},
#if 0 // Lisa: MC_SM_SEL has only 1 bit in Diamond.  9/10/2004
	/* SRAM (ALL) */
	{ 
		R_MC_SM_ADD_MIN,
		R_MC_SM_ADD_MAX,
		R_MC_SM_WR_DAT, 
		R_MC_SM_RD_DAT,  
		R_MC_SM_ADD_MIN_LD,
		3
	},
#endif
	/* DRAM */
	{
		R_MC_DM_ADD_MIN,
		R_MC_DM_ADD_MAX,
		R_MC_DM_WR_DAT, 
		R_MC_DM_RD_DAT,  
		R_MC_DM_ADD_MIN_LD,
		E_NO_SEL
	}
};

enum
{
	BA_NONE=0,
	BA_READ=1,
	BA_WRITE=2
};
static int lastDramOp=BA_NONE;

/*
 * Globals for resolve_section to use to detect access to
 * an EMU ram. For standard simulation the EMU rams are given
 * their own shadow ram. In all simulation modes the Kread/Kwrte
 * functions are not expected to be re-entrant so use of globals 
 * is ok. In hardware mode the functions are re-entrant.
 */
//static BOOL bEmuRamAccess=FALSE;
//static BOOL bCombinedMode=FALSE;
//static UINT emuBlockStart=0;
static EmuRamId emuRamId;

#endif



#if 0  // Lisa  9/17/2004
#if Kalos_Tester

/*******************************************************************
 *
 * TESTER ADDRESS SIMULATION
 * Availability: target
 *
 */

/*
 * Simulation method #1: 
 * Each section is assigned a small region of memory. 
 * Addresses wrap when the section's offset exceeds its allocated
 * space. Used for address regions too large to practically 
 * simulate (PG srams, and other memory)
 *
 * Simulation method #2:
 * A block of memory equal in size to the piece of hardware
 * being simulation is allocated on the heap. This consumes
 * several megabytes of DRAM so the allocation occurs only
 * when simulation mode is enabled.
 */

/*
 * runtime (hw exists) flag. The first meaningful assignment
 * is done in rt_boot
 */
/* lisa: Moved it to the top of the file. 2/3/04
int g_tester_mapped=FALSE;
*/

/*
 * Description of the simulation buffers
 */
//##ModelId=3FCF75BB038C
typedef struct
{
	UINT* pBuf;
	UINT size;   /* in UINTs (not bytes */
} t_simbufDesc;

/* Kread/Kwrite */
// cko change form NULL to 0
static t_simbufDesc OM0sim  = { 0, 172032 };  /* 0x22000 central + 0x8000 channel */
static t_simbufDesc OM1sim  = { 0, 16384 };   /* 0x22000 central + 0x8000 channel */
static t_simbufDesc EMU0sim = { 0, 16384 };
static t_simbufDesc EMU1sim = { 0, 16384 };
static t_simbufDesc ANC0sim = { 0, 1081392 };
static t_simbufDesc ANC1sim = { 0, 16384 };
static t_simbufDesc ABCsim  = { 0,  1280 };
static t_simbufDesc MEMsim  = { 0,   512 };

/* KEmuRead/KEmuWrite */
static t_simbufDesc EMU0_SRAM0_sim = { 0, S_SIM_EMU_SRAM*EMU_RAM_NELEM };
static t_simbufDesc EMU0_SRAM1_sim = { 0, S_SIM_EMU_SRAM*EMU_RAM_NELEM };
static t_simbufDesc EMU1_SRAM0_sim = { 0, S_SIM_EMU_SRAM*EMU_RAM_NELEM };
static t_simbufDesc EMU1_SRAM1_sim = { 0, S_SIM_EMU_SRAM*EMU_RAM_NELEM };
static t_simbufDesc EMU0_DRAM_sim  = { 0, S_SIM_EMU_DRAM*EMU_RAM_NELEM };
static t_simbufDesc EMU1_DRAM_sim  = { 0, S_SIM_EMU_DRAM*EMU_RAM_NELEM };

t_simbufDesc* emu0Desc[N_EMU_RAM_TYPE] = 
{
	&EMU0_SRAM0_sim, 
	&EMU0_SRAM1_sim, 
	&EMU0_SRAM0_sim, 
	&EMU0_DRAM_sim 
};
t_simbufDesc* emu1Desc[N_EMU_RAM_TYPE] = 
{
	&EMU1_SRAM0_sim, 
	&EMU1_SRAM1_sim, 
	&EMU1_SRAM0_sim, 
	&EMU1_DRAM_sim 
};

/* Table of pointers for dynamic buffer allocation/deallocation */
static t_simbufDesc* dynSimTable[] =
{
	&OM0sim,	&OM1sim,	&EMU0sim,	&EMU1sim,	&ANC0sim, &ANC1sim,
	&ABCsim,    &MEMsim,
	&EMU0_SRAM0_sim,        &EMU0_SRAM1_sim,        &EMU0_DRAM_sim,
	&EMU1_SRAM0_sim,        &EMU1_SRAM1_sim,        &EMU1_DRAM_sim,
	/* NULL terminated */
	0	
};

void
DumpSimTable()
{
	printf("OM0sim: addr=0x%08X  size=%d\n", (UINT)OM0sim.pBuf, OM0sim.size);
	printf("OM1sim: addr=0x%08X  size=%d\n", (UINT)OM1sim.pBuf, OM1sim.size);
	printf("EMU0sim: addr=0x%08X  size=%d\n",(UINT)EMU0sim.pBuf,EMU0sim.size);
	printf("EMU1sim: addr=0x%08X  size=%d\n",(UINT)EMU1sim.pBuf,EMU1sim.size);
	printf("ANC0sim: addr=0x%08X  size=%d\n",(UINT)ANC0sim.pBuf,ANC0sim.size);
	printf("ANC1sim: addr=0x%08X  size=%d\n",(UINT)ANC1sim.pBuf,ANC1sim.size);
	printf("ABCsim: addr=0x%08X  size=%d\n", (UINT)ABCsim.pBuf, ABCsim.size);
	printf("MEMsim: addr=0x%08X  size=%d\n", (UINT)MEMsim.pBuf, MEMsim.size);

	printf("EMU0_SRAM0_sim: addr=0x%08X  size=%d\n",(UINT)EMU0_SRAM0_sim.pBuf,EMU0_SRAM0_sim.size);
	printf("EMU0_SRAM1_sim: addr=0x%08X  size=%d\n",(UINT)EMU0_SRAM1_sim.pBuf,EMU0_SRAM1_sim.size);
	printf("EMU0_DRAM_sim: addr=0x%08X  size=%d\n", (UINT)EMU0_DRAM_sim.pBuf, EMU0_DRAM_sim.size);
	printf("EMU1_SRAM0_sim: addr=0x%08X  size=%d\n",(UINT)EMU1_SRAM0_sim.pBuf,EMU1_SRAM0_sim.size);
	printf("EMU1_SRAM1_sim: addr=0x%08X  size=%d\n",(UINT)EMU1_SRAM1_sim.pBuf,EMU1_SRAM1_sim.size);
	printf("EMU1_DRAM_sim: addr=0x%08X  size=%d\n", (UINT)EMU1_DRAM_sim.pBuf, EMU1_DRAM_sim.size);
}

/* Trace enables for register write and read */
int g_kwriteTrace=FALSE;
int g_kreadTrace=FALSE;
 
STATUS
rt_rwi_set_trace(BOOL bEnable)
{
  g_kwriteTrace = bEnable!=0;
  g_kreadTrace = bEnable!=0;
  return OK;
}
 
/*
 * The following table programs the simulation behavior.
 */
//##ModelId=3FCF75BB0314
struct s_simsectMap
{
    //##ModelId=3FCF75D002BB
	t_simbufDesc* stdRam;
    //##ModelId=3FCF75D00301
	t_simbufDesc** exRam;
};

// cko replace NULL to 0
struct s_simsectMap simInfo[K_NUMSECTIONS] =
{
	{ &OM0sim,  0},  /* OMNI0     */
	{ &OM1sim,  0},  /* OMNI1     */
	{ &OM0sim,  0},  /* OMNI2     */
	{ &OM1sim,  0},  /* OMNI3     */
	{ &OM0sim,  0},  /* OMNI4     */
	{ &OM1sim,  0},  /* OMNI5     */
	{ &OM0sim,  0},  /* OMNI6     */
	{ &OM1sim,  0},  /* OMNI7     */
	{ &OM0sim,  0},  /* OMNI8     */
	{ &OM1sim,  0},  /* OMNI9     */
	{ &OM0sim,  0},  /* OMNI10    */
	{ &OM1sim,  0},  /* OMNI11    */
	{ &OM0sim,  0},  /* OMNI12    */
	{ &OM1sim,  0},  /* OMNI13    */
	{ &OM0sim,  0},  /* OMNI14    */
	{ &OM1sim,  0},  /* OMNI15    */
	{ &OM0sim,  0},  /* OMNI16    */
	{ &OM1sim,  0},  /* OMNI17    */

	{ &EMU0sim, emu0Desc }, /* EMU0      */
	{ &EMU1sim, emu1Desc }, /* EMU1      */
	{ &EMU0sim, emu0Desc }, /* EMU2      */
	{ &EMU1sim, emu1Desc }, /* EMU3      */
	{ &EMU0sim, emu0Desc }, /* EMU4      */
	{ &EMU1sim, emu1Desc }, /* EMU5      */
	{ &EMU0sim, emu0Desc }, /* EMU6      */
	{ &EMU1sim, emu1Desc }, /* EMU7      */
	{ &EMU0sim, emu0Desc }, /* EMU8      */
	{ &EMU1sim, emu1Desc }, /* EMU9      */
	{ &EMU0sim, emu0Desc }, /* EMU10     */
	{ &EMU1sim, emu1Desc }, /* EMU11     */
	{ &EMU0sim, emu0Desc }, /* EMU12     */
	{ &EMU1sim, emu1Desc }, /* EMU13     */
	{ &EMU0sim, emu0Desc }, /* EMU14     */
	{ &EMU1sim, emu1Desc }, /* EMU15     */
	{ &EMU0sim, emu0Desc }, /* EMU16     */
	{ &EMU1sim, emu1Desc }, /* EMU17     */

 	{ &ANC0sim, 0}, /* ANC0      */
	{ &ANC1sim, 0}, /* ANC1      */
	{ &ANC0sim, 0}, /* ANC2      */
	{ &ANC1sim, 0}, /* ANC3      */
	{ &ANC0sim, 0}, /* ANC4      */
	{ &ANC1sim, 0}, /* ANC5      */
	{ &ANC0sim, 0}, /* ANC6      */
	{ &ANC1sim, 0}, /* ANC7      */
	{ &ANC0sim, 0}, /* ANC8      */
	{ &ANC1sim, 0}, /* ANC9      */
	{ &ANC0sim, 0}, /* ANC10     */
	{ &ANC1sim, 0}, /* ANC11     */
	{ &ANC0sim, 0}, /* ANC12     */
	{ &ANC1sim, 0}, /* ANC13     */
	{ &ANC0sim, 0}, /* ANC14     */
	{ &ANC1sim, 0}, /* ANC15     */
	{ &ANC0sim, 0}, /* ANC16     */
	{ &ANC1sim, 0}, /* ANC17     */

	{ &ABCsim,  0},  /* BIF0      */
	{ &ABCsim,  0},  /* BIF1      */
	{ &ABCsim,  0},  /* BIF2      */
	{ &ABCsim,  0},  /* BIF3      */
	{ &ABCsim,  0},  /* BIF4      */
	{ &ABCsim,  0},  /* BIF5      */
	{ &ABCsim,  0},  /* BIF6      */
	{ &ABCsim,  0},  /* BIF7      */
	{ &ABCsim,  0},  /* BIF8      */
	{ &ABCsim,  0},  /* BIF9      */
	{ &ABCsim,  0},  /* BIF10     */
	{ &ABCsim,  0},  /* BIF11     */
	{ &ABCsim,  0},  /* BIF12     */
	{ &ABCsim,  0},  /* BIF13     */
	{ &ABCsim,  0},  /* BIF14     */
	{ &ABCsim,  0},  /* BIF15     */
	{ &ABCsim,  0},  /* BIF16     */
	{ &ABCsim,  0},  /* BIF17     */

	{ 0,     0},  /* OMNI      */
	{ 0,     0},  /* EMU       */
	{ 0,     0},  /* ANC       */
	{ 0,     0},  /* BIF       */
	{ 0,     0},  /* ASICS     */
	{ 0,     0},  /* OMNI_MCAST*/
	{ 0,     0},  /* EMU_MCAST */
	{ 0,     0},  /* ANC_MCAST */
	{ 0,     0},  /* BIF_MCAST */

	{ &ANC0sim, 0},  /* K_ANC_M   */
	{ &ANC1sim, 0},  /* K_ANC_S   */
	{ &OM0sim,  0},  /* SYSMON    */
	{ &MEMsim,  0},  /* GLOBAL    */
};

/*
 * This function takes a section and returns a list of addresses
 * in the simulation memory to access. The function returns
 * the number of items it has written into "addr".
 */

static int
resolveSection(unsigned section, unsigned offset, UINT** addr)
{
	int total=0; 
	int i=0;

	switch (section)
	{
	case ASICS:
		total += resolveSection(OMNI,offset,addr+total);
		total += resolveSection(MCFPGA,offset,addr+total);
		total += resolveSection(IC,offset,addr+total);
		break;

	case OMNI:
		for (i=0; i<n_omni; i++)
			total += resolveSection(OMNI0+i,offset,addr+total);
		break;

	case MCFPGA:
		for (i=0; i<n_emu; i++)
			total += resolveSection(MCFPGA0+i,offset,addr+total);
		break;

	case IC:
		for (i=0; i<n_omni; i++)
			total += resolveSection(IC0+i,offset,addr+total);
		break;

	case BIF:
		for (i=0; i<n_omni; i++)
			total += resolveSection(BIF0+i,offset,addr+total);
		break;

	/*
	 * Multicast not supported in standard simulation
	 * or in verilog simulation without BIF. Only supported
	 * in verilog simulation WITH BIF.
	 */
	case OMNI_MCAST:
	case MCFPGA_MCAST:
	case IC_MCAST:
	case BIF_MCAST:
		break;

	default:
		/*
		 * gls 3/30/04
		 */
		{
#if 0
			t_simbufDesc* pBufDesc;
			if (bEmuRamAccess==FALSE)
			{
				/* 
				 * standard shadow ram
				 *
				 * The omni address space is too big for simulation
				 * using ram, but it has a big hole in it above 0x22000.
				 * Adjust the offset to move the channel space (>0x100000)
				 * into the hole.
				 */
				if (RtGetBroadSection(section)==OMNI)
				{
					if (offset>=0x100000)
						offset -= 0x100000-0x22000;
				}
				pBufDesc=simInfo[section].stdRam;
				ASSERT(pBufDesc);
				ASSERT(pBufDesc->pBuf);
				offset %= pBufDesc->size;
				*addr++ = pBufDesc->pBuf + offset;
				total++;
			}
			else
			{
				/* EMU Extended ram */
				if (!bCombinedMode || emuRamId==EMU_DRAM)
				{
					/* Independant - selection based on emuRamId */
					ASSERT((unsigned)emuRamId<N_EMU_RAM_TYPE);
					pBufDesc=simInfo[section].exRam[emuRamId];
					ASSERT(pBufDesc);
					ASSERT(pBufDesc->pBuf);
					ASSERT(pReg);
					offset -= pReg->address;
					offset += emuBlockStart;
					offset %= pBufDesc->size;
					*addr++ = pBufDesc->pBuf+offset;
					total++;
				}
				else
				{
					/* Combined mode - sram selection based on address */
					UINT size;
					t_simbufDesc** rams;
					ASSERT((unsigned)emuRamId<N_EMU_RAM_TYPE);
					ASSERT(pReg);
					rams = simInfo[section].exRam;
					ASSERT(rams);
					ASSERT(rams[EMU_SRAM0]);
					ASSERT(rams[EMU_SRAM1]);
					size=rams[EMU_SRAM0]->size;
					size+=rams[EMU_SRAM1]->size;
					offset -= pReg->address;
					offset += emuBlockStart;
					offset %= size;
					if (offset<rams[EMU_SRAM0]->size)
						pBufDesc=rams[EMU_SRAM0];
					else
					{
						pBufDesc=rams[EMU_SRAM1];
						offset -= rams[EMU_SRAM0]->size;
					}
					ASSERT(pBufDesc->pBuf);
					*addr++ = pBufDesc->pBuf+offset;
					total++;
				}
			}
#endif
			break;
		}
	}

	return total;
}

#endif

#if Kalos_Tester

/*******************************************************************
 *
 * KSIM Support
 * Availability: target
 *
 */

//##ModelId=3FCF75BB01A2
typedef struct
{
	char* name;
	UINT spe_sect;
	UINT vlg_slice;
	UINT vlg_type;
	UINT vlg_id;
} s_ksim_map;

static s_ksim_map ksim_map[K_NUMSECTIONS] =
{
	{ "OMNI0",    OMNI0,     V_SLICE_ID_1,   V_ASIC_OMNI,   V_ASIC_ID_1   },
    { "OMNI1",    OMNI1,     V_SLICE_ID_2,   V_ASIC_OMNI,   V_ASIC_ID_1   },
	{ "OMNI2",    OMNI2,     V_SLICE_ID_3,   V_ASIC_OMNI,   V_ASIC_ID_1   },
    { "OMNI3",    OMNI3,     V_SLICE_ID_4,   V_ASIC_OMNI,   V_ASIC_ID_1   },
	{ "OMNI4",    OMNI4,     V_SLICE_ID_5,   V_ASIC_OMNI,   V_ASIC_ID_1   },
    { "OMNI5",    OMNI5,     V_SLICE_ID_6,   V_ASIC_OMNI,   V_ASIC_ID_1   },
	{ "OMNI6",    OMNI6,     V_SLICE_ID_7,   V_ASIC_OMNI,   V_ASIC_ID_1   },
    { "OMNI7",    OMNI7,     V_SLICE_ID_8,   V_ASIC_OMNI,   V_ASIC_ID_1   },
	{ "OMNI8",    OMNI8,     V_SLICE_ID_9,   V_ASIC_OMNI,   V_ASIC_ID_1   },
    { "OMNI9",    OMNI9,     V_SLICE_ID_10,  V_ASIC_OMNI,   V_ASIC_ID_1   },
	{ "OMNI10",   OMNI10,    V_SLICE_ID_11,  V_ASIC_OMNI,   V_ASIC_ID_1   },
    { "OMNI11",   OMNI11,    V_SLICE_ID_12,  V_ASIC_OMNI,   V_ASIC_ID_1   },
	{ "OMNI12",   OMNI12,    V_SLICE_ID_13,  V_ASIC_OMNI,   V_ASIC_ID_1   },
    { "OMNI13",   OMNI13,    V_SLICE_ID_14,  V_ASIC_OMNI,   V_ASIC_ID_1   },
	{ "OMNI14",   OMNI14,    V_SLICE_ID_15,  V_ASIC_OMNI,   V_ASIC_ID_1   },
    { "OMNI15",   OMNI15,    V_SLICE_ID_16,  V_ASIC_OMNI,   V_ASIC_ID_1   },
    { "OMNI16",   OMNI16,    V_SLICE_ID_17,  V_ASIC_OMNI,   V_ASIC_ID_1   },
    { "OMNI17",   OMNI17,    V_SLICE_ID_18,  V_ASIC_OMNI,   V_ASIC_ID_1   },

	{ "MCFPGA0",     MCFPGA0,      V_SLICE_ID_1,   V_ASIC_MCFPGA,    V_ASIC_ID_1   },
    { "MCFPGA1",     MCFPGA1,      V_SLICE_ID_2,   V_ASIC_MCFPGA,    V_ASIC_ID_1   },
	{ "MCFPGA2",     MCFPGA2,      V_SLICE_ID_3,   V_ASIC_MCFPGA,    V_ASIC_ID_1   },
    { "MCFPGA3",     MCFPGA3,      V_SLICE_ID_4,   V_ASIC_MCFPGA,    V_ASIC_ID_1   },
	{ "MCFPGA4",     MCFPGA4,      V_SLICE_ID_5,   V_ASIC_MCFPGA,    V_ASIC_ID_1   },
    { "MCFPGA5",     MCFPGA5,      V_SLICE_ID_6,   V_ASIC_MCFPGA,    V_ASIC_ID_1   },
	{ "MCFPGA6",     MCFPGA6,      V_SLICE_ID_7,   V_ASIC_MCFPGA,    V_ASIC_ID_1   },
    { "MCFPGA7",     MCFPGA7,      V_SLICE_ID_8,   V_ASIC_MCFPGA,    V_ASIC_ID_1   },
	{ "MCFPGA8",     MCFPGA8,      V_SLICE_ID_9,   V_ASIC_MCFPGA,    V_ASIC_ID_1   },
    { "MCFPGA9",     MCFPGA9,      V_SLICE_ID_10,  V_ASIC_MCFPGA,    V_ASIC_ID_1   },
	{ "MCFPGA10",    MCFPGA10,     V_SLICE_ID_11,  V_ASIC_MCFPGA,    V_ASIC_ID_1   },
    { "MCFPGA11",    MCFPGA11,     V_SLICE_ID_12,  V_ASIC_MCFPGA,    V_ASIC_ID_1   },
	{ "MCFPGA12",    MCFPGA12,     V_SLICE_ID_13,  V_ASIC_MCFPGA,    V_ASIC_ID_1   },
    { "MCFPGA13",    MCFPGA13,     V_SLICE_ID_14,  V_ASIC_MCFPGA,    V_ASIC_ID_1   },
	{ "MCFPGA14",    MCFPGA14,     V_SLICE_ID_15,  V_ASIC_MCFPGA,    V_ASIC_ID_1   },
    { "MCFPGA15",    MCFPGA15,     V_SLICE_ID_16,  V_ASIC_MCFPGA,    V_ASIC_ID_1   },
    { "MCFPGA16",    MCFPGA16,     V_SLICE_ID_17,  V_ASIC_MCFPGA,    V_ASIC_ID_1   },
    { "MCFPGA17",    MCFPGA17,     V_SLICE_ID_18,  V_ASIC_MCFPGA,    V_ASIC_ID_1   },

	{ "IC0",     IC0,      V_SLICE_ID_1,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "IC1",     IC1,      V_SLICE_ID_2,   V_ASIC_NA,     V_ASIC_ID_1   },
	{ "IC2",     IC2,      V_SLICE_ID_3,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "IC3",     IC3,      V_SLICE_ID_4,   V_ASIC_NA,     V_ASIC_ID_1   },
	{ "IC4",     IC4,      V_SLICE_ID_5,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "IC5",     IC5,      V_SLICE_ID_6,   V_ASIC_NA,     V_ASIC_ID_1   },
	{ "IC6",     IC6,      V_SLICE_ID_7,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "IC7",     IC7,      V_SLICE_ID_8,   V_ASIC_NA,     V_ASIC_ID_1   },
	{ "IC8",     IC8,      V_SLICE_ID_9,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "IC9",     IC9,      V_SLICE_ID_10,  V_ASIC_NA,     V_ASIC_ID_1   },
	{ "IC10",    IC10,     V_SLICE_ID_11,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "IC11",    IC11,     V_SLICE_ID_12,  V_ASIC_NA,     V_ASIC_ID_1   },
	{ "IC12",    IC12,     V_SLICE_ID_13,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "IC13",    IC13,     V_SLICE_ID_14,  V_ASIC_NA,     V_ASIC_ID_1   },
	{ "IC14",    IC14,     V_SLICE_ID_15,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "IC15",    IC15,     V_SLICE_ID_16,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "IC16",    IC16,     V_SLICE_ID_17,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "IC17",    IC17,     V_SLICE_ID_17,  V_ASIC_NA,     V_ASIC_ID_1   },

    { "BIF0",     BIF0,      V_SLICE_ID_1,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF1",     BIF1,      V_SLICE_ID_2,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF2",     BIF2,      V_SLICE_ID_3,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF3",     BIF3,      V_SLICE_ID_4,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF4",     BIF4,      V_SLICE_ID_5,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF5",     BIF5,      V_SLICE_ID_6,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF6",     BIF6,      V_SLICE_ID_7,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF7",     BIF7,      V_SLICE_ID_8,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF8",     BIF8,      V_SLICE_ID_9,   V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF9",     BIF9,      V_SLICE_ID_10,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF10",    BIF10,     V_SLICE_ID_11,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF11",    BIF11,     V_SLICE_ID_12,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF12",    BIF12,     V_SLICE_ID_13,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF13",    BIF13,     V_SLICE_ID_14,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF14",    BIF14,     V_SLICE_ID_15,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF15",    BIF15,     V_SLICE_ID_16,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF16",    BIF16,     V_SLICE_ID_17,  V_ASIC_NA,     V_ASIC_ID_1   },
    { "BIF17",    BIF17,     V_SLICE_ID_18,  V_ASIC_NA,     V_ASIC_ID_1   },

	{ "OMNI",     OMNI,      V_SLICE_ID_ALL, V_ASIC_OMNI,   V_ASIC_ID_ALL },
    { "MCFPGA",      MCFPGA,       V_SLICE_ID_ALL, V_ASIC_MCFPGA,    V_ASIC_ID_ALL },
    { "IC",      IC,       V_SLICE_ID_ALL, V_ASIC_NA,     V_ASIC_ID_ALL },
    { "BIF",      BIF,       V_SLICE_ID_ALL, V_ASIC_NA,     V_ASIC_ID_ALL },
    { "ASICS",    ASICS,     V_SLICE_ID_ALL, V_ASIC_ALL,    V_ASIC_ID_ALL },

	{ "OMNI_MCAST", OMNI_MCAST, V_SLICE_ID_MCAST, V_ASIC_OMNI, V_ASIC_ID_ALL },
    { "MCFPGA_MCAST",  MCFPGA_MCAST,  V_SLICE_ID_MCAST, V_ASIC_MCFPGA,  V_ASIC_ID_ALL },
    { "IC_MCAST",  IC_MCAST,  V_SLICE_ID_MCAST, V_ASIC_NA,   V_ASIC_ID_ALL },
    { "BIF_MCAST",  BIF_MCAST,  V_SLICE_ID_MCAST, V_ASIC_NA,   V_ASIC_ID_ALL },

	/* Kalos 96 Compatibility */
    { "K_IC_M",  K_IC_M,   0,              V_ASIC_NA,     0             },
    { "K_IC_S",  K_IC_S,   0,              V_ASIC_NA,     0             },
    { "K_SYSMON", K_SYSMON,  0,              V_ASIC_NA,     0             },
    { "K_GLOBAL", K_GLOBAL,  0,              V_ASIC_NA,     0             }
};

/*
 * This function primarily maps the section number to the
 * verilog slice/type/id codes. It also initializes all the
 * values of acc_command to defined values.
 *
 * The function returns FALSE if the section is not supported
 * by ksim, TRUE otherwise.
 */
static BOOL
setup_ksim_cmd(struct acc_command* pCmd, UINT section, UINT cmd)
{
	pCmd->hdr.length=sizeof(*pCmd)-sizeof(pCmd->hdr);
	pCmd->hdr.command=cmd;
	pCmd->offset=0;
	pCmd->data=0;
	pCmd->mask=0;

	ASSERT(RtSectionCheck(section));
	if (ksim_map[section].vlg_type==V_ASIC_NA)
		return FALSE;
	pCmd->slice=ksim_map[section].vlg_slice;
	pCmd->asic_type=ksim_map[section].vlg_type;
	pCmd->asic_id=ksim_map[section].vlg_id;
	return TRUE;
}

/*
 * Update the KSIM section map whenever the system configuration changes
 */
/*
void
UpdateKsimMap()
{
	UINT type, s;
	UINT slice_id;

	// BIF
	if (CfgGetSysInfo(CFG_KSIMBIF))
		type=V_ASIC_BIF;
	else
		type=V_ASIC_NA;
	for (s=BIF0; s<=BIF17; s++)
		ksim_map[s].vlg_type=type;
	ksim_map[BIF].vlg_type=type;
	ksim_map[BIF_MCAST].vlg_type=type;

	// ANC
	if (CfgGetSysInfo(CFG_KSIMANC))
		type=V_ASIC_ANC;
	else
		type=V_ASIC_NA;
	for (s=ANC0; s<=ANC17; s++)
		ksim_map[s].vlg_type=type;
	ksim_map[ANC].vlg_type=type;
	ksim_map[ANC_MCAST].vlg_type=type;

	// Broadcast sections. There may be 2 omnis simulated
	// but the current mode is X1. To mimic a 1 omni simulation
	// make the broadcast sections only access omni 0.
	if (n_omni==1 && CfgGetSysInfo(CFG_KSIMOMNICOUNT)>1 && CfgGetSysInfo(CFG_KSIMETXCOUNT)==1)
		slice_id=V_SLICE_ID_1;
	else
		slice_id=V_SLICE_ID_ALL;
	ksim_map[OMNI].vlg_slice=slice_id;
	ksim_map[EMU].vlg_slice=slice_id;
	ksim_map[ANC].vlg_slice=slice_id;
	ksim_map[BIF].vlg_slice=slice_id;
	ksim_map[ASICS].vlg_slice=slice_id;
}
*/
#endif

#if Kalos_Tester

/*******************************************************************
 *
 * Test Vector Generation
 * Availability: target
 *
 */

static char vector_basename[256];
static char vector_filename[256];
static int vector_sfx=0;
static BOOL vector_open_instance(const char* basename, int version);

#define VECTOR_MAX_FILESIZE 1048576

/* cko
void
vector_log_access(const char* type, UINT section, UINT offset, UINT value)
{
	vector_log("%s %s %X %X\r\n",type,RtGetSectionName(section),
		offset, value);
}
*/

/* cko
void 
vector_log(const char* fmt, ...)
{
	long pos;
	va_list vaList;

	if (pVectorFile==NULL)
		return;

	va_start(vaList, fmt);
	pos = ftell(pVectorFile);
	if (pos>VECTOR_MAX_FILESIZE)
	{
		if (vector_open_instance(vector_basename,vector_sfx++)==FALSE)
			return;
	}
	vfprintf(pVectorFile,fmt,vaList);
	va_end(vaList);
}
*/

/* cko
BOOL
vector_open(const char* basename)
{
	if (vector_close()==FALSE)
		return FALSE;

	ASSERT(basename!=NULL && basename[0]!='\0');
	strcpy(vector_basename,basename);
	vector_sfx=0;

	return vector_open_instance(vector_basename,vector_sfx++);
}
*/

/* cko
BOOL
vector_open_instance(const char* basename, int version)
{
	if (vector_close()==FALSE)
		return FALSE;

	sprintf(vector_filename,"%s%03d.txt",basename,version);
	pVectorFile = fopen(vector_filename,"wb");
	if (pVectorFile==NULL)
	{
		printf("vector_open: Failed to open %s\n",vector_filename);
		vector_filename[0]='\0';
		return FALSE;
	}
	return TRUE;
}
*/

/* cko
BOOL
vector_close()
{
	if (pVectorFile==NULL)
		return TRUE;
	if (fclose(pVectorFile)!=0)
	{
		printf("vector_close: can't close %s\n",vector_filename);
		return FALSE;
	}
	pVectorFile=NULL;
	vector_filename[0]='\0';
	return TRUE;
}
*/

//##ModelId=3FCF75BB0075
#endif

#if Kalos_Tester

/*******************************************************************
 *
 * BIF Configuration
 * Availability: target
 *
 */

/*
 * Initialize the BIF to its power up state
 */
/*STATUS
rt_bif_init()
{
	// Configure the multi-slice registers for the current mode.
	//
	// Hardware
	// ========
	// @boot          n_omni=1 this function programs the power up state
	// @testblock     n_omni may be 1, 2, 4, etc. Caldiag will preset the 
	//                slice registers when setting the mode. This code will 
	//                program the master slice to the same codes already in 
	//                hardware.
	//
	// KSIM w/BIF 2-omni
	// =================
	// 1ETX@boot      omni=2. The simulation (bif_init.v) inits the BIF to 
	//                2-slice mode (slice1=slave). This code will reprogram 
	//                the master slice to the same codes already in hardware.
	//                When mode-switching only the slice0 side of the BIF is 
	//                changed. The slave side is disabled in X1 mode by remapping 
	//                the broadcast sections to slice 0 only (i.e. OMNI -> OMNI0) 
	//                (see UpdateKsimMap)
	// 1ETX@testblock n_omni may be 1 or 2. Caldiag will preset slice 0 to
	//                the correct mode. This function will program the same
	//                codes already in hardware. Slice 1 is not changed since
	//                there is no way for the ETX to access the slave side of
	//                the BIF. The slave side is always programmed to slave.
	//                The broadcast sections are remapped to disabled the
	//                slave side when in X1 mode.
	// 2ETX@boot      This is the same as Hardware@boot
	// 2ETX@testblock This is the same as Hardware@testblock
	//
	// KSIM w/o BIF
	// ============
	// This function has no effect
	//
	// Std Simulation
	// ==============
	// This function has no effect
	// 
	rt_bif_set_slice_cfg(n_omni);

	// Disable all interrupts
	K2write(BIF,R_BIF_INTR_EN_REG,0);
	K2write(BIF,R_BIF_LC_INTR_REG,0);

	// Clear the timers - timer4 can't be cleared
	K2write(BIF,R_BIF_TIMER1,0);
	K2write(BIF,R_BIF_TIMER2,0);
	K2write(BIF,R_BIF_TIMER3_RST,0); // value doesn't matter
	K2write(BIF,R_BIF_TIMER4_RNG,0);

	// Disable multi-cast
	K2write(BIF,R_BIF_BCAST_ADDR,V_SLICE_ID_NOMCAST);
	
	return OK;
}
*/
/*
 * Map a slice mode to an array index where the array has one element for
 * each mode. mode is expected to be 1, 2, 4, 8, 16, or 18. The return value
 * is from 0 thru 5 or 0xFF if mode is invalid.
 */
// static UINT
// rt_bif_mode2idx(UINT mode)
// {
//	static BYTE map[] =
//	{
//		/*                                          1   1   1   1   1   1   1   1   1 */
//		/*  0   1   2   3   4   5   6   7   8   9   0   1   2   3   4   5   6   7   8 */
//		   -1,  0,  1, -1,  2, -1, -1, -1,  3, -1, -1, -1, -1, -1, -1, -1,  4, -1,  5
//	};
//	if (mode >= sizeof(map)/sizeof(map[0]))
//		return 0xFF;
//	return map[mode];
//}

/*
 * External function to simply check that num_slices is a valid mode
 */
//int
//rt_bif_validate_mode(UINT num_slices)
//{
//	return rt_bif_mode2idx(num_slices)!=0xFF;
//}

/*
 * Slice Configuration table.
 */

typedef struct 
{
	BYTE k2master[N_SLICE_BPL];
	BYTE master_cfg[N_SLICE_BPL];
	BYTE slave_cfg[N_SLICE_BPL];
	BYTE wr_dly_val[N_SLICE_BPL];
	BYTE rd_dly_val[N_SLICE_BPL];
} s_bif_config_map;

static s_bif_config_map bif_map[] = 
{
	/*
	 * 1 Slice Mode
	 *
     *                                  1  1  1  1  1  1  1  1
	 *    0  1  2  3  4  5  6  7  8  9  0  1  2  3  4  5  6  7
	 *    =====================================================
	 */
	{
		{ 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }, /* K2MASTER   */ 
		{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* MASTER_CFG */
		{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* SLAVE_CFG  */
		{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* WR_DLY_VAL */
		{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* RD_DLY_VAL */

	},

	/*
	 * 2 Slice Mode
	 *
     *                                  1  1  1  1  1  1  1  1
	 *    0  1  2  3  4  5  6  7  8  9  0  1  2  3  4  5  6  7
	 *    =====================================================
	 */
	{
		{ 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0 }, /* K2MASTER   */ 
		{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* MASTER_CFG */
		{ 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1 }, /* SLAVE_CFG  */
		{ 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0 }, /* WR_DLY_VAL */
		{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* RD_DLY_VAL */

	},

	/*
	 * 4 Slice Mode
	 *
     *                                  1  1  1  1  1  1  1  1
	 *    0  1  2  3  4  5  6  7  8  9  0  1  2  3  4  5  6  7
	 *    =====================================================
	 */
	{
		{ 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1 }, /* K2MASTER   */ 
		{ 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0 }, /* MASTER_CFG */
		{ 0, 1, 2, 2, 0, 1, 2, 2, 0, 1, 2, 2, 0, 1, 2, 2, 0, 0 }, /* SLAVE_CFG  */
		{ 3, 2, 0, 0, 3, 2, 0, 0, 3, 2, 0, 0, 3, 2, 0, 0, 0, 0 }, /* WR_DLY_VAL */
		{ 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 0, 0 }, /* RD_DLY_VAL */

	},

	/*
	 * 8 Slice Mode
	 *
     *                                  1  1  1  1  1  1  1  1
	 *    0  1  2  3  4  5  6  7  8  9  0  1  2  3  4  5  6  7
	 *    =====================================================
	 */
	{
		{ 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1 }, /* K2MASTER   */ 
		{ 6, 0, 0, 0, 2, 0, 0, 0, 6, 0, 0, 0, 2, 0, 0, 0, 0, 0 }, /* MASTER_CFG */
		{ 0, 1, 2, 2, 4, 4, 2, 2, 0, 1, 2, 2, 4, 4, 2, 2, 0, 0 }, /* SLAVE_CFG  */
		{ 6, 5, 3, 3, 3, 3, 0, 0, 6, 5, 3, 3, 3, 3, 0, 0, 0, 0 }, /* WR_DLY_VAL */
		{ 4, 5, 3, 3, 3, 3, 0, 0, 4, 5, 3, 3, 3, 3, 0, 0, 0, 0 }, /* RD_DLY_VAL */

	},

	/*
	 * 16 Slice Mode
	 *
     *                                  1  1  1  1  1  1  1  1
	 *    0  1  2  3  4  5  6  7  8  9  0  1  2  3  4  5  6  7
	 *    =====================================================
	 */
	{
		{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1 }, /* K2MASTER   */ 
		{ 7, 0, 0, 0, 3, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* MASTER_CFG */
		{ 0, 1, 2, 2, 4, 4, 2, 2, 2, 2, 2, 2, 4, 4, 4, 4, 0, 0 }, /* SLAVE_CFG  */
		{ 6, 5, 3, 3, 3, 3, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0 }, /* WR_DLY_VAL */
		{ 4, 5, 3, 3, 3, 3, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0 }, /* RD_DLY_VAL */

	},

	/*
	 * 18 Slice Mode
	 *
     *                                  1  1  1  1  1  1  1  1
	 *    0  1  2  3  4  5  6  7  8  9  0  1  2  3  4  5  6  7
	 *    =====================================================
	 */
	{
		{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* K2MASTER   */ 
		{ 7, 0, 4, 0, 3, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* MASTER_CFG */
		{ 0, 1, 2, 2, 4, 4, 2, 2, 2, 2, 2, 2, 4, 4, 4, 4, 4, 4 }, /* SLAVE_CFG  */
		{ 6, 5, 3, 3, 3, 3, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0 }, /* WR_DLY_VAL */
		{ 4, 5, 3, 3, 3, 3, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0 }, /* RD_DLY_VAL */

	},
};

/*
 * Setup the BIF for a slice configuration. To configure for
 * multi-slice mode each tester controller must configure its
 * local BIF. The operation is coordinated by the NT host.
 *
 * num_slices can be 1, 2, 4, 8, 16, or 18.
 */

//STATUS
//rt_bif_set_slice_cfg(UINT num_slices)
//{
//	static char funid[] = "rt_bif_set_slice_cfg";
//	UINT idx;
//	UINT slice;

//	/* Get the outer table index */
//	idx = rt_bif_mode2idx(num_slices);
//	if (idx==0xFF)
//	{
//		printf("RT_ERROR> %s invalid mode %d",funid,num_slices);
//		return ERROR;
//	}

//	/* Get the inner table index */
//	slice = NvmSlice2Offset(TPEGetModuleId());
//	ASSERT(slice<N_SLICE_BPL);

//	/* Program the BIF */
//	K2write(BIF0,R_BIF_CUR_SLICE_ID,TPEGetModuleId()%num_slices);
//	K2write(BIF0,R_BIF_K2MASTER,bif_map[idx].k2master[slice]);
//	K2write(BIF0,R_BIF_MASTER_CFG,bif_map[idx].master_cfg[slice]);
//	K2write(BIF0,R_BIF_SLAVE_CFG,bif_map[idx].slave_cfg[slice]);
//	K2write(BIF0,R_BIF_RD_DLY_VAL,bif_map[idx].rd_dly_val[slice]);
//	K2write(BIF0,R_BIF_RD_DLY_EN,1);
//	K2write(BIF0,R_BIF_WR_DLY_VAL,bif_map[idx].wr_dly_val[slice]);
//	K2write(BIF0,R_BIF_WR_DLY_EN,1);
//
//	return OK;
//}

/*
 * gls 3/30/04
 */
#if 0
STATUS
rt_bif_set_mcast(UINT* pSliceList)
{
	int i;
	if (rt_is_null_pointer(pSliceList, "pSliceList", "rt_bif_set_mcast")) 
		return ERROR;
	if (!rt_is_valid_datalist(TRUE,pSliceList+1,"pSliceList",pSliceList[0],
		n_omni,"rt_bif_set_mcast"))
		return ERROR;
	K2write(BIF,R_BIF_BCAST_ADDR,V_SLICE_ID_NOMCAST);
	for (i=1; i<=pSliceList[0]; i++)
		K2write(BIF0+pSliceList[i],R_BIF_BCAST_ADDR,V_SLICE_ID_MCAST);
	return OK;
}

STATUS
rt_bif_get_mcast(UINT* pSliceList)
{
	int i,c;
	if (rt_is_null_pointer(pSliceList, "pSliceList", "rt_bif_get_mcast")) 
		return ERROR;
	for (i=c=0; i<n_omni; i++)
	{
		if (K2read(BIF0+i,R_BIF_BCAST_ADDR)==V_SLICE_ID_MCAST)
			pSliceList[1+c++]=i;
	}
	pSliceList[0]=c;
	return OK;
}

#endif
#endif

#ifdef Kalos_Tester

/*******************************************************************
 *
 * BIF burst read/write
 * Availability: target
 *
 */

// cko
/*
#include <time.h>
#include <sysLib.h>
#include <wdlib.h>
#include <vmlib.h>
#include <cachelib.h>
*/
/*
static volatile UINT burst_status=0;
static UINT phys_page_size=0;
static UINT max_bif_burst=0;
static void* pPhysStat=0;
static UINT* pWriteStageBuf=NULL;
static void* pPhysStage=0;
BOOL g_bif_direct_write=0;
static volatile UINT* pChanReg;

static WDOG_ID watchId=NULL;
static int watch_delay=0;
static volatile UINT watch_clk=0;   // put watch and start close together 
static UINT start_clk=0;            // so they will be in the same page 
*/

/* 
 * Bump the watch timer each second
 */
/* cko
static int
watch_handler(int param)
{
	watch_clk++;
	if (watch_delay>0)
		wdStart(watchId,watch_delay,watch_handler,0);
	return 0;
}
*/

/*
 * Setup the system for BIF Bursts. Needs
 * to be called once after bif is inited.
 */
/* cko
void
SetupBifBurst()
{
	static int bOnce=0;
	STATUS stat;
	int ticks_sec = sysClkRateGet();

	if (bOnce)
		return;

	printf("Initializing BIF Burst Service\n");
	watch_delay = ticks_sec;  // 1 second tick 
	watchId=wdCreate();
	ASSERT(watchId!=NULL);
	wdStart(watchId,watch_delay,watch_handler,0);
	burst_status=0;
	phys_page_size = vmPageSizeGet();
	max_bif_burst=2048;
	stat=vmTranslate(NULL,(void*)&burst_status,&pPhysStat,VIRT_TO_PHYS);
	if (stat!=OK)
	{
		printf("vmTranslate failed stat=%d\n",stat);
	}
	pWriteStageBuf = cacheDmaMalloc(phys_page_size);
	ASSERT(pWriteStageBuf);
	stat=vmTranslate(NULL,(void*)pWriteStageBuf,&pPhysStage,VIRT_TO_PHYS);
	if (stat!=OK)
	{
		printf("vmTranslate failed stat=%d\n",stat);
	}
	pChanReg = KALOS_ADDRESS[OMNI0] + A_OM_CH_REG;

	bOnce=1;
}
*/

/*
 * Unset the system for BIF bursts
 */
/* cko
void
TeardownBifBurst()
{
	printf("Teardown BIF Burst Service\n");
	watch_delay=0;
	 // This seems to occur only rarely when the system is 
	 // shut down if an error is detected elsewhere
	if (watchId!=NULL)
	  wdDelete(watchId);
	watchId=NULL;
	if (pWriteStageBuf!=NULL)
		cacheDmaFree(pWriteStageBuf);
	pWriteStageBuf=NULL;
}
*/

/*
 * Perform a BIF burst (Read or Write)
 */
/* cko
int g_bif_burst_trace=0;

void 
DMABurst(volatile UINT* pci_address, volatile UINT* etx_address, UINT nElements, BOOL bRead)
{
	UINT db_address;

	//
	 // Get the Tester DB address. This is different from the virtual address
	 // that is stored in KALOS_ADDRESS. The VA spans the range 0x4000_0000 thru
	 // 0xBFFF_FFFF. The ETX/PCI hardware translates this to the Tester DB
	 // range of 0x0000_0000 thru 0x7FFFF_FFFF. Additionally the BIF strips
	 // off the 2lsbs (byte offset) and shifts the chip address space
	 // 2 bits (inserts a 00 for chip ID). We have to do this manually.
	 //
	 //          33 2222 222 2221111111111
	 //    Bits  10 9876 543 210987654321098765432 10
	 //   =====================================================================
	 //    VA   01 ssss ccc aaaaaaaaaaaaaaaaaaaaa 00
	 //         10 ssss ccc aaaaaaaaaaaaaaaaaaaaa 00
	 //
	 //         33 2222 222 22 21111111111
	 //   Bits  10 9876 543 21 098765432109876543210
	 //   =====================================================================
	 //    DB   00 ssss ccc 00 aaaaaaaaaaaaaaaaaaaaa
	 //         01 ssss ccc 00 aaaaaaaaaaaaaaaaaaaaa
     //
	 //
	db_address = ((UINT)pci_address) + 0xC0000000;
	db_address &= ~0x7FFFFF;
	db_address += ((UINT)pci_address>>2) & 0x1FFFFF;

	//
	 // Lock out all tasks
	 //
	taskLock();

	//
	 // When writing make sure the DRAM is updated. The BIF reads only 
	 //the DRAM, not the cache. There is a bug in either the
	 //ETX hardware or the VxWorks OS. The sequence:
	 //
	 //  alloc user buffer 'B' of size 72 bytes
	 //  write 9 words to B
	 //  (all 9 words are in the DRAM)
	 //  Do a BIF burst write of 9
	 //  read 9 words from B 
	 //  write 18 words to B
	 //  Do a BIF burst write of 18
	 //
	 //At this point the 18 words are in the cache, but the first 64 bytes 
	 //are not in the DRAM. Even after a long wait (100us) the data is still 
	 //not in the DRAM. Since the BIF reads only from the DRAM it sends 
	 //garbage to the tester bus. It is the initial read of 9 words that 
	 //confuses the cache. If the read is not done prior to the write of 
	 //18 the problem does not occur. If the initial write/read is > 9 the 
	 //problem does not occur. The recommended sequence is
	 //  
	 //  if (!bRead)
	 //  {
	 //     CACHE_USER_FLUSH(etx_address,nElements*4);
	 //     CACHE_PIPE_FLUSH();
	 //  }
	 //
	 //The cache flush functions do not work. For reasons not understood
	 //a dummy PCI read flushes the cache out to the DRAM. The safest
	 //solution is to copy the data to a cache safe buffer and having the BIF 
	 //read from that buffer. The copy-before-write approach is 2X slower
	 //than doing the dummy PCI read. The global g_bif_direct_write switches
	 //between the two methods.
	 //
	if (!bRead && g_bif_direct_write)
		*pChanReg;

	//
	 // Loop until all data transfered
	 //
	while (nElements>0)
	{
		UINT nElemThisPage;
		UINT* pPhys=NULL;

		//
		 // Get the physical address of the DRAM. For writes this is the
		 //staging area.
		 //
		if (bRead || g_bif_direct_write)
		{
			if (vmTranslate(NULL,(UINT*)etx_address,(void**)&pPhys,VIRT_TO_PHYS)!=OK)
				ASSERT(FALSE);
		}
		else
			pPhys=pPhysStage;
		nElemThisPage = (phys_page_size - ((UINT)pPhys%phys_page_size))/sizeof(UINT);

		//
		 // Loop until all elements on the current page are transferred
		 //
		while (nElemThisPage>0)
		{
			UINT nElemSoFar=0;

			//
			 // Handle partial page 
			 //
			int nElem=nElemThisPage;
			if (nElements<nElem)
				nElem=nElemThisPage=nElements;

			//
			 // Enforce any BIF burst limitation
			 //
			if (max_bif_burst<nElem)
				nElem=max_bif_burst;

			//
			 // For WRITES copy the data from user memory (COPYTHROUGH caching)
			 //into DMA memory (cache safe)
			 //
			if (!bRead && !g_bif_direct_write)
				bcopyLongs((char*)etx_address,(char*)(pWriteStageBuf+nElemSoFar),nElem);

			//
			 // Start the burst
			 //
			if (g_bif_burst_trace)
			{
				printf("%s burst: nElem=%-4d phys=0x%08X pci=0x%08X db=0x%08X\n",bRead?"read ":"write",
					nElem,(UINT)pPhys,(UINT)pci_address,db_address);
			}
			burst_status=0;
			K2write(BIF0,R_BIF_BRST_STAT_ADDR,(UINT)pPhysStat);
			K2write(BIF0,R_BIF_ETX_STRT_ADDR,(UINT)pPhys);
			K2write(BIF0,R_BIF_DB_STRT_ADDR,db_address);
			K2write(BIF0,R_BIF_BURST_SIZE, nElem);
			K2write(BIF0,R_BIF_BURST_TYPE,bRead!=0);
			start_clk=watch_clk;
			K2write(BIF0,R_BIF_BRST_START,1);

			//
			 // Wait for the burst to complete or 1 full tick to expire
			 //If this is just after the last tick it may take almost
			 //2 ticks before a timeout, but it is guaranteed to be
			 //at least 1.
			 //
			while (burst_status==0)
			{
				if (watch_clk-start_clk>1)
				{
					printf("bif burst timed out at pci address 0x%08X\n",(UINT)pci_address);
					taskUnlock();
					return;
				}
			}

			//
			 // Update the counters
			 //
			nElements -= nElem;
			nElemThisPage -= nElem;
			nElemSoFar += nElem;
			pPhys += nElem;
			db_address += nElem;
			etx_address += nElem;
		}
	}

	//
	 // When reading make sure the cache is invalidated. The underlying
	 //DRAM data has changed.
	 //
	if (bRead)
	{
		CACHE_USER_INVALIDATE(etx_address,nElements*4);
	}

	//
	 // Remove the lock
	 //
	taskUnlock();

	return;
}
*/


void
iota(UINT* pData, int nElements)
{
	int i;
	for (i=0; i<nElements; i++)
		pData[i]=i;
}


/*
 * fioRead()
 */
int
fioRead(int socket, char *pBuf, int pktsiz){

    char *bufptr=pBuf;
    int nBytes;
    int nRtn = pktsiz;
/* gls
    while(pktsiz>0){
        nBytes = recv(socket, bufptr, pktsiz, 0);
        if (nBytes == -1){
            perror("fioRead: recv");
	    return -1;
	}
	if (nBytes == 0)
	    return 0;

	pktsiz -= nBytes;
	bufptr += nBytes;
    }
*/
    return nRtn;
}  // fioread()


void
cleanup_sim()
{
    printf("Cleaning up from the last simulation\n");
/*
    CLOSESOCKET(g_sim_socket);
*/
}
#endif

#endif  // Lisa  9/17/2004
