#ifndef RTUS_BIT_CODES_H
#define RTUS_BIT_CODES_H
/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.      

    File: rtus_bit_codes.h

    Created:  Mark Deome, 3-27-90

    Purpose: 	To house all RTUS (Run Time Utility Software) parameter bit codes 
		and enumerations that the RTTS routines need to understand as well.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
        6/2/93  vas  Revised EVd_PS8V_RANGE, EVd_PS16V_RANGE and EVd_PS8V2_RANGE
      10/05/93  vas  Revised evC_board_id_struct_t and evC_cat_id_struct_t
      10/18/93  vas  Deleted evC_bid_config[], revised evB_board_id_struct_t,
                       added evC_board_status_t
      11/18/93  vas  Added element error to evC_board_id_struct_t
       3/31/94  vas  Updated board type enum for CABB, CBIF, TCALP3, FARM50 and ABIF2 boards
       6/16/94  vas  Added TPAT2 board for D50 and EVb_EPIF, EVb_IDDQP for Delta Series
       6/21/94  vas  Added TSEQ50 board for D50
       7/8/94   bs   Changed names for TPAT IDs as follows: EVb_TPAT2 => BE; EVb_TPAT1_D50 => DF
       8/26/94  vas  Corrected board IDs for EVb_APSB2 and EVb_APSB3. Removed EVb_APSB
       9/02/94  vas  Augmented enum evC_board_status_t with IN_CONFIG and AVAILABLE
       9/27/94  vas  Added DPS name definitions for ConfigTool
       10/4/94  vas  Revised 'dps_names' to resolve a name conflict
       3/10/95  vas  Added FARM50AC board for D50
       3/13/95  vas  Added DWBFA board for D50
       3/14/95  vas  Revised board type THBD6 to THBD7
       3/16/95  vas  Added VMOD_4M and VMOD_8M boards for D50
       3/31/95  vas  Added EVb_APSMX, EVb_APSPX, EVb_APGNP
       4/11/95  vas  Added EVb_FARM50B
       5/01/95  vas  Added EVb_FARM50C and EVb_FARM50CX
       6/09/95  vas  Added EVb_TSEQET, EVb_TCALPET, EVb_FARMET, EVb_WMODET_4M and EVb_WMODET_8M
                     Added EVb_ASPU_HR and EVb_ASPU_HS
                     Added EVb_HVCPMU, EVb_HVDUTP, EVb_HVAPSA, EVb_HVAPSB2, and EVb_HVAPSB3
       6/29/95  vas  Added EVb_TSCtb
       9/13/95  vas  Added simulator SystemFile names to evS_system_type_struct_t
      11/08/95  vas  Added EVb_SPAG for D100 APS
       1/05/96  vas  Added EVb_SPMY2M, EVb_SPMY4M, EVb_SPMY8M and EVb_SPMY16M for D100 APS
      12/20/95  vas  Added Delta ST system type EVs_DST
      06/17/96  BS   Updated for Delta NT - only updated EVc_THIS_PORT for EVc_DNT_PORT; more changes still to 
					 be done to this file.
      09/24/96  vas  Updated VMSET board IDs (4M = F0, 8M = F1) (SPR LTXtr08056)
      08/29/96  DHJ  LTXtr07688:  Added EVb_DWBFM
      10/23/96  vas  Added EVb_TCALSET and TPAT2A (SPR LTXtr08454)
      12-05-96  vas  Added EVb_TSINT, EVb_FARMNT, EVb_DWBFNT, EVb_CBIFNT, EVb_TCALNT, EVb_TPATNT boards (SPR LTXtr08407)
      12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
      08-07-96  MED  Added EVb_CASET and EVb_IGSET for STE systems (LTXtr12475)
      04/14/98  las  Changed instances of Delta NT to Fusion DS and EVs_DNT to
                     EVs_FDS or EVs_FHF or EVs_FUSION_G - LTXsj20404
      05/03/98  jmd  Added evC_board_part_numbers.  LTXsj20758
      07/30/98  vas  Revised for Fusion HF configuration (SPR LTXsj20758)
                     
      08-13-98  vas  Added EVb_TLBD (SPR LTXsj22325)
      10-01-98  vas  Added Fusion HF board type name arrays (SPR LTXun00454)
      11-13-98  vas  Fusion HF board type revision (SPR LTXun00454)
      12-02-98  vas  Added EVc_CONTROLLER_CONFIG for TSINT run time config check (SPR LTXun01461)
      02-24-99  vas  Added EVb_TPATHF (SPR LTXun02771)
      05-24-99  vas  Added HSDC into config (SPR LTXun04326)
      02-16-00  vas  Update for hardware licensing / Added DPRO/FLMY (SPR LTXun08265)
      03-06-00  vas  Revised DPRO/FLMY board IDs (SPR LTXun08265)
      03-13-00  aday Added CTMUX info
      06-23-00  vas  Revised DPRO/FLMY board type to EVb_DPRO (SPR LTXun08265)
      11-07-00  vas  Added TLBD2 to config (SPR LTXun13892)
      08-09-04  vas  Added PECVX/JPEC GTO boards to config (SPR 90653)

   ***************************************************************************** */
