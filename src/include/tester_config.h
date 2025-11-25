#if !defined(TESTER_CONFIG_H)
#define TESTER_CONFIG_H

/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.

    File: tester_config.h

    Created:  Mark Deome,  Date: 1-30-90

    Purpose: Tester dynamic configuration structures

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-7-90  .MED. 	Removed TC dynamic config structure and moved it to
			the shmem_struct so multiple processes can use it. Also
			moved tester config stuff from tr_typedefs.h to here.
	3-8-90  .MED.	Added macros for RTLS pin group config checks.
	3-12-90 .MED.	Changed pin_def macros to use -1 as no pin available.
	6-14-90 .MED.	Moved RTLS dynamic config structure to here from shmem_struct.h.
        4-14-93  ERD    Changed PMU_PER_TPA to 2 for DS
       04-19-93 .JNN.   Added FARM definitions for DS.
        5-19-93 .TJL.   Added adc bus enumeration for DS.
       05-27-93 .JNN.   Split DS definitions into D100 & D50 definitions.
       06-07-93 .JNN.   Added PINS_PER_EMM & PINS_PER_WTM for D50.  And MAX_PAT definition for D50.
       06-07-93 .TJL.   Added methods for DUTP configuration.
       06-21-93 .WRC.   Added methods for DS PPMU force voltage and force current functions
       06-28-93 .WRC.   Added methods for DS PPMU measure voltage and measure current functions
       09-02-93 .JNN.   Temporarily changed max pins for D50 to 256.
       09-28-93 .TJL.   Added method GetAdcVMRange() to EV_TpaDConfig class. (DS only)
       10-05-93  vas    Added MAX_BDS_PER_TPA and MAX_BDS_PER_SYS definitions
       10-21-93  vas    Revised MAX_BDS_PER_TPA for D50 and D100
       11-23-93  vas    Revised MAX_BDS_PER_TPA for MMP
       12-09-93  vas    #define statement cleanup
       01-25-94  vas    Revised with EMM and WTM related names for Delta Series instead of TSSM and WCM names
       01-31-94  vas    Revised MAX_BDS_PER_TPA for D50 and D100 to add TPAT boards
       03-28-94  vas    Added macro EVr_CHAN_CHECK
       04-22-94  vas    Removed 256 pin limit for D50 (PINS_PER_TPA, etc)
       04-27-94  vas    Revised MAX_BDS_PER_TPA for D100
       04/30/94 -mpb-   Corrected size of EVc_PMU_VM_SIZE.
       06/06/94  vas    Added MAX_CPM_BOARDS
       09/08/94  vas    Added definition of config_errors.txt filename
       09/16/94  vas    Added PINS_PER_DWSM
       01/25/95  vas    Added macro EVr_TPAT_CHAN_CHECK for D50 and TPAT definitions
       06/01/95 ISOBE   Added some global variables for D50, D50C and DET timing conversion.
       07/11/95  vas    Corrected definition of PINS_PER_PPMU for MM
       01/05/96  vas    Revised MAX_BDS_PER_TPA D100 to add APS boards
       01/28/96  mm     Added ASPUHR_PER_HEAD limit.
       12/09/96  vas    Revised for Delta NT
       12/12/96  vas    Corrected PINS_PER_WTM for Delta NT
       12/19/96  vas    Revised for Delta NT (SPR LTXtr08407)
       01/10/97  vas    Revised MAX_BDS_PER_TPA for Delta NT (SPR LTXtr08407)
       04/07/97  vas    Revised TOTAL_TIMING_SETS & TPATs for Delta NT (SPR LTXtr08407)
       08/20/97  hfz    Added "TOTAL_GLOBAL_PERIODS" for DNT (SPR LTXtr12473)
       11/25/97  vas    Corrected EV_MAX_RLifM_SIZE & added PINS_PER_TSEQ for Delta NT (SPR LTXtr12096)
       08/05/98  vas    Updated macro EVr_TPAT_CHAN_CHECK for HF (SPR LTXtr22232)
       07/29/98  vas    Revised for Fusion HF configuration (SPR LTXsj20758)
       08/13/98  vas    Revised for PECHF board (SPR LTXsj22352)
       10/26/98  vas    Revised to expand tester pins to 1024 for Fusion HF (SPR LTXsj22201)
       12-02-98  vas    Added check for TSINTs used by test program (SPR LTXun01461)
       02/12/99  vas    Further updates to 1024 pins for Fusion HF (SPR LTXun02576)
       04/12/99 -mpb-   Moved timing cal related defines to this file. (SPR LTXun3264)
       05-24-99  vas    Revised for HSDC board (SPR LTXun04326)
       06-02-99  vas    Revised hsdc_map structure name for HSDC board (SPR LTXun04326)
       06-08-99  vas    Base Period Primitive Support for Fusion HF (SPR LTXun03974)
       07-21-99  vas    Added tester config baseline for Fusion HF (SPR LTXun05617)
       09-10-99  vas    Update TSW For Two Test Heads (SPR LTXun05291)
         000412 -mpb-   LTXun09633 - Update EVc_MAX_TG_COMP_MARKERS for VX500.
       04-13-00  vas    Update VX500 DPM to 64M (SPR LTXun10607)
       06-23-00 -vas-   Revised DPRO/FLMY board type to EVb_DPRO (SPR LTXun08265)
       07-05-00  eyy	Update for the Action Bus Distribution Board (SPR LTXun11993)
       11-07-00  vas    Added TLBD2 to config (SPR LTXun13892)
       12-22-00  jw     Added PINS_PER_CBIF (SPR LTXun14702)
       01-10-01  jw     Added variable BusType into struct tpa_dconfig_t.
                        Added BusType and accessor GetBusType() into class
                        EV_TpaDConfig. (SPR LTXun14702)
       01-18-01 -vas-   Added VX4 board types (SPR LTXun15189)
       02-27-01 -vas-   Added VX4 PE board type (SPR LTXun15824)
       01-18-02  jcp    Added DvmHwDecomp variable to struct tpa_dconfig_t.
       10-05-01 -din-   Added VX4 CPM memory(SPR LTXun18279)
       05-05-03 -vas-   Added GetPECType() and PEType[] (SPR 74258)
       05-23-03 -vas-   Added evC_TesterType global (SPR 74258)
       08-09-04  vas    Added PECVX/JPEC GTO boards to config (SPR 90653)

   ***************************************************************************** */
#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>
#endif

#if !defined(EVX_TYPES_HXX)
#include <evxa/EVX_Types.hxx>
#endif

#if !defined(TESTER_RESOURCE_H)
#include <evx_include/tester_resource.h>
#endif

#include <ev_hsio_enums.h>
#include <hsio_consts.h>

/* ***************************************************************************** */
/* * GLOBAL configuration definitions                                          * */
/* ***************************************************************************** */
#ifndef MAX_TPA
const int  MAX_TPA = 1;
#endif

const int  PINS_PER_PPMU = 1;
const int  PINS_PER_FARM = 16;	/* 16 pins per FARM */
const int  EV_PINS_PER_DPRO	=  128;
static const int32 EVc_PINS_PER_GROUP = 16;
/*static const int32 EVc_MAX_GROUPS = MAX_TESTER_PINS / EVc_PINS_PER_GROUP; */

/* stage 3 constants */
const int MAX_TESTER_PINS_ARRAYSIZE = 1024;

#if defined(PHASE_TM)
const int MAX_TESTER_PINS = MAX_TESTER_PINS_ARRAYSIZE;
#endif
#ifdef WIN32 //added for porting to ASLX
const int MAX_TESTER_PINS = MAX_TESTER_PINS_ARRAYSIZE;
#endif// WIN32 //added for porting to ASLX


const int PINS_PER_TPA = MAX_TESTER_PINS_ARRAYSIZE;
const int PINS_PER_TPAT = PINS_PER_TPA;
const int PPMU_PER_TPA = (PINS_PER_TPA/PINS_PER_PPMU);
const int MAX_CPM_BOARDS = (MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_FARM);  /* max amount of CPM boards */
const int EV_MAX_DPRO		= (MAX_TESTER_PINS_ARRAYSIZE/ EV_PINS_PER_DPRO);
const int EV_MAX_SOURCE_SYNC_MODE_SIZE = PINS_PER_TPA / 32 / 2;  /* 1 bit per pin pair and 32 bits per word.*/
const int EVP_PIN_BUFF_SIZE = PINS_PER_TPA / 32;  /* 32 pins per word */
const int EVP_SOURCE_SYNC_BUFF_SIZE = PINS_PER_TPA / 32 / 2;  /* 1 bit per pair of pins.  Need 2 modes (normal, SS). */
const int EVP_XOR_BUFF_SIZE = PINS_PER_TPA / 32 / 2;  /* 1 bit per pair of pins.  The pair of pins need to be in XOR (2.5Gbit mode). */
const int EVP_SOURCE_SYNC_MAX_PAIRS = PINS_PER_TPA / 2;  /* Need to be in pairs */
static const int32 EVc_MAX_GROUPS = PINS_PER_TPA / 16;



const int MAX_TEST_HEAD = 2;
const int MAX_TPAT = 1;
const int MAX_ANA = 2;					/* max amount of analog crates */
const int MAX_DIGITAL = 4;				/* max amount of digital crates */
const int MAX_QUAD = 4;
const int MAX_CONT = 0;					/* max amount of control crates */
const int MAX_PAT = 0;					/* max amount of pattern crates */
const int TOTAL_TIMING_SETS = 64;			/* 64 timeset per pin max */
const int TOTAL_HDM_TIMING_SETS = 8;                    /*  8 timeset per pin per global timeset in HDM mode for FX2 PatGens */
const int TOTAL_HFM_TIMING_SETS = 4;			/*  4 timeset per pin in HFM mode */
const int TOTAL_HDM_GLOBAL_PERIODS = 16;                /* 16 global period timesets in HDM mode for FX2 PatGens */
const int TOTAL_HFM_GLOBAL_PERIODS = 32;		/* 32 global periods in HFM mode for FXHS*/

const int EV_MAX_CPM_SIZE = 4096;			/* size of CPM memory */
const int EV_MAX_LOG_SIZE = 1024;			/* size of standard logs */
const int EV_MAX_LOG_SIZE_VALID = EV_MAX_LOG_SIZE - 24;	/* According to HW engineering last log locations may be corrupt */
const int EV_MAX_DPM_SIZE = 67108864;			/* size of DPM memory (minimum) As per FX1 tester */
//const int EV_MAX_DPM_SIZE = 134217728;			/* size of DPM memory (minimum) */
const int TOTAL_GLOBAL_PERIODS = 64;			/* 64 global periods */
const int TOTAL_WAVEFORM_SETS = TOTAL_TIMING_SETS * 2;	/* 128 waveform set per pin max */
const int EV_MAX_WTM_SIZE = 16352;			/* size of WTM memory minus 32 for 1 to 1 map */
const int EV_MAX_RLM_SIZE = 1024;			/* size of RLM memory */
const int EV_MAX_APG_SIZE = 256;			/* size of APG memory */

const int CHAN_PER_ABDB = 16;

const int MAX_CGEN = 4;		/* maximum amounts of CGENs */
const int MAX_SDPS_CONTROLLERS = 2;  /* Synchro DPS Controllers */
const int MAX_SPPS_SCPS_CONTROLLERS = 1;  /* Synchro PPS/CPS Controller */

const int PMU_PER_BOARD =  2;		/* PMUs per board */
const int ASPUHR_PER_HEAD = 64;      /* AspuHrs per head */

const int FIRST_HVDP_PIN = 512;      /* First HVDP pin always at 512 */
const int NON_HVDP_TYPE = 0;
const int HVDP_TYPE = 1;
const int HVDP_50V_TYPE = 2;

const int FIRST_GTO_PIN = 1023;
const int MAX_ABDB   =  1;		/* Number of ABDB Boards */


const int MAX_SDPS   =  6;              /* Number of DPS boards */
const int MAX_SCPS   =  8;              /* Number of CPS boards */
const int MAX_SECPS  =  4;              /* Number of ECPS boards */
const int MAX_SPPS   =  8;              /* Number of PPS boards */

const int DPS_PER_SOVI = 8;/* Number of DPSs per OVI board */
const int DPS_PER_SVI16 = 16;/*Number of DPSs per VI16 board */
const int DPS_PER_SVI16B = 16;/*Number of DPSs per VI16 board */
const int MAX_SOVI = 32;    /* Number of OVI boards */
const int MAX_SVI16 = 32;  /*  Number of VI16 boards */
const int MAX_SVI16B = 32;  /*  Number of VI16 boards */
const int DPS_PER_HCOVI = 8;/* Number of DPSs per OVI board */
const int MAX_HCOVI = 32;    /* Number of OVI boards */

const int DPS_PER_SDPS = 2;         /* Number of DPSs per DPS board */
const int DPS_PER_SCPS = 4;          /* Number of CPSs per CPS board */
const int DPS_PER_SECPS = 1;         /* Number of ECPSs per ECPS board */
const int DPS_PER_SPPS = 4;          /* Number of PPSs per PPS board */

