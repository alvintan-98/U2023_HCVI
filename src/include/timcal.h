#if !defined(TIMCAL_H)
#define TIMCAL_H

/*
***************************************************************************
**                                                                       **
**                       TIMING CALIBRATION INCLUDE FILE                 **
**                                                                       **
***************************************************************************

      UPDATES:
          GKG CREATE   APR    15 1991     Original 'C' release.
	  11/06/94 -mpb- Fixed define of ERR_HEADER.
	  11/23/94 -mpb- Added MUX_DRIVE_DT1 and MUX_DRIVE_DT2.
	  06-17-97   vas   Revised for improved register R/W handling (SPR LTXtr11584)

    This is the timing calibration include file for all modules.
*/

#include <Vx6_Attr.hxx>
#define	EVt_ATTR_TYPE	Vx6_Attr

#include <tpa_context.h>

#include <math.h>

#define MY_ABS(value) (((value) == TR_NO_FLOAT) ? (value) : (((value) < 0.0) ? -(value) : (value)))

#define  DEBUG_HEADER                   " <<<< DEBUG >>>> - "        /* Header for debug writes */
#define  DEFAULT_MEASURE_VERNIER_RES       2.000E-12                 /* Default LSB resolution of the measure vernier */
#define  DEFAULT_RTD_VALUE                 0x2000                    /* Default, best guess, RTD */

#define  ERR_HEADER                     "* ERROR -"                  /* Header for error condition for enhanced cal*/
#define  ERROR_HEADER                   " **** ERROR **** - "        /* Header for error condition */
#define  ERROR_SPACER                   "                   "        /* Header for non error condition */
#define  ERR_SPACER                     "         "                  /* Header for non error condition for enhanced cal*/

#define  GLOBAL_TCAL_DVH                   5.000                     /* DVH for TCAL comp_align pulse */
#define  GLOBAL_TCAL_DVL                   0.000                     /* DVL for TCAL comp_align pulse */
#define  GLOBAL_TCAL_CVH                   1.000                     /* CVH for TCAL comp_align pulse rising edge */
#define  GLOBAL_TCAL_CVL                   4.000                     /* CVL for TCAL comp_align pulse falling edge */
#define  GLOBAL_TCAL_ISK                 -20.000E-3                  /* ISK for TCAL comp_align pulse */
#define  GLOBAL_TCAL_ISR                  20.000E-3                  /* ISR for TCAL comp_align pulse */
#define  GLOBAL_TCAL_VRF                   0.000                     /* VRF for TCAL comp_align pulse */

#define  LONG_PIN_LENGTH_REF               0x0003                    /* Long reference TREF address */
#define  LOWEST_ALLOWED_TCAL2_REV          5                         /* Lowest compatible TCAL2 revision number */
#define  LOWEST_ALLOWED_TCAL2_BIMOS_REV    9                         /* Lowest compatible TCAL2 revision number for BIMOS */
#define  LOWEST_ALLOWED_TCAL3_REV          0                         /* Lowest compatible TCAL3 revision number */
#define  LOWEST_ALLOWED_TCAL3_BIMOS_REV    6                         /* Lowest compatible TCAL3 revision number for BIMOS */

#define  MAX_AM_VM_TPA_OFF_ALLOWED        15.000E-9                  /* Maximum allowed TPA offset for AM && VM */
#define  MAX_TPA_OFF_ALLOWED              20.000E-9                  /* Maximum allowed TPA offset for MM, MMp, VMp, MM_2 && SM */

#define  NCF                              TR_NO_FLOAT                /* No change for the float parameter. */
#define  NCI                              TR_NO_INT                  /* No change for the integer parameter. */

#define  RELATIVE_TT_STOP_ADDRESS          9                         /* Truth table stop address */
#define  RTD_5NS_MAXIMUM_LIMIT            35.000E-9                  /* Maximum allowed RTD value at 5.0ns base period */
#define  RTD_5NS_MINIMUM_LIMIT             5.000E-9                  /* Minimum allowed RTD value at 5.0ns base period */

