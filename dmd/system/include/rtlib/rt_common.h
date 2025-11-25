#ifndef RT_COMMON_H
#define RT_COMMON_H

/// File Name: RT_COMMON_H
//
//  Description: This is RT_COMMON base type in RT Library.
//               All the include file must be approved by CCB team.
//
//       

//All the include file must be approved by CCB team.
#include "ktypes.h"
#include <assert.h>
#include "dmd_addr.h"
#include "kspec.h"
#include <iomanip>

#define RECHECK_WAIT  5

//////////////////////////////////////////////////////////////////////////////////////////////
// From rt_system.h
//
//////////////////////////////////////////////////////////////////////////////////////////////

 //******************************************
 //***          Virtual Pin Map           ***
 //******************************************
 
// Omni VP Map has to agree with IC VP MAP
enum RtVp {
  //RT_VP_SYS_CH  = (S_OM_VP_RAM0-1),
  //RT_VP_ALL_CH  = (RT_VP_SYS_CH-1),
  //RT_VP_ODD_CH  = (RT_VP_ALL_CH-1),
  //RT_VP_EVEN_CH = (RT_VP_ODD_CH-1),
    RT_VP_EVEN_CH = 3200,
    RT_VP_ODD_CH  = 3201,
    RT_VP_ALL_CH  = 3202,
    RT_VP_SYS_CH  = 3204,
   

    // cal/diag reserved 
  //RT_VP_CD0	= (RT_VP_EVEN_CH-1),
  //RT_VP_CD1	= (RT_VP_CD0-1),
  //RT_VP_CD2	= (RT_VP_CD1-1),
  //RT_VP_USER0	= (RT_VP_CD2-1),
  //RT_VP_USER1	= (RT_VP_USER0-1),
  //RT_VP_USER2	= (RT_VP_USER1-1),
  //RT_VP_NULL    = (RT_VP_USER2-1), // null vpin (no chnls enabled) 
    RT_VP_CD0    = 3205,
    RT_VP_CD1    = 3206,
    RT_VP_CD2    = 3207,
    RT_VP_USER0  = 3208,
    RT_VP_USER1  = 3209,
    RT_VP_USER2  = 3210,
    RT_VP_NULL   = 3211,



  //insert new definitions above this line and equate to the last below
  RT_VP_END_GLBL= RT_VP_NULL,
  
  RT_VP_UTIL_0	= N_CHNL,
  RT_VP_UTIL_1	= (RT_VP_UTIL_0+1),
  RT_VP_UTIL_2	= (RT_VP_UTIL_1+1),
  RT_VP_UTIL_3	= (RT_VP_UTIL_2+1),
  RT_VP_UTIL_4	= (RT_VP_UTIL_3+1),
  RT_VP_UTIL_5	= (RT_VP_UTIL_4+1),
  RT_VP_UTIL_6	= (RT_VP_UTIL_5+1),
  RT_VP_UTIL_7	= (RT_VP_UTIL_6+1),
  RT_VP_UTIL_8	= (RT_VP_UTIL_7+1),
  RT_VP_UTIL_9	= (RT_VP_UTIL_8+1),
  RT_VP_UTIL_10	= (RT_VP_UTIL_9+1),
  RT_VP_UTIL_11	= (RT_VP_UTIL_10+1),
  RT_VP_UTIL_12	= (RT_VP_UTIL_11+1),
  RT_VP_UTIL_13	= (RT_VP_UTIL_12+1),
  RT_VP_UTIL_14	= (RT_VP_UTIL_13+1),
  RT_VP_UTIL_15	= (RT_VP_UTIL_14+1),
  RT_VP_UTIL_16	= (RT_VP_UTIL_15+1),
  RT_VP_UTIL_17	= (RT_VP_UTIL_16+1),
  RT_VP_UTIL_18	= (RT_VP_UTIL_17+1),
  RT_VP_UTIL_19	= (RT_VP_UTIL_18+1),
  RT_VP_UTIL_20	= (RT_VP_UTIL_19+1),
  RT_VP_UTIL_21	= (RT_VP_UTIL_20+1),
  RT_VP_UTIL_22	= (RT_VP_UTIL_21+1),
  RT_VP_UTIL_23	= (RT_VP_UTIL_22+1),
  RT_VP_UTIL_24	= (RT_VP_UTIL_23+1),
  RT_VP_UTIL_25	= (RT_VP_UTIL_24+1),
  RT_VP_UTIL_26	= (RT_VP_UTIL_25+1),
  RT_VP_UTIL_27	= (RT_VP_UTIL_26+1),
  RT_VP_UTIL_28	= (RT_VP_UTIL_27+1),
  RT_VP_UTIL_29	= (RT_VP_UTIL_28+1),
  RT_VP_UTIL_30	= (RT_VP_UTIL_29+1),
  RT_VP_UTIL_31	= (RT_VP_UTIL_30+1),
  RT_VP_UTIL_ALL= (RT_VP_UTIL_31+1),
  
  // aliases 
  RT_VP_ADC   = RT_VP_UTIL_1,
  RT_VP_CAL   = RT_VP_UTIL_0,
  RT_VP_SYNC  = RT_VP_UTIL_0,
  RT_VP_VRLD  = RT_VP_UTIL_0      // VRload VP 
};

enum RtVpMap {
  RT_VP_MAP_OMNI = 1<<0,
  RT_VP_MAP_ANC  = 1<<1
};

 //****************************************
 //           Conversions               ***
 //****************************************
 //
 // runtime allow the conversion between runtime standard uints
 // and kalos binary coded decimal.
 //

enum RtConvKey {
  RT_CONV_TG_TSET     =  0,         // TG TSET                  
  RT_CONV_TG_PER      =  1,         // TG Period                
  RT_CONV_TG_CAL      =  2,         // TG EVEN/ODD CAL          
  RT_CONV_PE_VIH      =  3,         // VIH                      
  RT_CONV_PE_VIL      =  4,         // VIL                      
  RT_CONV_PE_VOH      =  5,         // VOH                      
  RT_CONV_PE_VOL      =  6,         // VOL                      
  RT_CONV_PE_IOH      =  7,         // IOH                      
  RT_CONV_PE_IOL      =  8,         // IOL                      
  RT_CONV_PE_VTH      =  9,         // VTH                      
  RT_CONV_PE_VIHH     =  10,        // VIHH                     
  RT_CONV_PMU_FV      =  11,        // PMU Force V              
  RT_CONV_PMU_MV      =  12,        // PMU Measure V            
  RT_CONV_PMU_FFV     =  13,        // PMU Fast Force V         
  RT_CONV_PMU_FI_2D5UA=  14,        // PMU Force I @2.5uA       
  RT_CONV_PMU_FI_25UA =  15,        // PMU Force I @25uA        
  RT_CONV_PMU_FI_250UA=  16,        // PMU Force I @250uA       
  RT_CONV_PMU_FI_2D5MA=  17,        // PMU Force I @2.5mA       
  RT_CONV_PMU_FI_25MA =  18,        // PMU Force I @25mA        
  RT_CONV_PMU_MI_2D5UA=  19,        // PMU Measure I @2.5uA     
  RT_CONV_PMU_MI_25UA =  20,        // PMU Measure I @25uA      
  RT_CONV_PMU_MI_250UA=  21,        // PMU Measure I @250uA     
  RT_CONV_PMU_MI_2D5MA=  22,        // PMU Measure I @2.5mA     
  RT_CONV_PMU_MI_25MA =  23,        // PMU Measure I @25mA      
  RT_CONV_ADC_X1      =  24,        // ADC X1 Input             
  RT_CONV_ADC_X10     =  25,        // ADC X10 Input            
  RT_CONV_PMU_VLIM       =  26,     // PMU Cmp Limit Voltage    
  RT_CONV_PMU_ILIM_2D5UA =  27,     // PMU Cmp Limit I @2.5uA   
  RT_CONV_PMU_ILIM_25UA  =  28,     // PMU Cmp Limit I @25uA    
  RT_CONV_PMU_ILIM_250UA =  29,     // PMU Cmp Limit I @250uA   
  RT_CONV_PMU_ILIM_2D5MA =  30,     // PMU Cmp Limit I @2.5mA   
  RT_CONV_PMU_ILIM_25MA  =  31,     // PMU Cmp Limit I @25mA    
  RT_CONV_VCC_VOLT   = 32,          // DPS VCC Voltage          
  RT_CONV_VPP_VOLT   = 33,          // DPS VPP Voltage          
  RT_CONV_VCC_ILIMIT = 34,          // DPS VCC Current Limit    
  RT_CONV_VPP_ILIMIT = 35,          // DPS VPP Current Limit    
  RT_CONV_VCC_ICOMP  = 36,          // DPS VCC Current Compare  
  RT_CONV_VPP_ICOMP  = 37,          // DPS VPP Current Compare  
  RT_CONV_CLAMP_VOLT = 38,          // PE Clamp Voltage         
  RT_CONV_CLAMP_ALRM = 39,          // PE Clamp Alarm           
  RT_CONV_VCC_MON    = 40,          // DPS VCC Current Monitor  
  RT_CONV_VPP_MON    = 41,          // DPS VPP Current Monitor  
  RT_CONV_CLAMP_MON  = 42,          // PE Clamp Current Monitor 
  RT_CONV_TIMER      = 43,          // ABC 24/32 bit timers     
  RT_CONV_ADC_HIRES  = 44          //* A/D average with 32 bits resolution
} ;


