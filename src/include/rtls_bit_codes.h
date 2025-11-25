#ifndef RTLS_BIT_CODES_H
#define RTLS_BIT_CODES_H
/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File: rtls_bit_codes.h

    Created:  Mark Deome, 3-27-90

    Purpose: 	To house all RTLS parameter bit codes and enumerations that the
		RTTS routines need to understand as well.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
       10/29/92  vas  Added enum for ev_RTLS_drive_format_efm
       11/11/92  vas  Added enum for efm_resp_mode
        3/30/93  vas  Revised ev_RTLS_chan_control, ev_RTLS_ab_control_bits and
	                ev_RTLS_params for Delta Series
        5/25/93  wrd Added DS relay definitions to ev_RTLS-relays
       06-08-93 .JNN. Changed BS's C++ comments to C comments.
	 6/8/93  vas  Expanded CBIT enums for Delta Series
	              Modified ev_RTLS_pin_type_flags and ev_pintype_states_t
	1/12/94  vas  Added WTM to enum ev_RTLS_sys_resources for Delta Series
	1/31/94  vas  Added VME_CRATE to enum ev_RTLS_crates
	2/09/94  vas  Revised ALL_CRATES in enum ev_RTLS_crates
    11/14/95 bs   Merged RESET_PWT in enum ev_RTLS_sys_resources from R4.3
        12/06/95 vas  Added RSEQ_PWR and RSEQ_SWAP_PWR to enum ev_RTLS_on_off
         9/12/96 vas  Deleted RSEQ_PWR and RSEQ_SWAP_PWR to enum ev_RTLS_on_off and
                       added RSEQ_PWR_FROM
       12-04-96  vas  Added DIGITAL crate enum (SPR LTXtr08407)
       12-19-96  vas  Revised for Delta NT (SPR LTXtr08407).
       07-11-97  jcp  Added UNMASK_INT to v_RTLS_sys_resources to unmask TPA
       interrupts on RESET.
       06-11-98  jmd  Added DPSx and CPSx for DNT device power supplys
       07-27-98  vas  Revised for Fusion HF configuration (SPR LTXsj20758)
       11-16-99  vas  Added EV_DRIVER_DRON to ev_RTLS_driver_mode (SPR LTXun07714)
       05-29-03  JT   Added PT_NOT_ACTIVE to indicate that the pin isn't in the
                      active loadboard.  The pin with this type flag is also set
                      to PT_NULL.

   ***************************************************************************** */
#ifndef FUSION_INVENTORY

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#ifndef STAGE_DEPENDENCIES
#include <stage_dependencies.h>
#endif

#include <register_names.h>

#if !defined(TESTER_RESOURCE_H)
#include <evx_include/tester_resource.h>
#endif

//#ifndef TESTER_CONFIG_H
//#include <tester_config.h>
//#endif

#include <mtplib/system_reset_flags.h>

/* ***************************************************************************** */
/* RTLS structures */
/* ***************************************************************************** */

struct ev_block_struct_t {
  reg_names reg_name;		/* register name */
  int32 pin_def;		/* pin_group or pin_number */
  int32 i_value;		/* integer value (f_value has to be set to TR_NO_FLOAT) */
  tr_float_t f_value;		/* floating point value to be written */
};


struct ev_pintype_states_t
                        /* note: these are ordered intentionally - see
                        pin_type_mix.cxx */
{
    boolean DpsVRng1;
    boolean DpsVRng2;
    boolean DpsVRng3;
    boolean Power;
    boolean DC;
    boolean HighPower;
    boolean Normal;
    boolean Muxed;
    boolean Resource;
    boolean CbitPin;
    boolean Reserved;
    boolean Output;
    boolean Input;
    boolean Bidirect;
    boolean PullUp;
    boolean PullDown;
    boolean NoTerm;
    boolean Analog;
    boolean Hiper2;
    boolean DCRef;
    boolean NoPPMU;
    boolean NullPin;
    boolean SerDesPin;
    boolean HighVoltagePin;
    boolean FreeRunning;
    boolean Gated;
    boolean LoadOnPin;
    boolean LoadOffPin;
    boolean DriveLowPin;
    boolean DriveHighPin;
    boolean Pec2XPin;
    boolean Pec3XPin;
    boolean NotActive;
    boolean PatTrigger1;	/* These are obsolete now but could be referenced in customer methods. */
    boolean PatTrigger2;
    boolean DutTrigger;
    boolean SyncClock;
// Constructor moved to EVe_PinTypeMix.cxx
    ev_pintype_states_t( void );
};