#define  TC_MEAS_LSB                    1.90E-9
#define  TCAL_AUTO_MODE_CONNECT_OPEN    0x552A
#define  TCAL_ADVANCE_MODE_CONNECT_OPEN 0x553B
#define  TCAL_TURN_OFF                  0x5D2B 
#define  TCAL_AUTO_MODE                 0x5D2A
#define  TCAL_COMP_ALIGN_MODE           0x5D2F
#define  TCAL_ADVANCE_MODE              0x5D3B
#define  TCAL_COMP_ALIGN_INVERT_MODE    0x5DAF
#define  TCAL_ADVANCE_AND_INVERT_MODE   0x5DBB

#define  TCAL2_BD_T                     0x0011                       /* Board type for TCAL2 board */
#define  TCAL3_BD_T                     0x004C                       /* Board type for TCAL3 board */
#define  TIMING_PERIOD                  600.000E-9                   /* Basic timing period used for TCAL */
#define  TT_LENGTH                      (RELATIVE_TT_STOP_ADDRESS + 1) /* Total length of truth table */
#define  TT_LOOPS                       200                          /* Number of loops of truth table repeat section */

#define  VOLTAGE_EQV_OF_IMPEDANCE       ((10 / 1.542) / 4096)        /* TCAL comparator resolution in voltage form */ 

#define  WARNING_HEADER                 " *** WARNING *** - "        /* Header for warning conditions */

#define  WFP                            stdout

#define  EVc_NUM_DRIVE_MARKERS			4
#define  EVc_NUM_COMPARE_MARKERS		2
#define  Dt1WcmEdge                     0
#define  Dt2WcmEdge                     1
#define  Dt3WcmEdge                     2
#define  Dt4WcmEdge                     3
#define  Ct1WcmEdge                     0
#define  Ct2WcmEdge                     1

#define  EVC_WRITE_B(xreg,xpin,xval)  (evReg.Write((reg_names)(xreg), (xpin), (xval)))
/* -------------------------------------------------- First level types -------------------------------------------------------*/
            
enum  pin_select_mode {
           SEL_NORM,
           SEL_SYNC, 
           SEL_ALT_SYNC  
        };      /* pin select mode types for pin select language statement */

enum  pin_mode_comp {
           COMP_MASK,
           COMP_STATE,
           COMP_NORM
        };        /* Pin mode stmnt for compators */

enum  pin_mode_driver {
           DRIVER_OFF,
           DRIVER_ANRZ,
           DRIVER_ARZ
        };      /* Pin mode stmnt for drivers */

enum  pin_mode_load {
           LOAD_OFF, 
           LOAD_ON, 
           LOAD_NORM, 
           LOAD_PULL_UP, 
           LOAD_PULL_DOWN,
           PLPC_DRIVER_DISABLE
        };          /* pin mode stmnt for loads */

enum  efm_mode_driver {        /* Pin mode stmnt for efm */
           DRIVER_RZ, 
           DRIVER_RO, 
           DRIVER_NRZ, 
           DRIVER_RTC
        };     

enum  efm_mode_driver_control {
            DRIVER_HI, 
            DRIVER_LO, 
            IO_CONTROL_ON,
            IO_CONTROL_OFF
         }; 

enum  edge_t {
           IO_EDGE, 
           MUX_EDGE, 
           SBC_EDGE, 
           PULL_UP_EDGE, 
           PULL_DOWN_EDGE, 
           OPEN_COLLECTOR_UP,
           OPEN_COLLECTOR_DOWN,
           NOT_USED
        };

enum  sync_clock_resource_t {
           PRIMARY, 
           ALTERNATE
        };

enum  cal_edge_t {          /* availiable edge types used for calibration */
            DT1_EDGE, 
            DT2_EDGE, 
            DT3_EDGE, 
            DT4_EDGE, 
            DT1_EDGE_mux, 
            DT2_EDGE_mux, 
            DT3_EDGE_mux, 
            DT4_EDGE_mux,
            CT1_EDGE, 
            CT2_EDGE, 
            CT1_EDGE_mux, 
            CT2_EDGE_mux, 
            NO_EDGE
        };  

