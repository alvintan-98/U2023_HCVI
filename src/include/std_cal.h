/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: std_cal.h

	Created: Alan Achor

	Purpose: This is the C equivalent of /trillium/ins/calibration.ins.pas.
		 This files contains elements of calibration.ins.pas and
		 cal_primitives.ins.pas and is used to define file structures
		 for the enVision versions of the current calibration files.
		 The Pascal equivalents are in //li/master_source_6.x/ins/ev_cal_conversions.ins.pas

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
		4-02-91 .MED. Added into enVision environment.
                9-30-93 .WRC. Added DS levels support  
               10-18-93 .TJL. Added calibration indexes for DS. Added cal loading functions.
	        6-01-94 .SHN. Added off4cal, fourth cal offset for D50.
	       12-09-94 .SHN. Added CAL_MARKER_OFFSET for D50 and D100.
                7/24/95 -mpb- Added EVk_FOCUS_TIMING_KEY for Focus Calibration.
               12/29/95 -mm- Added EVk_ASPUHR_KEY, EVk_aspuhr_cal_t and EVk_cal_aspuhr_name for AspuHr support.               
	        1/28/96 -mm- Removed ASPUHR_PER_HEAD as this really belongs in tester_config.h.
                4/12/96 -mpb- Moved VDLY default values to this file from "TimeCal.hxx"
                6/13/97 -mpb- Made DNT changes.  Removed D100 & MM code.
               10/17/97 -mpb- Moved most of the code having to do with timing calibration to "standard_cal.h"
                4/06/99 -mpb- Removed unused code.  Separated out DNT and D50 structs that deal
                              with timing calibration.
                9/17/99 -mpb- LTXun06159 - Changed dclnodeoff to tcal_length in EVc_SysPerPinInfo_t.
                 000225 -mpb- LTXun09633 - Update EVc_TCal_Comp_Markers enum for VX500.
                 000315 -mpb- LTXun09633 - Update EVc_TimeCalCompSearchIndex and EVc_TCalCompMuxSearchIndex
                              for VX500.  Removed D50 code and did other cleanup.
                 000413 -mpb- LTXun09633 - Change consts EVc_TIMECAL_FILE_REV and EVc_FOCUSCAL_FILE_REV for
                              VX500.  Made VX500 versions of timing cal related structures.

 ***************************************************************************/

#if !defined(STD_CAL_H)
#define STD_CAL_H

#include <time.h>
#include <stdlib.h>

#include <reg_arrays.h>

//#include <reg_ranges.hxx>

#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>
#endif

#if !defined(TESTER_CONFIG_H)
#include <tester_config.h>
#endif

// #if !defined(__HWP_H__) 
// #include <hwp.h>  /* for EVr_DNT_MARKER_HALF_LSB */
// #endif


/* const tr_float_t CAL_MARKER_OFFSET = EVr_DNT_MARKER_HALF_LSB; */
const tr_float_t CAL_MARKER_OFFSET = 7.8125e-12;

enum  evK_std_cal_indexes
{
  EVk_LEVELS_KEY,
  EVk_TIMING_KEY,
  EVk_FARMNT_KEY,
  EVk_TSINT_KEY,
  EVk_HSIO_KEY,
  EVk_HSIO_LVDS_KEY,
  EVk_MAX_KEY,
  EVk_ADCU_KEY,
  EVk_CPMU_KEY,
  EVk_DUTP_KEY,
  EVk_FSU_KEY,
  EVk_ASPUHR_KEY,
  EVk_LEVELS2_KEY,
  EVk_DCL_PPMU_KEY,
  EVk_LEVELSMP_KEY
};


enum  evK_std_calfile_types
{
   EVk_STD_NORM,
   EVk_STD_2V,
   EVk_STD_MUX
};


/* This is for delete purposes later on -htc- 06/29/05 */
class cal_base_class
{
};

/* Data type used to send data to the TPA via an RPC
   Used in:
     rtls/utility/ev_load_std_cal.cxx
     rtts/standard_cal/ev_standard_load.cxx */