/////////////////////////////////////////////////////////////////////////////////////////////
// From rt_i960.h
//
/////////////////////////////////////////////////////////////////////////////////////////////


 enum {
    /* individual asic enables */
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

    MCFPGA0       = 18,
    MCFPGA1       = 19,
    MCFPGA2       = 20,
    MCFPGA3       = 21,
    MCFPGA4       = 22,
    MCFPGA5       = 23,
    MCFPGA6       = 24,
    MCFPGA7       = 25,
    MCFPGA8       = 26,
    MCFPGA9       = 27,
    MCFPGA10      = 28,
    MCFPGA11      = 29,
    MCFPGA12      = 30,
    MCFPGA13      = 31,
    MCFPGA14      = 32,
    MCFPGA15      = 33,
	MCFPGA16      = 34,
	MCFPGA17      = 35,

	IC0       = 36,
	IC1       = 37,
	IC2       = 38,
	IC3       = 39,
	IC4       = 40,
	IC5       = 41,
	IC6       = 42,
	IC7       = 43,
	IC8       = 44,
	IC9       = 45,
	IC10      = 46,
	IC11      = 47,
	IC12      = 48,
	IC13      = 49,
	IC14      = 50,
	IC15      = 51,
	IC16      = 52,
	IC17      = 53,

    /* BIF */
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

	/* combined asic enables */
    OMNI       = 72,
    EMU        = 73, // lisa: keep it here in order to compile
    MCFPGA     = 73,
    ANC	       = 74, // lisa: keep it here in order to compile
    IC	       = 74,
    BIF        = 75, // ben: keep it here in order to compile
    BI         = 75,
    ASICS      = 76,

	/* multicast */
	OMNI_MCAST = 77,
	MCFPGA_MCAST  = 78,
	IC_MCAST  = 79,
	BIF_MCAST  = 80,

	/* Kalos 96 Compatibility */
	K_IC_M    = 81,
	K_IC_S    = 82,

	/* system monitor */
	K_SYSMON   = 83,

	/* CPU Address Space */
	K_GLOBAL   = 84,

	/* boundaries for error checking */
	K_MINSECTION    = 0,
	K_MAXSECTION    = 84,
	K_NUMSECTIONS   = 85
};


#define ALL_ASIC ASICS
#define ALL_OMNI OMNI
#define ALL_MCFPGA MCFPGA
#define K_BIF BIF0
#define K_ABC K_BIF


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
	int bIncludesOmni;
};


extern const struct s_sectionInfo rtSectionInfo[K_NUMSECTIONS];

typedef enum
{
 EMU_SRAM0 = 0,
 EMU_SRAM1 = 1,
 // EMU_SRAM  = 2,  // Lisa: removed on 9/16/2004  No such mode in Diamond.
 EMU_DRAM  = 2,
 N_EMU_RAM_TYPE
} EmuRamId;
#define EMU_RAM_WIDTH (256)   /* data width of the emu memory */
#define EMU_RAM_NELEM (8)     /* number of UINTs needed to hold one word */


typedef unsigned long EmuRamData[EMU_RAM_NELEM];



enum RtKalosMode
{
	RT_MASTER = 0,
	RT_SLAVE  = 1,
	RT_DUAL   = 2,
	RT_NUMKALOSMODES
};


#define rt_mode   (RT_MASTER)
#define rt_dual   (FALSE)

#ifdef __cplusplus
extern "C" { // Defined as extern "C" in rt_i960.h and rt_i960_apg.h
#endif

/* runtime (hw exists) flag */
extern BOOL g_tester_mapped;

/* Trace enables for register write and read */
/* (also declared in kmos/coresoft.h)*/
extern BOOL g_kwriteTrace;
extern BOOL g_kreadTrace;

#ifdef __cplusplus
}
#endif

//////////////////////////////////////////////////////////////////////////////////////////
// rt_global.h
//
/////////////////////////////////////////////////////////////////////////////////////////
struct _NvmDut {
    
  unsigned long id;
    
  unsigned long *pinlist;
    
  struct _NvmDut *next;
};

typedef struct _NvmDut NvmDut;


typedef enum {
  RT_DUT_X1 = 1,
  RT_DUT_X2 = 2,
  RT_DUT_X4 = 4,
  RT_DUT_X8 = 8,
  RT_DUT_X9 = 9,
  RT_DUT_X16 = 16,
  RT_DUT_X18 = 18,
  RT_DUT_X32 = 32,
  RT_DUT_X36 = 36
} RtDutWdth;

////////////////////////////////////////////////////////////////////////////
//  rt_pe.h
//
////////////////////////////////////////////////////////////////////////////


// INT type values in uV and nA 
typedef struct {
  int vil;
  int vih;
  int voh;
  int vol;
  int ioh;
  int iol;
  int vt;
  int vihh;
} RtLvlSetup;

// REAL type values in V and A 
typedef struct {
  double vil;
  double vih;
  double voh;
  double vol;
  double ioh;
  double iol;
  double vt;
  double vihh;
} RtLvlSetup_real;

// names of all 6 registers for switches of each channel 

typedef enum {
/*
 * gls 3/30/04
 *
  RT_SW_CTRL	= A_ANC_BC_SW_REG0,
  RT_SW_MODE1	= A_ANC_BC_SW_REG1,
  RT_SW_MODE2   = A_ANC_BC_SW_REG2,
  RT_SW_MODE3   = A_ANC_BC_SW_REG3,
  RT_SW_MODE4	= A_ANC_BC_SW_REG4,
  RT_SW_MODE5	= A_ANC_BC_SW_REG5,
*/
  // alias: mappings of mode registers 
  RT_SW_CTRL,
  RT_SW_MODE1,
  RT_SW_MODE2,
  RT_SW_MODE3,
  RT_SW_MODE4,
  RT_SW_MODE5,

  RT_SW_MODE_NORM  = RT_SW_MODE1,
  RT_SW_MODE_VIHH  = RT_SW_MODE2,
  RT_SW_MODE_PMU   = RT_SW_MODE3,
  RT_SW_MODE_OFF   = RT_SW_MODE4,
  RT_SW_MODE_TG_LOW= RT_SW_MODE5
} RtSwReg;



typedef enum {
  RT_SW_DB_CTRL,
  RT_SW_TG_CTRL
} RtSwCtrl;

typedef enum {
  RT_SW_OFF  = 1<<0,       // off      
  RT_SW_NORM = 1<<1,       // normal   
  RT_SW_VIHH = 1<<2,       // vihh     
  RT_SW_PMU  = 1<<3       // pmu      
} RtSwMode;



///////////////////////////////////////////////////////////////////////////
// rt_k2_analog.h
//
///////////////////////////////////////////////////////////////////////////

// Extra channels are channels beyond 48 normal channels in a slice,
// These channels are named locally from slice point of view, say
// channels XCH48, XCH49, XCH50 ....XCH52 of slice n. The definition of these
// channels together with corresponding rt dpram functions provide
// a support for setting/getting levels, gain and offset for these 
// channels from channel point of view. Although they are actually
// mapped to different DPSs and clamps.

typedef enum  {
  XCH48 = 48,					  /* Extra channel 48 */
  XCH49 = 49,					  /* Extra channel 49 */
  XCH50 = 50,					  /* Extra channel 50 */
  XCH51 = 51,					  /* Extra channel 51 */
  XCH52 = 52,					  /* Extra channel 52 */
  XCH_MIN =XCH48,
  XCH_MAX =XCH52
}RtExtraCh;

enum RtPeAlrm {
  RT_PE_ALRM_PE_OVERT = 0x1,  // PE over temp          
  RT_PE_ALRM_VCL_TRIP = 0x2,  // channel lo clamp trip 
  RT_PE_ALRM_VCH_TRIP = 0x4   // channel hi clamp trip 
};


///////////////////////////////////////////////////////////////////////////
// rt_tg.h
//
///////////////////////////////////////////////////////////////////////////
typedef enum { RT_TG_ENABLE, RT_TG_DISABLE } RtTgEnaDis ;
typedef enum { RT_TG_SS0, RT_TG_SS1, RT_TG_BOTH_SS, RT_TG_BOTH_SS_SAME } RtTgSsBit ;
typedef enum { RT_TG_CNT_A, RT_TG_CNT_B, RT_TG_CNT_BOTH} RtTgFcounter ;
typedef enum { 
	RT_TG_FLEX_AND = 0x8,
	RT_TG_FLEX_OR  = 0xe,
	RT_TG_FLEX_NAND= 0x7,
	RT_TG_FLEX_NOR = 0x1,
	RT_TG_FLEX_XOR = 0x6,
	RT_TG_FLEX_NXOR= 0x9,
	RT_TG_FLEX_DDF= 0xd
} RtTgFlexGateMask ;

 //
 // Source Select
 // -------------
 // RtTgSs -- for source select sources to TG
 //