/* ***************************************************************************** */
/* RTLS enumerations                                                             */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Changes to the following enums should also be reflected in files              */
/* such as ExprEnums.                                                            */
/* ***************************************************************************** */

typedef ev_TesterResource ev_RTLS_ps_names;
typedef ev_TesterResource ev_RTLS_ab_control_bits;

enum  ev_RTLS_init_control {			/* initialize_tester modes */
  POWER_ON,
  POWER_OFF,
  INIT_ONLY,
  IC_NC	= TR_NO_INT
};

enum  ev_RTLS_tpa_sync {			/* tpa sync enumeration */
  EV_SYNC_NO_ACTION = 0x0,
  EV_DMA_SYNC = 0x1,		/* wait for last DMA to finish */
  EV_PS_SYNC = 0x2,		/* wait for last Pin Scrambler action to finish */
  EV_DELAY_SYNC = 0x4,		/* wait for all posted delays to finish */
  EV_BUSY_SYNC = 0x8		/* wait for tester to not be busy */
};



typedef enum {
  EV_DRIVER_ANRZ,
  EV_DRIVER_ARZ,
  EV_DRIVER_FRZ,
  EV_DRIVER_DROFF,
  EV_DRIVER_DRON,
  EV_DRIVER_PRESET_LOW,
  EV_DRIVER_PRESET_HI,
  EV_DRIVER_PRESET_HIZ,
  EV_DRIVER_STATIC_LOW,
  EV_DRIVER_STATIC_HI,
  EV_DRIVER_STATIC_HIZ,
  EV_DRIVER_NC = TR_NO_INT
} ev_RTLS_driver_mode;

enum  ev_RTLS_drive_format_efm {
  EV_DRIVE_EFM_RZ,
  EV_DRIVE_EFM_RO,
  EV_DRIVE_EFM_NRZ,
  EV_DRIVE_EFM_RTC,
  EV_DRIVE_EFM_NC = TR_NO_INT
};

enum  ev_RTLS_strobe_mode {
  EV_STROBE_NORM,
  EV_STROBE_MASK,
  EV_STROBE_FLOAT,
  EV_STROBE_STATE,
  EV_STROBE_LEVEL,
  EV_STROBE_NC = TR_NO_INT
};
enum ev_RTLS_driver_state {
  EV_DRIVE_NORM,
  EV_DRIVE_LOW,
  EV_DRIVE_HIGH,
  EV_DRIVE_ON,
  EV_DRIVE_OFF,
  EV_DRIVE_PULL_DOWN,
  EV_DRIVE_PULL_UP,
  EV_DRIVE_DATA,
  EV_DRIVE_XOR,
  EV_DRIVE_NC = TR_NO_INT
};
enum ev_RTLS_load_state {
  EV_LOAD_NORM,
  EV_LOAD_ON,
  EV_LOAD_OFF,
  EV_LOAD_DATA,
  EV_LOAD_XOR,
  EV_LOAD_LV,
  EV_LOAD_LV_XOR,
  EV_LOAD_NC = TR_NO_INT
};

/* DVO 12/5/93 Moved ev_RTLS_expected to stage_dependencies.h for the staged build. */

enum  ev_RTLS_on_off {			/* unit_c enumeration */
  REMOVE,			/* power down and disconnect */
  APPLY,			/* power up and connect */
  CONN,				/* connect */
  DISCONN,			/* disconnect */
  RSEQ,				/* connect before and disconnect after */
  RSEQ_SWAP,			/* SWAP_TO before and SWAP_FROM after */
  POWER_UP,			/* power on */
  POWER_DOWN,			/* power down */
  RSEQ_SWAP_FROM,               /* SWAP_FROM before and SWAP_TO after */
  OO_NC = TR_NO_INT
};

typedef enum {
  SAMPLE_LEGACY_RULE,           /* Use to set gate time with legacy algorithm */
  SAMPLE_10,                    /* All others denote new gate time algorithm */
  SAMPLE_100,
  SAMPLE_1K,
  SAMPLE_10K,
  SAMPLE_100K,
  SAMPLE_1M
} ev_RTLS_frequency_sample_size;

enum ev_RTLS_meas_method {
  PARALLEL,
  SERIAL,
  GANGED,
  MM_NC = TR_NO_INT
};

enum ev_RTLS_trigger_source {
  EV_DPSTRIG = 1,
  EV_SCOPE_SYNC = 2,
  TS_NC = TR_NO_INT
};

enum  ev_RTLS_chan_control {			/* ppmu channel control enumeration */
  EV_CH_A,
  EV_CH_B,
  EV_CH_C,
  EV_CH_D,
  EV_CH_E,
  EV_CH_F,
  EV_CH_G,
  EV_CH_H,
  EV_CH_ALL,
  CC_NC = TR_NO_INT
};