#ifndef FUSION_INVENTORY
    
#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

//#ifndef PHASE_BUILD_PREP
//#include <reg_arrays.h>
//#endif /* !PHASE_BUILD_PREP because it is not built yet ! */

#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif

#ifndef RTLS_BIT_CODES_H
#include <rtls_bit_codes.h>
#endif

#ifndef STAGE_DEPENDENCIES
#include <stage_dependencies.h>
#endif

#endif /* ifndef FUSION_INVENTORY */

typedef enum {
  EVc_NO_PORT= -3,
  EVc_AM_PORT,				/* Arraymaster software port */
  EVc_SM_PORT,				/* Synchromaster software port */
  EVc_MM_PORT,				/* Micromaster software port */
  EVc_D100_PORT,                        /* Delta Series D100 software port */
  EVc_D50_PORT,                          /* Delta Series D50 software port */
  EVc_DNT_PORT,				/* Delta Series NT software port */
  EVc_END_PORT
} evC_code_port_t;

#if defined AM
#define EVc_THIS_PORT EVc_AM_PORT
#elif defined NGM
#define EVc_THIS_PORT EVc_DMP_PORT
#elif defined SM
#define EVc_THIS_PORT EVc_SM_PORT
#else
#define EVc_THIS_PORT EVc_DNT_PORT
#endif

/* ***************************************************************************** */
/* RTUS definitions */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* RTUS enumerations */
/* ***************************************************************************** */

enum {			/* config update modes */
  EVc_CONFIG_CHECK,		/* test that user config will support program */
  EVc_CONFIG_LOAD,		/* load config with passed in structure */
  EVc_CONFIG_APPEND,		/* append passed in structure to config */
  EVc_CONFIG_INTERSECT		/* intersect passed in structure with config */
};

enum {				/* board id control */
  EVc_READ_FROM_SRAM,
  EVc_READ_FROM_HW,
  EVc_READ_AND_UPDATE
};

enum {			/* tpa config update control */
  EVc_PHYSICAL_CONFIG,
  EVc_USER_CONFIG,
  EVc_CONTROLLER_CONFIG,
  EVc_HS_PIN_CONFIG,
  EVc_HV_PIN_CONFIG,
  EVc_PPMU_CONFIG,
  EVc_GTO_PIN_CONFIG,
  EVc_FX2_PIN_CONFIG,
  EVc_HSIO_PIN_CONFIG
};