typedef enum {
	RT_TG_SS_LO= 0,
	RT_TG_SS_HI,
	RT_TG_SS_ADDRM,
	RT_TG_SS_ADDRN,
	RT_TG_SS_DATAM,
	RT_TG_SS_DATAN,
	RT_TG_SS_DATAO,
	RT_TG_SS_DATAP,
	RT_TG_SS_LVMM,
	RT_TG_SS_LVMN,
	RT_TG_SS_LVMO,
	RT_TG_SS_LVMP,
	RT_TG_SS_DDR,
	RT_TG_SS_FR
} RtTgSs;


// KII Edges 
typedef enum { T1=0, T2, T3, T4 } RtTgEdge ;
#define RT_TG_EXP_BIT      0x80
#define RT_TG_DIS_EDGE_BIT 0x40
#define RT_TG_FMT_LGC_MASK 0x7f
typedef enum {
	// Drive Formats 
        FMT_BEGIN = 0,
        DRIVE_FMT_BEGIN = 0,
	RT_FMT_DL=0,
	RT_FMT_DH,
	RT_FMT_DADDR_M,
	RT_FMT_DADDR_N,
	RT_FMT_DDG_M,

	RT_FMT_DDG_N, // 5 
	RT_FMT_DDG_O,
	RT_FMT_DDG_P,
	RT_FMT_DLV_M,
	RT_FMT_DLV_N,

	RT_FMT_DLV_O, // 10 
	//RT_FMT_DLV_P,
	RT_FMT_DSRC1,
	RT_FMT_DSRC2,
	RT_FMT_DZ,
	RT_FMT_DDF,		
       	//RT_FMT_DVHH,   

	RT_FMT_DADDR_M_,  // 15
        RT_FMT_DADDR_N_,
        RT_FMT_DLV_N_PRE_Z,
        RT_FMT_DLV_N__PRE_Z,
	RT_FMT_DDG_M_,

	RT_FMT_DDG_N_,	// 20 
	RT_FMT_DDG_O_,
	RT_FMT_DDG_P_,
	RT_FMT_DLV_M_,
	RT_FMT_DLV_N_,

	RT_FMT_DLV_O_,	// 25 
	RT_FMT_DLV_P_,
	RT_FMT_DSRC1_,
	RT_FMT_DSRC2_,
	RT_FMT_LVM_HIZ,
        DRIVE_FMT_END,

	// Compare Formats 
	RT_FMT_EL	= ( RT_FMT_LVM_HIZ + 1 ) | RT_TG_EXP_BIT, // 30 
        EXP_FMT_BEGIN = RT_FMT_EL,
	RT_FMT_EH ,
	RT_FMT_EADDR_M,
	RT_FMT_EADDR_N,
	RT_FMT_EDG_M,

	RT_FMT_EDG_N,	// 35 
	RT_FMT_EDG_O,
	RT_FMT_EDG_P,
	RT_FMT_ELV_M,
	RT_FMT_ELV_N,

	RT_FMT_ELV_O,	// 40 
	RT_FMT_ELV_P,
	RT_FMT_ESRC1,
	RT_FMT_ESRC2,	
	RT_FMT_OW,

	RT_FMT_DC,		// 45 
	RT_FMT_EM,
	RT_FMT_EADDR_M_,
	RT_FMT_EADDR_N_,
	RT_FMT_EDG_M_,

	RT_FMT_EDG_N_,	// 50 
	RT_FMT_EDG_O_,
	RT_FMT_EDG_P_,
	RT_FMT_ELV_M_,
	RT_FMT_ELV_N_,

	RT_FMT_ELV_O_,	//  55 
	RT_FMT_ELV_P_,
	RT_FMT_ESRC1_,
	RT_FMT_ESRC2_,
	RT_FMT_ELVN_MLO,	
	
	RT_FMT_EDMDUT,  // 60 Multi DUT, 	
	RT_FMT_MASK_M,
	RT_FMT_MASK_N,
	RT_FMT_EV,
	// insert new formats above this comment 
	RT_FMT_E_SPR,
	
	RT_FMT_E_SPR_END = 64|RT_TG_EXP_BIT
} RtTgFmt;

//The strobe bit and the disable edge bit cannot be both asserted 
//under any situation, as that will cause unreliable failures
//Hanna Cai 8/23/2004
//comment out the exp bit and then add the disable edge bit
#define RT_FMT_DIS_EDGE	(64 | (RT_FMT_DC & 0x7f))
//#define RT_FMT_DIS_EDGE	64
#define RT_FMT_DCNT	RT_FMT_DIS_EDGE // this does edge disable which has the net effect of dcnt 
#define RT_FMT_DMDUT RT_FMT_DSRC1 
#define N_DRV_FMTS	(RT_FMT_EL&0x3F)

typedef enum {
	RT_TG_ERR_LOOP_DD_TO_COMP_LO = 0x1,
	RT_TG_ERR_LOOP_DD_TO_COMP_HI = 0x2,
	RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI = 0x3
} RtTgErrLoop ;

// arg to function 'rt_set_ev_hc_lc_mode' that controls wheather 
//an expect edge does expect valid, independent compares for LC and 
//HC or normal expect. see bitchart TG_FMT_FAIL_MOD 
typedef enum { NORM_FAIL_MOD=0, LC_HC_FAIL_MOD=0x1, EV_FAIL_MOD=0x2 } RtTgFailMod ;
 

typedef enum {
	RT_SS_LO,
	RT_SS_HI,
	RT_SS_ADM,
	RT_SS_ADN,
	RT_SS_DGM,
	RT_SS_DGN,
	RT_SS_DGO,
	RT_SS_DGP,
	RT_SS_LVM,
	RT_SS_LVN,
	RT_SS_LVO,
	RT_SS_LVP,
	RT_SS_DEAD,
	RT_SS_FAIL,
	RT_SS_SPR1,
	RT_SS_SPR2
} rt_ss ;

typedef struct  {
	unsigned long period;
	unsigned long t1;
	unsigned long t2;
	unsigned long t3;
	unsigned long t4;
	RtTgFmt f1;
	RtTgFmt f2;
	RtTgFmt f3;
	RtTgFmt f4; 
}RtTimFmt;

typedef enum { 
	RtTgEnRstDd=0x1, 
	RtTgEnRstDHiz=0x2,
	RtTgEnRstMisc=0x4,
	RtTgEnRstEHiz=0x8,
	RtTgEnRstWinEn=0x10
} FmtrRstFlags;

typedef enum {RT_TG_FRC_DD_LO=0, RT_TG_FRC_DD_HI=1} RtTgFrcDD;
typedef enum {RT_TG_FRC_HIZ_LO=0, RT_TG_FRC_HIZ_HI=1} RtTgFrcHIZ;

enum RtTgOutMxSel{
	RT_TG_OUT_MX_A = 1<<0,
 	RT_TG_OUT_MX_B = 1<<1,
	RT_TG_OUT_MX_C = 1<<2,
	RT_TG_OUT_MX_D = 1<<3,
 	RT_TG_OUT_MX_ALL = 0xf
};


typedef enum {
    RT_TG_OUT_MX_IN_ZERO = 0,
    RT_TG_OUT_MX_IN_OR = 1,
    RT_TG_OUT_MX_IN_A = 2,
    RT_TG_OUT_MX_IN_B = 3,
    RT_TG_OUT_MX_IN_C = 4,
    RT_TG_OUT_MX_IN_D = 5,
    RT_TG_OUT_MX_IN_MAT = 6,
    RT_TG_OUT_MX_IN_DGM = 7
} RtTgOutMxSrc;


typedef enum { ExpType, DrvType, DCType, DZType, EDisType } RtEdgeModeType;


// EG: K2 Utiliy ROUTINES to MANIPULATE CAL_RAM resource */

typedef unsigned long * TVplist;

typedef enum { DRV_SIDE=0, EXP_SIDE=1} TDrvExp;

typedef enum {MUX_MODE_OFF, MUX_MODE_ON} RtTgMuxMode;

typedef enum {ACT_SET, ACT_ADD, ACT_SUB, ACT_MIN, ACT_MAX, ACT_ISVALID} TAct;

typedef enum {T_1=0, T_2=1, T_3=2, T_4=3, T_ALL} TEdge;

typedef enum {
	CAL_DL=0x1, CAL_DH=0x2, CAL_DZ=0x4, CAL_DVHH=0x8, 
	CAL_EL=0x10, CAL_EH=0x20, CAL_OW=0x40,
	CAL_DRV=0xF, CAL_CMP=0x70, CAL_ALL=0x7F 
} TRes;