// U2023 and beyond only support Xseries-FX1 system type.  All MaxSizes are determined here in tester_config.h just like original envision circa 1989.
const int MAX_DPS_ARRAYSIZE = (MAX_SOVI * DPS_PER_SOVI + MAX_SVI16 * DPS_PER_SVI16 +MAX_SVI16B *DPS_PER_SVI16B + MAX_HCOVI * DPS_PER_HCOVI );
const int MAX_DPS = ((MAX_SOVI * DPS_PER_SOVI) + (MAX_SVI16 * DPS_PER_SVI16) + (MAX_SVI16B * DPS_PER_SVI16B) + (MAX_HCOVI * DPS_PER_HCOVI) ); /*Number of DPS channels (32*8 + 32*16 + 32*16 + 32*8) */
const int DPS_PER_TPA_ARRAYSIZE  = MAX_DPS_ARRAYSIZE;
const int DPS_PER_TPA    = MAX_DPS;
const int MAX_DPS_CONTROLLERS = (MAX_SOVI + MAX_SVI16 + MAX_SVI16B + MAX_HCOVI ); /* MAX_DPS_CONTROLLERS is really the total number of source boards (32 + 32 + 32= 96 ) */
const int MAX_DPS_CONTROLLERS_ARRAYSIZE = (MAX_SOVI + MAX_SVI16 + MAX_SVI16B + MAX_HCOVI ); /* MAX_DPS_CONTROLLERS is really the total number of source boards */
const int MAX_CTMUX   = 1;

/* All the different boards we will want to import from IU DB */
/* Currently 9 : SDPS "source",  SDPS "control", */
/*               SCPS "pin",     SCPS "control", */
/*               SECPS "pin",                    */
/*               SPPS "pin",     SPPS "control"  */
/*               CTMUX "source", CTMUX "control"  */
const int MAX_SYN_IUS = 9;

/* Max number of boards to import from UI DB */
#define MAX_SYN_IU_BOARDS ( MAX_CTMUX + MAX_SDPS + MAX_SCPS + MAX_SPPS + MAX_SECPS \
							  + MAX_SDPS_CONTROLLERS + MAX_SPPS_SCPS_CONTROLLERS )

const int  ADC_PER_TPA    = (MAX_ANA);
const int  PMU_PER_TPA    = (PMU_PER_BOARD*MAX_ANA);
const int  CTMUX_PER_TPA  = MAX_CTMUX;
const int  CBITS_PER_TPA  = (128); 	/* 128 control bits */
const int  CBITS_PER_TPAT = (128);

const int  MAX_PMU = (PMU_PER_TPA);

#define MAX_TESTER_PINS_LIMIT (( MAX_TESTER_PINS >  FX1_MAX_TESTER_PINS) ?  FX1_MAX_TESTER_PINS : MAX_TESTER_PINS)
#define FX1_512PIN_MASK 0x1FF
#define FX1_32PEC_MASK 0x1F

const long double LR_BASE_PER_STEPS = 320.0;	// low resolution per Hz
const long double HR_BASE_PER_STEPS = 524288;	// FX synthesizer resolution per Hz
const long double LR2HR_BASEPER_MULTIPLIER = HR_BASE_PER_STEPS / LR_BASE_PER_STEPS;
const long double HR2LR_BASEPER_MULTIPLIER = LR_BASE_PER_STEPS / HR_BASE_PER_STEPS;

union U64to32Bit {
    int64 Bit64;
    int32 Bit32[sizeof(int64)/sizeof(int32)];

    U64to32Bit(int64 val = 0L) : Bit64(val) { };
    bool operator==(const U64to32Bit &ot) const { return Bit64 == ot.Bit64; }
};

const int  PINS_PER_PE = 16;		/* 16 pins per Pin Electronic Card */
const int  PINS_PER_PECHV = 8;	/* 8 usable pins per PECHV */
const int  PINS_PER_DWBF = 128;	/* 128 pins per DWBF */
const int  PINS_PER_WTM = 1;		/* pins per WTM word */
const int  PINS_PER_PSEL = 32;	/* pins per pattern select word */
const int  PINS_PER_FSU = 8;
const int  PINS_PER_LEV = 8;		/* pins per levels card */
const int  PINS_PER_CPM = 16;		/* pins per CPM memory card (FARM) */
const int  PINS_PER_DPM = 16;		/* pins per DPM memory card (FARM) */
const int  PINS_PER_PC = PINS_PER_FARM;
const int  PINS_PER_DWSM = 128 ;      /* pins per DWSM (DWBF board) */
const int  PINS_PER_TSEQ = 256 ;      /* pins per TSEQ (TSINT board) */
const int  PINS_PER_CBIF = 256 ;      /* pins per CBIF (CBIFNT or CBIFGL2 boards) */

/* Max number of IGENs */
const int  EV_MAX_SEGMENTS = 8;
const int  PINS_PER_PATI = 4;

const int  EVs_PIN_SS_CLEAR    =  0x00;
const int  EVs_PIN_IS_NON_DDR3 =  0x01;
const int  EVs_PIN_IS_DDR3     =  0x02;
const int  EVs_PIN_IS_DDR4     =  0x03;
const int  EVS_PIN_IS_DMM      =  0x10;


static const int32 EVc_PINS_PER_TSINT = 256;
static const int32 EVc_MAX_TSINTS = 4;
static const int32 EVc_PINS_PER_DWBFNT = 128;
static const int32 EVc_MAX_DWBFNTS = 8;
static const int32 EVc_MAX_TG_MARKERS = 8;
static const int32 EVc_MAX_TG_DRIVE_MARKERS = 4;
static const int32 EVc_MAX_TG_COMP_MARKERS = 4;

const int EVD_MAX_WSSELECTORS = 2;
const int EVD_MAX_MSD_MASKS = 4;
const int EVD_MAX_DRIVE_MARKERS = 4;
const int EVD_MAX_CMP_MARKERS = 4;

const int  MAX_BDS_PER_TPA = 320; // [0..63]=PEC, [64-127]=GTO, [128-191]=GTO_PIN, [192-255]=GPCB, [256-320]=Other Digital
const int  MAX_SYN_BOARDS_PER_SYS =  64;   // For Safety it increased 50->64

const int MAX_PINS = (MAX_TESTER_PINS_ARRAYSIZE*4);		/* Four is arbitrary */

const int  MAX_CBIT = (LAST_CBIT-FIRST_CBIT+1);
//const int  EV_DPS_MASK = (MAX_DPS-1);
const int  MAX_GPIB = 4	;	/* maximum GPIB ports */
const int  TOTAL_MARKERS = 6;
const int  MAX_BOARDS_PER_SYS = (MAX_BDS_PER_TPA+MAX_SYN_BOARDS_PER_SYS);

// HSIO definition

static const int32 EV_HSIO_TX_P_CHAN = (HSIO_TX_P_NORMALIZED_RES);
static const int32 EV_HSIO_TX_N_CHAN = (HSIO_TX_N_NORMALIZED_RES);
static const int32 EV_HSIO_RX_P_CHAN = (HSIO_RX_P_NORMALIZED_RES);
static const int32 EV_HSIO_RX_N_CHAN = (HSIO_RX_N_NORMALIZED_RES);
static const int32 EV_HSIO_CHANNELS_PER_LANE = (HSIO_NUM_RESOURCES_PER_LANE);
static const int32 EV_HSIO_CHANNELS_PER_SD   = (HSIO_NUM_RESOURCES_PER_SD);
static const int32 EV_HSIO_CHANNELS_PER_BRD  = (HSIO_NUM_RESOURCE_PER_INSTRUMENT);
static const int32 EV_HSIO_MAX_SD_NUM        = (HSIO_MAX_SD_PER_SYSTEM);
static const int32 EV_HSIO_MAX_CHANNEL       = (HSIO_MAX_RESOURCE_PER_SYSTEM);
static const int32 EV_HSIO_MAX_LANE_CHANNEL  = EV_HSIO_MAX_CHANNEL / EV_HSIO_CHANNELS_PER_LANE;

const int MAX_HSIO_SYS_BOARD_QTY = HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM;
const int MAX_HSIO_SYS_PIN_QTY = EV_HSIO_CHANNELS_PER_BRD * MAX_HSIO_SYS_BOARD_QTY;


// added these macros to help deal with SourceSync channels (1024 - 1152)  -Brune 9/2003
#define IS_PEC_CHAN(p) ((p >= 0) && (p < MAX_TESTER_PINS_ARRAYSIZE))
#define IS_SS_CHAN(p) (( p >= ev_FIRST_EXT_SS_CLOCK ) && ( p < ev_LAST_EXT_SS_CLOCK ))
#define IS_DIG_CHAN(p) (IS_PEC_CHAN(p) || IS_SS_CHAN(p))

#define MAP_SS_CHAN_TO_PEC_BD(n) (( n - SSCP0 ) & 0x3f )
#define MAP_SS_CHAN_TO_PEC_CHAN(n) (MAP_SS_CHAN_TO_PEC_BD(n) * PINS_PER_PE)

enum  tester_type_t {		/* tester types */
  EVc_TESTER_UNKNOWN,
  EVc_AM,			/* Arraymaster */
  EVc_VM,			/* Validmaster */
  EVc_VMP,			/* Validmaster Plus */
  EVc_MM,			/* Micromaster */
  EVc_MM2,			/* Micromaster II */
  EVc_MMP,			/* Micromaster Plus */
  EVc_SM,			/* Synchromaster */
  EVc_DM,			/* Deltamaster */
  EVc_QM,			/* Quantummaster */
  EVc_DMP,			/* Deltamaster Plus */
  EVc_D100,                     /* Delta Series D100 */
  EVc_D50,                      /* Delta Series D50 */
  EVc_D50C,                     /* Delta Series D50C */
  EVc_DET,                      /* DeltaET / AL7260 */
  EVc_PH4			/* replace with phase 4 machine name */
};

enum  dps_type_t {		/* DPS types */
  EVc_NO_DPS,
  EVc_DDPS2,			/* DDPS2 and DDPS3 */
  EVc_DDPS4,			/* DDPS4 */
  EVc_DPSPL,			/* DPSPL */
  EVc_DUTP			/* NGM, D100 & D50 DPS */
};

enum  pe_type_t {	/* PE types */
  EVc_NO_PE,
  EVc_PE_CMOS,			/* 90 ohm PECS */
  EVc_PE_CMOS_VM,		/* 90 ohm ValidMaster PECS */
  EVc_PE_BIMOS,			/* 50 ohm PE50 */
  EVc_PE_BIMOS_VM,		/* 50 ohm Validmaster PECS */
  EVc_PE_PLPC,			/* PLPC board */
  EVc_PE_FMAX,			/* FMAX board */
  EVc_PE_HIPER,			/* Hiper Card */
  EVc_PE_DS,                    /* D100 & D50 PEC */
  EVc_PE_HF,                    /* Fusion PEC */
  EVc_PE_CT,                    /* Fusion CT PEC */
  EVc_PE_VX,                    /* Fusion HF PECVX */
  EVc_JPEC,                     /* Fusion HF Javelin PEC */
  EVc_PE100,  	                /* NGM PE */
  EVc_CPEC,                     /* Fusion HF Crossbow PEC */
  EVc_PECVX_GTO,                /* Fusion HF PECVX/GTO PEC */
  EVc_JPEC_GTO,			/* Fusion HF JPEC/GTO PEC */
  EVc_PECVX_GTO_PIN,             /* Fusion HF GTO pin PEC */
  EVc_JPEC_GTO_PIN,              /* Fusion HF GTO pin PEC */
  EVc_PECFX,			/* Fusion HF PECFX */
  EVc_PECFX2,                   /* Fusion HF PECFX2 */
  EVc_PECHS,                    /* Fusion HF PECFX High Speed */
  EVc_PECFXHV,                  /* Fusion HF PECFX High Voltage */
  EVc_HSIO                      /* X-Series SERDES card */

};

typedef enum {
  EVc_standard_bus_b,
  EVc_glink_bus_b,
  EVc_unknown_bus_b
} evC_bus_type_t;


/* ***************************************************************************** */
/* board_id array */
/* ***************************************************************************** */

