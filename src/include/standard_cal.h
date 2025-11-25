/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: standard_cal.h

	Created: 8-22-91 Mark Deome

	Purpose: Class definitions for EV_StandardCal object. Used to hold
		 all standard calibration information in the TPA.

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

            NOTE: The struct ev_cal_table_t is defined in the build-generated file reg_arrays.h
                  It lives in the $STAGE_DIR/customer/include directory

	History:  5-19-93  -TJL-  Updated to support CPMU calibration. (delta series)
                  6-02-93  -WRC-  Updated to support FSU force calibration.  (DS ppmu)
                  6-28-93  -WRC-  Updated to support FSU measure calibration.
		  6-01-94  -SHN-  Added fourth cal offset for D50 cal structure
		  1/24/95  -mpb-  Added another MakeReady function to the EV_StandardTiming class (DS only).
		  3-08-95  -AL-   Separate Delta Series EV_StandardAnalog class into if D100 and if D50
		  3-14-95  -JNN-  Added support for ppmu voltage clamps
                  1/11/96  -mm-   Adding ASPUHR Calibration support.
                  6/13/97  -mpb-  Made DNT changes.
                  7/15/97  -mpb-  Removed D100 & MM code.  Converted C++ comments to C.
                  9/30/97  -mpb-  Added DNT code to the EV_StandardTiming class.
                                  Added include of tr_typedefs.h to make this file stand-alone.
                  4/02/99  -mpb-  Added more elements to EV_StandardTiming for VBP.
                   000320  -mpb-  LTXun09633 - Updated EV_StandardTiming class for VX500.  Removed D50 code.
                   000413  -mpb-  LTXun09633 - More VX500 updates for EV_StandardTiming class.
                 12/25/02  -vas-  Deletion of references to obsolete hardware (SPR LTXun23525).
                   030718  -mpb-  SPR 76716 - Add Javelin specific calibration factors to EV_StandardTiming.
                   040629  -mpb-  SPR 88741 - Add compare reclock code.

 ****************************************************************************/

#if !defined(STANDARD_CAL_H)
#define STANDARD_CAL_H

#include <stdio.h>

#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>  /* for int32 and tr_float_t */
#endif

#if !defined(VIRTARRAY_HXX)
#include <dev/VirtArray.h>
#endif

#if !defined(TIMECALDEFS_HXX)
#include <timecal_Defs.hxx>
#endif

/*These define are from reg_ranges.hxx */
#define evR_PEPMEM_MAX_INDEX 19 
#define evR_PEPPMUFI_MAX_INDEX 14
#define evR_PE_MAX_INDEX 18

#define evR_PEPPMU_MAX_INDEX 8 


#define evR_PMLIMLO_MAX_INDEX 2
#define evR_PEFSUVAL_MAX_INDEX 9
#define evR_PEFSU2_MAX_INDEX 16
#define evR_PMLIMHI_MAX_INDEX 2

#define evR_AD_2V 5
#define evR_AD_32V 1
#define evR_AD_250uA 33
#define evR_AD_256mA 23
#define evR_AD_312uA_HOLD 22
#define evR_AD_5A 7
#define evR_AD_FSU_2V 44
#define evR_AD_FSU_8mA 34
#define evR_PM_2V 5


/* #define evR_PM_LL256mA 2 #define evR_PM_LL32V 1  #define evR_PM_LH256mA 2 #define evR_PM_LH32V 1 */

enum EVc_BFT_ELEMENTS
{
   EVc_BFT_T1,
   EVc_BFT_T2,
   EVc_BFT_T3,
   EVc_BFT_T4,
   EVc_BFT_CT1,
   EVc_BFT_CT2,
   EVc_BFT_CT3,
   EVc_BFT_CT4,
   EVc_BFT_WFCaptHi,
   EVc_BFT_WFCaptLo,
   EVc_BFT_MaxMkr,
   EVc_BFT_PS_TGEN,
   EVc_BFT_PinRTD,
   EVc_BFT_DeclPin,
   EVc_BFT_DiffDriveRF_Cal,
   /* SourceSync stuff starts here */
   EVc_BFT_SS_Start,
   EVc_BFT_SS_CompPathDiffH,
   EVc_BFT_SS_CompPathDiffL,
   EVc_BFT_SS_IntClkOff_DDRH,
   EVc_BFT_SS_IntClkOff_DDRL,
   EVc_BFT_SS_IntClkOff_SDR,
   EVc_BFT_SS_ExtClkOff_DDRH,
   EVc_BFT_SS_ExtClkOff_DDRL,
   EVc_BFT_SS_ExtClkOff_SDR,
   EVc_BFT_SS_CompDlyCH,
   EVc_BFT_SS_CompDlyFH,
   EVc_BFT_SS_CompDlyCL,
   EVc_BFT_SS_CompDlyFL,
   EVc_BFT_SS_ClkDlyC,
   EVc_BFT_SS_ClkDlyF,
   EVc_BFT_CompReclkRawMax,
   EVc_BFT_CompReclkOff,
   EVc_BFT_DriveReclkOff,
   EVc_BFT_Max
};

