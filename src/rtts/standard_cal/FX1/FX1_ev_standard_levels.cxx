/* *****************************************************************************

    File: FX1_ev_standard_levels.cxx

    Created:  Rajshri

    Purpose: standard calibration table loader for levels
    
    History:
 
   ***************************************************************************** */

#include "reg_exceptions.h"

/********************************************************************************/
/* DS RTTS                                                                      */
/********************************************************************************/
const int RANGE_A = 0;
const int RANGE_B = 1;
const int RANGE_C = 2;
const int RANGE_D = 3;
const int RANGE_E = 4;

void ev_std_levels_load (int32 pin, EVk_levels_cal_t *rec, int32 size)
{
   EV_ASSERT2((size == sizeof(struct EVk_levels_cal_t)),
              "ev_std_levels_load () - Bad LEVELS byte size (%d) - expected %d",
              size, sizeof (struct EVk_levels_cal_t));
   
   if ((pin / (PINS_PER_TPA)) == physical_tpa_number){
      int32 instance = pin - physical_tpa_number * (PINS_PER_TPA);
      int range = 0;                     // level specific register range
      int ii = 0;
      if (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV ){
	 range = 1;
      }
      else if ((ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 )){
	 range = 2;                  
      }
      else {
	 range = 0;
      }
      struct ev_cal_table_t ct;
      EVk_gain_offset_t NomCal; NomCal.gain = 1.0; NomCal.offset = 0.0;
         
      if (evReg.Read(SWCALMODE, 0) == 1)  //If 'new' type of levels cal file
      {
	 evWrite (reg_names(PEDVLGN + range),    (evTestCh)instance, rec->dvl.gain, Digital_Pins);
	 evWrite (reg_names(PEDVLOF + range),    (evTestCh)instance, rec->dvl.offset, Digital_Pins);
	 evWrite (reg_names(PEDVHGN + range),    (evTestCh)instance, rec->dvh.gain, Digital_Pins);
	 evWrite (reg_names(PEDVHOF + range),    (evTestCh)instance, rec->dvh.offset, Digital_Pins);
	 evWrite (reg_names(PECVLGN + range),    (evTestCh)instance, rec->cvl.gain, Digital_Pins);
	 evWrite (reg_names(PECVLOF + range),    (evTestCh)instance, rec->cvl.offset, Digital_Pins);
	 evWrite (reg_names(PECVHGN + range),    (evTestCh)instance, rec->cvh.gain, Digital_Pins);
	 evWrite (reg_names(PECVHOF + range),    (evTestCh)instance, rec->cvh.offset, Digital_Pins);
	 evWrite (reg_names(PEISRCGN + range),   (evTestCh)instance, rec->isrc.gain, Digital_Pins);
	 evWrite (reg_names(PEISRCOF + range),   (evTestCh)instance, rec->isrc.offset, Digital_Pins);
	 evWrite (reg_names(PEISNKGN + range),   (evTestCh)instance, rec->isnk.gain, Digital_Pins);
	 evWrite (reg_names(PEISNKOF + range),   (evTestCh)instance, rec->isnk.offset, Digital_Pins);
	 evWrite (reg_names(PETCLGN + range),    (evTestCh)instance, rec->tcl.gain, Digital_Pins);
	 evWrite (reg_names(PETCLOF + range),    (evTestCh)instance, rec->tcl.offset, Digital_Pins);
	 evWrite (reg_names(PETCHGN + range),    (evTestCh)instance, rec->tch.gain, Digital_Pins);
	 evWrite (reg_names(PETCHOF + range),    (evTestCh)instance, rec->tch.offset, Digital_Pins);
	 evWrite (reg_names(PEPPMUFVGN + range), (evTestCh)instance, rec->ppmufv.gain, Digital_Pins);
	 evWrite (reg_names(PEPPMUFVOF + range), (evTestCh)instance, rec->ppmufv.offset, Digital_Pins);
	 evWrite (reg_names(PEPPCLGN + range),   (evTestCh)instance, rec->ppcl.gain, Digital_Pins);
	 evWrite (reg_names(PEPPCLOF + range),   (evTestCh)instance, rec->ppcl.offset, Digital_Pins);
	 evWrite (reg_names(PEPPCHGN + range),   (evTestCh)instance, rec->ppch.gain, Digital_Pins);
	 evWrite (reg_names(PEPPCHOF + range),   (evTestCh)instance, rec->ppch.offset, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIGA+range), (evTestCh)instance, rec->ppmufi[RANGE_A].gain, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIOA+range), (evTestCh)instance, rec->ppmufi[RANGE_A].offset, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIGB+range), (evTestCh)instance, rec->ppmufi[RANGE_B].gain, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIOB+range), (evTestCh)instance, rec->ppmufi[RANGE_B].offset, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIGC+range), (evTestCh)instance, rec->ppmufi[RANGE_C].gain, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIOC+range), (evTestCh)instance, rec->ppmufi[RANGE_C].offset, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIGD+range), (evTestCh)instance, rec->ppmufi[RANGE_D].gain, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIOD+range), (evTestCh)instance, rec->ppmufi[RANGE_D].offset, Digital_Pins);
	 if (( ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 ) ){
	    evWrite (reg_names(PEPPMUFIGE+1), (evTestCh)instance, rec->ppmufi[RANGE_E].gain, Digital_Pins);
            evWrite (reg_names(PEPPMUFIOE+1), (evTestCh)instance, rec->ppmufi[RANGE_E].offset, Digital_Pins);
	    evWrite (reg_names(PEVREFGN+1),   (evTestCh)instance, rec->vref.gain, Digital_Pins);
	    evWrite (reg_names(PEVREFOF+1),   (evTestCh)instance, rec->vref.offset, Digital_Pins);
	    evWrite (reg_names(PEVTRMGN+1),   (evTestCh)instance, rec->vtrm.gain, Digital_Pins);
	    evWrite (reg_names(PEVTRMOF+1),   (evTestCh)instance, rec->vtrm.offset, Digital_Pins);
	    evWrite (reg_names(PEHVTRMGN),   (evTestCh)instance, rec->vtrmHV.gain, Digital_Pins);
	    evWrite (reg_names(PEHVTRMOF),   (evTestCh)instance, rec->vtrmHV.offset, Digital_Pins);	 
	 }
	 if (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX ){
	    evWrite (reg_names(PEPPMUFIGE), (evTestCh)instance, rec->ppmufi[RANGE_E].gain, Digital_Pins);
            evWrite (reg_names(PEPPMUFIOE), (evTestCh)instance, rec->ppmufi[RANGE_E].offset, Digital_Pins);
	    evWrite (reg_names(PEVREFGN),   (evTestCh)instance, rec->vref.gain, Digital_Pins);
	    evWrite (reg_names(PEVREFOF),   (evTestCh)instance, rec->vref.offset, Digital_Pins);
	    evWrite (reg_names(PEVTRMGN),   (evTestCh)instance, rec->vtrm.gain, Digital_Pins);
	    evWrite (reg_names(PEVTRMOF),   (evTestCh)instance, rec->vtrm.offset, Digital_Pins);
	 }
	 if (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV )
         {
	    evWrite (reg_names(PEVREFGNH),   (evTestCh)instance, rec->vrefH.gain, Digital_Pins);
	    evWrite (reg_names(PEVREFOFH),   (evTestCh)instance, rec->vrefH.offset, Digital_Pins);
	    evWrite (reg_names(PEVREFGNL),   (evTestCh)instance, rec->vrefL.gain, Digital_Pins);
	    evWrite (reg_names(PEVREFOFL),   (evTestCh)instance, rec->vrefL.offset, Digital_Pins);
         }
      }
      else{
	 evWrite (reg_names(PEDVLGN + range),    (evTestCh)instance, 1/rec->dvl.gain, Digital_Pins);
	 evWrite (reg_names(PEDVLOF + range),    (evTestCh)instance, -rec->dvl.offset, Digital_Pins);
	 evWrite (reg_names(PEDVHGN + range),    (evTestCh)instance, 1/rec->dvh.gain, Digital_Pins);
	 evWrite (reg_names(PEDVHOF + range),    (evTestCh)instance, -rec->dvh.offset, Digital_Pins);
	 evWrite (reg_names(PECVLGN + range),    (evTestCh)instance, 1/rec->cvl.gain, Digital_Pins);
	 evWrite (reg_names(PECVLOF + range),    (evTestCh)instance, -rec->cvl.offset, Digital_Pins);
	 evWrite (reg_names(PECVHGN + range),    (evTestCh)instance, 1/rec->cvh.gain, Digital_Pins);
	 evWrite (reg_names(PECVHOF + range),    (evTestCh)instance, -rec->cvh.offset, Digital_Pins);
	 evWrite (reg_names(PEISRCGN + range),   (evTestCh)instance, 1/rec->isrc.gain, Digital_Pins);
	 evWrite (reg_names(PEISRCOF + range),   (evTestCh)instance, -rec->isrc.offset, Digital_Pins);
	 evWrite (reg_names(PEISNKGN + range),   (evTestCh)instance, 1/rec->isnk.gain, Digital_Pins);
	 evWrite (reg_names(PEISNKOF + range),   (evTestCh)instance, rec->isnk.offset, Digital_Pins);
	 evWrite (reg_names(PETCLGN + range),    (evTestCh)instance, 1/rec->tcl.gain, Digital_Pins);
	 evWrite (reg_names(PETCLOF + range),    (evTestCh)instance, -rec->tcl.offset, Digital_Pins);
	 evWrite (reg_names(PETCHGN + range),    (evTestCh)instance, 1/rec->tch.gain, Digital_Pins);
	 evWrite (reg_names(PETCHOF + range),    (evTestCh)instance, -rec->tch.offset, Digital_Pins);
	 evWrite (reg_names(PEPPMUFVGN + range), (evTestCh)instance, 1/rec->ppmufv.gain, Digital_Pins);
	 evWrite (reg_names(PEPPMUFVOF + range), (evTestCh)instance, -rec->ppmufv.offset, Digital_Pins);
	 evWrite (reg_names(PEPPCLGN + range),   (evTestCh)instance, 1/rec->ppcl.gain, Digital_Pins);
	 evWrite (reg_names(PEPPCLOF + range),   (evTestCh)instance, -rec->ppcl.offset, Digital_Pins);
	 evWrite (reg_names(PEPPCHGN + range),   (evTestCh)instance, 1/rec->ppch.gain, Digital_Pins);
	 evWrite (reg_names(PEPPCHOF + range),   (evTestCh)instance, -rec->ppch.offset, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIGA+range), (evTestCh)instance, 1/rec->ppmufi[RANGE_A].gain, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIOA+range), (evTestCh)instance, -rec->ppmufi[RANGE_A].offset, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIGB+range), (evTestCh)instance, 1/rec->ppmufi[RANGE_B].gain, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIOB+range), (evTestCh)instance, -rec->ppmufi[RANGE_B].offset, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIGC+range), (evTestCh)instance, 1/rec->ppmufi[RANGE_C].gain, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIOC+range), (evTestCh)instance, -rec->ppmufi[RANGE_C].offset, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIGD+range), (evTestCh)instance, 1/rec->ppmufi[RANGE_D].gain, Digital_Pins);
	 evWrite ((reg_names)(PEPPMUFIOD+range), (evTestCh)instance, -rec->ppmufi[RANGE_D].offset, Digital_Pins);
	 if (( ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 ) ){
	    evWrite (reg_names(PEPPMUFIGE+1), (evTestCh)instance, 1/rec->ppmufi[RANGE_E].gain, Digital_Pins);
            evWrite (reg_names(PEPPMUFIOE+1), (evTestCh)instance, -rec->ppmufi[RANGE_E].offset, Digital_Pins);
	    evWrite (reg_names(PEVREFGN+1),   (evTestCh)instance, 1/rec->vref.gain, Digital_Pins);
	    evWrite (reg_names(PEVREFOF+1),   (evTestCh)instance, -rec->vref.offset, Digital_Pins);
	    evWrite (reg_names(PEVTRMGN+1),   (evTestCh)instance, 1/rec->vtrm.gain, Digital_Pins);
	    evWrite (reg_names(PEVTRMOF+1),   (evTestCh)instance, -rec->vtrm.offset, Digital_Pins);
	 }
	 if (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX ){
	    evWrite (reg_names(PEPPMUFIGE), (evTestCh)instance, 1/rec->ppmufi[RANGE_E].gain, Digital_Pins);
            evWrite (reg_names(PEPPMUFIOE), (evTestCh)instance, -rec->ppmufi[RANGE_E].offset, Digital_Pins);
	    evWrite (reg_names(PEVREFGN),   (evTestCh)instance, 1/rec->vref.gain, Digital_Pins);
	    evWrite (reg_names(PEVREFOF),   (evTestCh)instance, -rec->vref.offset, Digital_Pins);
	    evWrite (reg_names(PEVTRMGN),   (evTestCh)instance, 1/rec->vtrm.gain, Digital_Pins);
	    evWrite (reg_names(PEVTRMOF),   (evTestCh)instance, -rec->vtrm.offset, Digital_Pins);
	 } 
      }//end else

      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::DVL,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VIL + range)));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::DVH,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VIH + range)));
      if (( ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 )){
	 ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::CVL,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VOL_HS)));
	 ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::CVH,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VOH_HS)));
      }
      else{
	 ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::CVL,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VOL + range)));
	 ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::CVH,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VOH + range)));
      }
      if (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV ){
	 ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::CVL_HV,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VOL_HV)));
	 ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::CVH_HV,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VOH_HV)));
      }
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::IOL,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_IOL + range)));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::IOH,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_IOH + range)));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::VREF,  *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VREF + range)));
      if (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV )
      {
//         ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::VREFH,  *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VREFH + range)));
//         ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::VREFL,  *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VREFL + range)));
      }

      if ((ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS )|| ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 )){
	 ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::VTRM,  *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VTRM + 1)));
	 ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::HVTRM,  *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_HVTRM)));
      }
      if ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX ) 
	 ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::VTRM,  *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_VTRM + range)));
      
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::TCL,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_TCLO + range)));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::TCH,   *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_TCHI + range)));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::PPMUFV,*ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_PEPPMUFV + range)));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::PPCL,  *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_PPCL + range)));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::PPCH,  *ev_gain_to_cal_table(&ct, &NomCal,  (reg_names)(EVp_PPCH + range)));
      for ( ii = PEPPMUFI_range[range].start; ii < PEPPMUFI_range[range].stop; ii++)  //Get force current cal factors
	 ev_scal.GetLevels () -> LoadPPmuFI (instance, evR_PEPPMUFI_enum(ii), *ev_gain_to_cal_table(&ct, &NomCal, (reg_names)(PEPPMUFI+ii)));
  
   
      for (ii = PEPMEM_range[range].start; ii < PEPMEM_range[range].stop; ii++){  //Get measurement cal factors
	 ev_scal.GetLevels () -> LoadPPmuMeas (instance, evR_PEPMEM_enum (ii), *ev_gain_to_cal_table(&ct, &(rec -> ppmum[ii-PEPMEM_range[range].start]), (reg_names)(PEPMEM+ii)));
      }
      for (ii = PEPPMUFI_range[range].start; ii < PEPPMUFI_range[range].stop; ii++) {  //Get force current cal factors
	 tr_float_t val = rec -> ppmucm[ii-PEPPMUFI_range[range].start].offset;
	 ev_scal.GetLevels () -> LoadPPmuCommonMode(instance, evR_PEPPMUFI_enum(ii), val);
      }
      
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::R1M, (rec -> calR1));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::R100K, (rec -> calR2));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::R10K, (rec -> calR3));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::R1K, (rec -> calR4));
      ev_scal.GetLevels()->LoadLevels(instance, EV_StandardLevels::R80, (rec -> calR5));  

      if (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV )
      {
//            int32 wrval = rec->DAC_Bits | 0x1020844;
//            printf("Writing pin %d PECALDAC to 0x%X\n", pin, wrval);
         if ((pin % 2) == 0)
            evReg.Write (PECALDAC, pin, rec->DAC_Bits | 0x1020844);

         evReg.Write (DCLCALRF, pin, ((rec->pglMult & 3) << 13) | 0x8000);
      }
   }  //if TPA pin number
}