typedef enum {
EVb_BD_NOT_INSTALLED = 0,
EVb_DPROPL     = 0x008,
EVb_CTMUX      = 0x058,
EVb_HSDC       = 0x068,
EVb_PECHV      = 0x069,  /* High Voltage pin on HF/HFi (not the FXHV on X-Series) */
EVb_PECVX      = 0x06A,
EVb_FACB       = 0x06B,
EVb_VXBUF      = 0x06C,
EVb_TLBD3      = 0x06D,
EVb_TMBD       = 0x06E,
EVb_TMBD2      = 0x071,
EVb_FTBP       = 0x06F,
EVb_CBIFGL2    = 0x070,
EVb_DPROL      = 0x078,
EVb_FARMCT     = 0x079,
EVb_TPATHF     = 0x07B,
EVb_TLBD       = 0x07C,
EVb_TLBD2      = 0x07D,
EVb_PECCT      = 0x087,
EVb_PECHF      = 0x088,
EVb_TPAT2      = 0x0BE,
EVb_TPAT2A     = 0x0CD,
EVb_TPATNT     = 0x0CE,
EVb_FLMYDB     = 0x0D5,
EVb_DPRO       = 0x0D6,
EVb_FARMNT     = 0x0D9,
EVb_CBIFNT     = 0x0E3,
EVb_FARM500    = 0x0E4,
EVb_DWBFNT     = 0x0E9,
EVb_DWBFNTa    = 0x0EA,  /* DWBFNT modified by Ando */
EVb_DWBFCT     = 0x0EB,
EVb_TSI500     = 0x0F6,
EVb_TSINT      = 0x0F7,
EVb_TSI3       = 0x0FB,	 /* Valid substitute board of TSI500 */
EVb_FLMYHF     = 0x0F8,
EVb_TSICT      = 0x0F9,
EVb_TSINTa     = 0x0FA,  /* TSINT modified by Ando */
EVb_TRIGNT     = 0x0A0,  /* TRIGNT board in config */
EVb_JPEC       = 0x0A1,  /* Javelin PEC */
EVb_CPEC       = 0x0A2,  /* Crossbow PEC */
EVb_FAXB       = 0x0A3,
EVb_TMXB       = 0x0A4,
EVb_PECVX_GTO  = 0x0A5,  /* PECVX-GTO */
EVb_JPEC_GTO   = 0x0A6,  /* Javelin PEC-GTO */
EVb_PECFX      = 0x0A7,  /* Crossbow PEC */
EVb_FACFX      = 0x0A8,
EVb_TMBDFX     = 0x0A9,
EVb_PECVX_GTO_PIN = 0x0AA, /* GTO pin PEC for VX4*/
EVb_JPEC_GTO_PIN  = 0x0AB, /* GTO pin PEC for VX5*/
EVb_GPCB       = 0x0AC,
EVb_PECHS      = 0x0AD,  /* FXHS (High Speed)   for X-Series digital */
EVb_PECFXHV    = 0x0AE,  /* FXHV (High Voltage) for X-Series digital */
EVb_PECFX2     = 0x0AF,  /* FX2  (High Density) for X-Series digital */
EVb_TMBDFX_TMBD2_REFCLK          = 0x0B0,
EVb_TMBDFX_TMBD2_TMU             = 0x0B1,
EVb_TMBDFX_TMBD2_TMU_REFCLK      = 0x0B2,
EVb_TMBDFX_RIDR1                 = 0x0B3,
EVb_TMBDFX_RIDR2                 = 0x0B4,
EVb_TMBDFX_RIDR3                 = 0x0B5,
EVb_TMBDFX_RIDR4                 = 0x0B6,
EVb_TMBDFX_RIDR5                 = 0x0B7,
EVb_TMBDFX_TMBD3_TMP_REFCLK      = 0x0B8,
EVb_TMBDFX_TMBD3                 = 0x0B9,
EVb_TMBDFX_TMBD3_REFCLK          = 0x0BA,
EVb_TMBDFX_TMBD3_TMP             = 0x0BB,
EVb_HSIO      = 0x0BC,
EVb_LAST_DIGITAL_BOARD = 0x3FF,
EVb_FIRST_SYNCHRO_BOARD = 0x400,

EVb_SDPS       = 0x401,
EVb_SCPS       = 0x402,
EVb_SPPS       = 0x403,
EVb_TMUPLUS    = 0x404,
EVb_ABDB       = 0x405,
EVb_SECPS      = 0x406,
EVb_SOVI       = 0x407,
EVb_SVI16      = 0x408,
EVb_HCOVI      = 0x409,
EVb_SVI16B     = 0x40A,

EVb_LAST_SYNCHRO_BOARD,
EVb_LAST_BOARD
} evC_board_types_t;

// Bit-field enumeration to identify whether specific control is enabled/disabled
enum EVTPA_UserControls {
    EVTPA_DisablePinModeFixes    = 0x00000001,
    EVTPA_DisableSetPinFixes     = 0x00000002,
    EVTPA_DisableBasePeriodFix   = 0x00000004,
    EVTPA_SPARE_1                = 0x00000008,
    EVTPA_SPARE_2                = 0x00000010
};

const int32 PINS_PER_TSINT = 256;
/* Define the paramaters of data to be stored for the TGENX - per pin */
/*
#define   EVc_NO_ACTION  0
#define   EVc_LOW        2
#define   EVc_HIGH       3
#define   EVc_OFF        4
#define   EVc_ON         5
#define   EVc_ON_LOW     6
#define   EVc_ON_HIGH    7
#define   EVc_WIN        16
#define   EVc_ES1_FLOAT  17
#define   EVc_ES1_LOW    18
#define   EVc_ES1_HIGH   19
#define   EVc_CW_VALID   20
#define   EVc_CW_FLOAT   21
#define   EVc_CW_LOW     22
#define   EVc_CW_HIGH    23
#define   EVc_ES2_FLOAT  25
#define   EVc_ES2_LOW    26
#define   EVc_ES2_HIGH   27
#define   EVc_ES3_FLOAT  29
#define   EVc_ES3_LOW    30
#define   EVc_ES3_HIGH   31
*/

enum EVc_TgenxEvents
{
/* enum representing the possible modes (TGENX event codes) */
   EVc_TGENX_EV_NO_ACTION,
/* Code #1 is INVALID */
/* Drive Events */
   EVc_TGENX_LOW, /* = 2, */
   EVc_TGENX_HIGH,
   EVc_TGENX_OFF,
   EVc_TGENX_ON,
   EVc_TGENX_ON_LOW,
   EVc_TGENX_ON_HIGH,
/* Codes 8 - 15 are INVALID */
/* Compare Events */
   EVc_TGENX_WIN, /* = 16, */
   EVc_TGENX_ES1_FLOAT,
   EVc_TGENX_ES1_LOW,
   EVc_TGENX_ES1_HIGH,
   EVc_TGENX_CW_VALID,
   EVc_TGENX_CW_FLOAT,
   EVc_TGENX_CW_LOW,
   EVc_TGENX_CW_HIGH,
/* Code #24 is INVALID */
   EVc_TGENX_ES2_FLOAT, /* = 25, */
   EVc_TGENX_ES2_LOW,
   EVc_TGENX_ES2_HIGH,
/* Code #28 is INVALID */
   EVc_TGENX_ES3_FLOAT, /*  = 29, */
   EVc_TGENX_ES3_LOW,
   EVc_TGENX_ES3_HIGH,
   EVc_TGENX_MAX_EVENT
};

/* The EVc_TgenxEventMatrix array is used to cross reference with the EVc_TgenxEvents
   enum to provide the actual value needed to program the event section of the register

   USAGE:  int32 GetTgenxEventCode(int32 event) { return(EVc_TgenxEventMatrix[event]); } */
const int32 EVc_TgenxEventMatrix[] =
{
   0x0,                           /* No Action */
   0x2, 0x3, 0x4, 0x5, 0x6, 0x7,  /* Drive Modes */
   0x11, 0x12, 0x13,              /* ES1 Modes */
   0x14, 0x15, 0x16, 0x17,        /* CW Modes */
   0x19, 0x1A, 0x1B,              /* ES2 Modes */
   0x1D, 0x1E, 0x1F               /* ES3 Modes */
};


/* FARM board instance to HSDC board instance mapping struct */
struct farm_to_hsdc_t {
   int farm_inst;
   int hsdc_inst;
};

struct hsdc_map_t {
   int head;        /* head number to map (0 = head 1) */
   int num_hsdc;    /* number of HSDC boards */
   farm_to_hsdc_t map[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];  /* instance mapping */
};

struct hvdp_map_t {
    int     first_hvdp_farm;                // first HVDP FARM board
    int     hvdp_type[MAX_TESTER_PINS_ARRAYSIZE];   // HVDP type; 0 = non HVDP, 1 = HVDP, 2 = HVDP_50V
    int     map[MAX_TESTER_PINS_ARRAYSIZE];         // instance mapping
};

struct gto_pin_map_t {
    int     first_gto_pec;               // first  GTO board
    boolean is_gto[MAX_TESTER_PINS_ARRAYSIZE];     // if it is a GTO pin
    boolean is_gpcb[MAX_TESTER_PINS_ARRAYSIZE];     // if it is a GPCB pin
    int     map[MAX_TESTER_PINS_ARRAYSIZE];        // instance mapping
    boolean gto_hardware_flag;           // will set a global flag for GTO hardware
    boolean ppmu_needs_companion_pec[MAX_TESTER_PINS_ARRAYSIZE];
    boolean cpmu_needs_companion_pec[MAX_TESTER_PINS_ARRAYSIZE];
    boolean gto_companion_pec_not_installed[MAX_TESTER_PINS_ARRAYSIZE];// If the companion pec is not present, as of now GTO cannot use PPMU, it defaults to CPMU
};

union ev_dctest_converter {
    int32	integer_value;
    tr_float_t	floating_value;
};

enum ev_dctest_unit {
    EVr_INVALID_UNIT,
    EVr_CURRENT_UNIT,
    EVr_VOLTAGE_UNIT
};

struct ev_dctest_setup_t {
    tr_float_t		force_value;
    tr_float_t		force_range;
    tr_float_t		measure_range;
    tr_float_t		low_clamp;
    tr_float_t		high_clamp;
    tr_float_t		low_limit;
    tr_float_t		high_limit;
    ev_dctest_unit	force_unit;
    ev_dctest_unit	measure_unit;
};

struct ev_dctest_setup_internal_data {
    int32		force_value;
    int32		force_range;
    int32		measure_range;
    int32		low_clamp;
    int32		high_clamp;
    int32		low_limit;
    int32		high_limit;
    ev_dctest_unit	force_unit;
    ev_dctest_unit	measure_unit;
};

struct ev_dcref_setup_t {
    tr_float_t		force_range;
    ev_dctest_unit	force_unit;
};

struct ev_dcref_setup_internal_data {
    int32		force_range;
    ev_dctest_unit	force_unit;
};

const double PTS_CLOCK_DEFAULT = 50e6;
const double PTS_TO_TGEN_CONVERSION_FACTOR = 32.0;
const double MIN_BASE_PERIOD = 625.0e-12;
const double MAX_BASE_PERIOD_5P = 656.25e-12;
const double MAX_BASE_PERIOD = 781.25e-12;
/*
  Following constant variable(s) have been defined in $ms/rtm/$TESTER_files/$TESTER_globals.cxx
*/
extern double const NUM_BASE_TICKS;		/*  = 4.0 (for VX6), 8.0 (for FX1) */
const double LSB_SCALING_MULTIPLIER = 1.6e9;
const int32  BASE_PERIOD_STEP_RATIO = 320;

struct evC_ppmu_limits {                /* struct to handle the data received from Ev_exec */
    tr_float_t min_ppmu_mv;
    tr_float_t max_ppmu_mv;
    tr_float_t min_ppmu_fv;
    tr_float_t max_ppmu_fv;
    tr_float_t min_ppmu_mi;
    tr_float_t max_ppmu_mi;
    tr_float_t min_ppmu_fi;
    tr_float_t max_ppmu_fi;
};

extern EVX_DIGITAL_CRATE_TYPE evC_TesterType;  /* Digital Hardware Type */
extern boolean evC_VX5_TESTER;

extern void ProgramBasePeriod(double base_per);
extern void ProgramBasePeriodHR(long double base_per);

#if defined(TPA)
/* ***************************************************************************** */
/* * TPA dynamic configuration structure                                       * */
/* ***************************************************************************** */
#include <reg_arrays.h>
#if !defined(TR_REG_BIT_VALUES_H)
#include <tr_reg_bit_values.h>
#endif
#if !defined(STAGE_DEPENDENCIES)
#include <stage_dependencies.h>
#endif
#if !defined(MULTI_INT_HXX)
#include <Multi_Int32.hxx>
#endif
#if !defined(MULTI_FLOAT_HXX)
#include <Multi_Float.hxx>
#endif
#if !defined(PIN_ATTR_HXX)
#include <PinAttr.hxx>
#endif
/* Misc external configuration variables */
extern boolean second_tpat;        /* flags presence of second TPAT board for the TPA (Delta 50) */
extern boolean tpatnt;             /* flags presence of TPATNT board for the TPA (Delta NT) */
extern boolean ev_tlbd2_is_installed;

enum  ev_adc_bus_t {
  EVr_BUS_OFF,
  EVr_PMU_BUS,
  EVr_CAL_BUS,
  EVr_MEAS_BUS,
  EVr_FSU_BUS,
  EVr_TCAL_BUS,
  EVr_MAX_ADC_BUS
};

enum  ev_sample_node_t {				/* sample node declaration */
  EVr_SM_ADC,
  EVr_SM_PMU,
  EVr_SM_PPMU,
  EVr_SM_DPS,
  EVr_SM_MISC1,
  EVr_SM_MISC2,
  EVr_SM_MISC3,
  EVr_SM_MISC4,
  EVr_SM_MAX
};

enum  evC_sram_config_t {
  EVc_SYS_TYPE,					/* system type identifier */
  EVc_POWER_STATE,				/* present power state */
  EVc_PWR_AT_LAST_CONFIG,			/* power state at last config resolve */
  EVc_RTD_LSB,					/* value of lsb of rtd vernier */
  EVc_MAX_SRAM_CF
};

enum  evC_length_levels_t {
  EVr_LLEVEL_LO,
  EVr_LLEVEL_MID,
  EVr_LLEVEL_HI,
  EVr_MAX_LLEVEL
};

enum  evC_marker_index_t {
  EVr_NORM_ONE,
  EVr_NORM_ZERO,
  EVr_MUX_ONE,
  EVr_MUX_ZERO,
  EVr_PECX2_ONE,
  EVr_PECX2_ZERO,
  EVr_PECX3_ONE,
  EVr_PECX3_ZERO,
  EVr_MAX_MARKER_INDEX
};