#if defined(TPA)

/* ***** WARNING ***** */
/* Do NOT modify the of class object sizes or member functions contained below without consulting
   the core software group.  These are used exclusively in the TPA where memory usage and run-time
   speed are EXTREMELY CRITICAL */

enum evS_calibration_section
{
   EVs_ANALOG_CAL,
   EVs_LEVELS_CAL,
   EVs_LEVELSMP_CAL,
   EVs_TIMING_CAL,
   EVs_ASPUHR_CAL,
   EVs_HSIO_CAL,
   EVs_MAX_STD_CAL_SECTS
};

enum evS_calibration_type
{
   EVs_NO_CAL,
   EVs_STANDARD_CAL
};

enum evS_adcu_resistor_t
{
   EVs_ADCU_10ohm,
   EVs_ADCU_100ohm,
   EVs_ADCU_1K,
   EVs_ADCU_10K,
   EVs_ADCU_100K,
   EVs_ADCU_1M,
   EVs_ADCU_10M,
   EVs_ADCU_100M
};

enum evS_board_type_t
{
   EVs_Farm,
   EVs_Tsint
};

/* ***************************************************************************** */
 
class EV_HWCalHolder {
    private:
        VInt2dArray List;
        int OpenSite;
        int OpenCalId;
 
    public:
        EV_HWCalHolder ();
        ~EV_HWCalHolder ();
 
        boolean Open (int CalId);               /* Open record for recording */
        void Close ();                          /* Close and save record Id */
        void Execute (int CalId);               /* Insure active sites are in HW */
        void Reset ();                          /* Blast all active Ids */
 
        void Dump (int CalId, int Site);        /* Dump contents of a specific Id */
 
        static void ResetActiveIds ();          /* Will force next Ids to be loaded */
};

/* ***************************************************************************** */

/* ***************************************************************************** */
/* Delta Series EV_StandardCal class */
/* ***************************************************************************** */

class EV_StandardCal
{
  private:
   evS_calibration_type type;
   evS_calibration_section section;
   int32 thnum; /*test_head;  changed this name to prevent conflict with drived classes */
  public:
   EV_StandardCal(evS_calibration_section sect, evS_calibration_type def_type = EVs_NO_CAL, int32 head = 0);
   ~EV_StandardCal();
   
   evS_calibration_section GetSection()		    { return section; }
   evS_calibration_type GetType()		    { return type; }
   void UpdateType(evS_calibration_type new_type)   { type = new_type; }
   void UpdateHead(int32 new_head)		    { thnum = new_head; }
};

/* ***************************************************************************** */
/* Delta Series EV_StandardAnalog class */
/* ***************************************************************************** */

class EV_StandardAnalog : public EV_StandardCal
{
  private:
   /* force value calibrations */
   struct ev_cal_table_t DpsForceCal[DPS_PER_TPA_ARRAYSIZE];
   struct ev_cal_table_t DpsILimCal[DPS_PER_TPA_ARRAYSIZE];
   struct ev_cal_table_t PmuForceCal[PMU_PER_TPA][(int32)evR_PE_MAX_INDEX];
   struct ev_cal_table_t PmuLoLimCal[PMU_PER_TPA][(int32)evR_PMLIMLO_MAX_INDEX];
   struct ev_cal_table_t PmuHiLimCal[PMU_PER_TPA][(int32)evR_PMLIMHI_MAX_INDEX];
#define EV_PE_2uA 1 
#define EV_PE_PPVF15 1
   struct ev_cal_table_t PPmuForceCal[PPMU_PER_TPA][(int32)evR_PEFSUVAL_MAX_INDEX];
   struct ev_cal_table_t PPmuDACCal[PPMU_PER_TPA][(int32)evR_PEFSU2_MAX_INDEX];
   /* measure value calibrations */

   /* These next sections are for the ADCU. The following changes were made to
      support multiple Analog Bay per TPA. The original Delta Series design didn't
      support this. */