enum {
  EVw_USE_NO_SCLK,              /* normal pin */
  EVw_USE_PRIM_SCLK,            /* sync clock primary usage */
  EVw_USE_ALT_SCLK,             /* sync clock alternate usage */
  EVw_USE_BOTH_SCLK,            /* both primary and alternate usage (primary) */
  EVw_SLAVE_SCLK                /* both primary and alternate usage (alternate) */
};

typedef enum {         /* board status (for system config) */
  NOT_IN_CONFIG,       /* board is not in the defined system configuration (and is not found) */
  INSTALLED,           /* board is in the defined system configuration and is found */
  NOT_INSTALLED,       /* board is in the defined system configuration and is not found */
  IN_CONFIG,           /* board is in the defined system configuration (user_config only) */
  AVAILABLE,           /* board is not in the defined system configuration and is found */
  UNKNOWN_STATUS
} evC_board_status_t;

/* ***************************************************************************** */
/* board_id array */
/* ***************************************************************************** */

/* typedef enum {
// EVb_BD_NOT_INSTALLED = 0,       
// EVb_CTMUX      = 0x058, 
// EVb_HSDC       = 0x068,
// EVb_PECHV      = 0x069,
// EVb_CBIFGL2    = 0x070, 
// EVb_DPROL      = 0x078,
// EVb_FARMCT     = 0x079,
// EVb_TPATHF     = 0x07B, 
// EVb_TLBD       = 0x07C, 
// EVb_PECCT      = 0x087,
// EVb_PECHF      = 0x088,
// EVb_TPAT2      = 0x0BE,
// EVb_TPAT2A     = 0x0CD, 
// EVb_TPATNT     = 0x0CE, 
// EVb_FLMYDB     = 0x0D5,
// EVb_FLMY       = 0x0D6,
// EVb_FARMNT     = 0x0D9,
// EVb_CBIFNT     = 0x0E3,
// EVb_FARM500    = 0x0E4,
// EVb_DWBFNT     = 0x0E9,
// EVb_DWBFNTa    = 0x0EA,  / * DWBFNT modified by Ando * /
// EVb_DWBFCT     = 0x0EB,
// EVb_TSI500     = 0x0F6, 
// EVb_TSINT      = 0x0F7,
// EVb_FLMYHF     = 0x0F8,
// EVb_TSICT      = 0x0F9,
// EVb_TSINTa     = 0x0FA,  / * TSINT modified by Ando * /

// EVb_LAST_DIGITAL_BOARD = 0x3FF,
// EVb_FIRST_SYNCHRO_BOARD = 0x400,

// EVb_SDPS       = 0x401,
// EVb_SCPS       = 0x402,
// EVb_SPPS       = 0x403,
// EVb_TMUPLUS    = 0x404,

// EVb_LAST_SYNCHRO_BOARD,
// EVb_LAST_BOARD 
// } evC_board_types_t;
*/

/* ***************************************************************************** */
/* Fusion HF boards */
/* ***************************************************************************** */