enum  cal_resource_t {     /* Availible calibration resource */
           cal_cap, 
           comp_align,
           driv_align,
           efm_driv_align,
           efm_io_align,                  
           imp_offset,
           io_align,
           length_cal,
           load_bd_cl, 
           load_bd_op,
           m_comp_align,
           m_driv_align,
           m_efm_driv_align, 
           m_efm_io_align, 
           m_io_align,
           rtd_cal,
           rtd_verify,
           sbc_clock,      
           sync_clock, 
           tcal_cal
        };

enum  setup_pin_mode_t {        /* Avaliable customer pin modes */
            NORM, 
            SYNC, 
            INPUT_MUX, 
            OUTPUT_MUX, 
            IO_MUX,
            ALT_SYNC,
            BOTH_SYNC,
            RMUX_SYNC, 
            RMUX_ALT_SYNC, 
            RMUX_BOTH_SYNC,
            UNDF
        };

enum  setup_efm_drive_mode_t {    /* Available customer EFM modes */
            IO_MODE, 
            DRIVE_MODE
        };          

enum  correction_factor_type_t {      /* Avaliable types of offsets */
            CT2_WINDOW_CORRECTION, 
            RTD_CORRECTION, 
            PE_RISING_CORRECTION, 
            PE_FALLING_CORRECTION,
            CT1_RISING_OC,
            CT1_FALLING_OC, 
            CT2_RISING_OC,
            CT2_FALLING_OC, 
            CT1_AE_RISING_OC,
            CT2_AE_FALLING_OC,
            COMP_TERMINATED
        };   

enum  sim_level_resource_t {     /* Different levels resources */
            LR_DVL, 
            LR_DVH, 
            LR_CVL,
            LR_CVH,
            LR_ISK,
            LR_ISR,
            LR_VRF
        }; 

enum  sim_marker_resource_t {      /* Different timing resources */
            MR_DT1, 
            MR_DT2, 
            MR_DT3, 
            MR_DT4, 
            MR_CT1,
            MR_CT2,
            MR_SBC,
            MR_SYNC_A_DEL,
            MR_SYNC_A_WID, 
            MR_SYNC_B_DEL,
            MR_SYNC_B_WID, 
            MR_SYNC_C_DEL, 
            MR_SYNC_C_WID,
            MR_SYNC_D_DEL, 
            MR_SYNC_D_WID,
            MR_LB
        }; 

enum  permission_resource_t {     /* Allowed calibration resources */
            EFM_DRIVER, 
            EFM_IO_SWITCH, 
            NORM_COMP_CT1, 
            NORM_COMP_CT2, 
            NORM_DRIVER_DT1, 
            NORM_DRIVER_DT2, 
            NORM_DT3_IO, 
            NORM_DT4_IO, 
            MUX_COMP,
            MUX_DRIVER, 
            MUX_EFM_DRIVER, 
            MUX_EFM_IO_SWITCH,
            MUX_IO_DT3,
            MUX_IO_DT4,
            SYNC_CLOCK,
            SBC_CLOCK,
            LOAD_BD,
            MUX_DRIVER_DT1, 
            MUX_DRIVER_DT2 
        };          

enum  tt_resource_t {      /* Different truth table requirements */
            CAP_CAL,
            EFM_DATA, 
            EFM_IO, 
            EFM_MUX_DATA, 
            EFM_MUX_IO, 
            INIT_EFM_TT, 
            INIT_TT,
            LENGTH, 
            LOAD_BD_BOTH, 
            MUX_CT1,  
            MUX_CT2,  
            MUX_DT1,  
            MUX_DT2,  
            MUX_DT3,  
            MUX_DT4,
            NORM_CT1, 
            NORM_CT2, 
            NORM_DT1, 
            NORM_DT2,
            NORM_DT3,
            NORM_DT4,
            PERIOD_CAL, 
            RTD_CAL, 
            SYNC_CLOCK_DEL, 
            SYNC_CLOCK_WID, 
            SBC_BOTH, 
            TCAL_CAL
        };   