   struct ev_cal_table_t *AdcIndexes[EVr_MAX_ADC_BUS];
/*   struct ev_cal_table_t AdcVoltageCal[(int32)(((EV_AD_2V - EV_AD_32V) + 1)*ADC_PER_TPA)]; */
/*   tr_float_t AdcResistors[(EVs_ADCU_100M - EVs_ADCU_10ohm + 1)*ADC_PER_TPA]; */
   struct ev_cal_table_t AdcVoltageCal[(int32)(((evR_AD_2V - evR_AD_32V) + 1)*1)];
   tr_float_t AdcResistors[(EVs_ADCU_100M - EVs_ADCU_10ohm + 1)*1];
   struct ev_cal_table_t PmuMeasCal[PMU_PER_TPA][(int32)(evR_AD_250uA - evR_AD_256mA + evR_AD_2V - evR_AD_32V) + 2];
   struct ev_cal_table_t DpsMeasCal[DPS_PER_TPA_ARRAYSIZE][(int32)(evR_AD_312uA_HOLD - evR_AD_5A) + 1];
   struct ev_cal_table_t PPmuMeasCal[PPMU_PER_TPA][(int32)(evR_AD_FSU_2V - evR_AD_FSU_8mA) + 1];
   struct ev_cal_table_t PPmuHiClCal[PPMU_PER_TPA];
   struct ev_cal_table_t PPmuLoClCal[PPMU_PER_TPA];

  public:
   EV_StandardAnalog(evS_calibration_type def_type = EVs_NO_CAL, int32 head = 0);
   ~EV_StandardAnalog();

   void Resync();				/* update no calibration values */
   struct ev_cal_table_t *GetAMMEAS( int adc );	/* gets the ADC source connected */

   tr_float_t *GetAdcResistors ( int adcu ) 
   {
      if ( adcu == 0 )
         return AdcResistors;
      else
         return ( AdcResistors + (EVs_ADCU_100M - EVs_ADCU_10ohm + 1) );
   }

   struct ev_cal_table_t *GetDpsForce(int32 dps)	
   { 
      return (struct ev_cal_table_t *)&DpsForceCal[dps]; 
   }
   struct ev_cal_table_t *GetDpsILim(int32 dps)
   { 
      return (struct ev_cal_table_t *)&DpsILimCal[dps]; 
   }
   struct ev_cal_table_t *GetPmuLoLim(int32 pmu);
   struct ev_cal_table_t *GetPmuHiLim(int32 pmu);
   
/************************************ ppmu *************************************/
   struct ev_cal_table_t *GetPPmuForce(int32 ppmu)	
   { 
      return (struct ev_cal_table_t *)&PPmuForceCal[ppmu][ev_conf.GetPPmuFrcRange(ppmu)];
   }
   struct ev_cal_table_t *GetPPmuDAC(int32 ppmu, int32 range)	
   { 
      return (struct ev_cal_table_t *)&PPmuDACCal[ppmu][range]; 
   }
   struct ev_cal_table_t *GetPPmuHiClCal(int32 ppmu)  /* for supporting PPMU high voltage clamp */
   {
      return (struct ev_cal_table_t *)&PPmuHiClCal[ppmu];
   }
};  /* class EV_StandardAnalog */

/* ***************************************************************************** */
/* ***************************************************************************** */


class EV_StandardTiming : public EV_StandardCal
{
  private:
   enum EVc_SS_ClkDat
   {
      EVc_SS_DDRH,
      EVc_SS_DDRL,
      EVc_SS_SDR
   };
   /***** Per Pin Information *****/
   tr_float_t T1Cal[PINS_PER_TPA][EVc_MAX_DRIVE_DATA_INDEX];
   tr_float_t T2Cal[PINS_PER_TPA][EVc_MAX_DRIVE_DATA_INDEX];
   tr_float_t T3Cal[PINS_PER_TPA][EVc_MAX_DRIVE_DATA_INDEX];
   tr_float_t T4Cal[PINS_PER_TPA][EVc_MAX_DRIVE_DATA_INDEX];
   tr_float_t CT1Cal[PINS_PER_TPA][EVc_MAX_CT1_DATA_INDEX];
   tr_float_t CT2Cal[PINS_PER_TPA][EVc_MAX_CT2_DATA_INDEX];
   tr_float_t CT3Cal[PINS_PER_TPA][EVc_MAX_CT1_DATA_INDEX];
   tr_float_t CT4Cal[PINS_PER_TPA][EVc_MAX_CT2_DATA_INDEX];