struct EVk_std_cal_rpc_t
{
  int32 head;				/* testhead number */
  int32 instance;                       /* instance number */
  evK_std_cal_indexes key;		/* cal record type */
  int32 byte_size;			/* amount of bytes in cal data */
  void *data_start;			/* start of cal_data */
};


/* This is currently unused - delete?????  -mpb- 9/29/97 */
struct EVk_date_time_t
{
      int16 year;
      int16 month;
      int16 day;
      int16 hour;
      int16 minute;
      int16 second;
};

/*
   This union must be an exact image of stream_$sk_t in /sys/ins/base.ins.c
*/
union  STREAM_SK_T
{
      int32 offset;
      struct
      {
            int32 rec_adr;
            int32 byte_adr;
            int32 flags;
      } key;
};  /* seek key returned on most stream calls */

struct EVk_gain_offset_t
{
      tr_float_t gain;
      tr_float_t offset;
}; 

struct EVk_offset_t
{
      tr_float_t offset;
}; 

struct EVk_coefficient_t
{
      float64 cal_A;
      float64 cal_B;
      float64 cal_C;
}; 

/* ---------------------------------- AD calibration types -------------------------------------- */

typedef unsigned16 EVk_AD_CAL_REC_T[4];

struct EVk_ad_cal_t : public cal_base_class
{
      struct EVk_gain_offset_t meas_v[5];      /* 5 voltage ranges */
      tr_float_t meas_v_cmr[5];                /* 5 voltage ranges, cmr */
      tr_float_t resistors[8];                 /* 8 cal resistors */
};

/* --------------------------------- VI calibration types --------------------------------------- */
struct EVk_vi_cal_t : public cal_base_class
{
      struct EVk_gain_offset_t force_v[5];       /* 5 voltage force ranges */
      struct EVk_gain_offset_t force_c[11];      /* 11 current force ranges */
      struct EVk_gain_offset_t measure_v[5];     /* 5 voltage measure ranges */
      struct EVk_gain_offset_t measure_c[11];    /* 11 current measure ranges */
      struct EVk_gain_offset_t v_clamp[2];       /* 2 voltage clamps */
      struct EVk_gain_offset_t c_clamp[2];       /* 2 current clamps */
};

/* --------------------------------- PS calibration types --------------------------------------- */
struct EVk_ps_cal_t : public cal_base_class
{
      struct EVk_gain_offset_t force_v;             /* 1 voltage force range per ps */
      struct EVk_gain_offset_t c_clamp;             /* 1 current clamp per ps */
      struct EVk_gain_offset_t i_meas_static[9];    /* 9 static current measure ranges */
      struct EVk_gain_offset_t i_meas_dynamic[9];   /* 9 dynamic current measure ranges */
      struct EVk_gain_offset_t cal_resistor[2];     /* 2 cal resistors */
};

/* --------------------------------- FSU calibration types ------------------------------------- */
struct EVk_fsu_cal_t : public cal_base_class
{
      struct EVk_gain_offset_t force_v[16];      /* 16 section of one range */
      struct EVk_gain_offset_t force_c[7];       /* 7 current force ranges */
      struct EVk_gain_offset_t measure_v[4];     /* 4 voltage measure ranges */
      struct EVk_gain_offset_t measure_c[7];     /* 7 current measure ranges */
      struct EVk_gain_offset_t v_clamp[2];       /* 2 voltage clamps */
};


/* ------------------------------- LEVELS calibration types ------------------------------------- */
#define evR_PEPPMU_MAX_INDEX 8 // from reg_ranges.hxx 
#define evR_PE_MAX_INDEX 18 // from reg_ranges.hxx
#define evR_PEPPMUFI_MAX_INDEX 14 // from reg_ranges.hxx
#define evR_PEPMEM_MAX_INDEX 19 // from reg_ranges.hxx
#define evR_MAX_DAC_SEGMENTS 4