///////////////////////////////////////////////////////////////////////////
// rt_pg.h
//
///////////////////////////////////////////////////////////////////////////

 //
 // Static Controls
 //  ---------------
 //  RtRst      - Resets
 // RtStopCond - for seven stop conditions
 // RtBraCond  - for 34 branch conditions and branch invert
enum RtRst{
  RT_RST_NONE = 0,
  RT_RST_PG   = 1<<0,
  RT_RST_FP   = 1<<1
 };



typedef struct {
	BOOL ur_stop;
	BOOL bra;
	BOOL no_bra;
	BOOL cyc_cmp;
	BOOL fail;
	BOOL match;
	BOOL mdut;
} RtStopCond;


typedef struct {
	BOOL sf;
	BOOL pf;
	BOOL lc0;
	BOOL lc1;
	BOOL lc2;
	BOOL lc3;
	BOOL cg;
	BOOL flg;
	BOOL lvm;
	BOOL mat;
	BOOL anc_bz;
	BOOL dram_bz;
	BOOL em0_ecr;
	BOOL em1_ecr;
	BOOL blk0;
	BOOL blk1;
	BOOL no_sf;
	BOOL no_pf;
	BOOL no_lc0;
	BOOL no_lc1;
	BOOL no_lc2;
	BOOL no_lc3;
	BOOL no_cg;
	BOOL no_flg;
	BOOL no_lvm;
	BOOL no_mat;
	BOOL no_anc_bz;
	BOOL no_dram_bz;
	BOOL no_em0_ecr;
	BOOL no_em1_ecr;
	BOOL no_blk0;
	BOOL no_blk1;
	BOOL mdf;
	BOOL no_mdf;
	BOOL inv;
} RtBraCond;

 //
 // Misc. Counters
 // --------------
 // RtLc      -- macros for four Loop Counters
 // RtMiscCtr -- Misc. counter values
 //

enum RtLc {
  RT_LC0    = 1<<0,
  RT_LC1    = 1<<1,
  RT_LC2    = 1<<2,
  RT_LC3    = 1<<3,
  RT_LC_ALL = 0xf
};


typedef struct {
	unsigned long rpt_cnt;  // UINT
	unsigned long lc0_cnt;  // UINT
	unsigned long lc1_cnt;  // UINT
	unsigned long lc2_cnt;  // UINT
	unsigned long lc3_cnt;  // UINT
	int cyc_boc;            // BOOL
	unsigned long cyc_cmp;  // UINT
	int cyc_stop;           // BOOL
	unsigned long cyc_cnt;  // UINT
	int ref_boc;            // BOOL
	unsigned long ref_addr; // UINT
	unsigned long ref_cnt;  // UINT
} RtMiscCtr;


 //
 // Counter Groups
 // --------------
 // CG_NULL -- value -1
 // RtCg    -- macros for six counter groups
 //


#define CG_NULL 0xffffffff

enum RtCg {
  RT_CGA = 1<<0,
  RT_CGB = 1<<1,
  RT_CGC = 1<<2,
  RT_CGD = 1<<3,
  RT_CGE = 1<<4,
  RT_CGF = 1<<5,
  RT_CG_ALL = 0x3f
};


 //
 // Data Generator (DG)
 // -------------------
 // RtDg    -- macros for two DGs
 // RtDgRam -- DG RAM data words
 // RtDgIn  -- DG input sources for the two 5:1 input muxes
 // RtDgOut -- DG output, i.e. the sources of the 2:1 ALU Switch On mux
 // RtDgDbmSel -- sources for the two 3:1 DBM Switch Off muxes
 // RtDgPath   -- specifies the data flow inside the DG
 // RtDgCtrl   -- DG control word
 //

enum RtDg {
  RT_DG_M   = 1<<0,
  RT_DG_N   = 1<<1,
  RT_DG_ALL = 3
};


enum RtDgRam {
  RT_DGRAM0    = 1<<0,
  RT_DGRAM1    = 1<<1,
  RT_DGRAM2    = 1<<2,
  RT_DGRAM3    = 1<<3,
  RT_DGRAM4    = 1<<4,
  RT_DGRAM5    = 1<<5,
  RT_DGRAM6    = 1<<6,
  RT_DGRAM7    = 1<<7,
  RT_DGRAM8    = 1<<8,
  RT_DGRAM_ALL = 0x1ff,
  /* aliases */
  RT_DGRAM_inJ_XOR_0 = RT_DGRAM0,
  RT_DGRAM_inJ_XOR_1 = RT_DGRAM1,
  RT_DGRAM_inK_XOR_0 = RT_DGRAM2,
  RT_DGRAM_inK_XOR_1 = RT_DGRAM3,
  RT_DGRAM_inRAM_0   = RT_DGRAM4,
  RT_DGRAM_inRAM_1   = RT_DGRAM5,
  RT_DGRAM_CTRL      = RT_DGRAM6,
  RT_DGRAM_outRAM_0  = RT_DGRAM7,
  RT_DGRAM_outRAM_1  = RT_DGRAM8
};


typedef enum {
  RT_DG_inJ        = 0,
  RT_DG_inK        = 1,
  RT_DG_inRAM      = 2,
  RT_DG_inREG      = 3,
  RT_DG_inCOIN     = 4,
  RT_DG_inCOIN_NOR = 5
} RtDgIn;

typedef enum {
  RT_DG_ALU   = 0,
  RT_DG_SHIFT = 1
} RtDgAluShfSel;


typedef enum {
  RT_DG_SHL = 0,
  RT_DG_SHR = 1,
  RT_DG_RTL = 2,
  RT_DG_RTR = 3
} RtDgShfMod;


typedef enum {
  RT_DG_SHF_X1  = 0,
  RT_DG_SHF_X2  = 1,
  RT_DG_SHF_X4  = 2,
  RT_DG_SHF_X8  = 3,
  RT_DG_SHF_X9  = 4,
  RT_DG_SHF_X16 = 5,
  RT_DG_SHF_X18 = 6,
  RT_DG_SHF_X32 = 7,
  RT_DG_SHF_X36 = 8
} RtDgShfSel;


typedef enum {
  RT_DG_outALU = 0,
  RT_DG_outRAM = 1
} RtDgOut;


typedef enum {
  RT_DG_SEL_DGOUT = 0,
  RT_DG_SEL_DBM0  = 1,
  RT_DG_SEL_DBM1  = 2,
  RT_DG_SEL_MIX   = 3
} RtDgDbmSel;


typedef struct {
  unsigned long          aluFunc; //UINT
  RtDgIn        inA;
  RtDgIn        inB;
  RtDgAluShfSel aluShfSel;
  unsigned long          shfIn;   //UINT
  RtDgShfMod    shfMod;
  RtDgShfSel    shfSel;
  RtDgOut       out;
  RtDgDbmSel    dbmSel0;
  RtDgDbmSel    dbmSel1;
} RtDgCtrl;


 //
 // Topo
 // ----
 // RtTopo -- macros for the two TOPOs
 //
enum RtTopo {
  RT_TOPO_M   = 1<<0,
  RT_TOPO_N   = 1<<1,
  RT_TOPO_ALL = 3
};

// 
 // Scramble
 // --------
 // RtScr   -- macros for the two scramblers
 // RtScram -- start bit for each of the scramble RAMs
 //
enum RtScr {
  RT_SCR_M   = 1<<0,
  RT_SCR_N   = 1<<1,
  RT_SCR_ALL = 3
};


enum RtScram {
  RT_SCRAM_DIRECT =  0,
  RT_SCRAM_SCRAMA = 40,
  RT_SCRAM_SCRAMB = 50,
  RT_SCRAM_SCRAMC = 60,
  RT_SCRAM_LO     = 70,
  RT_SCRAM_HI     = 71
};

 //
 // Channel Muxes
 // -------------
 // RtTopoOut -- macros for channel data mux M, O, N, P
 //
enum RtTopoOut {
	RT_TOPO_OUT_M   = 1<<0,
	RT_TOPO_OUT_O   = 1<<1,
	RT_TOPO_OUT_N   = 1<<2,
	RT_TOPO_OUT_P   = 1<<3,
	RT_TOPO_OUT_ALL = 0xf
};

//
 // History RAM
 // -----------
 // RtHistPg      -- PG History RAM target section macros
 // RtHistArm     -- History RAM arm event macros
 // RtHistTrig    -- History RAM trigger event macros
 // RtHistArmTrig -- History RAM arm or trigger event value registers
 // RtHistCtrl    -- History RAM control field values
 //
 // 32_to_64_porting
extern unsigned int g_hist_stop_cyc_cnt; /*history ram stop cycle counter made global mostly for showbitz use*/