   tr_float_t WFCaptCalHi[PINS_PER_TPA];  /* Waveform Capture Compare Offsets */
   tr_float_t WFCaptCalLo[PINS_PER_TPA];

   tr_float_t SS_CompPathDiffH[PINS_PER_TPA];
   tr_float_t SS_CompPathDiffL[PINS_PER_TPA];
   tr_float_t SS_InternalClkOff[PINS_PER_TPA][EVc_NUM_SS_CLK_VALS];
   tr_float_t SS_ExternalClkOff[PINS_PER_TPA][EVc_NUM_SS_CLK_VALS];

   tr_float_t SS_CompHighDlyCoarse[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];
   tr_float_t SS_CompHighDlyFine[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];
   tr_float_t SS_CompLowDlyCoarse[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];
   tr_float_t SS_CompLowDlyFine[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];
   tr_float_t SS_ClkDlyCoarse[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];
   tr_float_t SS_ClkDlyFine[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];
   tr_float_t CompReclockRawMax[PINS_PER_TPA];
   tr_float_t CompReclockOff[PINS_PER_TPA];
   tr_float_t DriveReclockOff[PINS_PER_TPA];

   int PS_Tgen[PINS_PER_TPA];       /* TGMODE Bits 0 - 5 */

   tr_float_t PinRTD[PINS_PER_TPA]; /* SETUP Bits 0 - 11 */
   int FPS_Tgen[PINS_PER_TPA];      /* VXFPS */
   unsigned8  Flags[PINS_PER_TPA];		/* PSCapture bits, valid cal bits */
   boolean StoredStateDirty; /* indicates if standard cal storedstate needs to be updated */

  public:
        EV_StandardTiming (evS_calibration_type def_type = EVs_NO_CAL, int32 head = 0);
        ~EV_StandardTiming ();

        void Resync ();	               /* update no calibration values */
	void ReadyHWRegs ();           /* Ready HW registers per site for loaded sites */
	void MakeReady (int32 t_pin);  /* single pin version */

	void MakeReady (int32 t_pin, int32 brdtype);  /* per-board version */
        void LoadCell (int32 pinnum, int32 mkrnum, int32 eventnum, tr_float_t value);

        tr_float_t GetT1Cal (int32 pin, int32 eventnum)  { return T1Cal[pin][eventnum]; };
        tr_float_t GetT2Cal (int32 pin, int32 eventnum)  { return T2Cal[pin][eventnum]; };
        tr_float_t GetT3Cal (int32 pin, int32 eventnum)  { return T3Cal[pin][eventnum]; };
        tr_float_t GetT4Cal (int32 pin, int32 eventnum)  { return T4Cal[pin][eventnum]; };
        tr_float_t GetCT1Cal (int32 pin, int32 eventnum)  { return CT1Cal[pin][eventnum]; };
        tr_float_t GetCT2Cal (int32 pin, int32 eventnum)  { return CT2Cal[pin][eventnum]; };
        tr_float_t GetCT3Cal (int32 pin, int32 eventnum)  { return CT3Cal[pin][eventnum]; };
        tr_float_t GetCT4Cal (int32 pin, int32 eventnum)  { return CT4Cal[pin][eventnum]; };

        tr_float_t GetWFCFall (int32 pin) { return WFCaptCalLo[pin]; };
        tr_float_t GetWFCRise (int32 pin) { return WFCaptCalHi[pin]; };

        int GetPS_Tgen(int32 pinnum) { return PS_Tgen[pinnum]; }
        void LoadPS_Tgen(int32 pinnum, int32 inval) { PS_Tgen[pinnum] = inval; }

        int GetFPS_Tgen (int32 pinnum) { return FPS_Tgen[pinnum]; }
        void LoadFPS_Tgen (int32 pinnum, int32 fpsval) { FPS_Tgen[pinnum] = fpsval; }

        tr_float_t GetRTD (int32 pinnum) { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? PinRTD[pinnum] : TR_NO_FLOAT; }
        void LoadRTD (int32 pinnum, tr_float_t rtdval) { PinRTD[pinnum] = rtdval; }

	boolean IsStoredStateDirty();
	void SetStoredStateDirty(boolean val);