struct EVk_levels_cal_t : public cal_base_class
{
      int Valid;						/* 0 if cal is bad, 1 if good */
      int32 serialNum;
      struct EVk_gain_offset_t dvl;  
      struct EVk_gain_offset_t dvh;  
      struct EVk_gain_offset_t cvl;  
      struct EVk_gain_offset_t cvh;  
      struct EVk_gain_offset_t ref;  
      struct EVk_gain_offset_t isrc;
      struct EVk_gain_offset_t isrc_hi;
      struct EVk_gain_offset_t isnk;
      struct EVk_gain_offset_t isnk_hi;
      struct EVk_gain_offset_t tcl;  
      struct EVk_gain_offset_t tch;  
      struct EVk_gain_offset_t slew_dvl;                        /* Driver cal as a function of slew rate */
      struct EVk_gain_offset_t slew_dvh;                        /* Driver cal as a function of slew rate */
      struct EVk_gain_offset_t lvl;                             /* Low voltage mode addition to driver cal */
      struct EVk_gain_offset_t lvsl;                            /* Low voltage mode addition to driver cal */
      struct EVk_gain_offset_t lvh;                             /* Low voltage mode addition to driver cal */
      struct EVk_gain_offset_t lvsh;                            /* Low voltage mode addition to driver cal */
      struct EVk_gain_offset_t lvv;                             /* Low voltage mode addition to driver cal */
      struct EVk_gain_offset_t lvsv;                            /* Low voltage mode addition to driver cal */
      struct EVk_gain_offset_t lvs;                             /* Low voltage mode addition to driver cal */
      struct EVk_gain_offset_t diffl;                           /* Diff mode addition to compare cal */
      struct EVk_gain_offset_t diffh;                           /* Diff mode addition to compare cal */
      struct EVk_gain_offset_t attnGain;  /* Compare Attenuator gain factor PEC-HV Only */
      int32  pglMult;   /* PGL multiplier  PEC-HV Only */
      struct EVk_gain_offset_t vref;  
      struct EVk_gain_offset_t vrefL;     /* split VREF-Low   PEC-HV Only */
      struct EVk_gain_offset_t vrefH;     /* split VREF-High  PEC-HV Only */
      struct EVk_gain_offset_t vtrm;
      struct EVk_gain_offset_t vtrmHV;    /* VTRM High Voltage mode  PEC-HS Only */
      struct EVk_gain_offset_t vtt;                             /* Termination voltage for SourceSync cal */
      struct EVk_gain_offset_t ppmufv;                          /* PPMU force voltage calibration */
      struct EVk_gain_offset_t ppmufi[evR_PEPPMUFI_MAX_INDEX]; 	/* PPMU force current calibration */
      struct EVk_gain_offset_t ppmum[evR_PEPMEM_MAX_INDEX]; 	/* PPMU measure calibrations */
      struct EVk_offset_t      ppmucm[evR_PEPPMUFI_MAX_INDEX]; 	/* PPMU current common modes */
      struct EVk_gain_offset_t ppch;                            /* PPMU Voltage high clamp cal */
      struct EVk_gain_offset_t ppcl;                            /* PPMU Voltage low clamp cal */
      struct EVk_offset_t      calR1;                           /* PPMU Calibration Resistor cal */
      struct EVk_offset_t      calR2;                           /* PPMU Calibration Resistor cal */
      struct EVk_offset_t      calR3;                           /* PPMU Calibration Resistor cal */
      struct EVk_offset_t      calR4;                           /* PPMU Calibration Resistor cal */
      struct EVk_offset_t      calR5;                           /* PPMU Calibration Resistor cal */
      struct EVk_gain_offset_t GainDAC[evR_MAX_DAC_SEGMENTS];   /* four segment GAIN DAC cal factors */
      struct EVk_gain_offset_t OffsDAC[evR_MAX_DAC_SEGMENTS];   /* four segment OFFSET DAC cal factors */
      int32  DAC_Bits;                                          /* calibration values for DAC bits 11 - 15 */
};