typedef enum {
  /* PEC board IDs are upper 6 bits of board ID register */
EVf_HSDC       = 0x1A,  /*register name PEBDID */
EVf_PECHV      = 0x1B, 
EVf_PECCT      = 0x21,
EVf_PECHF      = 0x22,

  /* CTMUX board ID also upper 6 bits of board ID register */

EVf_CTMUX      = 0x0B,  /*register name CXBID  */

  /* other board IDs are upper 5 bits of board ID register */
EVf_CBIFGL2    = 0x0E,  /*register name CBBDID */
EVf_CBIFNT     = 0x1C,

EVf_FARMCT     = 0x0F,  /*register name FABID */
EVf_FARMNT     = 0x1B,
EVf_FARM500    = 0x1C,

EVf_DWBFNTa    = 0x01,  /*register name DWBBID */
EVf_DWBFCT     = 0x03,
EVf_DWBFNT     = 0x1D,

EVf_TSI500     = 0x01,  /*register name TSBDID */
EVf_TSI3       = 0x02,  

EVf_TSICT      = 0x02,
EVf_TSINTa     = 0x03,

EVf_TSINT      = 0x1E,

EVf_DPRO       = 0x01,  /*register name FLBID */
EVf_DPROPL     = 0x02,
EVf_DPROL      = 0x0F,
EVf_FLMYHF     = 0x1F,

EVf_FLMYDB     = 0x02,  /*register name FDBID */

EVf_TPATHF     = 0x0F,  /*register name TTBID */
EVf_TPAT2      = 0x17,
EVf_TPAT2A     = 0x19, 
EVf_TPATNT     = 0x19, 

EVf_TLBD       = 0x0F,  /*register name TLBBID */
EVf_TLBD2      = 0x01,

EVf_TRIGNT     = 0x01,	/*register name TRBDID */ 
EVf_PECVX      = 0x01,  /*register name PEXBID */
EVf_JPEC       = 0x02, 
EVf_CPEC       = 0x03, 
EVf_PECVX_GTO  = 0x04,
EVf_JPEC_GTO   = 0x05, 
EVf_PECFX      = 0x06,
EVf_PECVX_GTO_PIN = 0x07,
EVf_JPEC_GTO_PIN = 0x08,
EVf_GPCB       = 0x09,
EVf_PECHS      = 0x0A,
EVf_PECFXHV    = 0x0C,
EVf_PECFX2     = 0x0D,
EVf_VXBUF      = 0x01, /*register name  VXBDID */ 
EVf_FACB       = 0x01,  /*register name FACBID  */
EVf_TMBD       = 0x01,  /*register name TMBBID */
EVf_TMBD2      = 0x02,  
EVf_TMBDFX     = 0x03,  
EVf_TLBD3      = 0x01,  /*register name TLBBID */
EVf_TMXB       = 0x01,  /*register name TMBBID */
EVf_FAXB       = 0x01,  /*register name FACBID  */
EVf_FACFX      = 0x02,  /*register name FACBID  */
                        
EVf_LAST_BOARD = 0x3FF
} evC_hf_board_types_t;


/* ***************************************************************************** */
/* DPS boards */
/* ***************************************************************************** */

typedef enum {
   EVd_BD_NOT_INSTALLED = EVb_BD_NOT_INSTALLED,
   EVd_SDPS = EVb_SDPS,  /* synchro DPS  */
   EVd_SCPS = EVb_SCPS,  /* synchro CPS  */
   EVd_SECPS = EVb_SECPS,  /* synchro ECPS  */
   EVd_SPPS = EVb_SPPS,  /* synchro PPS  */
   EVd_SOVI = EVb_SOVI,  /* synchro OVI  */
   EVd_SVI16 = EVb_SVI16,/* synchro VI16 */
   EVd_SVI16B = EVb_SVI16B,/* synchro VI16 */
   EVd_HCOVI = EVb_HCOVI, /* synchro High current VI8 */
   EVd_LAST_BOARD = EVb_LAST_BOARD
} evC_dps_board_types;


/* ***************************************************************************** */
/* board categories */
/* ***************************************************************************** */

