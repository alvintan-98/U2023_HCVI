/* *****************************************************************************

    File: FX1_ev_standard_cal.cxx

    Created: Rajshri

    History:
***************************************************************************** */

#if !defined(TR_TYPEDEFS)
#endif


#if !defined(TESTER_CONFIG_H)
#endif

#if !defined(PRIMITIVES_H)
#endif

#if !defined(RTLS_BIT_CODES_H)
#endif

#if !defined(TR_MAGIC_H)
#endif

#if !defined(TR_REG_BIT_VALUES_H)
#endif

#if !defined(EV_STORED_STATE_H)
#include <ev_stored_state.h>
#endif

#if !defined(TPA_H)
#endif

#if !defined(PACKET_H)
#endif

#if !defined(RTTS_MACROS_H)
#endif

#if !defined(RTTS_STUBS_H)
#include <rtts_stubs.h>
#endif

#if !defined(REG_EXCEPTIONS_H)
#include <reg_exceptions.h>
#endif

#if !defined(__HWP_H__)
#endif

#if !defined(TPA_CONTEXT_H)
#endif

#if !defined(PARAM_INTERCHANGE_H)
#endif

// 1/12/96  - mm - Changed the listing order of std_cal.h and standard_cal.h
#if !defined(STD_CAL_H)
#endif

#if !defined(STANDARD_CAL_H)
#endif

#if !defined(_ASPUHR_MAPPINGS_HXX_)
#include <AspuHr_mappings.hxx>
#endif


/* ***************************************************************************** */
/* global standard calibration variables */

EV_StandardCalHolder ev_scal;

static struct ev_cal_table_t evS_null_cal = { 1.0, 0.0 };

void EV_StandardLevels::
LoadGain (int32 pin, evS_GainOffsetTypes ctype, struct ev_cal_table_t &values)
{
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    GainReg[ctype][pin].cal_data1 = values.cal_data1;
    GainReg[ctype][pin].cal_data2 = values.cal_data2;

}
void EV_StandardLevels::
LoadOff (int32 pin, evS_GainOffsetTypes ctype, struct ev_cal_table_t &values)
{
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    OffsetReg[ctype][pin].cal_data1 = values.cal_data1;
    OffsetReg[ctype][pin].cal_data2 = values.cal_data2;

}
void EV_StandardLevels::
LoadPmuMax (int32 pin, int ctype, struct ev_cal_table_t &values)
{
    tr_assert ((ctype >= 0) && (ctype < EV_PEPMEM_MAX_INDEX));
    if((pin >= 0) && (pin < PINS_PER_TPA)){
    PmuMax[ctype][pin].cal_data1 = values.cal_data1;
    PmuMax[ctype][pin].cal_data2 = values.cal_data2;
    }
}
void EV_StandardLevels::
LoadPmuMin (int32 pin, int ctype, struct ev_cal_table_t &values)
{
    tr_assert ((ctype >= 0) && (ctype < EV_PEPMEM_MAX_INDEX));
    if((pin >= 0) && (pin < PINS_PER_TPA)){
    PmuMin[ctype][pin].cal_data1 = values.cal_data1;
    PmuMin[ctype][pin].cal_data2 = values.cal_data2;
    }
}
void EV_StandardLevels::
LoadPPmuMeas (int32 pin, int ctype, struct ev_cal_table_t &values)
{
    tr_assert ((ctype >= 0) && (ctype < EV_PEPMEM_MAX_INDEX));
    if((pin >= 0) && (pin < PINS_PER_TPA)){
    PPmuMeasure[ctype][pin].cal_data1 = values.cal_data1;
    PPmuMeasure[ctype][pin].cal_data2 = values.cal_data2;
    }
}
void EV_StandardLevels::
LoadPPmuCommonMode (int32 pin, int ctype, tr_float_t &value)
{
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    tr_assert ((ctype >= 0) && (ctype < EV_PEPPMUFI_MAX_INDEX));
    PPmuCMode[ctype][pin] = value;
}
void EV_StandardLevels::
LoadPPmuFI (int32 pin, int ctype, struct ev_cal_table_t &values)
{
    tr_assert ((ctype >= 0) && (ctype < EV_PEPPMUFI_MAX_INDEX));
    if((pin >= 0) && (pin < PINS_PER_TPA)){
    PPmuFI[ctype][pin].cal_data1 = values.cal_data1;
    PPmuFI[ctype][pin].cal_data2 = values.cal_data2;
    }
}

struct ev_cal_table_t *EV_StandardLevels::
GetPmuMaxCal (int32 pin, int ctype) const
{
    tr_assert ((ctype >= 0) && (ctype < EV_PEPMEM_MAX_INDEX));
    if ((pin >= ev_FIRST_EXT_SS_CLOCK) && (pin  <= ev_LAST_EXT_SS_CLOCK))
      return &(evS_null_cal);
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    return &(((EV_StandardLevels *) this) -> PmuMax[ctype][pin]);
}

struct ev_cal_table_t *EV_StandardLevels::
GetPmuMinCal (int32 pin, int ctype) const
{
    tr_assert ((ctype >= 0) && (ctype < EV_PEPMEM_MAX_INDEX));
    if ((pin >= ev_FIRST_EXT_SS_CLOCK) && (pin  <= ev_LAST_EXT_SS_CLOCK))
      return &(evS_null_cal);
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    return &(((EV_StandardLevels *) this) -> PmuMin[ctype][pin]);
}

struct ev_cal_table_t *EV_StandardLevels::
GetPPmuMeasCal (int32 pin, int ctype) const
{
    tr_assert ((ctype >= 0) && (ctype < EV_PEPMEM_MAX_INDEX));
    if ((pin >= ev_FIRST_EXT_SS_CLOCK) && (pin  <= ev_LAST_EXT_SS_CLOCK))
      return &(evS_null_cal);
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    return &(((EV_StandardLevels *) this) -> PPmuMeasure[ctype][pin]);
}

struct ev_cal_table_t *EV_StandardLevels::
GetPPmuFI (int32 pin, int ctype) const
{
    tr_assert ((ctype >= 0) && (ctype <= EV_PEPPMUFI_MAX_INDEX));
    if ((pin >= ev_FIRST_EXT_SS_CLOCK) && (pin  <= ev_LAST_EXT_SS_CLOCK))
       return &(evS_null_cal);

    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    return &(((EV_StandardLevels *) this) -> PPmuFI[ctype][pin]);
}

tr_float_t EV_StandardLevels::
GetPPmuCommonMode (int32 pin, int ctype) const
{
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    tr_assert ((ctype >= 0) && (ctype < EV_PEPPMUFI_MAX_INDEX));
    return PPmuCMode[ctype][pin];
}