struct EVk_levels2_cal_t : public cal_base_class
{
      struct EVk_gain_offset_t slew_dvl;                      /* Driver cal as a function of slew rate */
      struct EVk_gain_offset_t slew_dvh;                      /* Driver cal as a function of slew rate */
      struct EVk_gain_offset_t lvl;                           /* Low voltage mode addition to driver cal */
      struct EVk_gain_offset_t lvh;                           /* Low voltage mode addition to driver cal */
      struct EVk_gain_offset_t diffl;                         /* Diff mode addition to compare cal */
      struct EVk_gain_offset_t diffh;                         /* Diff mode addition to compare cal */
};

/* ------------------------------- TIMING calibration types ------------------------------------- */
/* This structure is used store timing cal offsets for each pin of Fusion tester.
   In the TC side of the world it is used in timing calibration as a container to
   store data before it is shipped to the TPA.
*/

struct EVk_timing_cal_farm_t : public cal_base_class
{
      int32 scgenps_farmnt;
      int32 fps_farmnt;
      int32 refckdly_dwbfnt;
};


struct EVk_timing_cal_tsint_t : public cal_base_class
{
      int32 scgen_tsint;
      int32 fps_tsint;
};


/* These constants are used for timing calibration files */



enum EVc_MuxNoMux
{
   NON_MUXVAL,
   MUXVAL
};

enum EVc_TCal_Drive_Markers
{
   EVc_T1,
   EVc_T2,
   EVc_T3,
   EVc_T4
};






struct EVk_Quad_TDR_t  /* TDR info used for TPTCAL */
{
      double CVH_Pos_Tpw;
      double CVH_Neg_Tpw;
      double CVL_Pos_Tpw;
      double CVL_Neg_Tpw;

      double CVH_InvertOffset;
      double CVL_InvertOffset;
};


/* ------------------------------- TMU calibration types ------------------------------------- */

struct TMU_offsets
{
      tr_float_t TPDpx;
      tr_float_t TPDnx;
      tr_float_t TPDxn;
      tr_float_t TPDxp;
      tr_float_t TTp;
      tr_float_t TTn;
      tr_float_t PWp;
      tr_float_t PWn;
      tr_float_t PER;
      tr_float_t LdBd;
      tr_float_t SPARE;
};

struct TMU_ARM_offsets
{
      tr_float_t Arm1;
      tr_float_t Arm2;
      tr_float_t SPARE;
};

struct TMU_full_cal_t : public cal_base_class
{
      struct TMU_offsets CH1_cal;
      struct TMU_offsets CH2_cal;
      struct TMU_ARM_offsets ARM_cal;
};

/* ------------------------------- ASPUHR calibration types ------------------------------------- */

struct EVk_aspuhr_cal_t : public cal_base_class
{
      int32 instance;
      int32 channel;
      tr_float_t Gain_Error;
      tr_float_t meas_Gain[12];
      tr_float_t meas_Ratio[12];
      tr_float_t meas_Off[12];
      tr_float_t meas_Delta[12];
      tr_float_t meas_Off_Gn, meas_C_Shift, meas_F_Shift;
      tr_float_t meas_C_Off, meas_F_Off, meas_C_Gain, meas_F_Gain;
      int32 Linearity[8];
      int32 Diff_Gain, Diff_Off;
      tr_float_t Source_Gain[11];
      tr_float_t Source_Ratio[11];
      tr_float_t Source_Off[11];
      tr_float_t Source_Delta[11];
      tr_float_t Source_Off_Gn, Source_Gn_Gn, Source_C_Shift, Source_F_Shift;    
      tr_float_t Source_C_Off, Source_F_Off, Source_C_Gain, Source_F_Gain;
      tr_float_t spareFloat[8];
      int32 spareInt[8];	
      tr_float_t Filter[2][513];
};