enum  ev_RTLS_params {			/* parameter enumeration */
  EV_VIL,			/* Levels parameters */
  EV_VIH,
  EV_VOL,
  EV_VOH,
  EV_IOL,
  EV_IOH,
  EV_VREF,
  EV_VCC,
  EV_TCL,
  EV_TCH,
  EV_LAST_PARAM
};

enum  ev_RTLS_pin_states {			/* pin_state control enumeration */
  LS_OFF,
  LS_LOW,
  LS_HIGH,
  LS_FLOAT,
  LS_VALID_LEVEL,
  PS_NC = TR_NO_INT
};

#endif /* ifndef FUSION_INVENTORY */

enum  ev_RTLS_crates {			/* system crates */
  HEAD_1 = 	0x1,		/* test head 1 */
  HEAD_2 = 	0x2,		/* test head 2 */
  BOTH_HEADS = 	(HEAD_1|HEAD_2),
  ANALOG_CR = 	0x4,		/* analog crate */
  CONTROL_CR = 	0x8,		/* control crate */
  QUAD_ONE = 	0x10,		/* quad 1 */
  QUAD_TWO = 	0x20,		/* quad 2 */
  QUAD_THREE = 	0x40,		/* quad 3 */
  QUAD_FOUR = 	0x80,		/* quad 4 */
  ALL_QUADS = 	(QUAD_ONE|QUAD_TWO|QUAD_THREE|QUAD_FOUR),
  ANA_ONE = 	0x4,		/* analog crate 1 */
  ANA_TWO = 	0x8,		/* analog crate 2 */
  ALL_ANA = 	(ANA_ONE|ANA_TWO),
  BARN_ONE = 	0x10,		/* BARN 1 */
  BARN_TWO = 	0x20,		/* BARN 2 */
  BARN_THREE = 	0x40,		/* BARN 3 */
  BARN_FOUR = 	0x80,		/* BARN 4 */
  ALL_BARNS = 	(BARN_ONE|BARN_TWO|BARN_THREE|BARN_FOUR),
  PAT_ONE =     0x100,		/* PATTERN 1 */
  PAT_TWO =     0x200,		/* PATTERN 2 */
  ALL_PAT = 	(PAT_ONE|PAT_TWO),
  CONT_ONE =    0x400,		/* control crate 1 */
  CONT_TWO =    0x800,		/* control crate 2 */
  ALL_CONT =    (CONT_ONE|CONT_TWO),
  VME_CRATE =   0x1000,         /* computer section */
  DIGIT_ONE =   0x2000,         /* digital crate 1 */
  DIGIT_TWO =   0x4000,         /* digital crate 2 */
  ALL_DIGITAL = (DIGIT_ONE|DIGIT_TWO),
  SYNCHRO   =   0x8000,         /* synchro boards */
  ALL_CRATES = 	(BOTH_HEADS|ALL_ANA|ALL_DIGITAL|VME_CRATE|SYNCHRO)
};

#ifndef FUSION_INVENTORY