void EV_StandardLevels::
Resync()
{
    if (GetType() == EVs_NO_CAL) {		/* only resync no cal tables */
       //ev_cal_table_t gain_one;
       //gain_one.cal_data1 = 0.0;		/* offset */
       //gain_one.cal_data2 = 1.0;		/* gain */
       ev_cal_table_t gain_zero;
       gain_zero.cal_data1 = 0.0;		/* offset */
       gain_zero.cal_data2 = 0.0;		/* gain */

       for (int32 pin = 0; pin < PinsPerTPA; pin++) {
         int32 range = 0;
	 int ii = 0;
	 if ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV )
            range = 1;
         else if (( ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 ))
            range = 2;
         else
            range = 0;

	   LoadLevels (pin, DVL, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_VIL+range)].wr_default_cal);
	   LoadLevels (pin, DVH, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_VIH+range)].wr_default_cal);
	if (( ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 )){
	   LoadLevels (pin, CVL, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_VOL_HS)].wr_default_cal);
	   LoadLevels (pin, CVH, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_VOH_HS)].wr_default_cal);
	}
        else {
	   LoadLevels (pin, CVL, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_VOL+range)].wr_default_cal);
	   LoadLevels (pin, CVH, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_VOH+range)].wr_default_cal);
	}
	if (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV ){
	   LoadLevels (pin, CVL_HV, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_VOL_HV)].wr_default_cal);
	   LoadLevels (pin, CVH_HV, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_VOH_HV)].wr_default_cal);
	   LoadLevels (pin, VTRM,   *(struct ev_cal_table_t *)&reg_info[EVp_VTRM].wr_default_cal);
	}
	   LoadLevels (pin, VREF,*(struct ev_cal_table_t *)&reg_info[reg_names(EVp_VREF+range)].wr_default_cal);

	   if (( ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 )){
	     LoadLevels (pin, VTRM,*(struct ev_cal_table_t *)&reg_info[EVp_VTRM+1].wr_default_cal);
	     LoadLevels (pin, HVTRM,*(struct ev_cal_table_t *)&reg_info[EVp_HVTRM].wr_default_cal);
	   }
	   else {
	     LoadLevels (pin, HVTRM, gain_zero); // SPR 162486
	   }

	  if ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX )
	     LoadLevels (pin, VTRM,*(struct ev_cal_table_t *)&reg_info[EVp_VTRM].wr_default_cal);

	   LoadLevels (pin, IOL, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_IOL+range)].wr_default_cal);
	   LoadLevels (pin, IOH, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_IOH+range)].wr_default_cal);
	   LoadLevels (pin, TCL, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_TCLO+range)].wr_default_cal);
	   LoadLevels (pin, TCH, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_TCHI+range)].wr_default_cal);
	   LoadLevels (pin, PPMUFV, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_PEPPMUFV+range)].wr_default_cal);

        for (ii = PEPMEM_range[range].start; ii < PEPMEM_range[range].stop; ii++) {
	      LoadPPmuMeas (pin, ii, *(struct ev_cal_table_t *)&reg_info[PEPMEM + ii].wr_default_cal);
	}

	for (ii = PEPMEM_range[range].start; ii < PEPMEM_range[range].stop; ii++) {
	      LoadPmuMax (pin, ii, *(struct ev_cal_table_t *)&reg_info[PMUMAX + ii].wr_default_cal);
	      LoadPmuMin (pin, ii, *(struct ev_cal_table_t *)&reg_info[PMUMIN + ii].wr_default_cal);
         }

        for (ii = PEPPMUFI_range[range].start; ii < PEPPMUFI_range[range].stop; ii++)
	      LoadPPmuFI (pin, ii, *(struct ev_cal_table_t *)&reg_info[EVp_PEPPMUFI + ii].wr_default_cal);

            LoadLevels (pin, PPCH, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_PPCH+range)].wr_default_cal);
            LoadLevels (pin, PPCL, *(struct ev_cal_table_t *)&reg_info[reg_names(EVp_PPCL+range)].wr_default_cal);


            LoadGain (pin, PPMUFVGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFVGN+range)].wr_default_cal);
            LoadOff  (pin, PPMUFVOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFVOF+range)].wr_default_cal);
            LoadGain (pin, PPMUGA, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIGA+range)].wr_default_cal);
            LoadOff  (pin, PPMUOA, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIOA+range)].wr_default_cal);
            LoadGain (pin, PPMUGB, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIGB+range)].wr_default_cal);
            LoadOff  (pin, PPMUOB, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIOB+range)].wr_default_cal);
            LoadGain (pin, PPMUGC, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIGC+range)].wr_default_cal);
            LoadOff  (pin, PPMUOC, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIOC+range)].wr_default_cal);
            LoadGain (pin, PPMUGD, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIGD+range)].wr_default_cal);
            LoadOff  (pin, PPMUOD, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIOD+range)].wr_default_cal);
       if (( ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 )){
	    LoadGain (pin, PPMUGE, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIGE+1)].wr_default_cal);
            LoadOff  (pin, PPMUOE, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIOE+1)].wr_default_cal);
            LoadGain (pin, VREFGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEVREFGN+1)].wr_default_cal);
            LoadOff  (pin, VREFOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEVREFOF+1)].wr_default_cal);
            LoadGain (pin, VTRMGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEVTRMGN+1)].wr_default_cal);
            LoadOff  (pin, VTRMOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEVTRMOF+1)].wr_default_cal);
       }
       if  (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX) {
	    LoadGain (pin, PPMUGE, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIGE)].wr_default_cal);
            LoadOff  (pin, PPMUOE, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPMUFIOE)].wr_default_cal);
            LoadGain (pin, VREFGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEVREFGN)].wr_default_cal);
            LoadOff  (pin, VREFOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEVREFOF)].wr_default_cal);
            LoadGain (pin, VTRMGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEVTRMGN)].wr_default_cal);
            LoadOff  (pin, VTRMOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEVTRMOF)].wr_default_cal);
       }
            LoadGain (pin, DVLGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEDVLGN+range)].wr_default_cal);
            LoadOff  (pin, DVLOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEDVLOF+range)].wr_default_cal);
            LoadGain (pin, DVHGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEDVHGN+range)].wr_default_cal);
            LoadOff  (pin, DVHOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEDVHOF+range)].wr_default_cal);
            LoadGain (pin, CVHGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PECVHGN+range)].wr_default_cal);
            LoadOff  (pin, CVHOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PECVHOF+range)].wr_default_cal);
            LoadGain (pin, CVLGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PECVLGN+range)].wr_default_cal);
            LoadOff  (pin, CVLOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PECVLOF+range)].wr_default_cal);
            LoadGain (pin, TCHGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PETCHGN+range)].wr_default_cal);
            LoadOff  (pin, TCHOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PETCHOF+range)].wr_default_cal);
            LoadGain (pin, TCLGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PETCLGN+range)].wr_default_cal);
            LoadOff  (pin, TCLOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PETCLOF+range)].wr_default_cal);
            LoadGain (pin, PPCLGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPCLGN+range)].wr_default_cal);
            LoadOff  (pin, PPCLOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPCLOF+range)].wr_default_cal);
            LoadGain (pin, PPCHGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPCHGN+range)].wr_default_cal);
            LoadOff  (pin, PPCHOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEPPCHOF+range)].wr_default_cal);
            LoadGain (pin, ISNKGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEISNKGN+range)].wr_default_cal);
            LoadOff  (pin, ISNKOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEISNKOF+range)].wr_default_cal);
            LoadGain (pin, ISRCGN, *(struct ev_cal_table_t *)&reg_info[reg_names(PEISRCGN+range)].wr_default_cal);
            LoadOff  (pin, ISRCOF, *(struct ev_cal_table_t *)&reg_info[reg_names(PEISRCOF+range)].wr_default_cal);

    }
  }
}

void EV_StandardAnalog::
Resync()
/********************************************************************************/
/* D50 RTTS                                                              */
/********************************************************************************/
{
if (GetType() == EVs_NO_CAL)  		/* only resync no cal tables */
    {
      int32 ii, zz;

						/* resync ADCU */
      for (zz = 0; evR_adc_ranges[zz].max != BAD_FLOAT_NUMBER; zz++)
      {

          int index = evR_adc_ranges[zz].measure_index;

          AdcVoltageCal[index + (int32)(5)].cal_data1 = 0.0;  /* ADMEAS un-cal should have zero offset */
      }

						/* resync CPMU */
      for (ii = 0; ii < PMU_PER_TPA; ii++)
      {
      }
                                                /* resync DUTP */
      for (ii = 0; ii < DPS_PER_TPA; ii++)
      {
      }
                                                /* resync PPMU */
      for (ii = 0; ii < PPMU_PER_TPA; ii++)
      {
      }

    }
}