typedef struct bd_id_register_t  {
            int32 entire_register;     /* Entire board id register */ 
            int32 bd_type;          /* Board type */
            int32 bd_revision;      /* Board revision number */
        } bd_id_register_t;

typedef struct ct_legal_rec_t   {
            boolean rising;       /* Comparator rising edge valid */
            boolean falling;      /* Comparator falling edge valid */
            boolean actual;       /* Comparator result valid */
        } ct_legal_rec_t;

typedef struct ct_value_rec_t   {
            tr_float_t rising;    /* Comparator rising edge value */
            tr_float_t falling;   /* Comparator falling edge value */
            tr_float_t actual;    /* Comparator resultant value */
        } ct_value_rec_t;

typedef struct sync_clock_marker_align_voltages_t {
            tr_float_t delay_edge;
            tr_float_t width_edge;
        } sync_clock_marker_align_voltages_t;

typedef struct load_bd_t  {
            tr_float_t    dcl_open;                /* Value produced when DCL is open  */
            boolean       dcl_open_legal;           /* Defines whether above value is valid */
            tr_float_t    dcl_closed;               /* Value produced when DCL is closed  */
            boolean       dcl_closed_legal;         /* Defines whether above value is valid */
            tr_float_t    offset;                   /* One way distance from DCL to LB */
            boolean       offset_legal;             /* Defines whether above value is valid */ 
        } load_bd_t;

typedef struct rtd_rec_t  {
            unsigned32   rtd_integer;           /* Integer representation of RTD value */
            tr_float_t   rtd_real;              /* Real representation of RTD value */
        } rtd_rec_t;

typedef struct sbc_clock_t {
            tr_float_t  value;                  /* SBC search result */
            boolean     legal;                  /* SBC search result valid */
        } sbc_clock_t;

typedef struct sync_clock_ind_t {
            tr_float_t  delay;                  /* Sync clock delay result */
            tr_float_t  width;                  /* Sync clock width result */
            boolean     legal;                  /* Sync clock results valid */
        } sync_clock_ind_t; 
               
typedef sync_clock_ind_t sync_clock_t[2];           /* Alternate && primary sync clocks */

typedef struct tcal_levels_rec_t {
            int32  bottom;                      /* TCAL DVL driver level */
            int32  middle;                      /* TCAL reflected driver level */
            int32  top;                         /* TCAL DVH driver level */
        } tcal_levels_rec_t; 


typedef struct timing_length_cal_t { 
            int32      normal_offset;
            int32      tcal_bd_id; 
            int32      tcon_bd_id;
            tr_float_t meas_vernier_res;
            tr_float_t ref_vernier_res;
            tr_float_t rtd_vernier_res;
            int32      pin_lower_level;
            int32      pin_middle_level;
            int32      pin_upper_level;
            int32      ref_lower_level;
            int32      ref_middle_level;
            int32      ref_upper_level;
            int32      pin_length[PINS_PER_TPA];
        } timing_length_cal_t; 
  

/* --------------------------------------------- TCAL standard calibration types --------------------------------------*/

typedef struct tcal_hardware_standard_rec_t {
            tr_float_t  date_time;
            int32       tcal_bd_id; 
            int32       invert_offset; 
        } tcal_hardware_standard_rec_t;

/* --------------------------------------------- Full pin calibration -------------------------------------------------- */

typedef struct sync_clock_ind_rec_t { 
            tr_float_t delay;
            tr_float_t width;
        } sync_clock_ind_rec_t;  

typedef sync_clock_ind_rec_t  sync_clock_arr_rec_t[2];

struct sync_JUNK_MRI_HACK {
        sync_clock_arr_rec_t z;
};

typedef sync_clock_arr_rec_t  sync_clock_pin_rec_t[PINS_PER_TPA];     