typedef enum {
  EVc_NO_BD_TYPE,
  EVc_PIN_ELRF  ,                       /* "Pin Elect. & Ref. Board"    */
  EVc_ANA_BIF   ,                       /* "Analog Bus Interface Board" */
  EVc_CONT_BIF  ,                       /* "Control Bus Interface Board"*/
  EVc_DIGITAL_BD,                       /* "Digital Support Board"      */
  EVc_DIGITAL_OP,                       /* "Digital Optional Board"     */
  EVc_FARM_BD   ,                       /* "Format/Response Board"      */
  EVc_ADC_BD    ,                       /* "ADC Board"                  */
  EVc_ANA_BD    ,                       /* "Analog Support Board"       */
  EVc_ANA_OP    ,                       /* "Analog Optional Board"      */
  EVc_DPS_BD    ,                       /* "Device Power Supply"        */
  EVc_PMU_BD    ,                       /* "PMU Board"                  */
  EVc_EPIF_BD   ,                       /* "Prober / Handler Interface" */
  EVc_POWER_BD  ,                       /* "Power Controller Board"     */
  EVc_TSEQ_BD   ,                       /* "Timing/Seq. Control Board"  */
  EVc_TH_BIF    ,                       /* "TH Bus Interface Board"     */
  EVc_DIGITAL_BIF,                      /* "Digital Bus Interface Board"*/
  EVc_SYNCHRO_BD,                       /* "Synchro Board"              */
  EVc_LOG_MEM_BD,                       /* "Log memory board (DPRO)     */
  EVc_CTMUX_BD,                         /* "Central Time Measurement Unit" */
  EVc_TCAL_BD,				/* TCAL timing calibration board */
  EVc_CPAB_BD,				/* CPAB timing control board */
  EVc_TPA_BD,				/* TPA board */
  EVc_PIN_EL_A1,			/* "Pin Elect. Board alternate 1" */
  EVc_PIN_EL_A2,			/* "Pin Elect. Board alternate 2" */
  EVc_PIN_EL_A3,			/* "Pin Elect. Board alternate 3" */
  EVc_PIN_EL_A4,			/* "Pin Elect. Board alternate 4" */
  EVc_NEW_BD
} evC_board_cat_t;

typedef enum {
  EVc_DIG_VX2,
  EVc_DIG_DDP,
  EVc_DIG_VX3,
  EVc_DIG_VX4,
  EVc_DIG_VX5,
  EVc_DIG_FX1,
  EVc_DIG_FXHV,
  EVc_DIG_FXHD,
  EVc_VI_DPS,
  EVc_VI_CPS,
  EVc_VI_AP,
  EVc_VI_ECPS,
  EVc_VI_OVI,
  EVc_VI_HCOVI,
  EVc_VI_VI16,
  EVc_VI_VI16B,
  EVc_FX_TMU,
  EVc_QTMU,  
  EVc_VI_GND,
  EVc_DIGHSB,
  EVc_AWGHSB,
  EVc_DIG_HR,  // droth spr119757
  EVc_DIG_HS,  // droth spr119757
  EVc_DIG_STD, // droth spr119757
  EVc_CBIT,    // CBIT compatibility driver
  EVc_SERDES_HSIO,
  EVc_MAX_INST_TYPES
} evC_inst_type;

enum evD_DigitalTypes {
    evD_UnknownDigital,
    evD_VX125Digital,
    evD_VX250Digital,
    evD_VX3Digital,
    evD_VX4Digital,
    evD_VX5Digital,
    evD_VX5_EPCDigital,    
    evD_VX6Digital,
    evD_FX1Digital,
    evD_FXHVDigital,
    evD_FXHSDigital,
    evD_FXHDDigital,
    evD_DPIN96Digital,
    evD_MixedDigital
};

#ifndef FUSION_INVENTORY

struct evC_board_part_numbers {
      int32              prefixNumber;
      int32              baseNumber;
};

/* ***************************************************************************** */
/*  enVision config and BOARD ID structs */
/* ***************************************************************************** */

struct evC_board_id_struct_t {
  reg_names reg;                        /* register name of board ID register */
  evC_board_cat_t category;             /* category of board */
  int32 crate_type;                     /* crate or test head containing the board */
  int32 head;				/* test head of board */
  int32 tpa;                            /* TPA number for the board */
  int32 instance;                       /* instance of board */
  int32 chnls_per_bd;                   /* number of tester channels supported by board */
  evC_board_types_t bd_type;		/* board type */
  int32 var;				/* variation (dash) number */
  int32 rev;				/* revision number */
  int32 serial_num;			/* serial number */
  int32 prefix; 			/* board part number prefix */
  int32 base;   			/* board part number base */
  evC_board_status_t status;            /* board status in the system */
  int slot;                             /* board slot number */
  boolean error;                        /* an error occurred during configuration generation */

