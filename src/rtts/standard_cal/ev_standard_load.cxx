
/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.      

    File: 

    Created:  Mark Deome,  Date 4-16-91

    Purpose: RTTS routine for ev_load_std_cal. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
        10-04-93 -TJL- Added ev_load_std_cal for DS.
        990405   -mpb- Added processing for new keys in ev_load_std_cal.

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

#if !defined(TPA_H)
#endif

#if !defined(PACKET_H)
#endif

#if !defined(RTTS_MACROS_H)
#endif

#if !defined(RTTS_STUBS_H)
#endif

#if !defined(REG_EXCEPTIONS_H)
#include <reg_exceptions.h>
#endif

#if !defined(STD_CAL_H)
#endif

#if !defined(STANDARD_CAL_H)
#endif

/* ***************************************************************************** */

const char *evK_DisplayKeyType(evK_std_cal_indexes key)
{
   switch(key)
   {
      case EVk_ADCU_KEY   : return "EVk_ADCU_KEY";
      case EVk_CPMU_KEY   : return "EVk_CPMU_KEY";
      case EVk_DUTP_KEY   : return "EVk_DUTP_KEY";
      case EVk_DCL_PPMU_KEY : return "EVk_DCL_PPMU_KEY";
      case EVk_LEVELS_KEY : return "EVk_LEVELS_KEY";
      case EVk_LEVELSMP_KEY : return "EVk_LEVELSMP_KEY";
      case EVk_FSU_KEY    : return "EVk_FSU_KEY";
      case EVk_TIMING_KEY : return "EVk_TIMING_KEY";
      case EVk_ASPUHR_KEY : return "EVk_ASPUHR_KEY";
      case EVk_LEVELS2_KEY : return "EVk_LEVELS2_KEY";
      case EVk_FARMNT_KEY : return "EVk_FARMNT_KEY";
      case EVk_TSINT_KEY  : return "EVk_TSINT_KEY";
      case EVk_MAX_KEY    :
      default             : return "Unknown";
   }
}


struct ev_cal_table_t *ev_gain_to_cal_table (ev_cal_table_t *ct, EVk_gain_offset_t *rec, reg_names reg)
{
  // convert EVk_gain_offset_t to ev_cal_table_t, user reg for determining lsb.

   EV_ASSERT1 (rec->gain != 0.0, "ev_gain_to_cal_table () - Bad gain value (%f)", rec->gain);

   ct->cal_data1 = reg_info[reg].wr_default_cal.cal_data1 * rec->gain + rec->offset;
   ct->cal_data2 = reg_info[reg].wr_default_cal.cal_data2 / rec->gain;

   return ct;
}

int ev_load_std_cal (void *parameter_ptr, fifo_ptr )
{
   struct EVk_std_cal_rpc_t *ptr = (struct EVk_std_cal_rpc_t *)parameter_ptr;

   RTTS_TRACE5(EV_LOAD_STD_CAL,"ev_load_std_cal(%s, %d, %x, %d, %d)", evK_DisplayKeyType(ptr->key), ptr->instance, ptr->data_start, ptr->byte_size, ptr->head);

   int ii = ptr->instance;
   switch (ptr->key)
   {
      case EVk_ADCU_KEY:
      break;
      case EVk_CPMU_KEY:
      break;
      case EVk_DUTP_KEY:
      break;
      case EVk_DCL_PPMU_KEY:
      case EVk_LEVELS_KEY:
      ev_scal.SetActive(EVs_LEVELS_CAL, EVs_STANDARD_CAL);
      ev_std_levels_load (ii, (EVk_levels_cal_t *)&ptr->data_start, ptr->byte_size);
      break;
      case EVk_FSU_KEY:
      break;
      case EVk_TIMING_KEY:
      ev_scal.SetActive(EVs_TIMING_CAL, EVs_STANDARD_CAL);
      ev_std_timing_load (ii, (EVk_timing_full_cal_t *)&ptr->data_start, ptr->byte_size);
      break;
      case EVk_ASPUHR_KEY:
      break;
      case EVk_LEVELS2_KEY:
      break;

   case EVk_HSIO_KEY:
       ev_scal.SetActive(EVs_HSIO_CAL, EVs_STANDARD_CAL);
       ev_scal.GetHsio()->store(ii, (EVk_hsio_cal_t *)&ptr->data_start);
       break;
   case EVk_HSIO_LVDS_KEY:
       ev_scal.SetActive(EVs_HSIO_CAL, EVs_STANDARD_CAL);
       ev_scal.GetHsio()->setLvdsData(ii, (EVk_hsio_lvdsCal_t *)&ptr->data_start);
       break;
      case EVk_MAX_KEY:  break; 
      default:  break;
   }

   RTTS_TRACE0(EV_LOAD_STD_CAL,"ev_load_std_cal complete");
   return(EV_RPC_ASYNC_FLAG);
}