typedef struct timing_marker_cal_t {
            tr_float_t dt1; 
            tr_float_t dt2; 
            tr_float_t dt3;
            tr_float_t dt4;
            tr_float_t ct1;
            tr_float_t ct2;
        } timing_marker_cal_t;

typedef struct timing_pin_cal_t {
            sync_clock_arr_rec_t sync_clock;  
            timing_marker_cal_t marker_offsets[2];  
        } timing_pin_cal_t;


typedef struct timing_full_cal_t {
            tr_float_t sbc;
            int32      form_mv;
            int32      resp_mv;
            timing_pin_cal_t chnls[PINS_PER_TPA];
        } timing_full_cal_t;

/* ------------------------------------------------- Second level types -------------------------------------------------------*/

typedef struct pin_t {
            ct_legal_rec_t  ct1_legal;       /* True if comparator CT1 search was succsessful */
            ct_value_rec_t  ct1;             /* CT1 result */
            ct_legal_rec_t  ct2_legal;       /* True if comparator CT2 search was succsessful */
            ct_value_rec_t  ct2;             /* CT2 result */
            boolean         dt1_legal;       /* True if driver DT1 search was succsessful */
            tr_float_t      dt1;             /* DT1 result */
            boolean         dt2_legal;       /* True if driver DT2 search was succsessful */
            tr_float_t      dt2;             /* DT2 result */
            boolean         dt3_legal;       /* True if driver DT3 search was succsessful */
            tr_float_t      dt3;             /* DT3 result */
            boolean         dt4_legal;       /* True if driver DT4 search was succsessful */
            tr_float_t      dt4;             /* DT4 result */
            ct_legal_rec_t  ct1_ae_legal;    /* True if comparator CT1 search was succsessful */
            ct_value_rec_t  ct1_ae;          /* CT1 result */
            ct_legal_rec_t  ct2_ae_legal;    /* True if comparator CT2 search was succsessful */
            ct_value_rec_t  ct2_ae;          /* CT2 result */
        } pin_t;         


typedef struct print_ind_summary_t {
            boolean                 mux_pin;           /* True for mux pin */
            int32                   pin;               /* Which pin number */
            sim_marker_resource_t   resource;          /* Which resource */
            int32                   timing_set;        /* Which timing set */ 
            tr_float_t              value;             /* Actual value */
        } print_ind_summary_t;  

typedef int32 sim_marker_resource_set_t;            /* Set of marker resources */

typedef struct tcal_levels_arr_t {
            tcal_levels_rec_t  pin;         /* TCAL pin driver values */
            tcal_levels_rec_t  ref;         /* TCAL reference driver values */
        } tcal_levels_arr_t; 


/* -------------------------------------------------  Third level types -------------------------------------------------------*/

typedef struct calibration_results_length_t {
            tr_float_t             cap_card_offset[PINS_PER_TPA];   /* Capacitance offset adjustment to length values */
            int32                  impedance_offset[PINS_PER_TPA];  /* Pin card impedances */
            rtd_rec_t              rtd;                             /* RTD results */
            tcal_levels_arr_t      tcal_levels;                     /* TCAL driver levels */
            int32                  tcal_ref_vern;                   /* TCAL vernier values */
        } calibration_results_length_t;


typedef struct calibration_results_load_bd_t {
            load_bd_t        load_bd[PINS_PER_TPA];                                 /* Load board results */
            boolean          load_bd_executed;
            tr_float_t       max_form_tpa_off_used;                                 /* Maximum TPA offset used for format */
            tr_float_t       max_resp_tpa_off_used;                                 /* Maximum TPA offset used for response */
            pin_t            mux_pins[2][PINS_PER_TPA];                             /* Mux pin results */
            pin_t            norm_pins[2][PINS_PER_TPA];                            /* Normal pin results */
            sbc_clock_t      sbc_clock[PINS_PER_TPA];                               /* SBC results */
            sync_clock_t     sync_clock[PINS_PER_TPA];                              /* SYNC clock results */
        } calibration_results_load_bd_t;                   

