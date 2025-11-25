
/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.      

    File: ev_standard_timing.cxx

    Created:  Mark Deome,  Date 4-16-91

    Purpose: standard calibration table loader for timing

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:
             6-01-94  -SHN-   Added 4th cal offset for each marker for DS
	     1/12/95  -mpb-   Added SetActive call to ev_std_timing_load to load cal factors
			      to the tester.
	     1/24/95  -mpb-   Changed the above SetActive call to MakeReady(pin).
             7/15/97  -mpb-   Removed MM and D100 code.
            10/30/97  -mpb-   Added DNT code.
              000310  -mpb-   LTXun09633 - Removed D50 code.  Updated for VX500.
              000421  -mpb-   LTXun09633 - More VX500 updates for EV_StandardTiming class.
              020307  -mpb-   LTXun20090 - VX4 updates.
              040629  -mpb-   SPR 88741  - Add compare reclock code.
    History:

   ***************************************************************************** */
#if !defined(TR_TYPEDEFS)
#endif

//#if !defined()
//#include "reg_arrays.h"  //NOTE: This file lives in the build!
//#endif

//#if !defined(TESTER_CONFIG_H)
//#include "tester_config.h"
//#endif

//#if !defined(PRIMITIVES_H)
//#include "primitives.h"
//#endif

//#if !defined(RTLS_BIT_CODES_H)
//#include "rtls_bit_codes.h"
//#endif

//#if !defined(TR_MAGIC_H)
//#include "tr_magic.h"
//#endif

//#if !defined(TR_REG_BIT_VALUES_H)
//#include "tr_reg_bit_values.h"
//#endif

//#if !defined(TPA_H)
//#include "tpa.h"
//#endif

//#if !defined(PACKET_H)
//#include "packet.h"
//#endif

//#if !defined(RTTS_MACROS_H)
//#include "rtts_macros.h"
//#endif

//#if !defined(RTTS_STUBS_H)
//#include "rtts_stubs.h"
//#endif

#if !defined(REG_EXCEPTIONS_H)  //For tr_assert
#include <reg_exceptions.h>
#endif

#if !defined(STD_CAL_H)  //For EVk_timing_full_cal_t
#endif

#if !defined(STANDARD_CAL_H)  //For standard cal functions
#endif

//#if !defined(PARAM_INTERCHANGE_H)
//#include "param_interchange.h"
//#endif



/* ***************************************************************************** */

/********************************************************************************/
/* DS RTTS                                                                      */
/********************************************************************************/