enum RtHistPg {
  RT_HIST_CCTR       = 1<<0,
  RT_HIST_LC0        = 1<<1,
  RT_HIST_LC1        = 1<<2,
  RT_HIST_LC2        = 1<<3,
  RT_HIST_LC3        = 1<<4,
  RT_HIST_RPT        = 1<<5,
  RT_HIST_REF        = 1<<6,
  RT_HIST_LVM_ADDR   = 1<<7,
  RT_HIST_LVM_CCTR   = 1<<8,
  RT_HIST_MATCH_URAM = 1<<9,
  RT_HIST_DATA0      = 1<<10,
  RT_HIST_DATA1      = 1<<11,
  RT_HIST_DATA2      = 1<<12,
  RT_HIST_DATA3      = 1<<13,
  RT_HIST_DATA4      = 1<<14,
  RT_HIST_PG_ALL     = 0x7fff
};


enum RtHistArm {
  RT_HIST_ARM_LC0       = 1<<0,
  RT_HIST_ARM_LC1       = 1<<1,
  RT_HIST_ARM_LC2       = 1<<2,
  RT_HIST_ARM_LC3       = 1<<3,
  RT_HIST_ARM_URAM_ADDR = 1<<4,
  RT_HIST_ARM_RPT       = 1<<5,
  RT_HIST_ARM_CCTR      = 1<<6,
  RT_HIST_ARM_REF       = 1<<7,
  RT_HIST_ARM_STACK     = 1<<8,
  RT_HIST_ARM_LVM_ADDR  = 1<<9,
  RT_HIST_ARM_MATCH     = 1<<10,
  RT_HIST_ARM_LVM_CCTR  = 1<<11,
  RT_HIST_ARM_ADDR_M    = 1<<12,
  RT_HIST_ARM_ADDR_N    = 1<<13,
  RT_HIST_ARM_DATA_M    = 1<<14,
  RT_HIST_ARM_DATA_N    = 1<<15,
  RT_HIST_ARM_ALL       = 0xffff
 };


enum RtHistTrig {
  RT_HIST_TRIG_LC0       = 1<<0,
  RT_HIST_TRIG_LC1       = 1<<1,
  RT_HIST_TRIG_LC2       = 1<<2,
  RT_HIST_TRIG_LC3       = 1<<3,
  RT_HIST_TRIG_URAM_ADDR = 1<<4,
  RT_HIST_TRIG_RPT       = 1<<5,
  RT_HIST_TRIG_CCTR      = 1<<6,
  RT_HIST_TRIG_REF       = 1<<7,
  RT_HIST_TRIG_STACK     = 1<<8,
  RT_HIST_TRIG_LVM_ADDR  = 1<<9,
  RT_HIST_TRIG_MATCH     = 1<<10,
  RT_HIST_TRIG_LVM_CCTR  = 1<<11,
  RT_HIST_TRIG_ADDR_M    = 1<<12,
  RT_HIST_TRIG_ADDR_N    = 1<<13,
  RT_HIST_TRIG_DATA_M    = 1<<14,
  RT_HIST_TRIG_DATA_N    = 1<<15,
  RT_HIST_TRIG_SF        = 1<<16,
  RT_HIST_TRIG_ALL       = 0x1ffff
 };


typedef struct {
  unsigned long  lc0;       // UINT
  unsigned long  lc1;       // UINT
  unsigned long lc2;        // UINT
  unsigned long lc3;        // UINT
  unsigned long uram_addr;  // UINT
  unsigned long rpt;        // UINT
  unsigned long cctr;       // UINT
  unsigned long ref;        // UINT
  unsigned long stack;      // UINT
  unsigned long lvm_addr;   // UINT
  unsigned long match;      // UINT
  unsigned long lvm_cctr;   // UINT
  unsigned long addr_m;     // UINT
  unsigned long addr_n;     // UINT
  unsigned long data_m;     // UINT
  unsigned long data_n;     // UINT
  unsigned long addr_data_msb;/*data_n[35:32], data_m[35:32], addr_n[39:32], addr_m[39:32]*/
} RtHistArmTrig;


typedef struct {
  unsigned long stop_cyc_cnt;  //UINT
  char arm_first_cyc;
  char trig_first_cyc;
  char stv_on;
  char sof_on;
  char tga_exp; /*a set will set all channels the same. a get will get from channel 0*/
  char tgb_exp; /*a set will set all channels the same. a get will get from channel 0*/
  char tgc_exp; /*a set will set all channels the same. a get will get from channel 0*/
  char tgd_exp; /*a set will set all channels the same. a get will get from channel 0*/
  BOOL ref_sel_16bit;
} RtHistCtrl;


/*
 * Block Bypass
 * ------------
 * RtBlkCtrSel -- select address counter for block fail
 * RtBlkCfg    -- for block fail configuration
 */
enum RtBlkCtrSel {
  RT_BLK_ZERO = 0x0,
  RT_BLK_CGAX = 0x5,
  RT_BLK_CGAY = 0x6,
  RT_BLK_CGAZ = 0x7,
  RT_BLK_CGBX = 0x9,
  RT_BLK_CGBY = 0xa,
  RT_BLK_CGBZ = 0xb,
  RT_BLK_CGCX = 0xd,
  RT_BLK_CGCY = 0xe,
  RT_BLK_CGCZ = 0xf,
  RT_BLK_CGDX = 0x11,
  RT_BLK_CGDY = 0x12,
  RT_BLK_CGDZ = 0x13,
  RT_BLK_CGEX = 0x15,
  RT_BLK_CGEY = 0x16,
  RT_BLK_CGEZ = 0x17,
  RT_BLK_CGFX = 0x19,
  RT_BLK_CGFY = 0x1a,
  RT_BLK_CGFZ = 0x1b
};


enum RtBlkCfg {
	RT_BLK_CFG_ZERO = 0,
	RT_BLK_CFG_NOR  = 1,
	RT_BLK_CFG_XOR  = 6,
	RT_BLK_CFG_NAND = 7,
	RT_BLK_CFG_AND  = 8,
	RT_BLK_CFG_XNOR = 9,
	RT_BLK_CFG_OR   = 14,
	RT_BLK_CFG_ONE  = 15
};


/* 
 * Interrupt Request
 * -----------------
 * RtIrEn -- 
 */


enum RtIrEn {
  RT_IR_EN_STOP = 1<<0,
  RT_IR_EN_SF   = 1<<1,
  RT_IR_EN_FLG  = 1<<2,
  RT_IR_EN_ALL  = 0x7
};


/*
 * Multi DUT 
 * ---------
 * RtMdut        -- for eight DUTs in Multi DUT circuitry
 * RtMdutEn      -- macros for eight DUTs for DUT enable selection
 * RtMdutSet     -- chose which Multi DUT load set select reg to deal with
 * RtMdutLoadSet -- load decodes for Multi DUT Load Set Select Register
 * RtMdutCtrl    -- Multi DUT control fields
 */


typedef enum {
  RT_MD_DUT0 = 0,
  RT_MD_DUT1 = 1,
  RT_MD_DUT2 = 2,
  RT_MD_DUT3 = 3,
  RT_MD_DUT4 = 4,
  RT_MD_DUT5 = 5,
  RT_MD_DUT6 = 6,
  RT_MD_DUT7 = 7,
  RT_MD_ZERO = 8
} RtMdut;


enum RtMdutEn {
  RT_MD_EN_NONE = 0,
  RT_MD_EN_DUT0 = 1<<0,
  RT_MD_EN_DUT1 = 1<<1,
  RT_MD_EN_DUT2 = 1<<2,
  RT_MD_EN_DUT3 = 1<<3,
  RT_MD_EN_DUT4 = 1<<4,
  RT_MD_EN_DUT5 = 1<<5,
  RT_MD_EN_DUT6 = 1<<6,
  RT_MD_EN_DUT7 = 1<<7,
  RT_MD_EN_ALL  = 0xff
};


enum RtMdutSet {
  RT_MD_SET0    = 1<<0,
  RT_MD_SET1    = 1<<1,
  RT_MD_SET2    = 1<<2,
  RT_MD_SET3    = 1<<3,
  RT_MD_SET_ALL = 0xf
};

enum RtMdutLoadSet {
  RT_MD_LD_STAY	= 0,
  RT_MD_LD_NEW	= 1, 
  RT_MD_LD_FAIL	= 2,
  RT_MD_LD_AND	= 3,
  RT_MD_LD_OR	= 4,
  RT_MD_LD_XOR	= 5,
  RT_MD_LD_NOR	= 6
};


typedef struct {
  BOOL sf_one; // TRUE=sf from one omnis; FALSE=sf from all omni
  BOOL pf;     // TRUE=select pf; FALSE=select sf
  unsigned long dut_en; // RtMdutEn enum                // UINT
  BOOL rst_en;
  unsigned long set0;       // UINT            
  unsigned long set1;       // UINT
  unsigned long set2;       // UINT
  unsigned long set3;       // UINT
  unsigned long fdut;     // use enum RtMdutEn   UINT
  unsigned long fdut_inv; // use enum RtMdutEn   UINT
  unsigned long ddut;     // use enum RtMdutEn   UINT
  unsigned long cfg0;     // UINT
  unsigned long cfg1;     // UINT
  BOOL stop_en;
} RtMdutCtrl;