typedef struct print_summary_t {               
            print_ind_summary_t    max;            /* Maximum of all values */
            print_ind_summary_t    min;            /* Minimum of all values */
            tr_float_t             summation;      /* Running summation of values */
            int32                  sum_counter;    /* Total number of points */
        } print_summary_t;
   
typedef struct evC_reg_values_t {
        char               Valid;               /* is this pin to be calibrated */
        char               IOL_Valid;           /* Does IOL need set to min value */
        char               IOH_Valid;           /* Does IOL need set to min value */
        char               SpareFlag;
        edge_t             DriveOnEdge;
        edge_t             DriveOffEdge;
        setup_pin_mode_t   PinMode;
        boolean            GlobalSBC;
        boolean            PlpcMux;

                /* This stuff comes from the entry objects */
        tr_float_t         vih;                /* Customer DVH level */
        tr_float_t         vil;                /* Customer DVL level */
        tr_float_t         voh;                /* Customer CVH level */
        tr_float_t         vol;                /* Customer CVL level */
        tr_float_t         ioh;                /* Customer sink current */
        tr_float_t         iol;                /* Customer source current */
        tr_float_t         vrf;                /* Customer VREF level */
        tr_float_t         dt1_rise;           /* Customer Dt1 rising  level */
        tr_float_t         dt1_fall;           /* Customer Dt1 falling level */
        tr_float_t         dt2_rise;           /* Customer Dt2 rising  level */
        tr_float_t         dt2_fall;           /* Customer Dt2 falling level */
        tr_float_t         dt3_rise;           /* Customer Dt3 rising  level */
        tr_float_t         dt3_fall;           /* Customer Dt3 falling level */
        tr_float_t         dt4_rise;           /* Customer Dt4 rising  level */
        tr_float_t         dt4_fall;           /* Customer Dt4 falling level */

                /* This stuff comes from the ZipperTable */
        EVt_ATTR_TYPE      LoSpeed;             /* All low speed attributes can be gotten from here */
        char               DriveWcm[TOTAL_TIMING_SETS][EVc_NUM_DRIVE_MARKERS];
        char               CompareWcm[TOTAL_TIMING_SETS][EVc_NUM_COMPARE_MARKERS];
}evC_reg_values_t;

typedef struct reg_val_t {
            tr_float_t PRCVL_rval[PINS_PER_TPA];
            tr_float_t PRCVH_rval[PINS_PER_TPA];
            tr_float_t PRDVL_rval[PINS_PER_TPA];
            tr_float_t PRDVH_rval[PINS_PER_TPA];
            tr_float_t PRISK_rval[PINS_PER_TPA];
            tr_float_t PRISR_rval[PINS_PER_TPA];
            tr_float_t PRVRF_rval[PINS_PER_TPA];
} reg_val_t;
          

typedef struct {
            tr_float_t              base_period;                         /* Base period presently in use */
            boolean                 cal_lb_mode;                         /* type of focus cal to do, as far as  to DUT or LB, etc */
            int32                   CID;                                 /* this is the Calibration Identification number for this cal */
            boolean                 EfmMode;                             /* this is EFM flag to know which mode to do cal in . */
            int32                   LastTS;                              // temp fix to take care of last ts used for a node before adjusting cal searches values.
            tr_float_t              max_form_tpa_offset;                 /* Maximum allowed TPA offset for format */
            tr_float_t              max_resp_tpa_offset;                 /* Maximum allowed TPA offset for response */
            int32                   pgid;                                /* pin group to calibrate */
            int32                   rtd_cal_value;                       /* Value of RTD used durring cal */
            boolean                 series_e;                            /* Designates whether tester type is Series_E. */
            bd_id_register_t        tcal_bd_id;                          /* TCAL board id */
            tr_float_t              time_search_max;                     /* Maximum timing search value */
            tr_float_t              time_search_min;                     /* Minimum timing search value */
            tr_float_t              time_search_target;                  /* Expected value for timing searches */
            int32                   ts;                                  /*  */
            int32                   match_ts;                            /* used for timeset to timeset reduction */
        } starting_values_t; 