enum  evC_marker_type_t {
  EVr_DATA_ONE,
  EVr_DATA_ZERO,
  EVr_MAX_MARKER_TYPE
};

enum  evC_sync_clk_index_t {
  EVr_SC_PRIMARY,
  EVr_SC_ALTERNATE,
  EVr_MAX_SYNC_INDEX
};

struct evC_length_cal_t {
  int32 LengthPinLevels[EVr_MAX_LLEVEL];	/* level settings for pin length references */
  int32 LengthRefLevels[EVr_MAX_LLEVEL];	/* level settings for ref length references */
  int16 PinLengths[PINS_PER_TPA];		/* pin length offsets */
};


/* ***************************************************************************** */
/* linear and non-linear marker offset arrays */

extern int32 evR_nl_marker_offsets[256];
extern int32 evR_ln_marker_offsets[256];
#define EVr_MARKER_OFFSET_MASK 		0x1FE0
#define EVr_MARKER_OFFSET_SHIFT		5

/* ***************************************************************************** */
/* The ev_SiteManager class is used to manage the digital multisite fails. We have a
feature where a digital pin can be shared between sites. It was intended for input pins
but there is the case where the customer puts an interface device on the DUT board to test
outputs of the DUTs for some specific interface. In that case they might want to serialize
that resource across multiple sites at which they need it to post a failure to all active
sites. The hardware facility of FAFFLG and FAFFLGS do not support that feature so this
class provides the feature through logic and reads of the FAFPIN register. The class is
connected up to the FAFFLG1 and FAFFLG2 psuedo registers. */

class ev_SiteInfo;                      /* forward reference */

const int ev_MaxPossibleSiteBds = (MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE);
const int ev_MaxPossibleSiteBdBits = ((ev_MaxPossibleSiteBds + 31) / 32);

struct ev_SiteChanInfoStruct {
    unsigned32 ChanMask;                                        /* bit position in FAFPIN */
    ev_SiteMaskT SiteMask;       				/* sites that this bit represents */
};
const int ev_SiteChanInfoStructWords = (sizeof(ev_SiteChanInfoStruct)/sizeof(int32));

class ev_SiteManager {
    public:
        ev_SiteManager();
        ev_SiteManager(const ev_SiteManager &);
        ~ev_SiteManager();

        ev_SiteManager &operator = (const ev_SiteManager &);
        bool operator == (const ev_SiteManager &);
        bool operator != (const ev_SiteManager &);
                                                                        /* loaded sites configuration */
        void SetLoadedSites(const ev_SiteInfo &, int flmy_pin = -1);
                                                                        /* channel usage */
        void SetNumChansPerSite(int site, int max_ts);
        void SetChannel(int site, int chan);
                                                                        /* fail status */
        unsigned32 GetSiteFails(int board, int word) const;		/* per 16 board status */
        unsigned32 GetSiteFails(int word) const;			/* All pin status on specified 32 active sites */
        int GetSiteFails(int board, ev_SiteMaskT &fails) const;		/* fails for board, return number of failing sites */
        void GetSiteFails(ev_SiteMaskT &fails) const;			/* All site fails */
	bool IsSiteFailing(int board, int site) const;			/* test a specific site on a specific board */

	int GetSiteInfo(int t_pin, bool &shared) const;			/* first programmed site and flag for shared pin */

	bool IsSharedChannel(int t_pin) const;				/* Is the channel shared between sites? */
	bool IsActiveSharedChannel(int t_pin) const;			/* is the channel shared and presently active on at least one site? */
	void DisableSharedPins(const ev_SiteInfo &disable_sites);	/* Disable shared pin if all sites are disabled */
	int  NumSharedChannels() const;

        unsigned32 GetChannelMask(int site, int board) const;           /* Will return 16 channel mask for site where channel 0 is bit 0 */

        void DebugDump(FILE *fout, int indent) const;
    private:
        bool IsDirty;
        int32 NumLoadSite;                                                      /* max loaded site value */
	int32 MaxChanNum;							/* max channel number on all sites */
        ev_SiteMaskT LoadedSiteMask;             				/* local mask of loaded sites */
        int32 NChansPerSite[ev_MaxPossibleSites];                               /* number of channels vars per site */
        unsigned32 *ChansPerSite[ev_MaxPossibleSites];                          /* one bit per channel per site */
        unsigned32 BdMask[ev_MaxPossibleSites][ev_MaxPossibleSiteBdBits];	/* one bit per FAFPIN register per site */
	VInt2dArray BdChanInfo;							/* For each board an array of instructions */
	int32 NumRecs;								/* total number of recs in BdChanInfo */
	int32 FLMYPin;								/* FLMY pin which will be mapped to site 64 for now */
	VIntArray SharedChans;							/* array of tester channel numbers that are shared between sites */

        void Zap();
        void ZapSite(int site);
        void ClearUnusedSites();
	void UpdateNumChans();
        void Resolve();
};

/* ***************************************************************************** */

struct tpa_dconfig_t {
			/* static config variables */
  int32 valid_pmu[PMU_PER_TPA];			/* VI configuration */
  int32 dps_type[DPS_PER_TPA_ARRAYSIZE];			/* offset into reg_info array for dps type */
  struct evR_lookup_table_t *dps_range[DPS_PER_TPA_ARRAYSIZE];		/* measure range lookup table */
  int32 valid_papr[MAX_QUAD];			/* PAPR configuration */
  int32 valid_cbits[MAX_TEST_HEAD];		/* CBIT boards */

			/* dynamic config variables */
  int32 all_pin_write;				/* all pin write mode */
  int32 system_type;				/* system type enumeration */
  evC_bus_type_t BusType;                      /* bus type enumeration */
  boolean DvmHwDecompress;			/* flag to determine if cbifgl2 has dvm capability */
  int32 test_heads;				/* number of test heads on system */
  int32 baseline;				/* present system hardware baseline */
  int32 max_segments;                           /* maximum number of segments / igen */
  int32 am_meas_range;				/* offset into reg_info array for AMMEAS */
  int32 pmu_force_range[PMU_PER_TPA];		/* offset into reg_info array for VIVAL */
  tr_float_t dps_delay[DPS_PER_TPA_ARRAYSIZE];		/* last DPS delay value */
  tr_float_t pmu_delay[PMU_PER_TPA];		/* last PMU delay value */
  int32 vil_index;				/* index into array for PECS - PREF combination */
  int32 vih_index;				/* index into array for PECS - PREF combination */
  int32 vol_index;				/* index into array for PECS - PREF combination */
  int32 voh_index;				/* index into array for PECS - PREF combination */
  int32 iol_index;				/* index into array for PECS - PREF combination */
  int32 ioh_index;				/* index into array for PECS - PREF combination */
  int32 vref_index;				/* index into array for PECS - PREF combination */
  int32 sink_load_index[PINS_PER_TPA];		/* index into reg_info array for PRISK range */
  int32 source_load_index[PINS_PER_TPA];	/* index into reg_info array for PRISR range */
  int32 pin_range_index[PINS_PER_TPA];		/* index into reg_info array for voltage range */
  int32 cmos_reference;				/* boolean to identify PREF2 */
  int32 am_bus_setting;				/* index into am_bus_offset array */
  int32 *am_bus_offset[EVr_MAX_ADC_BUS];	/* pointers to ammeas indexs for ADC measurements */
  int32 dps_range_stale[DPS_PER_TPA_ARRAYSIZE];		/* flag whether PSRNG or PSRANGE was used to write range */
  int32 dps_im_range[DPS_PER_TPA_ARRAYSIZE];		/* DPS current range setting */
  int32 pmu_vm_range[PMU_PER_TPA];		/* PMU current measure range */
  int32 pmu_im_range[PMU_PER_TPA];		/* PMU current measure range */
  int32 pmu_irange_stale[PMU_PER_TPA];		/* flag whether VIRNG or VICRNG was used to write range */
  int32 pmu_vrange_stale[PMU_PER_TPA];		/* flag whether VIRNG or VIVRNG was used to write range */
  int32 th_impedance[MAX_TEST_HEAD];		/* test head impedance index */
  int32 meas_samples[EVr_SM_MAX];		/* measure sample counts */
  boolean split_mem;				/* memories split between test heads */
  int32 max_cpm;				/* maximum CPM size */
  int32 max_dpm;				/* maximum DPM size */
  int32 max_wcm;				/* maximum WCM size */
  int32 max_tssm;				/* maximum TSSM size */
  int32 max_timesets;				/* maximum timesets available */
  int32 max_installed_pins;			/* maximum of installed pins */
  int32 *form_marker_offsets[PINS_PER_TPA];	/* offsets for format marker non linearities */
  int32 *resp_marker_offsets[PINS_PER_TPA];	/* offsets for response marker non linearities */
  tr_float_t rtd_values[MAX_TEST_HEAD];		/* active rtd values */
  unsigned32 tcon_bid;				/* board id of TCON */
  unsigned32 tcal_bid;				/* board id of TCAL */
  tr_float_t base_period;			/* base period in nS */
  tr_float_t rtd_lsb;				/* lsb of the RTD analog vernier */
  tr_float_t rtd_stages;			/* stage offset of system */
};

extern struct tpa_dconfig_t *tpa_cf;	/* define global structure */

/* ***************************************************************************** */
/* dynmic config class */

#if defined(__cplusplus)


#define EVc_CAL_SIZE (sizeof(struct ev_cal_table_t))

// These #defines are for obsolete analog hardware
// and are left in for compilation purposes only.
#define EVc_DPS_IM_SIZE  256
#define EVc_PMU_IM_SIZE  256
#define EVc_PMU_VM_SIZE  256
#define EVc_PPMU_IM_SIZE 256
#define EVc_PPMU_VM_SIZE 256

#define EVc_DPM_ONLY_FLAG	0x1		/* Set if DPM only mod is available */
#define EVc_DWBFA_FLAG		0x2		/* Set if DWBFA is being used */
#define EVc_STOP_ON_FLAG	0x4		/* Set if hardware StopOnVector is available */
#define EVc_DWBFET_FLAG		0x8		/* Set if DWBFET is being used */
#define EVc_DWBFSET_FLAG	(0x10 | EVc_DWBFET_FLAG)	/* Set if DWBFSET or DWBF50 is being used */
#define EVc_PAT_TRIGGER_FLAG    0x40		/* Set if new ACPMU, ScopeSync trigger is used */
#define EVc_HIPER2_FLAG		0x80		/* Atleast 1 Hiper2 capabable board installed */


#define EVc_PSEQ_TYPE_MASK	0x300		/* two bits representing active PSeq type */

#define EVc_START_PAT_FROM_DPM	0x10000		/* Used to tell HWP that DPM is asserted... */
#define EVc_NON_RESTART_CPM	0x20000		/* Used to tell HWP that CPM is asserted... */
#define EVc_SWITCHED_TO_RESTART	0x40000		/* Used to tell HWP that DPM loop has been switched in... */
#define EVc_USE_DPM_ONLY	0x80000		/* Used to tell HWP which mode to use */

#define EVc_USING_PTS		0x100000
#define EVc_ASYNC_FREQ          0x200000        /* Updated FPGA for Async Freq measure */

#define EVc_EX2HFI_ADAPTER	0x1000000	/* Used to ParSearch about the adapter mapping */

#define EVc_DPM_STARTUP_COUNTS	19		/* pipeline for older DPM boards */
#define EVc_OLD_RESTART_ADDR	0
#define EVc_NEW_RESTART_ADDR	3

#define EVc_APG_FLAG		0x20		/* Set if APG is available */

#define EVr_NUM_AP                   (ev_LAST_AP - ev_FIRST_AP + 1)
#define EVr_NUM_OVI                  (OVI640 - OVI1 +1)
#define EVr_NUM_VI16                 (VI16_1216 - VI16_1 +1)
#define EVr_NUM_VI16B                 (VI16B1216 - VI16B1 +1)
#define EVr_NUM_HCOVI                (HCOVI640 - HCOVI1 +1)
#define EVr_AP_VALID(pin)            (((pin) >= ev_FIRST_AP) && ((pin) <= ev_LAST_AP))
#define EVr_OVI_VALID(pin)           (((pin) >= OVI1) && ((pin) <= OVI640))
#define EVr_VI16_VALID(pin)          (((pin) >= VI16_1) && ((pin) <= VI16_1216))
#define EVr_VI16B_VALID(pin)          (((pin) >= VI16B1) && ((pin) <= VI16B1216))
#define EVr_HCOVI_VALID(pin)         (((pin) >= HCOVI1) && ((pin) <= HCOVI640))
#define EVr_AP_INSTANCE(pin)         ((pin) - ev_FIRST_AP)
#define EVr_OVI_INSTANCE(pin)        ((pin) - OVI1)
#define EVr_VI16_INSTANCE(pin)       ((pin) - VI16_1)
#define EVr_VI16B_INSTANCE(pin)       ((pin) - VI16B1)
#define EVr_HCOVI_INSTANCE(pin)      ((pin) - HCOVI1)
#define EVr_NUM_EXT_SS_CLK           (ev_LAST_EXT_SS_CLOCK - ev_FIRST_EXT_SS_CLOCK + 1)
#define EVr_EXT_SS_CLK_VALID(pin)    (((pin) >= ev_FIRST_EXT_SS_CLOCK) && ((pin) <= ev_LAST_EXT_SS_CLOCK))
#define EVr_EXT_SS_CLK_INSTANCE(pin) ((pin) - ev_FIRST_EXT_SS_CLOCK)