/*
 * EMU Controller
 * --------------
 * RtEmu        -- for the two EMUs per board
 * RtDbmAddrSrc -- DBM address source mux macros
 * RtEcrAddrSrc -- ECR address source mux macros
 * RtEmuMod     -- EMU Address and Data Main/Alt Mode macros
 * RtEmuCfg     -- Select one of the sets from PG_EM_FF_ES_MX0/1/2/3, 
 *                 PG_EM_FF_DAT_MX0/1/2/3, PG_EM_ACT0/1/2/3
 * RtEmuDataMuxDbm -- for the four DBM data muxes
 * RtEmuDataMuxLvm -- for the four LVM data muxes
 * RtEmuCfgCtrl    -- for active, ftset and data configuration 
 *                    controlled by uram bits.
 */


typedef enum {
	RT_EMU0    = 1<<0,
	RT_EMU1    = 1<<1,
	RT_EMU_ALL = 3
} RtEmu;


typedef enum {
  RT_DBM_ADDR_SRC_LOG_M = 0,
  RT_DBM_ADDR_SRC_LOG_N = 1,
  RT_DBM_ADDR_SRC_DG_M  = 2,
  RT_DBM_ADDR_SRC_DG_N  = 3
} RtDbmAddrSrc;


typedef enum {
  RT_ECR_ADDR_SRC_LOG_M = 0,
  RT_ECR_ADDR_SRC_LOG_N = 1
} RtEcrAddrSrc;


typedef enum {
  RT_EMU_MOD_ALG = 0,
  RT_EMU_MOD_LVM = 1,
  RT_EMU_MOD_DBM = 2,
  RT_EMU_MOD_ECR = 3
} RtEmuMod;


enum RtEmuCfg{
	RT_EMU_CFG0	= 1<<0,
	RT_EMU_CFG1	= 1<<1,
	RT_EMU_CFG2	= 1<<2,
	RT_EMU_CFG3	= 1<<3,
	RT_EMU_CFG_ALL = 0xf
};


typedef struct {
	unsigned long dbm0_dgm;     // UINT
	unsigned long dbm0_dgn;     // UINT
	unsigned long dbm1_dgm;     // UINT
	unsigned long dbm1_dgn;     // UINT
} RtEmuDataMuxDbm;


typedef struct {
	unsigned long lvm_m;    // UINT
	unsigned long lvm_n;    // UINT
	unsigned long lvm_o;    // UINT
	unsigned long lvm_p;    // UINT
} RtEmuDataMuxLvm;


typedef struct {
	BOOL act_en;
	BOOL ftset_emu1;
	unsigned long dbm0_dgm;     // UINT
	unsigned long dbm0_dgn;     // UINT  
	unsigned long dbm1_dgm;     // UINT
	unsigned long dbm1_dgn;     // UINT
	unsigned long lvm_m;        // UINT
	unsigned long lvm_n;        // UINT
	unsigned long lvm_o;        // UINT
	unsigned long lvm_p;        // UINT
} RtEmuCfgCtrl;



///////////////////////////////////////////////////////////////////////////
// rt_cal.h
//
///////////////////////////////////////////////////////////////////////////
typedef enum {
  // terminator 
  CAL_NULL = 0,
  CAL_FLASH_HDR,
  // PMU 
  CAL_PMU_ADC,
  CAL_PMU_MV,
  CAL_PMU_FV,
  CAL_PMU_MI_RNG0,
  CAL_PMU_MI_RNG1,
  CAL_PMU_MI_RNG2,
  CAL_PMU_MI_RNG3,
  CAL_PMU_MI_RNG4,
  CAL_PMU_FI_RNG0, 
  CAL_PMU_FI_RNG1,
  CAL_PMU_FI_RNG2, 
  CAL_PMU_FI_RNG3,
  CAL_PMU_FI_RNG4, 
  CAL_PMU_FFV,
  // PE Level 
  CAL_LVL_VIH,
  CAL_LVL_VIL,
  CAL_LVL_VOH,
  CAL_LVL_VOL,
  CAL_LVL_IOH_RNG0,
  CAL_LVL_IOH_RNG1,
  CAL_LVL_IOH_RNG2,
  CAL_LVL_IOH_RNG3,
  CAL_LVL_IOH_RNG4,
  CAL_LVL_IOH_PNT2,
  CAL_LVL_IOH_PNT1,
  CAL_LVL_IOH_PNT0,
  CAL_LVL_IOL_RNG0,
  CAL_LVL_IOL_RNG1,
  CAL_LVL_IOL_RNG2,
  CAL_LVL_IOL_RNG3,
  CAL_LVL_IOL_RNG4,
  CAL_LVL_IOL_PNT2,
  CAL_LVL_IOL_PNT1,
  CAL_LVL_IOL_PNT0,
  CAL_LVL_VT,
  CAL_LVL_VIHH,
  CAL_PE_CAP,
  // DPS 
  CAL_VCC0_MAIN,
  CAL_VCC0_ALT,
  CAL_VCC0_ILOCMP,
  CAL_VCC0_IHICMP,
  CAL_VCC0_ILIMIT,
  CAL_VCC0_IMON,
  CAL_VCC1_MAIN,
  CAL_VCC1_ALT,
  CAL_VCC1_ILOCMP,
  CAL_VCC1_IHICMP,
  CAL_VCC1_ILIMIT,
  CAL_VCC1_IMON,
  CAL_VPP0_MAIN,
  CAL_VPP0_ALT,
  CAL_VPP0_ILOCMP,
  CAL_VPP0_IHICMP,
  CAL_VPP0_ILIMIT,
  CAL_VPP0_IMON,
  CAL_VPP1_MAIN,
  CAL_VPP1_ALT,
  CAL_VPP1_ILOCMP,
  CAL_VPP1_IHICMP,
  CAL_VPP1_ILIMIT,
  CAL_VPP1_IMON,
  // PE Clamp 
  CAL_VCH_MAIN,
  CAL_VCH_ALT,
  CAL_VCH_ALRM,
  CAL_VCH_IMON,
  CAL_VCL_MAIN,
  CAL_VCL_ALT,
  CAL_VCL_ALRM,
  CAL_VCL_IMON,
  // TG CVRN 
  CAL_CVRN_CHAN,
  CAL_CVRN_UTIL,
  // TDR 
  CAL_RISE_TIME_REF,
  CAL_PATHS,
  // CAL_RAM 
  CAL_RAM_MUX_OFF,
  CAL_RAM_MUX_ON,
  // CAL_REG 
  CAL_CAL_REG_CHAN,
  CAL_CAL_REG_UTIL,
  // S2S 
  CAL_S2S_BY_MODE,
  // CLK10_CLK2P5 
  CAL_CLK10_CLK2P5_CHAN,
  CAL_CLK10_CLK2P5_UTIL

} CalsetEnum;

/* Cal Flash Header */

const int MAX_CAL_ITEMS	=500;

typedef struct {
	char	    flash_name[30];				// Intel 28F128J3A 
	unsigned long	version;			       		// flash table version
	unsigned long	key_list[MAX_CAL_ITEMS];     		// key list for item 1 to N 
	unsigned long	size_list[MAX_CAL_ITEMS];   		// size list for item 1 to N 
	unsigned short	 block_list[MAX_CAL_ITEMS];	// block list for item 1 to N 
	unsigned long offset_list[MAX_CAL_ITEMS];  		// offset list for item 1 to N
	unsigned long n_cal;								// number of cal items 
	unsigned long n_bytes;							// number of total bytes for all the calsets, include header size 
	char caltime[60];						// time when calibration is stored 
} CalFlashHdrStruct; 

typedef struct {
  unsigned long vRef;  // dac4: DZ based 5V cal factor 
  double iRef[5];
  int valid;
} CalExtRefStruct;


//##ModelId=3FCF75A102F0
typedef enum {
	RT_ADJ_DL  = RT_FMT_DL ,
	RT_ADJ_DH  = RT_FMT_DH ,
	RT_ADJ_DD  = RT_FMT_DDG_M ,
	RT_ADJ_DD_ = RT_FMT_DDG_N ,
	RT_ADJ_DZ  = RT_FMT_DZ ,
	//RT_ADJ_DVHH= RT_FMT_DVHH ,
	RT_ADJ_DCNT= RT_FMT_DCNT ,
	RT_ADJ_EL  = RT_FMT_EL ,
	RT_ADJ_EH  = RT_FMT_EH ,
	RT_ADJ_ED  = RT_FMT_EDG_M ,
	RT_ADJ_ED_ = RT_FMT_EDG_N ,
	RT_ADJ_EM  = RT_FMT_EDG_O,
	RT_ADJ_DC  = RT_FMT_DC ,
	RT_ADJ_OW  = RT_FMT_OW ,
	RT_ADJ_ECNT= RT_FMT_DCNT ,
	RT_ADJ_EALL,
	RT_ADJ_DALL
} AdjEdgeFmt ;