struct EVk_hsio_cal_t : public cal_base_class
{
    tr_float_t m_gain;
    tr_float_t m_offset;

};
struct EVk_hsio_lvdsCal_t : public cal_base_class
{
	int32 m_LvdsIn;
	int32 m_LvdsOut;
	int32 m_LvdsIn64G;
	int32 m_LvdsOut64G;
};
enum cal_status
{
   EMPTY,
   INVALID,
   VALID
};

enum aspuhr_section
{
   ASPUHR_BOARD_SECTION,
   ASPUHR_SOURCE_SECTION,
   ASPUHR_MEASURE_SECTION
};


/* ----------------------------------------- Full pin calibration -------------------------------- */
#define EVk_cal_path                            "CALFILES"  /* environment variable name */

/* These are all consumed in rtls/utility/ev_load_std_cal.cxx */
#define EVk_cal_levels_name                     "levels_ppmu"
#define EVk_dcl_ppmu_name                       "dcl_ppmu_th1"
#define EVk_cal_levels2_name                    "levels2"
#define EVk_cal_adcu_name                       "adcu"
#define EVk_cal_timing_name                     "timing"
#define EVk_cal_cpmu_name                       "cpmu"
#define EVk_cal_dutp_name                       "dutp"
#define EVk_cal_fsu_name                        "fsu"
#define EVk_cal_aspuhr_name                     "ASPU_HR_CHAR_th"


/* ***************************************************************************** */
/* standard cal load declarations */

#if defined(TPA)
void ev_std_adc_load (int32 adc, struct EVk_ad_cal_t  *rec, int32 size);
void ev_std_dps_load (int32 dps, struct EVk_ps_cal_t  *rec, int32 size);
void ev_std_pmu_load (int32 pmu, struct EVk_vi_cal_t  *rec, int32 size);
void ev_std_fsu_load (int32 fsu, struct EVk_fsu_cal_t *rec, int32 size);
void ev_std_levels_load (int32 instance, EVk_levels_cal_t *rec, int32 size);
void ev_std_timing_load (int32 instance, struct EVk_timing_full_cal_t *rec, int32 size);  /* Transfer per-pin cal info to the TPA */
void ev_std_timing_load (int32 instance, struct EVk_timing_cal_farm_t *rec, int32 size);   /* Transfer per-FARMNT cal info to the TPA */
void ev_std_timing_load (int32 instance, struct EVk_timing_cal_tsint_t *rec, int32 size);  /* Transfer per-TSINT cal info to the TPA */
void ev_std_aspuhr_load (int32 instance, struct EVk_aspuhr_cal_t * rec,int32 size);
struct EVk_gain_offset_t ev_std_get_gain_offset (struct ev_cal_table_t *ct, reg_names reg);
struct ev_cal_table_t *ev_gain_to_cal_table (ev_cal_table_t *ct, EVk_gain_offset_t *rec, reg_names reg);
#else
void evK_load_std_cal(evK_std_cal_indexes key, int32 instance, cal_base_class *cal_struct, int32 size, int32 head = 0);

int evK_diskload_std_cal(evK_std_cal_indexes key, int32 head, const char *fname = NULL );
void evK_load_default_cal( evK_std_cal_indexes key, int32 head );

int evK_diskloadinit_std_cal(evK_std_cal_indexes key, cal_base_class *cal_struct, int32 head, boolean autoselect = TRUE);
int evK_diskloadinit_std_cal(evK_std_cal_indexes key, cal_base_class *cal_struct, int32 head, char *fname);

void evK_load_caltable(evK_std_cal_indexes key, cal_base_class *caltable, int32 size, int16 num_elements, int32 head);

int evK_save_std_cal(evK_std_cal_indexes key, cal_base_class *caltable, int32 head);
int evK_save_std_cal(evK_std_cal_indexes key, cal_base_class *caltable, int32 head, char *fname );
int evK_save_focus_cal(evK_std_cal_indexes key, cal_base_class *caltable, int32 head, char *fname );
#endif /* TPA */

#endif  /* if !STD_CAL_H */