enum  ev_RTLS_relays {		/* relay connection definitions */
  DCL_RELAY = 	0x1,
  CAL_RELAY = 	0x2,
  CAL1_RELAY = 	0x4,           /* use for CALxx relay on DSPC */
  MEAS_RELAY = 	0x8,
  PPMU_RELAY = 	0x10,
  PMU_RELAY = 	0x20,          /* pin card PMU relay */
  PMU_TO_QUAD =	0x40,          /* PMCONN & PMSECT on DS */
  ADC_RELAY = 	0x80,		   /* ADC_TO_CALBUS & PMSECT on DS */
  AUX_RELAY =   0x100,         /* pin card AUX relay on HF */
  USER_SETUP =	0x200,		/* fire any user defined setup */
  MEAS_KELVIN = 0x400,		/* ALINK relay on PECHF */
  DC_REF      = 0x800,          /* DC Refernce APPLY?REMOVE */
  PGL_RELAY   = 0x1000,
  PE_RELAY    = 0x2000,
  ATTN_MASK_RALAY    = 0x4000,
  ATTN_ENABLE_RELAY  = 0x8000,
  ABUS1_RELAY = 0x10000,
  ABUS3_RELAY = 0x20000,
  CALBUS_HI_RELAY = 0x40000,
  DCL =         (DCL_RELAY),
  ADC = 	(ADC_RELAY | PMU_RELAY | MEAS_RELAY | CAL1_RELAY),
  PMU = 	(PMU_TO_QUAD | PMU_RELAY | MEAS_RELAY | CAL1_RELAY),
  PPMU = 	(PPMU_RELAY | MEAS_RELAY | CAL1_RELAY),
  ABUS1 =       (ABUS1_RELAY | CAL1_RELAY),
  ABUS3 =       (ABUS3_RELAY | CAL1_RELAY),
  CALBUSHI =    (CALBUS_HI_RELAY | CAL1_RELAY),
  ALL_RELAYS = 	0x3FFF		/* Please keep this up to date */
/*  DCL_RELAY = 	0x1, */
/* MEAS_RELAY = 	0x2, */
/* PPMU_RELAY = 	0x4, */
/* PMU_RELAY = 	0x8,         */          /*pin card PMU relay */
/*   PMU_TO_QUAD =	0x10,*/          /* CPMU-to-SECT on DS */
/*    PMU_OUTPUT  = 0x20, */
/*    PMU_TO_CALBUS = 0x40, */
/*    ADC_TO_CALB    = 0x80, */
/*    AD_CALIO_TO_CALB   = 0x100, */
/*    AD_CALIO_TO_CALBUS = 0x200, */
/*    ADC_TO_PPMU        = 0x400, */
/*    PPMU_MUX_RELAY     = 0x800, */
/*   CAL_RELAY			 = 0x1000, */
/*   CAL1_RELAY		 = 0x2000, */
/*    DCL = 	(DCL_RELAY), */
/*    ADC =         (ADC_TO_CALB | AD_CALIO_TO_CALB | AD_CALIO_TO_CALBUS */
/*                   | PMU_TO_CALBUS | PMU_TO_QUAD | PMU_RELAY | MEAS_RELAY), */
/*     PMU =         (PMU_OUTPUT | PMU_TO_QUAD | PMU_RELAY | MEAS_RELAY), */
/*    PPMU =        (ADC_TO_PPMU | PPMU_MUX_RELAY | PPMU_RELAY), */
/*  ALL_RELAYS = 0x3FFF  */             /* Please keep this up to date also */
};




/* DVO 8/27/93 moved enums ev_RTLS_func_fail_type, ev_RTLS_pattern_type and ev_RTLS_func_results to
	stage_dependencies.h as part of StagedBuild project. */

enum  ev_RTLS_tc_counter_type {
  INHIBIT_COUNT,
  TEST_COUNT,
  EVr_NUM_TEST_COUNT_REGS
};

enum  ev_RTLS_pin_type_flags {			/* pin_type flags */
  PT_DEFAULT        = 0,
  PT_VRNG1PWR	    = 0x1,
  PT_VRNG2PWR	    = 0x2,
  PT_VRNG3PWR	    = 0x4,
  PT_POWER	    = 0x8,
  PT_DC 	    = 0x10,
  PT_HIGHPOWER	    = 0x20,
  PT_NORM	    = 0x40,
  PT_MUX	    = 0x80,
  PT_RES	    = 0x100,
  PT_CBIT	    = 0x200,
  PT_MIX	    = 0x400,
  PT_OUT	    = 0x800,
  PT_IN		    = 0x1000,
  PT_BI		    = 0x2000,
  PT_PUP	    = 0x4000,
  PT_PDOWN	    = 0x8000,
  PT_NT		    = 0x10000,
  PT_ANALOG	    = 0x20000,
  PT_HIPER2    	    = 0x40000,
  PT_DCREF 	    = 0x80000,
  PT_NO_PPMU   	    = 0x100000,
  PT_NULL	    = 0x200000,
  PT_SERDES	    = 0x400000,
  PT_HIGHVOLTAGE    = 0x800000,
  PT_LOAD_ON_PIN    = 0x1000000,
  PT_LOAD_OFF_PIN   = 0x2000000,
  PT_DRIVE_LOW_PIN  = 0x4000000,
  PT_DRIVE_HIGH_PIN = 0x8000000,
  PT_PECX2	    = 0x10000000,
  PT_PECX3	    = 0x20000000,
  PT_NOT_ACTIVE     = 0x40000000,  // for pin that's NOT in active adapterboard
  PT_TFIELD	    = (PT_POWER | PT_DC | PT_DCREF | PT_HIGHPOWER | PT_NORM | PT_ANALOG | PT_NULL | PT_RES |
			PT_CBIT | PT_PECX2 | PT_PECX3 | PT_SERDES | PT_HIGHVOLTAGE ),
  PT_DFIELD	    = (PT_OUT | PT_IN | PT_BI),
  PT_MFIELD	    = (PT_PUP | PT_PDOWN | PT_NT | PT_LOAD_ON_PIN | PT_LOAD_OFF_PIN
		 | PT_DRIVE_LOW_PIN | PT_DRIVE_HIGH_PIN),
  PT_MAX_FLAG = (PT_TFIELD | PT_DFIELD | PT_MFIELD | PT_MUX | PT_HIPER2 |
		 PT_NO_PPMU |PT_NOT_ACTIVE)
};