class DCTestSetupDatabase {
    int32				no_float_in_int;			/* integer representation of TR_NO_FLOAT */
    ev_dctest_setup_internal_data	PPMU_Setup     [PINS_PER_TPA];		/* setup values for per Pin PMU */
    ev_dctest_setup_internal_data	AP_Setup       [EVr_NUM_AP];		/* setup values for Analog Pins */
    ev_dctest_setup_internal_data	OVI_Setup      [EVr_NUM_OVI];		/* setup values for OVI */
    ev_dctest_setup_internal_data	VI16_Setup     [EVr_NUM_VI16];		/* setup values for VI16 */
    ev_dctest_setup_internal_data	VI16B_Setup    [EVr_NUM_VI16B];		/* setup values for VI16B */
    ev_dctest_setup_internal_data	HCOVI_Setup    [EVr_NUM_HCOVI];		/* setup values for HCOVI */

    ev_dctest_setup_internal_data	ExtSSPin_Setup [EVr_NUM_EXT_SS_CLK];	/* setup values for External Source Sync Pins */
public:
    DCTestSetupDatabase ();
    ~DCTestSetupDatabase ();
    void ResetDCTestCache (int instance);
    void UpdateDCTestCache (int reg, int instance, int value, boolean doSS = FALSE, boolean doAP = FALSE);
    int32 GetDCTestCacheValue (int reg, int instance) const;
    void DumpDCTestCache (FILE *fp, int indent) const;
    boolean GetDCTestSetup (int instance, ev_dctest_setup_t &setup) const;
};

class DCRefSetupDatabase {
    int32				no_float_in_int;			/* integer representation of TR_NO_FLOAT */
    ev_dcref_setup_internal_data	PPMU_Setup     [EV_MAX_POSSIBLE_TESTER_PINS];		/* setup values for per Pin PMU */
    ev_dcref_setup_internal_data	AP_Setup       [EVr_NUM_AP];		/* setup values for Analog Pins */
    ev_dcref_setup_internal_data        OVI_Setup      [EVr_NUM_OVI];		/* setup values for OVI */
    ev_dcref_setup_internal_data        VI16_Setup     [EVr_NUM_VI16];		/* setup values for VI16 */
    ev_dcref_setup_internal_data        VI16B_Setup    [EVr_NUM_VI16B];		/* setup values for VI16B */
    ev_dcref_setup_internal_data        HCOVI_Setup    [EVr_NUM_HCOVI];		/* setup values for HCOVI */
public:
    DCRefSetupDatabase ();
    ~DCRefSetupDatabase ();
    void ResetDCRefCache (int instance);
    void UpdateDCRefCache (int reg, int instance, int value, boolean doSS = FALSE, boolean doAP = FALSE);
    boolean GetDCRefSetup (int instance, ev_dcref_setup_t &setup) const;
};


enum ev_AllPinRead_Rule {
    ev_ReadFirstInstancePerSystem,
    ev_ReadFirstInstancePerBoard,
    ev_ReadAllInstancePerSystem,
    ev_AllPinRead,
    ev_MAX_AllPinRead_Rule
};

const int EV_NUM_ALT_REG_NAMES = 8;

struct ev_GlobalAllPinReadStruct {
    reg_names GlobalRegName;
    ev_AllPinRead_Rule Rule;
    reg_names AlternateRegNames [EV_NUM_ALT_REG_NAMES];
};
extern ev_GlobalAllPinReadStruct *ev_GlobalRegReadLookup;

class BoardResourceDatabase
{
private:
    char fmt001[1024/1];
    char fmt002[1024/2];
    char fmt004[1024/4];
    char fmt008[1024/8];
    char fmt016[1024/16];
    char fmt032[1024/32];
    char fmt064[1024/64];
    char fmt128[1024/128];
    char fmt256[1024/256];
    char fmt512[1024/512];
    char fmt1024[1024/1024];

    bool boards_database_dirty;
    int num_logical_boards;
    int num_physical_boards;
    int logical_boards[64];
    int physical_boards[32];
public:
    enum BoardsResourceView {
	BoardResourceLogicalView,
	BoardResourcePhysicalView
    };

    BoardResourceDatabase ();
    ~BoardResourceDatabase () { /* No code */ };
    void Zap ();
    void SetResourecInstalled (int tch, bool installed);
    void UpdateBoardsDatabase ();
    boolean IsResourceInstalled (int instance, int RegFormat) const;
    boolean FastIsResourceInstalled (int instance, int RegFormat) const;
    const int *GetInstalledBoards (int &num_boards, const BoardsResourceView view = BoardResourceLogicalView) const;
};

/* ***************************************************************************** */
/* ***************************************************************************** */