/* ***************************************************************************** */

void EV_StandardLevels::
LoadCell(reg_names reg, int32 pin, struct ev_cal_table_t *cal_t, int32 range)
{
  if ((cal_t->cal_data2 == TR_NO_FLOAT) || (cal_t->cal_data1 == TR_NO_FLOAT))
      return;

  switch(reg)
  {
      case EVp_VIL:
      {
	  LoadLevels (pin, DVL, *cal_t);
          TR_DEBUG3(STD_CAL, BIT_4, FALSE, "VIL HI %d - gain = %e - offset = %e",
                    pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case EVp_VIH:
      {
	  LoadLevels (pin, DVH, *cal_t);
          TR_DEBUG3(STD_CAL, BIT_5, FALSE, "VIH HI %d - gain = %e - offset = %e",
                    pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case EVp_VOL:
      {
	  LoadLevels (pin, CVL, *cal_t);
          TR_DEBUG3(STD_CAL, BIT_6, FALSE, "VOL HI %d - gain = %e - offset = %e",
                    pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case EVp_VOH:
      {
	  LoadLevels (pin, CVH, *cal_t);
          TR_DEBUG3(STD_CAL, BIT_7, FALSE, "VOH HI %d - gain = %e - offset = %e",
                    pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case EVp_IOL:
      {
	  LoadLevels (pin, IOL , *cal_t);
          TR_DEBUG3(STD_CAL, BIT_8, FALSE, "IOL HI %d - gain = %e - offset = %e",
                    pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case EVp_IOH:
      {
	  LoadLevels (pin, IOH , *cal_t);
          TR_DEBUG3(STD_CAL, BIT_9, FALSE, "IOH HI %d - gain = %e - offset = %e",
                    pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case EVp_VREF:
      {
	  LoadLevels (pin, VREF, *cal_t);
          TR_DEBUG3(STD_CAL, BIT_10, FALSE, "VREF HI %d - gain = %e - offset = %e",
                    pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case EVp_VTRM:
      {
          LoadLevels (pin, VTRM, *cal_t);
          TR_DEBUG3(STD_CAL, BIT_10, FALSE, "VTRM HI %d - gain = %e - offset = %e",
                    pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
//       case EVp_VTT:
//       {
//           LoadLevels (pin, VTT, *cal_t);
//           TR_DEBUG3(STD_CAL, BIT_10, FALSE, "VTT %d - gain = %e - offset = %e",
//                     pin, cal_t->cal_data2, cal_t->cal_data1);
//       }
//       break;
      case EVp_TCHI:
      {
	  LoadLevels (pin, TCH, *cal_t);
          TR_DEBUG3(STD_CAL, BIT_10, FALSE, "TCH %d - gain = %e - offset = %e",
                    pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case EVp_TCLO:
      {
	  LoadLevels (pin, TCL, *cal_t);
          TR_DEBUG3(STD_CAL, BIT_10, FALSE, "TCL %d - gain = %e - offset = %e",
                    pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFV:
      {
         LoadLevels (pin, PPMUFV, *cal_t);
         TR_DEBUG3(STD_CAL, BIT_10, FALSE, "PEPPMUFV %d - gain = %e - offset = %e",
                   pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFI:
      {
         LoadPPmuFI (pin, range, *cal_t);
         TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFI %d range %d - gain = %e - offset = %e",
                   pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPMEM:
      {
      LoadPPmuMeas (pin, range, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPMEM %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case EVp_PPCH:
      {
         LoadLevels (pin, PPCH, *cal_t);
         TR_DEBUG3(STD_CAL, BIT_10, FALSE, "PPCH %d - gain = %e - offset = %e",
                   pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case EVp_PPCL:
      {
         LoadLevels (pin, PPCL, *cal_t);
         TR_DEBUG3(STD_CAL, BIT_10, FALSE, "PPCL %d - gain = %e - offset = %e",
                   pin, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PMUMAX:
      {
      LoadPmuMax (pin, range, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PMUMAX %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PMUMIN:
      {
      LoadPmuMin (pin, range, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PMUMIN %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFIGA:
      {
          LoadGain (pin, PPMUGA, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFIGA %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFIOA:
	{
          LoadOff (pin, PPMUOA, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFIOA %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFIGB:
      {
          LoadGain (pin, PPMUGB, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFIGB %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFIOB:
	{
          LoadOff (pin, PPMUOB, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFIOB %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFIGC:
      {
          LoadGain (pin, PPMUGC, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFIGC %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFIOC:
      {
          LoadOff (pin, PPMUOC, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFIGC %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFIGD:
      {
          LoadGain (pin, PPMUGD, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFIGC %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFIOD:
      {
          LoadOff (pin, PPMUOD, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFIGD %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFIGE:
      {
          LoadGain (pin, PPMUGE, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFIGE %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFIOE:
      {
          LoadOff (pin, PPMUOE, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFIGE %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFVGN:
      {
          LoadGain (pin, PPMUFVGN, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFVGN %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      case PEPPMUFVOF:
      {
          LoadOff (pin, PPMUFVOF, *cal_t);
          TR_DEBUG4(STD_CAL, BIT_10, FALSE, "PEPPMUFVOF %d, range %d - gain = %e - offset = %e",
                    pin, range, cal_t->cal_data2, cal_t->cal_data1);
      }
      break;
      default:
          break;
  }
}

/********************************************************************************/
/* EV_StandardCalHolder class */
/********************************************************************************/

EV_StandardCalHolder::
EV_StandardCalHolder() :   ActiveAnalog (NULL), ActiveLevels (NULL),
            ActiveTiming (NULL), ActiveHsio (NULL),
  			   ActiveHead (0)

/********************************************************************************/
/* D50 RTTS                                                                */
/********************************************************************************/
{
  for (int32 head = 0; head < MAX_TEST_HEAD; head++) {
      for (int32 ii = EVs_ANALOG_CAL; ii < EVs_MAX_STD_CAL_SECTS; ii++) {
          s_cal[ii][head] = NULL;
          u_cal[ii][head] = NULL;
      }
      HWCal[head] = NULL;
      LastStoredStatedTiming[head] = NULL;
  }
  ActiveAnalog = NULL;
  ActiveLevels = NULL;
  ActiveTiming = NULL;
  ActiveHsio   = NULL;
  ActiveHead = 0;
//  ActiveAspuHr = NULL;

}
/********************************************************************************/
EV_StandardCalHolder::
~EV_StandardCalHolder()
/********************************************************************************/
/* D50 RTTS                                                                */
/********************************************************************************/
{
  for (int32 head = 0; head < MAX_TEST_HEAD; head++) {
      if (s_cal[EVs_ANALOG_CAL][head] != NULL)
          delete((EV_StandardAnalog *)s_cal[EVs_ANALOG_CAL][head]);
      if (u_cal[EVs_ANALOG_CAL][head] != NULL)
          delete((EV_StandardAnalog *)u_cal[EVs_ANALOG_CAL][head]);
      if (s_cal[EVs_LEVELS_CAL][head] != NULL)
          delete((EV_StandardLevels *)s_cal[EVs_LEVELS_CAL][head]);
      if (u_cal[EVs_LEVELS_CAL][head] != NULL)
          delete((EV_StandardLevels *)u_cal[EVs_LEVELS_CAL][head]);
      if (s_cal[EVs_TIMING_CAL][head] != NULL)
          delete((EV_StandardTiming *)s_cal[EVs_TIMING_CAL][head]);
      if (u_cal[EVs_TIMING_CAL][head] != NULL)
          delete((EV_StandardTiming *)u_cal[EVs_TIMING_CAL][head]);
      if (s_cal[EVs_HSIO_CAL][head] != NULL)
          delete((EV_StandardHsio *)s_cal[EVs_HSIO_CAL][head]);
      if (u_cal[EVs_HSIO_CAL][head] != NULL)
          delete((EV_StandardHsio *)u_cal[EVs_HSIO_CAL][head]);

//      if (s_cal[EVs_ASPUHR_CAL][head] != NULL)
//          delete((EV_StandardAspuHr *)s_cal[EVs_ASPUHR_CAL][head]);
//      if (u_cal[EVs_ASPUHR_CAL][head] != NULL)
//          delete((EV_StandardAspuHr *)u_cal[EVs_ASPUHR_CAL][head]);
      if (HWCal[head] != NULL) {
	  delete HWCal[head];
	  HWCal[head] = NULL;
      }
  }
}


/********************************************************************************/
void EV_StandardCalHolder::
SetActive(int32 head)
/********************************************************************************/
/* D50 | RTTS                                                              */
/********************************************************************************/
{
	EV_ASSERT1(((head >= 0) && (head < MAX_TEST_HEAD)),
		   " EV_StandardCalHolder::SetActive - test head number out of range (%d)", head);

	if (u_cal[EVs_ANALOG_CAL][head] == NULL)		/* create un-calibrated setup */
        {
            u_cal[EVs_ANALOG_CAL][head] = (EV_StandardCal *)new EV_StandardAnalog(EVs_NO_CAL, head);
    	    u_cal[EVs_LEVELS_CAL][head] = (EV_StandardCal *)new EV_StandardLevels(EVs_NO_CAL, head);
    	    u_cal[EVs_TIMING_CAL][head] = (EV_StandardCal *)new EV_StandardTiming(EVs_NO_CAL, head);
    	    u_cal[EVs_HSIO_CAL][head]   = (EV_StandardCal *)new EV_StandardHsio(EVs_NO_CAL, head);
//            u_cal[EVs_ASPUHR_CAL][head] = (EV_StandardCal *)new  EV_StandardAspuHr(EVs_NO_CAL, head);
        }

							/* if standard not available */
	if (s_cal[EVs_ANALOG_CAL][head] == NULL)
	    ActiveAnalog = (EV_StandardAnalog *)u_cal[EVs_ANALOG_CAL][head];	/* use non - cals */
	else
	    ActiveAnalog = (EV_StandardAnalog *)s_cal[EVs_ANALOG_CAL][head];

	if (s_cal[EVs_LEVELS_CAL][head] == NULL)
	    ActiveLevels = (EV_StandardLevels *)u_cal[EVs_LEVELS_CAL][head];
	else
	    ActiveLevels = (EV_StandardLevels *)s_cal[EVs_LEVELS_CAL][head];

	if (s_cal[EVs_TIMING_CAL][head] == NULL)
	    ActiveTiming = (EV_StandardTiming *)u_cal[EVs_TIMING_CAL][head];
	else
	    ActiveTiming = (EV_StandardTiming *)s_cal[EVs_TIMING_CAL][head];

	if (s_cal[EVs_HSIO_CAL][head] == NULL)
	    ActiveHsio = (EV_StandardHsio *)u_cal[EVs_HSIO_CAL][head];
	else
	    ActiveHsio = (EV_StandardHsio *)s_cal[EVs_HSIO_CAL][head];

//       if (s_cal[EVs_ASPUHR_CAL][head] == NULL)
//	    ActiveAspuHr = (EV_StandardAspuHr *)u_cal[EVs_ASPUHR_CAL][head];
// 	else
//	    ActiveAspuHr = (EV_StandardAspuHr *)s_cal[EVs_ASPUHR_CAL][head];

//       if (ActiveHead != head)
//           ActiveAspuHr->MakeReady();

	if (ActiveHead != head) {
           ActiveHead = head; // Since these routines depend on ActiveHead being set...
 	   EV_HWCalHolder::ResetActiveIds ();

	   LoadHWCal(0); //Reload standard cal from stored states.
	   if (ActiveTiming != NULL) { // needs to be done once when switching heads.
		    int32 brdnum = 0;
		    for (brdnum = 0; brdnum < EVc_MAX_GROUPS; brdnum++)
		    {
		       ActiveTiming->MakeReady(brdnum, EVs_Farm);
		       TR_DEBUG1(STD_CAL, BIT_27, 0, "ReadyHWRegs () group #%d", brdnum);
		    }

		    for (brdnum = 0; brdnum < EVc_MAX_TSINTS; brdnum++)
		    {
		       ActiveTiming->MakeReady(brdnum, EVs_Tsint);
		       TR_DEBUG1(STD_CAL, BIT_27, 0, "ReadyHWRegs () TSINT #%d", brdnum);
		    }
	    }
	}

        ActiveHead = head;
}

/********************************************************************************/
void EV_StandardCalHolder::
SetActive(evS_calibration_section which, evS_calibration_type mode)
/********************************************************************************/
/* D50 RTTS                                                                */
/********************************************************************************/
{
  if (u_cal[EVs_ANALOG_CAL][ActiveHead] == NULL) 		/* create un-calibrated setup */
  {
      u_cal[EVs_ANALOG_CAL][ActiveHead] = (EV_StandardCal *)new EV_StandardAnalog(EVs_NO_CAL, ActiveHead);
      u_cal[EVs_LEVELS_CAL][ActiveHead] = (EV_StandardCal *)new EV_StandardLevels(EVs_NO_CAL, ActiveHead);
      u_cal[EVs_TIMING_CAL][ActiveHead] = (EV_StandardCal *)new EV_StandardTiming(EVs_NO_CAL, ActiveHead);
      u_cal[EVs_HSIO_CAL][ActiveHead]   = (EV_StandardCal *)new EV_StandardHsio(EVs_NO_CAL, ActiveHead);
//      u_cal[EVs_ASPUHR_CAL][ActiveHead] = (EV_StandardCal *)new EV_StandardAspuHr(EVs_NO_CAL, ActiveHead);
  }
  // printf("SetActive Key: %d\n", which);
  switch(which)
  {
      case EVs_ANALOG_CAL:
          if (mode == EVs_NO_CAL)
              ActiveAnalog = (EV_StandardAnalog *)u_cal[EVs_ANALOG_CAL][ActiveHead];
          else
          {
              if (s_cal[EVs_ANALOG_CAL][ActiveHead] == NULL) 		/* create standard setup */
                  s_cal[EVs_ANALOG_CAL][ActiveHead] = (EV_StandardCal *)new EV_StandardAnalog(EVs_STANDARD_CAL, ActiveHead);
              ActiveAnalog = (EV_StandardAnalog *)s_cal[EVs_ANALOG_CAL][ActiveHead];
         }
      break;
      case EVs_LEVELS_CAL:
          if (mode == EVs_NO_CAL)
              ActiveLevels = (EV_StandardLevels *)u_cal[EVs_LEVELS_CAL][ActiveHead];
          else
          {
              if (s_cal[EVs_LEVELS_CAL][ActiveHead] == NULL) 		/* create standard setup */
                  s_cal[EVs_LEVELS_CAL][ActiveHead] = (EV_StandardCal *)new EV_StandardLevels(EVs_STANDARD_CAL, ActiveHead);
              ActiveLevels = (EV_StandardLevels *)s_cal[EVs_LEVELS_CAL][ActiveHead];
          }
      break;
      case EVs_TIMING_CAL:
          if (mode == EVs_NO_CAL)
              ActiveTiming = (EV_StandardTiming *)u_cal[EVs_TIMING_CAL][ActiveHead];
          else
          {
              if (s_cal[EVs_TIMING_CAL][ActiveHead] == NULL) 		/* create standard setup */
                  s_cal[EVs_TIMING_CAL][ActiveHead] = (EV_StandardCal *)new EV_StandardTiming(EVs_STANDARD_CAL, ActiveHead);
              ActiveTiming = (EV_StandardTiming *)s_cal[EVs_TIMING_CAL][ActiveHead];
          }
          break;
      case EVs_HSIO_CAL:
          if (mode == EVs_NO_CAL)
              ActiveHsio = (EV_StandardHsio *)u_cal[EVs_HSIO_CAL][ActiveHead];
          else
          {
              if (s_cal[EVs_HSIO_CAL][ActiveHead] == NULL) 		/* create standard setup */
                  s_cal[EVs_HSIO_CAL][ActiveHead] = (EV_StandardHsio *)new EV_StandardHsio(EVs_STANDARD_CAL, ActiveHead);
              ActiveHsio = (EV_StandardHsio *)s_cal[EVs_HSIO_CAL][ActiveHead];
          }
          break;

//    case EVs_ASPUHR_CAL:
//          if (mode == EVs_NO_CAL)
//              ActiveAspuHr = (EV_StandardAspuHr *)u_cal[EVs_ASPUHR_CAL][ActiveHead];
//          else
//          {
//              if (s_cal[EVs_ASPUHR_CAL][ActiveHead] == NULL) 		/* create standard setup */
//                  s_cal[EVs_ASPUHR_CAL][ActiveHead] = (EV_StandardCal *) new EV_StandardAspuHr(EVs_STANDARD_CAL, ActiveHead);
//              ActiveAspuHr = (EV_StandardAspuHr *)s_cal[EVs_ASPUHR_CAL][ActiveHead];
//          }
//      break;
      // Added the EVs_MAX_STD_CAL_SECTS to shut up the compiler warning
    case EVs_MAX_STD_CAL_SECTS:
    default:
      tr_assert (0);
      break;
  }
}

/********************************************************************************/
void EV_StandardCalHolder::
Resync()
/********************************************************************************/
/* D50 RTTS                                                         */
/********************************************************************************/
{
  for (int32 head = 0; head < MAX_TEST_HEAD; head++) {
      if (u_cal[EVs_ANALOG_CAL][head] != NULL)
          ((EV_StandardAnalog *)(u_cal[EVs_ANALOG_CAL][head]))->Resync();
      if (u_cal[EVs_LEVELS_CAL][head] != NULL)
          ((EV_StandardLevels *)(u_cal[EVs_LEVELS_CAL][head]))->Resync();
      if (u_cal[EVs_TIMING_CAL][head] != NULL)
          ((EV_StandardTiming *)(u_cal[EVs_TIMING_CAL][head]))->Resync();
      if (u_cal[EVs_HSIO_CAL][head] != NULL)
          ((EV_StandardHsio *)(u_cal[EVs_HSIO_CAL][head]))->Resync();
//      if (u_cal[EVs_ASPUHR_CAL][head] != NULL)
//         ((EV_StandardAspuHr *)(u_cal[EVs_ASPUHR_CAL][head]))->Resync();
  }
}

/* ***************************************************************************** */

void EV_StandardCalHolder::
LoadHWCal (int CalId)
{
    if (HWCal[ActiveHead] != NULL) {
	if (Current_SS_Open == NULL) {
	    TR_DEBUG1 (STD_CAL, BIT_24, 0, "EV_StandardCalHolder::LoadHWCal (%d)", CalId);
	    EV_StandardTiming *ST = GetTiming ();
	    if (ST != NULL) {
		if (ST->IsStoredStateDirty() || LastStoredStatedTiming[ActiveHead] != ST) {
		    TR_DEBUG3 (STD_CAL, BIT_24, 0, "EV_StandardCalHolder::LoadHWCal  Calling ReadyHWRegs() for 0x%08X [0x%08X] head = %d", ST, LastStoredStatedTiming[ActiveHead], ActiveHead);
		    // ST -> ReadyHWRegs ();
            ST -> SetStoredStateDirty(FALSE);
		    LastStoredStatedTiming[ActiveHead] = ST;
		}
	    }
	    HWCal[ActiveHead] -> Execute (CalId);
	}
	else /* if (evInStoredState ())*/ {
	    // Following change is made in order fix the SPR: 121772, which has the issue
	    // of EX hardware not getting proper cal value on the first execution of the program.
	    // That is when the regular flow-node stored states are generated.
	    // This problem can be seen any time stored state is getting generated.
	    // Note : We have to run the HWCal in order for it to update the hardware cal values
	    //        But that cal should not be made part of current Stored State
	    //        Hence disable the current active Stored State and execute the hardware cal
	    ev_StoredState *Current_SS_Open_backup = Current_SS_Open;
	    Current_SS_Open = NULL;			// Reset the Current_SS_Open
	    ev_SwitchToNormal ();			// Switch to Normal mode
	    TR_DEBUG1 (STD_CAL, BIT_24, 0, "EV_StandardCalHolder::LoadHWCal (%d)", CalId);
	    EV_StandardTiming *ST = GetTiming ();
	    if (ST != NULL) {
		if (ST->IsStoredStateDirty() || LastStoredStatedTiming[ActiveHead] != ST) {
		    TR_DEBUG3 (STD_CAL, BIT_24, 0, "EV_StandardCalHolder::LoadHWCal  Calling ReadyHWRegs() for 0x%08X [0x%08X] head = %d", ST, LastStoredStatedTiming[ActiveHead], ActiveHead);
		    ST -> ReadyHWRegs ();
		    LastStoredStatedTiming[ActiveHead] = ST;
		}
	    }
	    HWCal[ActiveHead] -> Execute (CalId);	// Execute the HWCal
	    ev_SwitchToSS ();				// Switch back to Stored State mode
	    Current_SS_Open = Current_SS_Open_backup;	// Restore back the Current_SS_Open
	}
    }
}

/* ***************************************************************************** */

void EV_StandardCalHolder::
ReadyHWCal ()
{
    if (HWCal[ActiveHead] == NULL)
        HWCal[ActiveHead] = new EV_HWCalHolder ();
    EV_StandardTiming *ST = GetTiming ();
    if (ST != NULL)
        ST -> ReadyHWRegs ();
}

/* ***************************************************************************** */

EV_HWCalHolder &EV_StandardCalHolder::
GetHWCalHolder () const
{
    if (HWCal[ActiveHead] == NULL)
        ((EV_StandardCalHolder *) this) -> HWCal[ActiveHead] = new EV_HWCalHolder ();
    return *HWCal[ActiveHead];
}

/********************************************************************************/
/* EV_StandardCal class */
/********************************************************************************/

EV_StandardCal::
EV_StandardCal(evS_calibration_section sect, evS_calibration_type def_type, int32 head)
/********************************************************************************/
/* D50 RTTS                                                         */
/********************************************************************************/
{
  type = def_type;
  section = sect;
//  test_head = head;
  thnum = head;
}

/********************************************************************************/
EV_StandardCal::
~EV_StandardCal()
/********************************************************************************/
/* D50 RTTS                                                                 */
/********************************************************************************/
{
}

/********************************************************************************/
/* EV_StandardAnalog class */
/********************************************************************************/

EV_StandardAnalog::
EV_StandardAnalog(evS_calibration_type def_type, int32 head) : EV_StandardCal (EVs_ANALOG_CAL, EVs_NO_CAL, head)
/********************************************************************************/
/* D50 RTTS                                                                      */
/********************************************************************************/
{
  AdcIndexes[EVr_PMU_BUS]  = (struct ev_cal_table_t *)&PmuMeasCal[0][0];
  AdcIndexes[EVr_MEAS_BUS] = (struct ev_cal_table_t *)&DpsMeasCal[0][0];
  AdcIndexes[EVr_CAL_BUS]  = (struct ev_cal_table_t *)&AdcVoltageCal[0];
  AdcIndexes[EVr_FSU_BUS]  = (struct ev_cal_table_t *)&PPmuMeasCal[0][0];
  Resync();                                     /* this causes defaults to be loaded */
  UpdateType(def_type);                         /* set the correct type in */
}

/********************************************************************************/
EV_StandardAnalog::
~EV_StandardAnalog()
/********************************************************************************/
/* D50 RTTS                                                         */
/********************************************************************************/
{
}


/* ***************************************************************************** */
/* EV_StandardLevels class */
/* ***************************************************************************** */

EV_StandardLevels::
EV_StandardLevels(evS_calibration_type def_type, int32 head) : EV_StandardCal (EVs_LEVELS_CAL, EVs_NO_CAL, head)
{
  Resync();					/* this causes defaults to be loaded */
  UpdateType(def_type);   			/* set the correct type in */
  							// SPR 162486
  tr_float_t value(0.0);
  for (int ctype = 0; ctype < EV_PEPPMUFI_MAX_INDEX; ctype++) {
	  for (int pin = 0; pin < PINS_PER_TPA; pin++) {
		  LoadPPmuCommonMode (pin, ctype, value);
	  }
  }
}


/* ***************************************************************************** */

EV_StandardLevels::
~EV_StandardLevels()
{
}
/* ***************************************************************************** */

void EV_StandardLevels::
LoadLevels (int32 pin, evS_LevelCalTypes ctype, struct ev_cal_table_t &values)
{

    tr_assert ((ctype >= 0) && (ctype < EndLevelsDef));
    if ( (pin >= ev_FIRST_EXT_SS_CLOCK) && (pin <= ev_LAST_EXT_SS_CLOCK)){
      if ((ctype == VTT)|| (ctype == CVL) || (ctype == CVH)){
	pin = ((pin - SSCP0) & 0x3F) * 16;
	Levels[ctype][pin].cal_data1 = values.cal_data1;
	Levels[ctype][pin].cal_data2 = values.cal_data2;
       }
       return;
    }
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    Levels[ctype][pin].cal_data1 = values.cal_data1;
    Levels[ctype][pin].cal_data2 = values.cal_data2;

}

/* ***************************************************************************** */
 /* ***************************************************************************** */

void EV_StandardLevels::
LoadLevels (int32 pin, evS_LevelCalTypes ctype, struct EVk_offset_t &values)
{

    tr_assert ((ctype >= 0) && (ctype < EndLevelsDef));

    if ( (pin >= ev_FIRST_EXT_SS_CLOCK) && (pin <= ev_LAST_EXT_SS_CLOCK)){
      if ((ctype == VTT)|| (ctype == CVL) || (ctype == CVH)){
	pin = ((pin - SSCP0) & 0x3F) * 16;
	Levels[ctype][pin].cal_data1 = values.offset;
//	Levels[ctype][pin].cal_data2 = values.gain;
       }
       return;
    }

    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    Levels[ctype][pin].cal_data1 = values.offset;
//    Levels[ctype][pin].cal_data2 = values.gain;

}

/* ***************************************************************************** */

struct ev_cal_table_t *EV_StandardLevels::
GetLevelsCal (int32 pin, evS_LevelCalTypes ctype) const
{

    tr_assert ((ctype >= 0) && (ctype < EndLevelsDef));
    if ((pin >= ev_FIRST_EXT_SS_CLOCK) && (pin <= ev_LAST_EXT_SS_CLOCK)){
      if ((ctype == VTT)|| (ctype == CVL) || (ctype == CVH))
	pin = ((pin - SSCP0) & 0x3F) * 16;
      else
	return &(evS_null_cal);
    }
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    return &(((EV_StandardLevels *) this) -> Levels[ctype][pin]);
}
/* ***************************************************************************** */

struct ev_cal_table_t *EV_StandardLevels::
GetPmuGainCal (int32 pin, evS_GainOffsetTypes ctype) const
{

    tr_assert ((ctype >= 0) && (ctype < EndGainOffsetDef));
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    return &(((EV_StandardLevels *) this) -> GainReg[ctype][pin]);
}
/* ***************************************************************************** */

struct ev_cal_table_t *EV_StandardLevels::
GetPmuoffsetCal (int32 pin, evS_GainOffsetTypes ctype) const
{

    tr_assert ((ctype >= 0) && (ctype < EndGainOffsetDef));
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    return &(((EV_StandardLevels *) this) -> OffsetReg[ctype][pin]);
}

/* ***************************************************************************** */

struct ev_cal_table_t *EV_StandardLevels::
GetLevelsGainCal (int32 pin, evS_GainOffsetTypes ctype) const
{

    tr_assert ((ctype >= 0) && (ctype < EndGainOffsetDef));
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    return &(((EV_StandardLevels *) this) -> GainReg[ctype][pin]);
}

/* ***************************************************************************** */

struct ev_cal_table_t *EV_StandardLevels::
GetLevelsOffsetCal (int32 pin, evS_GainOffsetTypes ctype) const
{

    tr_assert ((ctype >= 0) && (ctype < EndGainOffsetDef));
    tr_assert ((pin >= 0) && (pin < PINS_PER_TPA));
    return &(((EV_StandardLevels *) this) -> OffsetReg[ctype][pin]);
}

/* ***************************************************************************** */

/* ***************************************************************************** */
/* EV_StandardTiming class */
/* ***************************************************************************** */

EV_StandardTiming::
EV_StandardTiming (evS_calibration_type def_type, int32 head) : EV_StandardCal (EVs_TIMING_CAL, EVs_NO_CAL, head)
{
   StoredStateDirty = TRUE;
   int eventnum = 0, t_pin = 0;
   for (t_pin = 0; t_pin < PinsPerTPA; t_pin++)
   {
      WFCaptCalHi[t_pin] = 0.0;
      WFCaptCalLo[t_pin] = 0.0;

      for (eventnum = 0; eventnum < EVc_MAX_DRIVE_DATA_INDEX; eventnum++)
      {
         T1Cal[t_pin][eventnum] = EVr_DNT_MARKER_HALF_LSB;
         T2Cal[t_pin][eventnum] = EVr_DNT_MARKER_HALF_LSB;
         T3Cal[t_pin][eventnum] = EVr_DNT_MARKER_HALF_LSB;
         T4Cal[t_pin][eventnum] = EVr_DNT_MARKER_HALF_LSB;
      }

      for (eventnum = 0; eventnum < EVc_MAX_CT1_DATA_INDEX; eventnum++)
         CT1Cal[t_pin][eventnum] = EVr_DNT_MARKER_HALF_LSB;

      for (eventnum = 0; eventnum < EVc_MAX_CT2_DATA_INDEX; eventnum++)
         CT2Cal[t_pin][eventnum] = EVr_DNT_MARKER_HALF_LSB;

      for (eventnum = 0; eventnum < EVc_MAX_CT1_DATA_INDEX; eventnum++)
         CT3Cal[t_pin][eventnum] = EVr_DNT_MARKER_HALF_LSB;

      for (eventnum = 0; eventnum < EVc_MAX_CT2_DATA_INDEX; eventnum++)
         CT4Cal[t_pin][eventnum] = EVr_DNT_MARKER_HALF_LSB;
   }  //Pin Loop

   memset (PS_Tgen, char (0), sizeof (PS_Tgen));
   memset (FPS_Tgen, char (0), sizeof (FPS_Tgen));

   for (t_pin = 0; t_pin < PINS_PER_TPA; t_pin++)
   {
      PinRTD[t_pin] = 3.2e-9;
      FPS_Tgen[t_pin] = 0;
      SS_CompPathDiffH[t_pin] = 0.0;
      SS_CompPathDiffL[t_pin] = 0.0;
      SS_InternalClkOff[t_pin][0] = 0.0;
      SS_InternalClkOff[t_pin][1] = 0.0;
      SS_InternalClkOff[t_pin][2] = 0.0;
      SS_ExternalClkOff[t_pin][0] = 0.0;
      SS_ExternalClkOff[t_pin][1] = 0.0;
      SS_ExternalClkOff[t_pin][2] = 0.0;
      for (eventnum = 0; eventnum < EVc_NUM_SS_VERN_BITS; eventnum++)
      {
         tr_float_t cval = 90e-12 * (1 << eventnum);
         tr_float_t fval = 2.5e-12 * (1 << eventnum);
         SS_CompHighDlyCoarse[t_pin][eventnum] = cval;
         SS_CompHighDlyFine[t_pin][eventnum] = fval;
         SS_CompLowDlyCoarse[t_pin][eventnum] = cval;
         SS_CompLowDlyFine[t_pin][eventnum] = fval;
         SS_ClkDlyCoarse[t_pin][eventnum] = cval;
         SS_ClkDlyFine[t_pin][eventnum] = fval;
      }
      CompReclockRawMax[t_pin] = 0.0;
      CompReclockOff[t_pin] = 0.0;
      DriveReclockOff[t_pin] = 0.0;
   }

   memset ((char *)Flags, char (0), sizeof (Flags));
   UpdateType(def_type);                         /* set the correct type in */
}

/* **************************************************************************** */

EV_StandardTiming::
~EV_StandardTiming ()
{
}

/* **************************************************************************** */

void EV_StandardTiming::
Resync ()
{
}

void EV_StandardTiming::
ReadyHWRegs ()
{
    EV_Pgid pgid = cxt -> init_dcl_pins;
    TR_DEBUG2 (STD_CAL, BIT_26, 0, "Enter EV_StandardTiming::ReadyHWRegs () - pgid %d for TimingCal 0x%08X", (int) pgid, this);
    if (EV_IsPin (pgid) || EV_IsGroup (pgid)) {
        ev_SiteInfo SavedSites = cxt -> ActiveSites;
        EV_HWCalHolder &HWCal = ev_scal.GetHWCalHolder ();
        ev_SiteIterator Iter (cxt -> LoadedSites);

        for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
            cxt -> ActiveSites.SetSite (site);

            if (HWCal.Open (0))  // 0 is standard cal
            {
                evTestCh TestPin;
                int Pin;
                TPAPinIterator PinLoop (pgid);
                while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
                    TPASinglePinIterator SLoop (Pin);
                    while((TestPin = SLoop.Next ()) != TR_NULL_PIN) {
                        int t_pin = TestPin.Get ();
                        TR_DEBUG2 (STD_CAL, BIT_27, 0, "ReadyHWRegs () site %2d, t_pin %d", site, t_pin);
                        MakeReady (t_pin);
                    }
                }
                HWCal.Close ();
            }
        }
        cxt -> ActiveSites.SetSite (SavedSites);
    }
    SetStoredStateDirty(FALSE);
}  //ReadyHWRegs

void EV_StandardTiming::
MakeReady (int32 t_pin)
{
    evWrite (FAPRTD, (evTestCh)t_pin, PinRTD[t_pin], 0);  //Cast t_pin to evTestCh to call the correct evWrite function.
    TR_DEBUG2(STD_CAL, BIT_15, 0, "EV_StandardTiming::MakeReady() - Pin %4d RTD = %7.3fnS", t_pin, PinRTD[t_pin] * 1e9);
}

void EV_StandardTiming::
MakeReady (int32 brdnum, int32 brdtype)
{
   //Board level make ready - needs VX4 update
   int32 temp1 = brdnum;
   int32 temp2 = brdtype;
}

/* **************************************************************************** */

boolean EV_StandardTiming::
IsStoredStateDirty()
{
   return(StoredStateDirty);
}

/* **************************************************************************** */
void EV_StandardTiming::
SetStoredStateDirty(boolean val)
{
   StoredStateDirty = val;
}


/* **************************************************************************** */
void EV_StandardTiming::
LoadCell (int32 pinnum, int32 mkrnum, int32 eventnum, tr_float_t value)
{
   TR_DEBUG4(EV_CAL_DEBUG, BIT_11, 0, "EV_StandardTiming::LoadCell(Channel %3d, Marker %d, Event %d = %g)", pinnum, mkrnum+1, eventnum, value);
   int mode_size = 0;

   switch (mkrnum)
   {
      case EVc_BFT_T1:
      case EVc_BFT_T2:
      case EVc_BFT_T3:
      case EVc_BFT_T4:
      case EVc_BFT_CT1:
      case EVc_BFT_CT2:
      case EVc_BFT_CT3:
      case EVc_BFT_CT4:
      mode_size = EVc_TG_MODE_SIZES[mkrnum];  //Get correct size for mode offset array
      break;
      case EVc_BFT_SS_CompDlyCH:
      case EVc_BFT_SS_CompDlyFH:
      case EVc_BFT_SS_CompDlyCL:
      case EVc_BFT_SS_CompDlyFL:
      case EVc_BFT_SS_ClkDlyC:
      case EVc_BFT_SS_ClkDlyF:
      mode_size = EVc_NUM_SS_VERN_BITS;
      break;
      default:
      mode_size = 1;
      break;
   }

   tr_assert ((eventnum >= 0) && (eventnum < mode_size));
   StoredStateDirty = TRUE;

   switch (mkrnum)
   {
      case EVc_BFT_T1:   T1Cal[pinnum][eventnum] = value; break;
      case EVc_BFT_T2:   T2Cal[pinnum][eventnum] = value; break;
      case EVc_BFT_T3:   T3Cal[pinnum][eventnum] = value; break;
      case EVc_BFT_T4:   T4Cal[pinnum][eventnum] = value; break;
      case EVc_BFT_CT1: CT1Cal[pinnum][eventnum] = value; break;
      case EVc_BFT_CT2: CT2Cal[pinnum][eventnum] = value; break;
      case EVc_BFT_CT3: CT3Cal[pinnum][eventnum] = value; break;
      case EVc_BFT_CT4: CT4Cal[pinnum][eventnum] = value; break;
      case EVc_BFT_WFCaptHi: WFCaptCalHi[pinnum] = value; break;
      case EVc_BFT_WFCaptLo: WFCaptCalLo[pinnum] = value; break;
//Begin Javelin specific
      case EVc_BFT_SS_CompPathDiffH:  SS_CompPathDiffH[pinnum] = value; break;
      case EVc_BFT_SS_CompPathDiffL:  SS_CompPathDiffL[pinnum] = value; break;
      case EVc_BFT_SS_IntClkOff_DDRH: SS_InternalClkOff[pinnum][0] = value; break;
      case EVc_BFT_SS_IntClkOff_DDRL: SS_InternalClkOff[pinnum][1] = value; break;
      case EVc_BFT_SS_IntClkOff_SDR:  SS_InternalClkOff[pinnum][2] = value; break;
      case EVc_BFT_SS_ExtClkOff_DDRH: SS_ExternalClkOff[pinnum][0] = value; break;
      case EVc_BFT_SS_ExtClkOff_DDRL: SS_ExternalClkOff[pinnum][1] = value; break;
      case EVc_BFT_SS_ExtClkOff_SDR:  SS_ExternalClkOff[pinnum][2] = value; break;
      case EVc_BFT_SS_CompDlyCH: SS_CompHighDlyCoarse[pinnum][eventnum] = value; break;
      case EVc_BFT_SS_CompDlyFH: SS_CompHighDlyFine[pinnum][eventnum] = value; break;
      case EVc_BFT_SS_CompDlyCL: SS_CompLowDlyCoarse[pinnum][eventnum] = value; break;
      case EVc_BFT_SS_CompDlyFL: SS_CompLowDlyFine[pinnum][eventnum] = value; break;
      case EVc_BFT_SS_ClkDlyC:   SS_ClkDlyCoarse[pinnum][eventnum] = value; break;
      case EVc_BFT_SS_ClkDlyF:   SS_ClkDlyFine[pinnum][eventnum] = value; break;
      case EVc_BFT_CompReclkRawMax: CompReclockRawMax[pinnum] = value; break;
      case EVc_BFT_CompReclkOff: CompReclockOff[pinnum] = value; break;
      case EVc_BFT_DriveReclkOff: DriveReclockOff[pinnum] = value; break;
//End Javelin specific
      default:	break;
   }
}  //LoadCell
// ***********************
// HSIO
// ***********************

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

EVk_hsio_lvdsCal_t EV_StandardHsio::lvdsDat[EV_HSIO_MAX_SD_NUM];

EV_StandardHsio::EV_StandardHsio (evS_calibration_type def_type, int32 head)
: EV_StandardCal(EVs_HSIO_CAL, def_type, head)
{
    EVk_hsio_cal_t loc;

    loc.m_gain = 1;
    loc.m_offset = 0;

    for (int j = 0; j < MAX_HSIO_SYS_BOARD_QTY; ++j)
        dat[j] = loc;
}
EV_StandardHsio::~EV_StandardHsio (void)
{
}
void EV_StandardHsio::Resync (void)
{
    // Not sure what this functin is for.
    // It looks like initialization of additional data structures.
}
void EV_StandardHsio::store (int tch, EVk_hsio_cal_t *cal_dat)
{
    dat[index(tch)] = *cal_dat;
}
tr_float_t EV_StandardHsio::adjust (int tch, tr_float_t raw)
{
    EVk_hsio_cal_t &cal = dat[index(tch)];

    return raw * cal.m_gain + cal.m_offset;
}
void EV_StandardHsio::setLvdsData (int tch, EVk_hsio_lvdsCal_t *lvdsData)
{
	lvdsDat[index(tch,FMT16)] = *lvdsData;
}
int EV_StandardHsio::getLvds_i (int tch)
{
    EVk_hsio_lvdsCal_t &lvdsCal = lvdsDat[index(tch, FMT16)];
    return lvdsCal.m_LvdsIn64G ;
}
int EV_StandardHsio::getLvds_o (int tch)
{
    EVk_hsio_lvdsCal_t &lvdsCal = lvdsDat[index(tch, FMT16)];
    return lvdsCal.m_LvdsOut64G;
}
int EV_StandardHsio::index (int tch, formatType fType )
{
    if (tch >= HSIOTX1P)
        tch -= HSIOTX1P;

    tr_assert (tch < EV_HSIO_MAX_CHANNEL);

    switch (fType)
	{
	case FMT01:
	    tch  >>= 0;
	    break;
	case FMT02:
	    tch  >>= 1;
	    break;
	case FMT04:
	    tch  >>= 2;
	    break;
	case FMT08:
	    tch  >>= 3;
	    break;
	case FMT16:
	    tch  >>= 4;
	    break;
	case FMT32:
	    tch  >>= 5;
	    break;
	default:
	    tch  >>= 5;
	}

    return tch;
}
// ***********************
// ***********************
// End VX4 / FX code
// ***********************
// ***********************


/* ***************************************************************************** */

namespace
{
  VIntArray & ActiveIds()
  {
    static VIntArray * instance = new VIntArray(BASE_SHMINFO, EV_SS_ID_INVALID, 1, ev_MaxSite + 1);
    return *instance;
  } 
}

EV_HWCalHolder::
EV_HWCalHolder () : List (BASE_SHMINFO, EV_SS_ID_INVALID, 1, ev_MaxSite + 1, 8, 8), OpenSite (0), OpenCalId (-1)
{
}

EV_HWCalHolder::
~EV_HWCalHolder ()
{
    Reset ();
}

void EV_HWCalHolder::
Reset ()
{
    for (int site = 1; site <= ev_MaxSite; site++) {
	int NumIds = List[site].LargestDefined () + 1;
	for (int ii = 0; ii < NumIds; ii++) {
	    List[site][ii] = EV_SS_ID_INVALID;
	}
    }
    ResetActiveIds ();
}

boolean EV_HWCalHolder::
Open (int CalId)
{
    ev_SiteIterator Iter (cxt -> ActiveSites);
    int site = Iter.Start ();


    TR_DEBUG4 (STD_CAL, BIT_25, 0, "EV_HWCalHolder::Open (%d), site %d, Current_SS_Open 0x%X this = 0x%08X",
		CalId, site, Current_SS_Open, this);
    if (ValidSite (site) && (CalId >= 0) && (Current_SS_Open == NULL)) {
	OpenSite = site;
	OpenCalId = CalId;
        TR_DEBUG1 (STD_CAL, BIT_25, 0, "\tEV_HWCalHolder::Open List[OpenSite][OpenCalId] = %d",
		List[OpenSite][OpenCalId]);
	if (List[OpenSite][OpenCalId] != EV_SS_ID_INVALID) {
	    ev_ss_delete(List[OpenSite][OpenCalId]);
	    List[OpenSite][OpenCalId] = EV_SS_ID_INVALID;
	}
	List[OpenSite][OpenCalId] = ev_ss_create(0, EV_SS_TY_SEQ);
	if (List[OpenSite][OpenCalId] != EV_SS_ID_INVALID) {
	    ev_ss_open(0, List[OpenSite][OpenCalId]);
    	    TR_DEBUG2 (STD_CAL, BIT_25, 0, "    EV_HWCalHolder::Open (%d), SSID %d", CalId, List[OpenSite][OpenCalId]);
	    return TRUE;
	}
    }
    return FALSE;
}

void EV_HWCalHolder::
Close ()
{
    if ((OpenSite > 0) && (OpenCalId >= 0) && (Current_SS_Open != NULL)) {
	ev_ss_close();
	OpenSite = 0;
	OpenCalId = -1;
	ResetActiveIds ();
    }
}

void EV_HWCalHolder::
Execute (int CalId)
{
    if (CalId >= 0 && cxt->ValidSSID()) {
    	ev_SiteIterator Iter (cxt -> ActiveSites);
	for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	    int Id = List[site][CalId];
	    if (Id > EV_SS_ID_INVALID) {
		if (ActiveIds()[site] != Id) {
		    ev_ss_execute(Id);
    	    	    TR_DEBUG1 (STD_CAL, BIT_25, 0, "    EV_HWCalHolder::Execute %d", Id);
		    ActiveIds()[site] = Id;
		}
	    }
	}
    }
}

void EV_HWCalHolder::
ResetActiveIds ()
{
    if (ActiveIds().GetSize () < ev_MaxSite)
	ActiveIds().PreSize (ev_MaxSite);
    int *Ids = ActiveIds().GetArray ();
    if (Ids != NULL)
    	memset (Ids, char (EV_SS_ID_INVALID), sizeof (int) * (ev_MaxSite + 1));
}