enum  efm_resp_mode {                  /* Deltamaster EFM Modes */
  NOT_EFM,
  PHASE_AB,
  PHASE_BA,
  PHASE_A,
  PHASE_B,
  DEF_EFM = TR_NO_INT
};

enum ev_RTLS_serdes_drv_mode {
  EV_SERDES_DM_PATTERN,				/* driver under pattern mode */
  EV_SERDES_DM_LOW,				/* driver always low */
  EV_SERDES_DM_HIGH,				/* driver alwasy high */
  EV_SERDES_NO_DM = TR_NO_INT			/* NOP the parameter */
};

enum ev_RTLS_serdes_cmp_mode {
  EV_SERDES_CM_PATTERN,				/* enable all fails */
  EV_SERDES_CM_MASK,				/* disable all fails */
  EV_SERDES_NO_CM = TR_NO_INT			/* NOP the parameter */
};

enum ev_RTLS_serdes_load_mode {
  EV_SERDES_LM_OFF,				/* disable termination */
  EV_SERDES_LM_VTT,				/* 50 ohm termination */
  EV_SERDES_NO_LM = TR_NO_INT			/* NOP the parameter */
};

enum ev_RTLS_serdes_vcom_mode {
  EV_SERDES_VCOM_OFF,				/* disable common mode voltage from ppmu */
  EV_SERDES_VCOM_ON,				/* enable common mode voltage from ppmu */
  EV_SERDES_NO_VCOM = TR_NO_INT			/* NOP the parameter */
};

enum ev_RTLS_serdes_jitter_mode {
  EV_SERDES_JITTER_OFF,				/* disable jitter inducement */
  EV_SERDES_JITTER_PATTERN,			/* jitter on/off will be controlled by the pattern */
  EV_SERDES_NO_JM = TR_NO_INT			/* NOP the parameter */
};

enum ev_RTLS_serdes_disparity {
  EV_SERDES_DISPARITY_NONE,			/* disabled */
  EV_SERDES_DISPARITY_8B10B,			/* standard 8bit/10bit encoding */
  EV_SERDES_DISPARITY_TMDS,			/* TMDS encoding */
  EV_SERDES_NO_DISPARITY = TR_NO_INT		/* NOP the parameter */
};

enum ev_RTLS_serdes_relays {
  EV_SERDES_PPMU_LOCAL  = 0x01,                 /* connect/disconnect the PPMU to/from DUT using local sense  */
  EV_SERDES_PPMU_REMOTE = 0x02,                 /* connect/disconnect the PPMU to/from DUT using remote sense */
  EV_SERDES_DCL         = 0x10,                 /* connect/disconnect the Driver/Compare circuit of the instrument */
  EV_SERDES_NO_RELAY    = 0x10000
};

enum ev_RTLS_serdes_ppmu_mode {
    EV_SERDES_FVMV      = 0x00,                 /* force v measure i    */
    EV_SERDES_FVMI      = 0x01,                 /* force v measure v    */
    EV_SERDES_FIMV      = 0x02,                 /* force i measure v    */
    EV_SERDES_FIMI      = 0x03,                 /* force i measure v    */
    EV_SERDES_FNMV      = 0x04,                 /* force nothing measure v */
    EV_SERDES_NO_PPMU_MODE = TR_NO_INT          /* NOP the parameter      */
};

enum ev_RTLS_serdes_couple {
    EV_SERDES_DC_COUPLE,                        /* DC Couple */
    EV_SERDES_AC_COUPLE,                        /* AC Couple */
    EV_SERDES_INVALID_COUPLE = TR_NO_INT        /* NOP the parameter */
};

/* ***************************************************************************** */
/* RTLS definitions */
/* ***************************************************************************** */

#define EV_CPM			-1		/* CPM as source */
#define EV_DPM			-2		/* DPM as source */
#define EV_NULL_VEC		(UINT_MAX - 10)	/* unspecified vector */

#define EVr_GND			THGND
#define EVr_MAX_HWR		EV_MAX_VALID_RESOURCE	/* end of hardware resources */
						/* system_reset definitions */

#endif      /* ifndef FUSION_INVENTORY */
#endif		/* ifndef RTLS_BIT_CODES_H */