void ev_std_timing_load (int32 pin, struct EVk_timing_full_cal_t *rec, int32 size)
{
   tr_assert (rec != NULL);
   tr_assert (size == sizeof (struct EVk_timing_full_cal_t));

   EV_StandardTiming *StdTim = ev_scal.GetTiming();
   int32 eventnum;

   for (eventnum = 0; eventnum < EVc_MAX_DRIVE_DATA_INDEX; eventnum++)
   {
      if ((eventnum == EVc_DRIVE_ON_LOW_DATA) || (eventnum == EVc_DRIVE_ON_HIGH_DATA))
      {
         StdTim -> LoadCell (pin, EVc_BFT_T1, eventnum, rec -> t1_cal[EVc_DRIVE_ON_DATA]);
         StdTim -> LoadCell (pin, EVc_BFT_T2, eventnum, rec -> t2_cal[EVc_DRIVE_ON_DATA]);
         StdTim -> LoadCell (pin, EVc_BFT_T3, eventnum, rec -> t3_cal[EVc_DRIVE_ON_DATA]);
         StdTim -> LoadCell (pin, EVc_BFT_T4, eventnum, rec -> t4_cal[EVc_DRIVE_ON_DATA]);
      }
      else
      {
         StdTim -> LoadCell (pin, EVc_BFT_T1, eventnum, rec -> t1_cal[eventnum]);
         StdTim -> LoadCell (pin, EVc_BFT_T2, eventnum, rec -> t2_cal[eventnum]);
         StdTim -> LoadCell (pin, EVc_BFT_T3, eventnum, rec -> t3_cal[eventnum]);
         StdTim -> LoadCell (pin, EVc_BFT_T4, eventnum, rec -> t4_cal[eventnum]);
      }
   }

   for (eventnum = 0; eventnum < EVc_MAX_CT1_DATA_INDEX; eventnum++)
      StdTim -> LoadCell (pin, EVc_BFT_CT1, eventnum, rec -> ct1_cal[eventnum]);

   for (eventnum = 0; eventnum < EVc_MAX_CT2_DATA_INDEX; eventnum++)
      StdTim -> LoadCell (pin, EVc_BFT_CT2, eventnum, rec -> ct2_cal[eventnum]);

   for (eventnum = 0; eventnum < EVc_MAX_CT1_DATA_INDEX; eventnum++)
      StdTim -> LoadCell (pin, EVc_BFT_CT3, eventnum, rec -> ct3_cal[eventnum]);

   for (eventnum = 0; eventnum < EVc_MAX_CT2_DATA_INDEX; eventnum++)
      StdTim -> LoadCell (pin, EVc_BFT_CT4, eventnum, rec -> ct4_cal[eventnum]);

   StdTim -> LoadCell (pin, EVc_BFT_WFCaptHi, 0, rec -> wf_capt_cal_hi);
   StdTim -> LoadCell (pin, EVc_BFT_WFCaptLo, 0, rec -> wf_capt_cal_lo);

   StdTim -> LoadRTD(pin, rec -> rtd);

   StdTim -> LoadFPS_Tgen(pin, rec -> fps_tgen);

   StdTim->LoadCell(pin, EVc_BFT_SS_CompPathDiffH, 0, rec->ss_CompPathDiffH);
   StdTim->LoadCell(pin, EVc_BFT_SS_CompPathDiffL, 0, rec->ss_CompPathDiffL);
   StdTim->LoadCell(pin, EVc_BFT_SS_IntClkOff_DDRH, 0, rec->ss_InternalClkOff[0]);
   StdTim->LoadCell(pin, EVc_BFT_SS_IntClkOff_DDRL, 0, rec->ss_InternalClkOff[1]);
   StdTim->LoadCell(pin, EVc_BFT_SS_IntClkOff_SDR,  0, rec->ss_InternalClkOff[2]);
   StdTim->LoadCell(pin, EVc_BFT_SS_ExtClkOff_DDRH, 0, rec->ss_ExternalClkOff[0]);
   StdTim->LoadCell(pin, EVc_BFT_SS_ExtClkOff_DDRL, 0, rec->ss_ExternalClkOff[1]);
   StdTim->LoadCell(pin, EVc_BFT_SS_ExtClkOff_SDR,  0, rec->ss_ExternalClkOff[2]);
   for (eventnum = 0; eventnum < EVc_NUM_SS_VERN_BITS; eventnum++)
   {
      StdTim->LoadCell(pin, EVc_BFT_SS_CompDlyCH, eventnum, rec->ss_CompHighDlyCoarse[eventnum]);
      StdTim->LoadCell(pin, EVc_BFT_SS_CompDlyFH, eventnum, rec->ss_CompHighDlyFine[eventnum]);
      StdTim->LoadCell(pin, EVc_BFT_SS_CompDlyCL, eventnum, rec->ss_CompLowDlyCoarse[eventnum]);
      StdTim->LoadCell(pin, EVc_BFT_SS_CompDlyFL, eventnum, rec->ss_CompLowDlyFine[eventnum]);
      StdTim->LoadCell(pin, EVc_BFT_SS_ClkDlyC, eventnum, rec->ss_ClkDlyCoarse[eventnum]);
      StdTim->LoadCell(pin, EVc_BFT_SS_ClkDlyF, eventnum, rec->ss_ClkDlyFine[eventnum]);
   }


   StdTim -> MakeReady(pin);  //Update the hardware.
   ev_conf.ResetIfMatch (0);
}