      evC_board_id_struct_t( void );
      ~evC_board_id_struct_t( void );
};
typedef struct evC_board_id_struct_t *evC_board_id_array_t;


#if defined(ENVISION_TC)

/*********************************/
/*   enVision Board ID Structs   */
/*********************************/

struct evC_cat_id_struct_t {
  evC_board_cat_t category;
  const char *name;
  const char *enum_name;
};
extern struct evC_cat_id_struct_t evC_categories[];

struct evB_board_id_struct_t {
  evC_board_types_t bd_type;            /* board type enumeration */
  const char *bd_enum;                  /* ASCII string representation of enum type name */
  const char *bd_name;                  /* ASCII string representation */
  int32 min_rev;                        /* minimum revision level required */
  evC_board_cat_t category;             /* general board type */
  int32 sys_flags;                      /* flag bits for system compatibilities */
					/* custom integrity check pointer */
#if defined __STDC__ || defined C_PLUSPLUS
  int32 (*custom_ck)(evC_board_id_array_t bds, int32 element);
#else
  int32 (*custom_ck)();
#endif

  int32 option_flags;			/* special option flags such as TOC (Trigger On Count) */
  int32 pad;				/* pad to get array to mod 8 */
};
extern struct evB_board_id_struct_t evB_bds[];


struct evC_crate_id_struct_t {
  const char *enum_name;
  int32 crate;
};
extern struct evC_crate_id_struct_t evC_crates[];

struct evC_bd_status_t {
  const char *enum_name;
  evC_board_status_t status;
};
extern struct evC_bd_status_t evC_bd_status[];

struct evC_board_part_numbers_info {
      evC_board_types_t       board_type;
      evC_board_part_numbers  number;
};

extern const struct evC_board_part_numbers_info  evC_PartNumbersInfo[];
extern int32  evC_PartNumbersInfoSize;

/* relates board type and HW features EEPROM data to board part number variation */
struct evC_hw_feature_vars {
    evC_board_types_t   board_type;
    int                 feature_id;
    int                 variation;
};

extern const struct evC_hw_feature_vars  evC_HWFeatureVarInfo[];
extern int32 evC_HWFeatureVarInfoSize ;

#endif			/* ifdef ENVISION_TC */


struct evS_software_port_struct_t {
  evC_code_port_t code_port;
  const char *tester_name;			/* ASCII string representing TESTER variable (D50, DNT, etc.) */
};
extern struct evS_software_port_struct_t evS_sw_ports[];

struct evS_system_type_struct_t {
  int32 system_bit;                     /* system type bit */
  const char *sys_name;                       /* ASCII string representation */
  const char *sim_init_name;			/* name of simulator initialization file */
  const char *sim_sys_file_name;		/* name of simulator SystemFile */ //note: this information is not used in the new process model
  evC_code_port_t code_port;            /* What software system supports the tester */
  const char *sys_name_abbrev;		/* abbreviated system name */
};
extern struct evS_system_type_struct_t evS_systems[];

struct evC_bid_config_t {
  reg_names reg;                        /* register name of board id */
  int32 per_tpa;                        /* instances per tpa */
  int32 max_amount;                     /* maximum instances */
  int32 offset;				/* starting offset */
  int32 test_head;                      /* test_head number */
  evC_board_cat_t category;             /* board type category */
  int32 crate_type;			/* which crate does board live in */
  int32 pad;				/* pad to get array to mod 8 */
};

struct evC_bid_struct_t {
  unsigned32 bid;				/* board id */
  unsigned32 stat;				/* change status */
};

typedef struct evC_bid_struct_t *evC_bid_array_t;

struct ev_sys_bid {                     /* board ID array and size (for a TPA) */
  struct evC_bid_config_t bid_array[MAX_BOARDS_PER_SYS/MAX_TPA];
  int size;
};