/* ------------------------------------------ Timing module declarations ------------------------------------------------------*/

void timing_cal_cap ();               /* Defined in timcal_cal_cap.cxx          */
void timing_cal_comp_align (int32 normal_invert_offset);  /* Defined in timcal_comp_align.cxx       */
void timing_cal_determine_rtd ();     /* Defined in timcal_rtd.cxx              */
void timing_cal_driv_align ();        /* Defined in timcal_driv_align.cxx       */
void timing_cal_efm_driv_align ();    /* Defined in timcal_efm_driv_align.cxx   */
void timing_cal_efm_io_align ();      /* Defined in timcal_efm_io_align.cxx     */
void timing_cal_io_align ();          /* Defined in timcal_io_align.cxx         */
void timing_cal_length ();            /* Defined in timcal_length.cxx           */
void timing_cal_lb ();                /* Defined in timcal_load_bd.cxx          */
void timing_cal_m_comp_align (int32 normal_invert_offset);  /* Defined in timcal_m_comp_align.cxx     */
void timing_cal_m_driv_align ();      /* Defined in timcal_m_driv_align.cxx     */
void timing_cal_m_efm_driv_align ();  /* Defined in timcal_m_efm_driv_align.cxx */
void timing_cal_m_efm_io_align ();    /* Defined in timcal_m_efm_io_align.cxx   */
void timing_cal_m_io_align ();        /* Defined in timcal_m_io_align.cxx       */
void timing_cal_mult ();              /* Defined in timcal_mult.cxx             */
void timing_cal_sbc_clock ();         /* Defined in timcal_sbc_clock.cxx        */
void timing_cal_sync_clock ();        /* Defined in timcal_sync_clock.cxx       */
void timing_cal_rtd_cal ();           /* Defined in timcal_rtd_cal.cxx          */
void timing_cal_tcal_cal ();          /* Defined in timcal_tcal_cal.cxx         */
void timing_cal_verify_rtd ();        /* Defined in timcal_ver_rtd.cxx          */                               
void print_local_header (cal_resource_t resource, char comparator_char);
void datalog_line (cal_resource_t resource, int32 pin, int32 chnl, int32 ts, cal_edge_t edge, char *message, tr_float_t val1, tr_float_t val2, tr_float_t val3, tr_float_t val4, tr_float_t val5, boolean print_actual_or_avg);


/* ------------------------ Timing declarations for the TC side of focus cal - all defined in timcal_tc_read_setups.cxx --------------------------------*/

boolean read_setup (int32 ts);


/* ------------------------ Timing primitives declarations - all defined in timcal_prims.cxx --------------------------------*/

boolean average_auto_mode (int32 number_tries,tr_float_t *average_delay,int32 *average_register,tr_float_t *max_delay,tr_float_t *min_delay);
void analize_edge_data ();
void add_to_diff_list (print_summary_t &summary, tr_float_t value_to_add, sim_marker_resource_t resource, boolean mux_pin, int32 timing_set);
void calculate_tpa_offsets (tr_float_t driver_target, tr_float_t comparator_target);  
void check_pins ();
void clear_summary (print_summary_t &summary);
void combine_lb_offsets ();
void find_comparator_spread (print_summary_t &summary);  
void find_driver_spread (print_summary_t &summary); 
void generate_tt (tt_resource_t tt_resource);
tr_float_t get_correction_factor (correction_factor_type_t correction_factor_type, int32 channel, int32 pin);
void halt_check (cal_resource_t cal_name, evTestCh  evchnl, boolean mux_cal, boolean conn_dcl);
int32 KG_GetPin (int32 pin);
void load_tpa_offsets ();
boolean ok_to_cal_pin (permission_resource_t  permission_resource, int32 pin, int32 chnl, int32 ts);
void pause_char ();
boolean print_comparator_actual (int32 pin);
void print_compress_summary (print_summary_t &summary, tr_float_t standard_dev);
void print_small_summary (print_summary_t &summary);
void set_mux_pins (boolean mux_pins); 
void set_pins_to_6v_range (int32 pins_6v);
void set_pins_to_2v_range (int32 *pins_2v);
tr_float_t square (tr_float_t input_value);
void start_continuous_loop ();             
void stop_continuous_loop ();
void update_summary (print_summary_t &summary, boolean mux_pin, int32 pin, sim_marker_resource_t resource, 
                                        int32 timing_set, tr_float_t result);