	const tr_float_t *GetSS_CHCoarse (int32 pinnum) const { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? SS_CompHighDlyCoarse[pinnum] : NULL; }
	const tr_float_t *GetSS_CHFine (int32 pinnum) const { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? SS_CompHighDlyFine[pinnum] : NULL; }
	const tr_float_t *GetSS_CLCoarse (int32 pinnum) const { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? SS_CompLowDlyCoarse[pinnum] : NULL; }
	const tr_float_t *GetSS_CLFine (int32 pinnum) const { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? SS_CompLowDlyFine[pinnum] : NULL; }
	const tr_float_t *GetSS_ClkCoarse (int32 pinnum) const { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? SS_ClkDlyCoarse[pinnum] : NULL; }
	const tr_float_t *GetSS_ClkFine (int32 pinnum) const { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? SS_ClkDlyFine[pinnum] : NULL; }
        tr_float_t GetSS_IntClk_DDRH (int32 pinnum) { return (SS_InternalClkOff[pinnum][EVc_SS_DDRH]); }
        tr_float_t GetSS_IntClk_DDRL (int32 pinnum) { return (SS_InternalClkOff[pinnum][EVc_SS_DDRL]); }
        tr_float_t GetSS_IntClk_SDR (int32 pinnum) { return (SS_InternalClkOff[pinnum][EVc_SS_SDR]); }
        tr_float_t GetSS_ExtClk_DDRH (int32 pinnum) { return (SS_ExternalClkOff[pinnum][EVc_SS_DDRH]); }
        tr_float_t GetSS_ExtClk_DDRL (int32 pinnum) { return (SS_ExternalClkOff[pinnum][EVc_SS_DDRL]); }
        tr_float_t GetSS_ExtClk_SDR (int32 pinnum) { return (SS_ExternalClkOff[pinnum][EVc_SS_SDR]); }

        tr_float_t GetSSCompPathDiffH (int32 pinnum) { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? SS_CompPathDiffH[pinnum] : 0.0; }
        tr_float_t GetSSCompPathDiffL (int32 pinnum) { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? SS_CompPathDiffL[pinnum] : 0.0; }

        tr_float_t GetCompReclockRawMax (int32 pinnum) { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? CompReclockRawMax[pinnum] : 0.0; }
        tr_float_t GetCompReclockOff (int32 pinnum) { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? CompReclockOff[pinnum] : 0.0; }
        tr_float_t GetDriveReclockOff (int32 pinnum) { return ((pinnum >= 0) && (pinnum < PINS_PER_TPA)) ? DriveReclockOff[pinnum] : 0.0; }
};  /* class EV_StandardTiming */

/* **************************************************************************** */

/* NOTE: This object is no longer used and should be removed at some future date. */

/* ***************************************************************************** */
class EV_StandardLevels;
class EV_StandardLevelsMP;
class EV_StandardHsio;
class EV_StandardCalHolder
{
  private:
   EV_StandardCal *s_cal[EVs_MAX_STD_CAL_SECTS][MAX_TEST_HEAD];	/* standard cal table pointers */
   EV_StandardCal *u_cal[EVs_MAX_STD_CAL_SECTS][MAX_TEST_HEAD];	/* no - cal table pointers */
   EV_StandardAnalog *ActiveAnalog;
   EV_StandardLevels *ActiveLevels;
   EV_StandardLevelsMP *ActiveLevelsMP;
   EV_StandardTiming *ActiveTiming;
   EV_StandardHsio *ActiveHsio;
//   EV_StandardAspuHr *ActiveAspuHr;
   int32 ActiveHead;
   EV_HWCalHolder *HWCal[MAX_TEST_HEAD];
   EV_StandardTiming *LastStoredStatedTiming[MAX_TEST_HEAD];

  public:
   EV_StandardCalHolder();
   ~EV_StandardCalHolder();

   void SetActive(evS_calibration_section which, evS_calibration_type mode);
   void SetActive(int32 head);
   void Resync();
   EV_StandardAnalog *GetAnalog()		{ return ActiveAnalog; }
   EV_StandardLevels *GetLevels()		{ return ActiveLevels; }
//   EV_StandardLevels *GetLevelsMP()		{ return ActiveLevelsMP; }
   EV_StandardTiming *GetTiming()		{ return ActiveTiming; }
/*   EV_StandardAspuHr *GetAspuHr()		{ return ActiveAspuHr; } */
   EV_StandardHsio *GetHsio(void)       {return ActiveHsio; }
   void LoadHWCal (int CalId);                     /* Will load HW cal for all active sites */
   void ReadyHWCal ();                             /* Get standard cal HW tables ready */
   EV_HWCalHolder &GetHWCalHolder () const;        /* Get Cal holder for active head */

};

extern EV_StandardCalHolder ev_scal;

/* ***************************************************************************** */

#include <FX1_ev_standard_cal.hxx>
#include <FX1_tester_specific.hxx>

#endif /* if TPA */

#endif			/* ifndef STANDARD_CAL_H */