/* ***************************************************************************** */
/* pin_type definitions */
/* ***************************************************************************** */

struct def_pin_type_struct {
  int32 key;				/* pin_type keyword */
  tr_float_t range;			/* range identifier */
};

typedef struct def_pin_type_struct *ev_def_pin_type_t;

/* ***************************************************************************** */
/* DPS name definitions */
/* ***************************************************************************** */

struct dps_names_struct {
      evC_dps_board_types bd_type;          /* board type enumeration      */
      const char *enumName;                 /* dps board type enum name    */
      const char *dps_name1;                /* name of first DPS on board  */
      const char *dps_name2;                /* name of second DPS on board */
};

extern struct dps_names_struct evC_dps_names[];

#define DPS_BD_NAME_SIZE 10

struct dps_names {
  evC_dps_board_types bd_type;          /* board type enumeration */
  char dps_name1[DPS_BD_NAME_SIZE];     /* name of first DPS on board */
  char dps_name2[DPS_BD_NAME_SIZE];     /* name of second DPS on board */
};

#define MAX_DPS_BD_TYPES 8     /* DPS, CPS, PPS, ECPS, OVI, VI16,VI16B,HCOVI */
struct dps_list_struct {
  int32 name_count;                     /* number of dps_names_struct in list */
  struct dps_names dps_name[MAX_DPS_BD_TYPES];
};

/* ***************************************************************************** */
/* Fusion HF board type name arrays */
/* ***************************************************************************** */

struct board_names_struct {
      evC_hf_board_types_t bd_id;         /* board type field from BID register */
      evC_board_types_t bd_type;          /* board type enumeration             */
};

extern struct board_names_struct evC_pe_types[];
extern struct board_names_struct evC_cbif_types[];
extern struct board_names_struct evC_farm_types[];
extern struct board_names_struct evC_dwbf_types[];
extern struct board_names_struct evC_tsint_types[];
extern struct board_names_struct evC_tpat_types[];
extern struct board_names_struct evC_tlbd_types[];
extern struct board_names_struct evC_flbd_types[];
extern struct board_names_struct evC_ctmux_types[];
extern struct board_names_struct evC_trignt_types[];
extern struct board_names_struct evC_pecvx_types[];
extern struct board_names_struct evC_vxbuf_types[];
extern struct board_names_struct evC_facb_types[];
extern struct board_names_struct evC_tmbd_types[];
extern struct board_names_struct evC_tlbd3_types[];

/* ***************************************************************************** */
/* system flags */
/* ***************************************************************************** */

#ifndef TESTER_TYPES_H
#include <tester_types.h>
#endif

/* The following are composites of single tester types */

#define EVs_D50_G	(EVs_D50 | EVs_DST)
#define EVs_D50C_G	(EVs_D50C | EVs_DSC)
#define EVs_DSTE_G	(EVs_DET | EVs_D50D | EVs_DSTE)
#define EVs_ALL_D50	(EVs_D50_G | EVs_D50C_G | EVs_DSTE_G)
#define EVs_FDM_G	(EVs_D50D | EVs_DSTE)
#define EVs_FUSION_G (EVs_FDS | EVs_FHF) 

#define EVs_EV_TRILL (EVs_FDS | EVs_FHF) 
#define EVs_ALL_TRILL (EVs_EV_TRILL)

/* ***************************************************************************** */
/* dynamic config pin flag bit definitions */
/* ***************************************************************************** */

						/* TC pin_flag pin_type bits */