/////////////////////////////////////////////////////////////////////////////////////////////
// rt_ox.h
//
/////////////////////////////////////////////////////////////////////////////////////////////
typedef struct {
	uint64_t        dat[3]; // 48-bit channel fail capture data
        unsigned long   stil;
} RtMcFc; // Lisa: Created on 12/8/2004

typedef enum {
	RT_MC_BIT_X3 = 0,
	RT_MC_BIT_X4 = 1,
	RT_MC_BIT_X1 = 2,
	RT_MC_BIT_X2 = 3 
} RtMcBitMod; // Lisa: Created on 9/10/2004

// LVM mode: number of 32-bit data in the bit mode 
typedef enum {
	RT_MC_32_DAT_BIT_X3 = 6,
	RT_MC_32_DAT_BIT_X4 = 8,
	RT_MC_32_DAT_BIT_X1 = 3,
	RT_MC_32_DAT_BIT_X2 = 5 
} RtMcBitMod32Dat; // Lisa: Created on 9/20/2004

// Rev. B ECR mode: number of 32-bit data in the bit mode 
typedef enum {
	RT_MC_FC_32_DAT_BIT_X3 = 2,
	RT_MC_FC_32_DAT_BIT_X4 = 0,
	RT_MC_FC_32_DAT_BIT_X1 = 5, 
	RT_MC_FC_32_DAT_BIT_X2 = 3 
} RtMcFcBitMod32Dat; // Lisa: Created on 12/2/2004

typedef enum {
	RT_MC_FC_FO = 0, // fail only
	RT_MC_FC_ALWAYS = 1, // always
	RT_MC_FC_USER = 2 // user controlled, by FC field
} RtMcFcMod; // Lisa: Created on 12/7/2004

typedef enum {
	RT_OX_COMB    = 0,
	RT_OX_BGND_LD = 1,
	RT_OX_MIX     = 2
} RtOxCfgMod;

#define RT_OX_EMU_ODD  2000 /* all odd EMUs controlled by one ETX */

typedef enum {
	RT_OX_EDG_X1 = 0,
	RT_OX_EDG_X2 = 1,
	RT_OX_EDG_X4 = 2
} RtOxEdg;


typedef enum {
	RT_OX_ECR_X1   = 0,
	RT_OX_ECR_X2   = 1,
	RT_OX_ECR_X4   = 2,
	RT_OX_ECR_X8   = 3,
	RT_OX_ECR_X9   = 4,
	RT_OX_ECR_X16  = 5,
	RT_OX_ECR_X18  = 6,
	RT_OX_ECR_X32  = 7,
	RT_OX_ECR_X36  = 8,
	RT_OX_ECR_X48  = 9,
	RT_OX_ECR_X64  = 10,
	RT_OX_ECR_X72  = 11,
	RT_OX_ECR_X96  = 12,
	RT_OX_ECR_X192 = 13,
	RT_OX_DBM_X1   = RT_OX_ECR_X1,
	RT_OX_DBM_X2   = RT_OX_ECR_X2,
	RT_OX_DBM_X4   = RT_OX_ECR_X4,
	RT_OX_DBM_X8   = RT_OX_ECR_X8,
	RT_OX_DBM_X9   = RT_OX_ECR_X9,
	RT_OX_DBM_X16  = RT_OX_ECR_X16,
	RT_OX_DBM_X18  = RT_OX_ECR_X18,
	RT_OX_DBM_X32  = RT_OX_ECR_X32,
	RT_OX_DBM_X36  = RT_OX_ECR_X36,
	RT_OX_DBM_X64  = RT_OX_ECR_X64,
	RT_OX_DBM_X72  = RT_OX_ECR_X72,
	RT_OX_LVM_96X1 = RT_OX_ECR_X1,
	RT_OX_LVM_96X2 = RT_OX_ECR_X2,
	RT_OX_LVM_48X1 = RT_OX_ECR_X4,
	RT_OX_LVM_48X2 = RT_OX_ECR_X8
} RtOxDataWdth;


typedef enum {
	RT_OX_BGND_LD_E0S0      = 0, // Partitioned Mode, SRAM0 of EMU0
	RT_OX_BGND_LD_E0S1      = 1, // Partitioned Mode, SRAM1 of EMU0
	RT_OX_BGND_LD_E1S0      = 2, // Partitioned Mode, SRAM0 of EMU1
	RT_OX_BGND_LD_E1S1      = 3, // Partitioned Mode, SRAM1 of EMU1
	RT_OX_BGND_LD_E0E1S0    = 4, // Partitioned Mode, SRAM0 of both EMUs
	RT_OX_BGND_LD_E0S0_E1S1 = 5, // Partitioned Mode, SRAM0 of EMU0 and SRAM1 of EMU1
	RT_OX_BGND_LD_E0S1_E1S0 = 6, // Partitioned Mode, SRAM1 of EMU0 and SRAM0 of EMU1
	RT_OX_BGND_LD_E0E1S1    = 7, // Partitioned Mode, SRAM1 of both EMUs
	RT_OX_MIX_E0E1S0    = RT_OX_BGND_LD_E0S0, // Complex Mode, SRAM0 of both EMUs
	RT_OX_MIX_E0E1S1    = RT_OX_BGND_LD_E0S1, // Complex Mode, SRAM1 of both EMUs
	RT_OX_COMB_E0S0S1   = RT_OX_BGND_LD_E0S0, // Combined Mode, SRAM0+SRAM1 of EMU0
	RT_OX_COMB_E1S0S1   = RT_OX_BGND_LD_E0S1, // Combined Mode, SRAM0+SRAM1 of EMU1
	RT_OX_COMB_E0E1S0S1 = RT_OX_BGND_LD_E1S0  // Combined Mode, SRAM0+SRAM1 of both EMUs
} RtOxDmaCfg; 


typedef struct {
// emu_mod has to be set BEFORE dma_cfg! 
	RtOxCfgMod emu_mod;   // together with dma_cfg determine which SRAM to work with DRAM
	RtOxDmaCfg dma_cfg;
	unsigned long       dram_addr; // DRAM start address  UINT
	unsigned long       sram_addr; // DRAM start address  UINT
	unsigned long       size;      // dma depth           UINT
} RtOxDma;

/*
 * LVM mode
 * --------
 */
#define PHY2LGC_ADD_MAX 4

// maximum number of 48-bit channel data in one vector
#define MAX_LVM_48BIT_CHAN_DATA_PER_VECTOR      4 

typedef struct {
   /* for 1 bit mode, only dat[0] is used;
      for 2 bit mode, only dat[0] and dat[1] are used;
      for 3 bit mode, only dat[0], dat[1], dat[2] are used;
      for 4 bit mode, dat[0] to dat[3] are all used;
    */
	uint64_t dat[MAX_LVM_48BIT_CHAN_DATA_PER_VECTOR];        
	unsigned long   rpt;
	unsigned long   tset;
	unsigned long   fset;
        unsigned long   stil;
	BOOL   stv;
	BOOL   scop;
	BOOL   ignf;
        BOOL   fc_start;
        BOOL   fc_end;
} RtMcLvm;

typedef struct {
	uint64_t dat[PHY2LGC_ADD_MAX];              // UINT64
	unsigned long   rpt[PHY2LGC_ADD_MAX];       // UINT
	unsigned long   tset[PHY2LGC_ADD_MAX];      // UINT
	unsigned long   fset[PHY2LGC_ADD_MAX];      // UINT
	BOOL   stv[PHY2LGC_ADD_MAX];
	BOOL   scop[PHY2LGC_ADD_MAX];
	BOOL   ignf[PHY2LGC_ADD_MAX];
} RtOxLvm;

/*
 * BIST
 * ----
 * RtOxBistMod  -- BIST mode
 * RtOxBistShft -- BIST shift mode
 * RtOxBist     -- BIST setting before start the process
 * RtOxBistFail -- BIST readback data after the process
 */

typedef enum {
	RT_OX_BIST_RD    = 0,
	RT_OX_BIST_WR    = 1
} RtOxBistMod;


typedef struct {
	EmuRamData   dat_1st; // nine UINT 
	RtOxBistMod  mod;
	BOOL shft;
	BOOL inv;
	unsigned long startaddr; // for SRAM, bank 0 and bank 1 comprise a whole addr space  UINT
	unsigned long endaddr;   // UINT
} RtOxBist;


typedef struct {
	unsigned long addr;  // UINT
	EmuRamData exp;
	EmuRamData act;
} RtOxBistFail;

/*
 * RA - RFC, CFC, TFC, SFC
 * -----------------------
 * RtOxRaAddr   -- RA address
 * RtOxUpdtMod  -- RA update mode
 * RtOxFailCntr -- RA fail counter (count/overflow)
 */