void determine_rtd (tr_float_t driver_min, tr_float_t comparator_min);





/* ------------------------ Timing searches declarations - all defined in timcal_searches.cxx --------------------------------*/


tr_float_t search_cvh (int32 tt_block_st, int32 search_pin, boolean expected_test_result, tr_float_t lower_limit, 
                              tr_float_t upper_limit, tr_float_t first_attempt, tr_float_t first_increment, 
                              tr_float_t resolution, int32 max_attempts);
int32 search_integer_rtd (boolean expected_test_result, int32 lower_limit, int32 upper_limit, int32 first_attempt, 
                                 int32 first_increment, int32 max_attempts);
tr_float_t search_real_rtd (int32 tt_block_st, boolean expected_test_result, tr_float_t lower_limit, tr_float_t upper_limit, 
                                     tr_float_t first_attempt, tr_float_t first_increment, tr_float_t resolution, int32 max_attempts);
int32 search_tcal_ref (char resource, int32 lower_limit, int32 upper_limit, int32 first_attempt, int32 first_increment, 
                              int32 resolution, int32 max_attempts);   
int32 search_tcal_ref_vernier (int32 lower_limit, int32 upper_limit, int32 first_attempt, int32 first_increment, 
                                      int32 resolution, int32 max_attempts);
tr_float_t search_timing (sim_marker_resource_t resource, int32 timing_set_number, int32 tt_block_st, int32 search_pin, int32  search_chnl, 
                          boolean expected_test_result, tr_float_t lower_limit, tr_float_t upper_limit, tr_float_t first_attempt,
                          tr_float_t first_increment,tr_float_t resolution, int32 max_attempts);


/* --------------------- Langauge primitives declarations - All defined in timcal_language.cxx ------------------------ */

int32 Cal_marker_driver (int32 param, evTestCh instance, tr_float_t value, int32 timeset);
int32 Cal_markers_driver (int32 param, int32 pins, tr_float_t value, int32 timeset);
void cust_levels ();
void env_pin_mode (evTestCh evchnl, pin_mode_driver driver_state, pin_mode_comp comp_state, pin_mode_load load_state);
void env_pin_modes (int32 pins, pin_mode_driver driver_state, pin_mode_comp comp_state, pin_mode_load load_state);
void env_test_pattern (int32 start_address, int32 stop_address, int32 ignore_fail);
void env_efm_test_pattern (int32 start_address, int32 stop_count, int32 ignore_fail);  
void env_efm_pin_mode (evTestCh evchnl, efm_mode_driver driver_format, efm_mode_driver_control driver_control);
void env_efm_pin_modes (int32 pins, efm_mode_driver driver_format, efm_mode_driver_control driver_control);
void env_marker (evTestCh evchnl, int32 ts, tr_float_t marker1, tr_float_t marker2, tr_float_t marker3, tr_float_t marker4, 
                        tr_float_t marker5, tr_float_t marker6);
void env_markers (int32 pins, int32 ts, tr_float_t marker1, tr_float_t marker2, tr_float_t marker3, tr_float_t marker4, 
                        tr_float_t marker5, tr_float_t marker6);
void env_period (int32 time_set, tr_float_t period_val);
void env_global_sbc_marker (int32 ts, int32 pins, tr_float_t value);
void env_sync_markers (int32 time_set, tr_float_t value, sim_marker_resource_t resource);
void env_sync_clock (tr_float_t sync_period, tr_float_t sync_delay, tr_float_t sync_width, int32 sync_quad);
void env_chnl_select (evTestCh evchnl, pin_select_mode mode);

#endif