#define EVd_PS_VRNG1		0x1             /* DPS voltage ranges */
#define EVd_PS_VRNG2		0x2
#define EVd_PS_VRNG3		0x4             /* unused for now */
#define EVd_PT_PWR_BIT          PT_POWER	/* power pin */
#define EVd_PT_DC_BIT           PT_DC   	/* power pin - non power supply mode */
#define EVd_PT_HIPWR_BIT        PT_HIGHPOWER	/* high power pin */
#define EVd_PT_HIVOLT_BIT       PT_HIGHVOLTAGE	/* high voltage pin */
#define EVd_PT_NORM_BIT         PT_NORM		/* normal pin_type */
#define EVd_PT_MUX_BIT          PT_MUX		/* muxed pin_type */
#define EVd_PT_RES_BIT          PT_RES		/* resource pin */
#define EVd_PT_ABC_BIT          PT_CBIT		/* CBIT pin */
#define EVd_PT_MIX_BIT          PT_MIX		/* pin_type mix on pin_group */
#define EVd_PT_OUT_BIT          PT_OUT		/* output pin */
#define EVd_PT_IN_BIT           PT_IN		/* input pin */
#define EVd_PT_BI_BIT           PT_BI		/* bidirect pin */
#define EVd_PT_PUP_BIT          PT_PUP		/* power up mode */
#define EVd_PT_PDOWN_BIT        PT_PDOWN	/* power up mode */
#define EVd_PT_NT_BIT           PT_NT		/* no termination */

						/* quad bits 24 - 27 */
#define EVd_DIGITAL0		0x1000000
#define EVd_DIGITAL1		0x2000000
						/* pmu bits 28 - 31 */
#define EVd_PMU0 		0x10000000
#define EVd_PMU1 		0x20000000
#define EVd_PMU2 		0x40000000
#define EVd_PMU3 		0x80000000

						/* groups of bits */
#define EVd_DIGITAL_MASK	(EVd_DIGITAL0 | EVd_DIGITAL1)
#define EVd_DIGITAL_SHIFT	24		/* how far to shift digital crate bits */
#define EVd_PMU_MASK 		(EVd_PMU0 | EVd_PMU1 | EVd_PMU2 | EVd_PMU3)
#define EVd_PMU_SHIFT		28		/* how far to shift pmu bits */
#define EVd_PT_MASK		(EVd_PT_PWR_BIT | EVd_PT_DC_BIT | EVd_PT_HIPWR_BIT | EVd_NORM_BIT | EVd_MUX_BIT | EVd_RES_BIT | EVd_ABC_BIT)
#define EVd_PT_IN_MASK		(EVd_PT_IN_BIT | EVd_PT_BI_BIT)
#define EVd_PT_OUT_MASK		(EVd_PT_OUT_BIT | EVd_PT_BI_BIT)
#define EVd_PT_MODE_MASK	(EVd_PT_PUP_BIT | EVd_PT_PDOWN_BIT | EVd_PT_NT_BIT)

						/* pin_type bits 0 - 6 */
#define EVd_PIN_TYPE 		0x7		/* pin_type bits */
#define EVd_PIN_DIR		0x18		/* pin_dir  bits */
#define EVd_PIN_MODE 		0x60		/* pin_mode bits */
#define EVd_PIN_TYPE_MASK 	(EVd_PIN_TYPE | EVd_PIN_DIR | EVd_PIN_MODE )
#define EVd_PIN_DIR_SHIFT 	3		/* bits to shift to align pin_dir */
#define EVd_PIN_MODE_SHIFT 	5		/* bits to shift to align pin_mode */
#define EVd_PIN_TYPE_MAX	(RESOURCE_PIN | (BIDIRECT_PIN << EVd_PIN_DIR_SHIFT) | (PULL_DOWN_PIN << EVd_PIN_MODE_SHIFT))

/* ***************************************************************************** */
/*			Special option flags 					 */
/* ***************************************************************************** */

#define EVc_TOC			0x1			/* Trigger On Count option */
#define EVc_HACK		0x2			/* used to identify hack like exceptions */


#endif      /* ifndef FUSION_INVENTORY */
#endif		/* ifndef RTUS_BIT_CODES_H */