#define RT_OX_RFC_N_SCTR	S_OX_RA_RFC_ADD_ACTV  // number of RFC or SFC sectors
#define RT_OX_CFC_N_SCTR	S_OX_RA_CFC_ADD_ACTV  // number of CFC sectors

enum RtOxRaAddr {
	RT_OX_ADDR_COL = 0,
	RT_OX_ADDR_ROW = 16,
	RT_OX_ADDR_LO  = 32,
	RT_OX_ADDR_HI  = 33
};


typedef enum {
	RT_OX_UPDT_NO  = 0, // no change
	RT_OX_UPDT_DEC = 1, // decrement
	RT_OX_UPDT_INC = 2  // increment
} RtOxUpdtMod;


typedef struct {
	unsigned long  cntr;   // RFC: bit[7:0], CFC: bit[7:0], SFC: bit[16:0]
	BOOL ovflow; // RFC: bit[8],   CFC: bit[8],   SFC: bit[17]
} RtOxFailCntr;

/*
 * RA - SCAN
 * ---------
 * RtOxScanMod -- RA scan mode
 */


typedef enum {
	RT_OX_SCAN_NORM  = 0, // OX_RA_CLR_SET_EN[0]=0
	RT_OX_SCAN_CLEAR = 1, // OX_RA_CLR_SET_EN[0]=1, OX_RA_CLR_SET_EN[1]=0
	RT_OX_SCAN_SET   = 2  // OX_RA_CLR_SET_EN[0]=0, OX_RA_CLR_SET_EN[1]=1
} RtOxScanMod;


/* 
 * handy macros used to scale analog magnitude into runtime standard
 * internal units which are:
 *              V : in uV
 *              I : in nA
 *              R : in ohM
 *              T : in pS
 *				D : in degrees C
 */

/* 
 * Convert REAL to RT value
 *
 * If the following macros are used with constants (i.e. NSEC(100.0))
 * the compiler will do the conversion and there will be no runtime
 * cost. Using variables will cause floating point math to be done
 * at runtime which is discouraged.
 */
#define VOLT(x)      ((VVAL)((x)*1.0e6))
#define MVOLT(x)     ((VVAL)((x)*1.0e3))
#define UVOLT(x)     ((VVAL)(x))

#define AMP(x)       ((IVAL)((x)*1.0e9))
#define MILLIAMP(x)  ((IVAL)((x)*1.0e6))
#define MICROAMP(x)  ((IVAL)((x)*1.0e3))
#define NANOAMP(x)   ((IVAL)(x))

#define SEC(x)       ((TVAL)((x)*1e12+.5))
#define MSEC(x)      ((TVAL)((x)*1e9+.5))
#define USEC(x)      ((TVAL)((x)*1e6+.5))
#define NSEC(x)      ((TVAL)((x)*1e3+.5))
#define PSEC(x)      ((TVAL)((x)+.5))

#define OHM(x)       ((INT)(x))
#define KOHM(x)      ((INT)((x)*1.0e3))
#define MOHM(x)      ((INT)((x)*1.0e6))

/*
 * LSB weights (and their inverse) for each type of unit
 */
#define VOLT_LSB	 (1.0E-6)
#define AMP_LSB		 (1.0E-9)
#define SEC_LSB		 (1.0E-12)
#define TEMP_LSB     (1.0)
#define OHM_LSB		 (1.0)
#define VOLTI_LSB    (1.0E+6)
#define AMPI_LSB     (1.0E+9)
#define SECI_LSB     (1.0E+12)
#define TEMPI_LSB    (1.0)
#define OHMI_LSB     (1.0)

/* 
 * Convert RT value to REAL.
 */
#define REALVOLT(x)  (x*VOLT_LSB)
#define REALAMP(x)   (x*AMP_LSB)
#define REALSEC(x)   (x*SEC_LSB)
#define REALTEMP(x)  ((double)x)

/*
 * Enumerations for each kind of unit
 */
typedef enum {
	RT_NOUNITS=0,
	RT_VOLTAGE,
	RT_CURRENT,
	RT_TIME,
	RT_TEMPERATURE,
	RT_RESISTANCE,
	RT_NUMUNITTYPES
} RtUnitType;


/******************************************
 ***           Search Routine           ***
 ******************************************/
//##ModelId=3FCF75B5010D
#define RT_LINEAR  0
#define RT_BINARY  1
#define RT_PULSE   2

typedef struct{ 
  int search_type;            /* binary or linear */
  // 32_to_64_porting
  unsigned int *vplist;      /* pointer to vplist */  //UINT
  REAL lo_limit;              /* low end of the search */
  REAL hi_limit;              /* high end of the search */
  REAL lsb;                   /* system resolution */
  int low_pass;               /* flag, true if no fails are expected at lo_limit */
  unsigned long rule;         /* number of fails which determines value has been found */  //UINT
  REAL fail_val;              /* value assigned to channel if it failed */
  REAL *search_val;           /* pointer to array of search results values*/
  // 32_to_64_porting
  void (*setup_run)(unsigned int*);   /* this functions will load up the hardware, run the
                                          patgen burst, and collect the fail counter data 
                                          into fail-results array */ //UINT
  RtTgFmt* drvFmts ;			/* The next four are in effect bypass arguments to setup_run*/
  RtTgFmt* cmpFmts ;			/* these arguments are not the business of search itself */
  RtTgEdge* drvEdges ;			/* so they need not be added to the formal argument list */
  RtTgEdge* cmpEdges ;
} SEARCH;

/* Init value for R_TG_FMT_FAIL_MOD, sets it to accomodate seperate
   LC/HC response instead of regular ignore-fail or expect-valid
   this register is per edge, so some channels, some edges may still
   be used to do expect valid but this will not be the default.
*/
#define RT_TG_INIT_IGN_FAIL_MOD_SEP_LC_HC 0x55
#define RT_TG_INIT_IGN_FAIL_MOD_EXP_VLD	0xaa
#define RT_TG_INIT_IGN_FAIL_MOD_NORMAL 0x0
//added the fail mode for diamond in which
//defines the separate LC_HC mode for the 'D' edge only
//hcai 12/6/2004 added for independent compare of the high comparator 
//and low comparator CR CSC00046482
#define RT_TG_INIT_IGN_FAIL_MOD_SEP_LC_HC_D 0x6a

/* maximum value to program as timing value to an edge
the timing value register is 22bit =  0x3fffff
take away 0x1ff for period residue
take away 0xfff for maximum cal value 
take away 0xff  for maximum value for TG Offset register
anything greater than this is at risk of misprogramming. 
*/
#define RT_TG_MAX_TIM  0x3FED02
	

#define RT_TG_MIN_PERIOD		0x200 /*10ns*/
#define RT_TG_MIN_EXP_PERIOD	(RT_TG_MIN_PERIOD * 256) /*10ns*/
#define RT_TG_MAX_PERIOD		0xFFFFFF
#define RT_TG_MIN_KPERIOD		10000 /*10ns*/
#define RT_TG_MAX_KPERIOD		327679000 /*can go a wee bit over that...*/
#define RT_MAX_ESET			64
#define RT_MAX_FSET			256
#define RT_MAX_TSET			256
/*
 * Lisa: 6/22/2004  Changed RT_TG_DEFAULT_PERIOD from 0x400 (20ns) to 0x200
 * (10ns) for SF synchronization between OMNI0 and OMNI1 on one DPIN96 board.
 */
#define RT_TG_DEFAULT_PERIOD	        0x200
#define RT_TG_TIM_LSB			19.53125e-12
#define RT_TG_TIM_EXP_LSB		(RT_TG_TIM_LSB / 256) /* 76.293945313fs */

class RtActivePeriod {
 private:
    long double _periodRatio;
    double _periodLSB;
    double _periodExpLSB;

    void calcActivePeriodLSB() {
        _periodLSB = _periodRatio * RT_TG_TIM_LSB;
        _periodExpLSB = _periodRatio * RT_TG_TIM_EXP_LSB;
    }

    static RtActivePeriod * _instance;
 protected:
    // copy constructor
    RtActivePeriod(const RtActivePeriod &rtPer); // disallowed
    // constructor
    RtActivePeriod() {
        _periodRatio = 1.0;
        _periodLSB = RT_TG_TIM_LSB;
        _periodExpLSB = RT_TG_TIM_EXP_LSB;
    }

 public:
    // destructor
    ~RtActivePeriod();
    static RtActivePeriod * Instance() {
        if (_instance == NULL)
            _instance = new RtActivePeriod();
        return _instance;
    }
    void setActivePeriodRatio(long double ratio) {
        _periodRatio = ratio;
        calcActivePeriodLSB();
    }
    const long double getActivePeriodRatio() const { return _periodRatio; }
    const double getActivePeriodLSB() const { return _periodLSB; }
    const double getActivePeriodExpLSB() const { return _periodExpLSB; }
};

#endif  //RT_COMMON