class FatsptrData {
private:
    char BoardData[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
    char BoardFlags[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
    char PinData[MAX_TESTER_PINS_ARRAYSIZE];
public:
    FatsptrData();
    ~FatsptrData() { /* no code */ };

    void Init ();
    void SetBoard (int32 board, int ptr);
    void SetPin (int32 board, int32 tpin, int ptr);
    char Get (int32 tpin) const;
};

/* ***************************************************************************** */
/* ***************************************************************************** */

enum ev_EMRAction {
    ev_EMR_UNSET_EVENTS,
    ev_EMR_RESOLVE,
    ev_EMR_SET_EVENTS,
    ev_EMR_ACT_ACT,
    ev_EMR_ACT_DIS,
    ev_EMR_DIS_ACT,
    ev_EMR_DIS_DIS
};

enum ev_EMRFlags {
    ev_EMR_Virgin  = 0x00000000,
    ev_EMR_Valid   = 0x00000001,
    ev_EMR_Dirty   = 0x00000002,
    ev_EMR_Resolve = ev_EMR_Valid | ev_EMR_Dirty
};

struct ev_ResolvedRegs {
    int32 RegData[EVc_MAX_TG_MARKERS/2];                  // [0]=tgd12ev, [1]=tgd34ev, [2]=tgr12ev, [3]=tgr34ev
    int32 Ltsa;
    void Init() { memset (RegData, char(0), sizeof (RegData)); Ltsa = -1; }
};

struct ev_EMRPinData {
    ev_EMRFlags Flags;
    int32 Events[TOTAL_TIMING_SETS][EVc_MAX_TG_MARKERS];           // array of event data Events[64][8]
    ev_ResolvedRegs ResolvedRegs[TOTAL_TIMING_SETS];
    int32 NumResolvedLtsa;
};

class ev_EMREventData {

private:
    ev_EMRFlags StatusFlags;
    ev_EMRFlags SiteFlags[ev_MaxSite];                            // dirty flag per site
    ev_EMRPinData PinData[MAX_TESTER_PINS_ARRAYSIZE];             // pin specific data

    int         RegNameToIndex (reg_names reg, boolean t13);      // returns the data struct index based on regname
    void        Resolve (int site);
    void        ProgramEvents (int site, ev_EMRAction Action);

    void        SetStatus (int pin, int bits);
    ev_EMRFlags GetStatus (int pin) const;
    void        ResetStatus (int pin, int bits);

    void        SetSiteStatus (int site, int bits);
    ev_EMRFlags GetSiteStatus (int site) const;
    void        ResetSiteStatus (int site, int bits);

public:
    ev_EMREventData();
    ~ev_EMREventData() { /* no code */ };

    void        Init (boolean ClearHW = TRUE);                    // clears all caches to their default condition
    boolean     IsEMRUsed () const;
    void        SetEvent (int pin, int event, reg_names reg, boolean t13, boolean doSS = FALSE);
    void        ClearEvent (int pin, reg_names reg, boolean t13);

    void        SetStatus (int bits);
    ev_EMRFlags GetStatus () const;
    void        ResetStatus (int bits);

    void        DebugDump ();
};

inline void         ev_EMREventData::SetStatus (int bits)     { StatusFlags = ev_EMRFlags (StatusFlags | bits); }
inline ev_EMRFlags  ev_EMREventData::GetStatus () const       { return StatusFlags; }
inline void         ev_EMREventData::ResetStatus (int bits)   { StatusFlags = ev_EMRFlags (StatusFlags & ~bits); }

/* ***************************************************************************** */
/* ***************************************************************************** */

/*
 * The PatGenFX2 has a hardware bug which requires that the channel pair (in 8
 * channel mode) uses the same 5nS resolution counter value. A channel pair is
 * defined as the tester channel and the tester channel + 512; for example 0&512,
 * 1&513, etc. The class "ev_FX2RTD" is used to track the FX2 channel usage. The
 * class is used by UpdateRTD. This code should be removed for future PatGens
 * which have this issue fixed.
 */

class ev_FX2RTD {

private:
    int32       TesterChannelFlags[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE / 2];  // 1024 / 16 / 2 = 32 possible cards
    bool        NeedsInit;
    int32       MaxRow;

public:
    ev_FX2RTD();
    ~ev_FX2RTD();

    void        Init ();
    void        AddChannel (int channel);
    void        WriteRTD () const;
    void        DebugDump () const;
};

/* ***************************************************************************** */

/*
 * Class   : ev_CacheSegEnableContext declaration
 * Purpose : This class is used for automatic context save/restore of SEGEN
 *           (Segment Enable).
 *           The current SEGEN context gets saved as part of creation of object
 *           instance of this class. The saved SEGEN context gets restored
 *           when the the destructor is called on object instance of this class.
 * Example : ev_CacheSegEnableContext SaveCxt;
 */
class ev_CacheSegEnableContext {
public:
    ev_CacheSegEnableContext ();    /* Save    the SEGEN Context information */
    ~ev_CacheSegEnableContext ();   /* Restore the SEGEN Context information */
    void DebugDump () const;
private:
    int32 SavedSegmentEnableValue;
}; /* class ev_CacheSegEnableContext */

/* ***************************************************************************** */
/* ***************************************************************************** */


struct HSIO_Event {

    bool           dut_op;
    bool           dut_flg;
    bool           vcom_op;
    bool           vcom_flg;
    bool           ppmu_op;
    bool           ppmu_fv;
    float          v_range;
    float          i_range;
    float          clamp_lo;
    float          clamp_hi;
    int            state;
    float          user_delay ;
    ev_multi_float mvalue;

    HSIO_Event(): dut_op(false), dut_flg(false),
	          vcom_op(false), vcom_flg(false), ppmu_op(false), ppmu_fv(false),
		  v_range(TR_NO_FLOAT), i_range(TR_NO_FLOAT), clamp_lo(TR_NO_FLOAT),
		  clamp_hi(TR_NO_FLOAT), state(TR_NO_INT), user_delay(TR_NO_FLOAT)
    {}
	
    HSIO_Event( const HSIO_Event &src );

    HSIO_Event( bool   dut_op,   bool   dut_flg,
                bool   vcom_op,  bool   vcom_flg, bool   ppmu_op,
		bool   ppmu_fv,  float  v_range,  float  i_range,
		float  clamp_lo, float  clamp_hi, int    state,
		float  user_delay, ev_multi_float mvalue );

    int GetEventNum() const;
};

class EV_TpaDConfig {
    private:
					/* general config info */
        int32 max_digital_pins;                 /* maximum number pins  */
	int32 SysType;				/* present system type */
	int32 TestHeads;			/* number of test heads on system */
	int32 TestHeadType;                     /* Test head type */
	int32 Baseline;				/* present system hardware baseline */
	boolean ValidBaselineForHWSS;           /* Hardware Stored States enable flag based on baseline */
	boolean ValidBaselineForPPMUFI;         /* PPMU Force Current enable flag based on baseline */
	int32 THImpedance[MAX_TEST_HEAD];	/* test head impedance settings */
	boolean AllPinWrite;			/* is all pin write on? */
	int32 MaxPins[MAX_TEST_HEAD];		/* maximum installed pins */
	int32 MaxCPM;				/* maximum CPM vectors */
	int32 MaxDPM;				/* maximum DPM vectors */
	int32 MaxMem1;				/* maximum WCM vectors for MM; maximum WTM vectors for D100 and D50 */
	int32 MaxMem2;				/* maximum TSSM vectors for MM; maximum EMM vectors for D100; not used for D50 */
	int32 MaxTimesets;			/* maximum amount of timesets */
	unsigned32 TCONBid;			/* TCON board ID */
	unsigned32 TCALBid;			/* TCAL board ID */
					/* ADC bus config */
        ev_adc_bus_t AdcDMSelect;		/* which AMDIF mux selection */
        evC_bus_type_t BusType;                 /* bus type enumeration */
	boolean DvmHwDecompress;		/* cbifgl2 dvm capability */
        int32 *AdcDM[EVr_MAX_ADC_BUS];		/* which cal node below it */
        int32 AdcVMRange;			/* AMUX voltage measure range */

        int32 DpsIMRangeStatic[DPS_PER_TPA_ARRAYSIZE];    /* DPS static current range setting */
        int32 DpsIMRangeHold[DPS_PER_TPA_ARRAYSIZE];      /* DPS hold current range setting */

        int32 PmuVMRange[PMU_PER_TPA];		/* PMU voltage measure range */
        int32 PmuIMRange[PMU_PER_TPA];		/* PMU current measure range */
	int32 MeasSamples[EVr_SM_MAX];		/* amount of samples per measurement */
					/* DPS config */
        int32 DpsType[DPS_PER_TPA_ARRAYSIZE];		/* offset into reg_info array for dps type */
	int32 DpsIMIndex[DPS_PER_TPA_ARRAYSIZE];		/* offset into evR_AMMEAS_enum for dps type */
        struct evR_lookup_table_t *DpsRanges[DPS_PER_TPA_ARRAYSIZE];	/* measure range lookup table */
	tr_float_t DpsDelays[DPS_PER_TPA_ARRAYSIZE];	/* last delay setting on DPS */
					/* PMU config */
	boolean ValidPmu[PMU_PER_TPA];		/* installed flags */
	int32 PmuForceRange[PMU_PER_TPA];	/* VI force range */
	tr_float_t PmuDelays[PMU_PER_TPA];	/* last delay setting on PMU */
			        	/* PPMU config */
        int32 PPmuMeasRange[PPMU_PER_TPA];      /* PPMU / FSU measure ranges (voltage and current) */
        int32 PPmuForceRange[PPMU_PER_TPA];     /* PPMU force ranges (voltage and current) */
	bool PPmuHiZMode[PINS_PER_TPA];         /* track whether PPMU is in HiZ Mode */
					/* CBIT config */
	boolean ValidCbit[MAX_TEST_HEAD];	/* installed flags */
					/* Levels config */
	int32 DriverRange[PINS_PER_TPA];	/* PECHF + VX4/5 driver range */
	int32 LoadRange[PINS_PER_TPA];		/* PECHF load range */
					/* Timing config */
	tr_float_t ActiveRTD[MAX_TEST_HEAD];	/* rtd values per head */
	double  BasePeriod;			/* present base period */
	U64to32Bit BasePeriodSteps;		/* present master_clock value */
	U64to32Bit LastBaseSteps;		/* cached version of BasePeriodSteps used by RTD */
	int32 ExecMode;				/* pattern execution mode, normal or X2 */
	int32 SpanRatio;			/* span DAC ratio as a function of base period */
        int RtdValue[MAX_TEST_HEAD][MAX_PINS];  /* per pin cached rtd values (LSB is marker LSB scaled by the   */
                                                /* ratio of the present base period to the minimum base period) */
	int   FailClockPhaseDelay;		/* fail clock period start value in 4nS steps */
					/* Calibration config */
	ev_multi_int32 LastCalId;		/* cache of last cal ID that RTD was reloaded against */
	tr_float_t MeasLsb;			/* measure vernier LSB */
	tr_float_t RefLsb;			/* reference vernier LSB */
	evC_length_cal_t Cal[MAX_TEST_HEAD];	/* lenghth calibration info */

	boolean old_tpat_board;			/* is TPAT loaded (.vrs. TPATP)? */
	int32 *CachedFAFFLGS;

        double MarkerLSB;
        double MarkerMulti;                     /* 1 / MarkerLSB , Multiply is faster then divide */
        double PrevMarkerLSB;                   /* last marker LSB value */
        double PinPeriodOffset;
        double PeriodLSB;
        double PeriodMulti;                     /* 1 / PeriodLSB */
        double PeriodOffset;
        unsigned32 PeriodMask;                  /* 0x1FFFFFF8 for D50 / 0x1FFFFFFC for DET */

	int CpmStartVal;			/* Cached value of CPM start going to IGSTART */
	int DpmStartVal;			/* Cached value of DPM start going to VMPTD */
	int ConfigFlags;			/* Bit field flags used to keep system config */
	char Hiper2Boards[MAX_TEST_HEAD][MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];
	evC_board_types_t PEType[MAX_TEST_HEAD][MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];	/* Pin electronics type for each board */
					/* Pattern Controller config */
	boolean PattContUsed[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_TSEQ];	/* controller boards needed by test prog */


   	int32 Cached_SWCALMODE;
	int32 FCMask[PINS_PER_TPA / (PINS_PER_PE * 32)];	/* FCAB mask flags */
	int32 Cached_SPEDIFF              [MAX_TESTER_PINS_ARRAYSIZE];	/* Cached SPEDIFF value for Compare Mode (used to manage Compare Diff overwrite values) */
	int32 Cached_PEDIFF_DriveMode     [MAX_TESTER_PINS_ARRAYSIZE / 2];	/* Cached PEDIFF value for Drive       Mode (used by SPEDIFF pseudo register) */
	int32 Cached_PEDIFF_InvertData    [MAX_TESTER_PINS_ARRAYSIZE / 2];	/* Cached PEDIFF value for Invert Data Mode (used by SPEDIFF pseudo register) */
	int32 Cached_PEDIFF_CompareMode   [MAX_TESTER_PINS_ARRAYSIZE / 2];	/* Cached PEDIFF value for Compare     Mode (used by SPEDIFF pseudo register) */
	int32 Cached_PEDIFF_ReclockMode   [MAX_TESTER_PINS_ARRAYSIZE / 2];	/* Cached PEDIFF value for Reclock     Mode (used by SPEDIFF pseudo register) */
	int32 Cached_PEDIFF_SourceSyncMode[MAX_TESTER_PINS_ARRAYSIZE / 2];	/* Cached PEDIFF value for Source SYNC Mode (used by SPEDIFF pseudo register) */
	int32 Cached_PEDIFF_LowVoltageMode[MAX_TESTER_PINS_ARRAYSIZE / 2];	/* Cached PEDIFF value for Low Voltage Mode (used by SPEDIFF pseudo register) */
	int32 Cached_PEDIFF_FireWireMode  [MAX_TESTER_PINS_ARRAYSIZE / 2];	/* Cached PEDIFF value for Firewire    Mode (used by SPEDIFF pseudo register) */
	int32 SSClkMode[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE][2];   	/* Cached Source Synchronous clock mode per 8 tester channels */
	int32 Cached_PEDVH[MAX_TESTER_PINS_ARRAYSIZE];			/* Cached PEDVH value (used by PEDVHLV pseudo register) */
	int32 Cached_PEDVL[MAX_TESTER_PINS_ARRAYSIZE];			/* Cached PEDVL value (used by PEDVLLV pseudo register) */
	int32 Cached_PECVH[MAX_TESTER_PINS_ARRAYSIZE];			/* Cached PECVH value  */
	int32 Cached_PECVL[MAX_TESTER_PINS_ARRAYSIZE];			/* Cached PECVL value  */
	int32 Cached_PESWNG[MAX_TESTER_PINS_ARRAYSIZE];			/* Cached PESWNG value (used by PEDVHLLV pseudo register) */
	int32 Cached_PEVTRM[MAX_TESTER_PINS_ARRAYSIZE];			/* Cached PEVTRM value (PEVTRM value used by FX1 PEMODE pseudo register for NON Pullup/Pulldown) */
        int32 Cached_PERLY[MAX_TESTER_PINS_ARRAYSIZE];			/* Cached PERLY  value (for attenuator on or off for PECVL or PEDVH) */
	int32 Cached_PEVPUP[MAX_TESTER_PINS_ARRAYSIZE];			/* Cached PEVPUP value (PEDVH  value used by FX1 PEMODE pseudo register for Pullup) */
	int32 Cached_PEVPDN[MAX_TESTER_PINS_ARRAYSIZE];			/* Cached PEVPDN value (PEDVL  value used by FX1 PEMODE pseudo register for Pulldown) */
        char WFCaptureClkState[MAX_TESTER_PINS_ARRAYSIZE];              /* Contains the state of the wfcapture clock - needed for HW bug in PATGENFX */
        char AMVCO4[MAX_TESTER_PINS_ARRAYSIZE];              		/* Contains the last written state of the VXAMVCO4 psuedo register */
        char AMVCO16[MAX_TESTER_PINS_ARRAYSIZE / 16];             	/* Contains the last written state of the VXAMVCO16 psuedo register */
        tr_float_t PpmuForceVValue[PPMU_PER_TPA]; /* PPMU force voltage value */
	int32 SSDataMode[PINS_PER_TPA];                         /* Cached Source Synchronous data mode - used to determine mode 3/4 */
	int32 Cached_DIAGINFO[MAX_TESTER_PINS_ARRAYSIZE];                 /* Cached DIAGINGO value to be used by exceptions for PERLY and PECAL */
	char  MCLSSDataMode[PINS_PER_TPA];                      /* Cached Source Synchronous data mode - used by MCL's to determine mode 3/4 */
	tr_float_t SSRtdAddition[PINS_PER_TPA];
	tr_float_t SSClockValue[PINS_PER_TPA / PINS_PER_PE][2];
	tr_float_t SSClockPeriod[PINS_PER_TPA / 2];             /* Cached ClkPer (bitcell), used to calculate the SS clk vernier for DDSS */
	int32 SSDataPhase[PINS_PER_TPA];                        /* Cached Source Synchronous data phase value */

	int32 Cached_SEGEN;					/* Cached SEGEN value (used by SEGEN pseudo register) */
	int32 Cached_SEGEN_PerBoard [PINS_PER_TPA / PINS_PER_PE];
	int32 Cached_PEMODE [PINS_PER_TPA];
	int32 Cached_TGMODE [PINS_PER_TPA];
	int32 Cached_FAFMTMD [PINS_PER_TPA];
	int32 Cached_PSeq_FAFMTMD [PINS_PER_TPA];
	int32 Cached_CBALL;
	BoardResourceDatabase InstalledResource;		/* Installed board/pin database per register format */
	evTestChAttr SystemTestChAttr;				/* Composite attribute of all installed tester channels */
	evTestChAttrArray TestChAttrArray;			/* Array of evTestChAttr per tester channel */
	EV_PinAttr2dArray Pin_PinAttrArray;			/* Array to store Pin      PinAttr information */
	EV_PinAttr2dArray PinGroup_PinAttrArray;		/* Array to store PinGroup PinAttr information */
	FatsptrData FatsptrCache;
	ev_EMREventData EMREventCache;
        //int32 HSIO_Coupling [EV_NUM_HSIO_PINS];                 /* cache 0 base ( size 0 to 255 ) for HSIO instruments */
	// UHSIO evh_hsio_mode HSIO_Mode [EV_NUM_HSIO_BRDS];
	DCTestSetupDatabase DCTestSetupData;
	DCRefSetupDatabase DCRefSetupData;

	int32 RTDFlowNodeId;                                    /* Cached FlowNodeId used to detect the need to update RTD */
	int32 CurrentFlowNodeId;                                /* Cached FlowNodeId used to detect the need to update RTD */
	boolean RemoteConnectionFlag;                           /* Flag to see if OVI needs to be connected remote/local */

	evC_board_types_t FXBoardChanMap[MAX_TESTER_PINS_ARRAYSIZE]; /* array to Map a Channel to the Board Type */
	evC_board_types_t HSIOBoardChanMap[EV_HSIO_MAX_CHANNEL];     /* array to Map a Channel to the Board Type */

    public:
	void * operator new (size_t, void * place) {return place;}
	EV_TpaDConfig();
	~EV_TpaDConfig();
	void UpdateConfig(void *cf);
					/*** general config ***/
        int32 GetMaxDigitalPins();
	int32 GetSysType();
	int32 GetTestHeads();
	boolean GetPPMUFIValidFlag();
	void SetAllPinWrite(boolean state);
	boolean GetAllPinWrite() const;
	pe_type_t GetHeadType(int32 head);
	

	int32 GetMaxCPM();
	int32 GetMaxDPM();
	
	
	tr_float_t AdcVMRevLookup(int32 range_bits);
					/*** DPS config ***/
	void SetDpsType(int32 dps, int32 bdtype);
	void SetDpsDelay(int32 dps, tr_float_t delay);
	tr_float_t GetDpsDelay(int32 dps);
					/*** PMU config ***/
	void DisactivatePmus();
	int32 PmuIMLookup(int32 pmu, tr_float_t range);
	void SetPmuDelay(int32 pmu, tr_float_t delay);
					/*** PPMU config ***/
        int32 GetPPmuMeasRange (int32 pin) const;
        int32 GetPPmuFrcRange (int32 pin) const;
	void SetPPmuFrcRange (int32 pin, int32 range_bits, boolean doSS = FALSE);
	void SetPPmuHiZMode (int32 pin, bool value);
	bool GetPPmuHiZMode (int32 pin) const;

	void SetPPmuMeasRange (int32 pin, int32 range_bits, boolean doSS = FALSE);
 	tr_float_t CalcPPmuRange (int32 pin, int32 bits);

					/*** CBIT config ***/
					/*** Levels config ***/
        int32 GetDriverRange (int32 pin) const;
	void SetDriverRange (int32 pin, int32 range_bits, boolean DoSS = FALSE);
	void SetDriverRangeAllPin (int32 range_bits, boolean DoSS = FALSE);
	bool SetBasePeriodHR(int64 steps);
	void SetBasePeriodHR(long double bp_val);
	boolean SetBasePeriod(int32 steps);
	void SetBasePeriod(double bp_val);
	void ProgramBasePeriod (int64 steps);
	BoardResourceDatabase &GetBoardResourceDatabase () { return InstalledResource; }
	void ResetRTD ();
        tr_float_t GetPPmuVForce(int32 pin) const;
        void SetPPmuVForce(int32 pin, tr_float_t value);
	void ResetIfMatch(int calId);
	boolean UpdateRTD (boolean ForceIt = FALSE, int32 FlowNodeHandle = -1);
	double GetBasePeriod();
	int32 GetBasePeriodStepsLR();
	int32 GetBaseOffset (int32 pin);
        void SetRtdValue (int hd, int pin, int value, boolean NoStoredState = FALSE);
        int GetRtdValue (int hd, int pin);
					/*** Cal config ***/



/*	void LoadLengthCal(int32 head, void *lc);   Removed - Unused  -mpb- 7/17/97 */

					/*** Pattern Controller config ***/
	void SetPattController(int32 instance, boolean status);

	void SetToOldTPAT (boolean state);

        double GetMarkerLSB();
        double GetMarkerMulti();
        double GetPeriodLSB();
        double GetPeriodMulti();

	void SetCachedFAFFLGS(int32 tpin, int32 value, boolean AP = FALSE);
	int32 *GetCachedFAFFLGS() const;
	int32 GetSite(int pin) const;

	void SetCachedSWCALMODE(int32 value, boolean doSS = FALSE);
	int32 GetCachedSWCALMODE() const;
	int32 GetFCMask (int which) const;
	void SetCachedSPEDIFF (int32 tch, int32 value);
	void PresetCachedSPEDIFF (int32 value);
	int32 GetCachedPEDIFF    (int32 tch) const;	/* Note : PEDIFF register is FMT002, hence tch is divided by 2 internally */
	void SetCachedPEDIFF     (int32 tch, int32 value, boolean doSS = FALSE);	/* Note : PEDIFF register is FMT002, hence tch is divided by 2 internally */
	void PresetCachedPEDIFF  (int32 value);		/* Called from tr_system_reset, when system clear happens to clear/preset cache to reflect system cleared PEDIFF value */
	void  SetCachedPEDVH     (int32 tch, int32 value, boolean doSS = FALSE);
	void  SetCachedPEDVL     (int32 tch, int32 value, boolean doSS = FALSE);

	int32 GetCachedPEVTRM    (int32 tch) const;
	void  SetCachedPEVTRM    (int32 tch, int32 value, boolean doSS = FALSE);
	int32 GetCachedPERLY     (int32 tch) const;
        void  SetCachedPERLY     (int32 tch, int32 value, boolean doSS = FALSE);
	void  PresetCachedPEVTRM (int32 value);
	int32 GetCachedPEVPUP    (int32 tch) const;
	void  SetCachedPEVPUP    (int32 tch, int32 value, boolean doSS = FALSE);
	void  PresetCachedPEVPUP (int32 value);
	int32 GetCachedPEVPDN    (int32 tch) const;
	void  SetCachedPEVPDN    (int32 tch, int32 value, boolean doSS = FALSE);
	void  PresetCachedPEVPDN (int32 value);

	void  InitWFCaptureClkState ();
	void  SetWFCaptureClkState (int32 tch, int state);
	int32 GetWFCaptureClkState (int32 tch) const;

	void  SetAMVCO4 (int32 tch, int val);
	int32 GetAMVCO4 (int32 tch) const;
	void  SetAMVCO16 (int32 tch, int val);
	int32 GetAMVCO16 (int32 tch) const;

	void InitSSCache (boolean ResetRTD = FALSE);
	int32 GetSSClkMode (int32 tch) const;

	void SetSSClockValue(int32 clk_tch, tr_float_t value);
	int SetMCLSSDataMode (int tpin, int value, boolean doAP = FALSE);
	int GetMCLSSDataMode (int32 tch, boolean IncludeDMMBit = FALSE) const;


	class ev_HSIO_State {
	public:
	    ev_HSIO_State();
	    ~ev_HSIO_State();

	    // UHSIO void  InitHSIOCoupling();
	    // UHSIO void  SetHSIOCouplingArray (char (&coupling_array)[EV_NUM_HSIO_PINS] );
	    char  GetHSIOCoupling (int res_chan) const; // UHSIO, Deprecated, always returns 0
	    // UHSIO bool  GetHSIOCouplingByPgid (int Pgid, char &coupl) const;

	    void  SetHSIOVFState ( int res_chan, int fv_state );
	    int   GetHSIOVFState ( int res_chan ) const;
	    void  SetHSIOVFStateByPgid ( int Pgid, int fv_state );	
	    void  SetHSIOIFState ( int res_chan, int fi_state );
	    int   GetHSIOIFState ( int res_chan ) const;
	    void  SetHSIOIFStateByPgid ( int Pgid, int fi_state );	
	    void  SetHSIODrvModeByPgid( int Pgid, int drvMode );
	    bool  GetHSIODrvModeByPgid( int Pgid, int &drvMode ) const;	 
	    void  SetHSIOVComVal ( int res_chan, float vcom_val );
	    float GetHSIOVComVal ( int res_chan ) const;
	    bool  GetHSIOVComValByPgid( int Pgid, float &vcom_val ) const;

	    void  SetHSIOVTermVal( int res_chan, float vterm_val );
	    void  SetHSIOVTermValByPgid( int Pgid, float vterm_val );
	    float GetHSIOVTermVal( int res_chan ) const;

	    void  SetHSIOVSFTVal( int res_chan,   float vsft_val );
	    void  SetHSIOVSFTValByPgid( int Pgid, float vsft_val );
	    float GetHSIOVSFTVal( int res_chan ) const;
	    void  SetHSIOOOBCTL( int res_chan, int oobctl )  ;
	    void  SetHSIOOOBCTLByPgid( int Pgid, int oobctl  );
	    bool  GetHSIOOOBCTLByPgid( int Pgid, int &oobctl ) const;
	    void  SetHSIOSTXDPCTL( int res_chan, int stxdpctl    );
	    void  SetHSIOSTXDPCTLByPgid( int Pgid, int stxdpctl  );
	    bool  GetHSIOSTXDPCTLByPgid( int Pgid, int &stxdpctl ) const;
	    void  SetHSIOVClampHiValByPgid( int pgid, float vclamp_hi );
	    bool  GetHSIOVClampHiValByPgid( int pgid, float &vclamp_hi ) const;
	    void  SetHSIOVClampLoValByPgid( int pgid, float vclamp_lo );
	    bool  GetHSIOVClampLoValByPgid( int pgid, float &vclamp_lo ) const;

	    void  SetHSIOVComState   ( int res_chan, char vcomMode   );
	    void  SetHSIOVComFlag    ( int res_chan, bool vcom_stat  );
	    void  SetHSIOPpmuFlag    ( int res_chan, bool ppmu_stat  );
	    void  HSIOVComRealize    ( int res_chan );
	    bool  HSIOVComActState   ( int res_chan );
	    bool  HSIOPPmuActState   ( int res_chan );
	    bool  HSIODutSafeActState( int res_chan );
	    bool  GetHSIOVComActStateByPgid( int pgid, bool &vcom_act );
	    bool  GetHSIOPPmuActStateByPgid( int pgid, bool &pmu_act );
	    bool  GetHSIODutSafeActStateByPgid( int pgid, bool & dut_safe );

		void  SetHSIOVTermState( int res_chan, bool vterm_stat );
	    void  SetHSIOHiZState ( int res_chan, bool hiZ_stat );
		void  SetHSIOVTermStateByPgid( int Pgid, bool vterm_stat );
	    bool  GetHSIOHiZState ( int res_chan ) const;
	    void  SetHSIOHiZStateByPgid( int pgid, bool hiZ_stat );

	    void  SetHSIOVComStateByPgid( int Pgid, char vcomMode );

	    ev_hsio_vcom_mode GetHSIOVComMode( int res_chan) const;
	    ev_hsio_vcom_mode GetHSIOVComModeByPgid( int Pgid ) const;

	    void UpdateStateMachine( int pgid, const HSIO_Event &event );
	private:
	    
	    enum HSIO_State_enum {
		hsio_state_ppmu_bit     = 0x4,
		hsio_state_vcom_bit     = 0x5,
		hsio_state_dcl_bit      = 0x6,        // dcl connection
		hsio_state_act_ppmu_bit = 0x8,
		hsio_state_act_vcom_bit = 0x9,
		hsio_state_act_dsafe_bit= 0xa,
		hsio_state_hiz_bit      = 0xC,
		hsio_state_vterm_bit    = 0xD
	    };

	    float          HSIO_VTERM_Val  [EV_HSIO_MAX_LANE_CHANNEL];
	    float          HSIO_VSFT_Val   [EV_HSIO_MAX_LANE_CHANNEL];
	    unsigned int  HSIO_OOBCTL     [EV_HSIO_MAX_LANE_CHANNEL];
	    unsigned int  HSIO_STXDPCTL   [EV_HSIO_MAX_LANE_CHANNEL];

	    float HSIO_VCOM_Val   [EV_NUM_HSIO_PINS];
	    float HSIO_BPMUVF_Val [EV_NUM_HSIO_PINS];
	    float HSIO_BPMUIF_Val [EV_NUM_HSIO_PINS];
	    float HSIO_VCL_HI_Val [EV_NUM_HSIO_PINS];   // vclamp hi
	    float HSIO_VCL_LO_Val [EV_NUM_HSIO_PINS];   // vclamp lo

	    unsigned int  HSIO_MA_State   [EV_NUM_HSIO_PINS];
	    unsigned int  HSIO_VF_State   [EV_NUM_HSIO_PINS];
	    unsigned int  HSIO_IF_State   [EV_NUM_HSIO_PINS];
	    unsigned int  HSIO_DRV_MD     [EV_NUM_HSIO_PINS];
	    int32 (*State_Tbl[EV_VCOM_MODE_LAST][8]) (int pgid, const HSIO_Event &src );
		
	};
	ev_HSIO_State HSIO_State;

	class ev_HSIO_Jitter_State {
	public:
	    ev_HSIO_Jitter_State();
	    ~ev_HSIO_Jitter_State();	

	    ev_RTLS_serdes_jitter_type GetHSIOJitterType ( int32 sd_idx ) const;
	    void  SetHSIOJitterType ( int32 sd_idx, ev_RTLS_serdes_jitter_type type );

	    int32 GetHSIOJitterAmplitude ( int32 sd_idx ) const;
	    void  SetHSIOJitterAmplitude ( int32 sd_idx, int32 amp );
	    float GetHSIOJitterFrequency ( int32 sd_idx ) const;
	    void  SetHSIOJitterFrequency ( int32 sd_idx, float freq );

	    void  SetHSIOJitterUI ( int32 sd_idx, float ui );
	    float GetHSIOJitterUI ( int32 sd_idx ) const;

	    void  SetHSIOJitterSubRate ( int32 sd_idx, int32 sr );
	    int32 GetHSIOJitterSubRate ( int32 sd_idx ) const;
	    void  SetHSIOJitterLoaded ( int32 sd_idx, bool loaded );
	    bool  GetHSIOJitterLoaded ( int32 sd_idx ) const;

	private:
	    ev_RTLS_serdes_jitter_type	_type [EV_HSIO_MAX_SD_NUM]; // sine, triangle, square
	    int32			_amplitude [EV_HSIO_MAX_SD_NUM]; // percentage of UI
	    float			_frequency [EV_HSIO_MAX_SD_NUM];   
	    float			_UI [EV_HSIO_MAX_SD_NUM];
	    int32			_subRate [EV_HSIO_MAX_SD_NUM];
	    bool			_loaded [EV_HSIO_MAX_SD_NUM]; // jitter table has already been load, it used this HSIO_JITTER_UI, HSIO_JITTER_SubRate
	};
	ev_HSIO_Jitter_State HSIO_Jitter_State;

	void SetCachedSEGEN (int32 value, boolean doSS = FALSE);
	int32 GetCachedSEGEN () const;
	void SetCachedSEGID (int32 tpin, int32 value, boolean doAP = FALSE, boolean doSS = FALSE);
	void ResetCachedSEGEN (boolean doSS = FALSE);
        int32 GetCached_SEGEN_PerBoard (int) const;
	int32 GetResourceInstalled(int board);

	void SetCachedPEMODE (int32 tpin, int32 value, boolean doAP = FALSE, boolean doSS = FALSE);
	int32 GetCachedPEMODE (int32 tpin) const;
	void ResetCachedPEMODE (boolean doSS = FALSE);

	void ResetCachedTGMODE (boolean doSS = FALSE);

	void SetCachedFATSPTR (int32 tpin, int32 value, boolean doAP = FALSE);
	int32 GetCachedFATSPTR (int32 tpin) const;

	void SetCachedFAFMTMD (int32 tpin, int32 value, boolean doAP = FALSE, boolean doSS = FALSE);
	int32 GetCachedFAFMTMD (int32 tpin) const;
	void ResetCachedFAFMTMD (boolean doSS = FALSE);
	void SetCachedPSeqFAFMTMD (int32 tpin, int32 value, boolean doAP = FALSE, boolean doSS = FALSE);
	int32 GetCachedPSeqFAFMTMD (int32 tpin) const;
	void ResetCachedPSeqFAFMTMD (boolean doSS = FALSE);
	void SetCachedAutoIncr(	int32 value);
	int32 GetCachedAutoIncr ();

	// The SetEMREvent/ClearEMREvent/SyncEMRData methods were written to work around a FX1 PATGEN
	// hardware bug. The bug is related to executing a pattern which calls a timeset with the EMR
	// bit set, but NOA as the event.
	// The methods below interface with the ev_EMREventData class which 'sets' and 'clears' the
	// event ram in the upper timeset bank (64-127)
	void InitEMRCache ();
	void SetEMREvent (int pin, int event, reg_names reg, boolean t13, boolean doSS = FALSE);
	void ClearEMREvent (int pin, reg_names reg, boolean t13);
		void DebugEMRData ();
        // UHSIO void InitHSIOCoupling ();
	// UHSIO void InitHSIOMode ();

	// UHSIO void SetHSIOCouplingArray (char (&coupling_array)[EV_NUM_HSIO_PINS] );
	// Methods to get/set/update the system level PinAttr information
	void ZapSystemTestChAttr ();
	void ReComputeSystemTestChAttr ();
	void AddSystemTestChAttr (evTestChAttr &TestChAttr);
	evTestChAttr GetSystemTestChAttr () const;

	// Methods to get/set/update the tester channel PinAttr information
	void SetTesterChannelAttr (int channel, evTestChAttr &TestChAttr);
	void AddTesterChannelAttr (int channel, evTestChAttr &TestChAttr);
	void DelTesterChannelAttr (int channel, evTestChAttr &TestChAttr);
	evTestChAttr *GetTesterChannelAttr (int channel);

	// Methods to get/set/update the Pin/PinGroup PinAttr information
	// Clears the Pin/PinGroup in PinAttr lookup tables
	void ResetResourceLookup ();
	// Computes the PinAttr for given Pgid for LoadedSites
	void ComputePinAttr (int pgid);
	// Clear the evTestChAttr of given Pin/PinGroup Pgid
	void ZapPinAttr (int pgid);
	// Add the evTestChAttr of given Pin/PinGroup Pgid, Site
	void AddPinAttr (int pgid, const evTestChAttr &pin_attr, ev_SiteNumber site);
	// returns composite evTestChAttr of given Pgid for sites defined in site_info
	evTestChAttr GetPinAttr (int pgid, const ev_SiteInfo &site_info);
	// returns evTestChAttr of given Pgid for given site (valid for 1 <= site <= ev_MaxSite)
	// Note: site = ev_ActiveSites, if not passed, defaults to current active sites
	evTestChAttr GetPinAttr (int pgid, ev_SiteNumber site = ev_ActiveSites);
	// returns TRUE, if for the given Pgid and site_info, more than one of the PEC Type
	// attribute is set. (e.g., evAttr_PECFX, evAttr_PECHV, ...)
	boolean HasMixedPECAttr (int pgid, const ev_SiteInfo &site_info);
	// returns TRUE, if for the given Pgid and site (1 <= site <= ev_MaxSite),
	// more than one of the PEC type attribute is set. (e.g., evAttr_PECFX, evAttr_PECHV, ...)
	boolean HasMixedPECAttr (int pgid, ev_SiteNumber site = ev_ActiveSites);
	// returns TRUE, if for the given Pgid and site_info it has attribute flag set
	boolean HasPinAttr (int pgid, evAttrFlags flag, const ev_SiteInfo &site_info);
	// returns TRUE, if for the given Pgid and site it has attribute flag set
	boolean HasPinAttr (int pgid, evAttrFlags flag, ev_SiteNumber site = ev_ActiveSites);

	// Method to do various types of AllPinRead in FX tester
	int32 ReadFirstInstancePerSystem (const ev_GlobalAllPinReadStruct &GlobalAllPinReadStruct) const;
	int32 ReadFirstInstancePerBoard (const ev_GlobalAllPinReadStruct &GlobalAllPinReadStruct) const;
	int32 ReadAllInstancePerSystem (const ev_GlobalAllPinReadStruct &GlobalAllPinReadStruct) const;
	int32 AllPinRead (reg_names reg_name) const;
	int32 AllHsioRead (reg_names reg_name) const;
	// Update _REGSEGID to be in sync with SEGID
	void Update_REGSEGID () const;

	int GetConfigFlags () const;
	void SetConfigFlags (int flags);
	void SetConfigFlagBit (int bit);
	void ResetConfigFlagBit (int bit);

	void ResetDCTestCache (int instance);
	void UpdateDCTestCache (int reg, int instance, int value, boolean doSS = FALSE, boolean doAP = FALSE);
	int32 GetDCTestCacheValue (int reg, int instance) const;
	void DumpDCTestCache (FILE *fp, int indent = 1) const;
	boolean GetDCTestSetup (int instance, ev_dctest_setup_t &setup) const;

	void ResetDCRefCache (int instance);
	void UpdateDCRefCache (int reg, int instance, int value, boolean doSS = FALSE, boolean doAP = FALSE);
	boolean GetDCRefSetup (int instance, ev_dcref_setup_t &setup) const;

	void SetCurrentFlowNodeId (int32 id);
	void SetRTDFlowNodeId (int32 id)                { RTDFlowNodeId = id; }
	int32 GetCurrentFlowNodeId () const             { return CurrentFlowNodeId; }
	int32 GetRTDFlowNodeId () const                 { return RTDFlowNodeId; }

	boolean IsConnectRemote()             { return RemoteConnectionFlag; }
	void SetRemoteConnectionFlag()        { RemoteConnectionFlag = TRUE; }
	void ResetRemoteConnectionFlag()      { RemoteConnectionFlag = FALSE; }

	                        /* PPMU Config */
	tr_float_t MinPpmuFV;                    /* minimum ppmu force voltage limit */
	tr_float_t MaxPpmuFV;                    /* maximum ppmu force voltage limit */
	tr_float_t MinPpmuMV;                    /* minimum ppmu measure voltage limit */
	tr_float_t MaxPpmuMV;                    /* maximum ppmu measure voltage limit */
	tr_float_t MinPpmuFI;                    /* minimum ppmu force current limit */
	tr_float_t MaxPpmuFI;                    /* maximum ppmu force current limit */
	tr_float_t MinPpmuMI;                    /* minimum ppmu measure current limit */
	tr_float_t MaxPpmuMI;                    /* maximum ppmu measure current limit */

	                       /*  GTO Config */
	boolean IsGTO[MAX_TESTER_PINS_ARRAYSIZE];       /* if it is a GTO pin */
	int     GTOMap[MAX_TESTER_PINS_ARRAYSIZE];      /* instance mapping  */
	boolean GTOHardwareFlag;
	boolean HasAnyFXHV;
	boolean PpmuNeedsCompanionPec[MAX_TESTER_PINS_ARRAYSIZE];
	boolean CpmuNeedsCompanionPec[MAX_TESTER_PINS_ARRAYSIZE];
	boolean GTOUsesPpmu[MAX_TESTER_PINS_ARRAYSIZE];  /* This is run time flag to make decision */
	boolean CompanionPecNotInstalled[MAX_TESTER_PINS_ARRAYSIZE];

	void SetFXBoardChanMap (const int channel, evC_board_types_t bd_type) { if ((channel >= 0) && (channel < MAX_TESTER_PINS_ARRAYSIZE)) { FXBoardChanMap[channel] = bd_type; } }
	evC_board_types_t GetFXBoardChanMap (const int channel) const { return (((channel >= 0) && (channel < MAX_TESTER_PINS_ARRAYSIZE)) ? FXBoardChanMap[channel] : EVb_BD_NOT_INSTALLED); }

        void SetHSIOBoardChanMap (const int chnl, evC_board_types_t bd_type) { if ((chnl >= 0) && (chnl < EV_HSIO_MAX_CHANNEL)) { HSIOBoardChanMap[chnl] = bd_type; } }
	evC_board_types_t GetHSIOBoardChanMap (const int chnl) const { return (((chnl >= 0) && (chnl < EV_HSIO_MAX_CHANNEL)) ? HSIOBoardChanMap[chnl] : EVb_BD_NOT_INSTALLED); }


    boolean FXSlot32ModeChanMap[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE]; //default FALSE in 16 Channel Mode
        int32 first_board_tch[evAttr_PECAttr_Last+1];  // evAttr_PECAttr_Last is defined in $ms/include/PinAttr.hxx; current array contains the first tester channel in the specific board type

	int first_installed_channel;  // The tester channel in the first installed board;
private:
	boolean EnableFirmwarePoll;			/* overall firmware poll */
	boolean ProgramFirmwarePoll;			/* test program pins require firmware poll */

	boolean ExecuteFirmwarePoll () const;			// resolve for all dirty boards
        void SetFirmwarePoll(int t_pin, boolean AP);
	void SetDACPoll(int t_pin);
	void DoDACLevelsBusy() const;
public:
	boolean FirmwarePollEnabled () const			{ return EnableFirmwarePoll; }
	boolean SyncToFirmware () const				{ return (ProgramFirmwarePoll) ? ExecuteFirmwarePoll() : FALSE; }
        void QueueFirmwarePoll (int t_pin, boolean AP = FALSE)	{ if (ProgramFirmwarePoll) SetFirmwarePoll(t_pin, AP); }
	void QueueDACPoll (int t_pin)				{ if (ProgramFirmwarePoll) SetDACPoll(t_pin); }
	void ResolveFirmwarePoll ();
	void ResolveDACLevelsBusy() const			{ if (ProgramFirmwarePoll) DoDACLevelsBusy(); }
public:
    void SetCachedBPMUCFG    (int32 inst, int32 value);
    void SetCachedBPMUIRANGE (int32 inst, int32 value);
    void SetCachedBPMUMD     (int32 inst, int32 value);
    void SetCachedBADCMUXHI  (int32 inst, int32 value);

    void GetCachedBPMUCFG    (int32 inst, int32 &value) const;
    void GetCachedBPMUIRANGE (int32 inst, int32 &value) const;
    void GetCachedBPMUMD     (int32 inst, int32 &value) const;
private:
    int32
        cacheBPMUCFG    [MAX_HSIO_SYS_PIN_QTY],
        cacheBPMUIRANGE [MAX_HSIO_SYS_PIN_QTY],
        cacheBPMUMD     [MAX_HSIO_SYS_BOARD_QTY],
        cacheBADCMUXHI  [MAX_HSIO_SYS_BOARD_QTY];
    int32 &HsioCacheRef (int32 *cache, int32 instance, int gran);
    const int32 &HsioCacheRef (const int32 *cache, int32 instance, int gran) const;
    int HsioCacheIdx (int32 instance, int gran) const;
};

extern EV_TpaDConfig &ev_conf;

#endif /* __cplusplus */

extern int PinsPerTPA;             /* should contain the correct number of pins per TPA based on TPAT */
#endif /* TPA */

extern int32 hwp_first_hsio_instance; // Initialized by File: FX1_hwp.cxx, Method: tr_set_hsio_resource_offset ()
extern int32 hwp_last_hsio_instance;  // Initialized by File: FX1_hwp.cxx, Method: tr_set_hsio_resource_offset ()

/* ***************************************************************************** */
#define EVr_CHAN_CHECK(chan_inst,tpa_num) (((chan_inst >= 0) && (chan_inst < EV_MAX_VALID_RESOURCE)) || (((chan_inst >= hwp_first_hsio_instance) && (chan_inst <= hwp_last_hsio_instance))))
  /* the DNT TPAT supports 1024 pins */
#define EVr_TPAT_CHAN_CHECK(chan_inst) (((chan_inst >= 0) && (chan_inst < EV_MAX_VALID_RESOURCE)) || (((chan_inst >= hwp_first_hsio_instance) && (chan_inst <= hwp_last_hsio_instance))))

/* ***************************************************************************** */

#define CONFIG_ERR_FILE "/tmp/config_errors.txt."    /* configuration error messages filename */
/*
  Following #defines have been changed to constant variables. They are defined
  in $ms/rtm/$TESTER_files/$TESTER_globals.cxx
*/


extern const double MIN_SVM_PERIOD;
extern const double MIN_DVM_PERIOD;


/* The constants defined below are used for the checking the tester compatibility
   and should be updated whenever the EV_MAX_CPM_SIZE changes */

#define EV_DNT_MAX_CPM_SIZE    16384
#define EV_VX500_MAX_CPM_SIZE  16384
#define EV_VX4_MAX_CPM_SIZE    4096

const double  MAX_DNT_TG_VALUE = 1.024e-6;
const double  MAX_VX500_TG_VALUE = 1.024e-6;
const double  MAX_VX4_TG_VALUE = 0.819e-6;

/* Constants below are used for Frequency constraint checking */

extern float  const EV_MAX_FREQ_LIM;
extern float  const EV_MIN_FREQ_LIM;
extern float  const EV_MIN_FREQ_GATETIME;

/* Constants to get rdbu gnerated file data */
/* #define EV_PE_MAX_INDEX_STAGE1 16 */
/* #define EV_PEPPMU_MAX_INDEX_STAGE1 6 */
extern const int ev_pe_max_index;
extern const int ev_peppmu_max_index;
extern int ev_GetSlotNum(int board);
extern void ev_GetBaselineByBoardtype(evC_board_types_t, int,int);
extern int ev_GetBaselineBySlot(int);

struct board_range {
  int start;
  int stop;
};

extern const board_range PEPPMUFI_range[8];
extern const board_range PEPMEM_range[8];

extern int ev_GetMaxTesterPin();

#endif /* if !TESTER_CONFIG_H */
