#define DONTMATCH_STS     0
  
#include "include/tm_arch.h"
#include <stdio.h>
#include "include/ltx_std.h"
#include "include/util.h"

#include "include/status_msg.h"

#include "include/status.h"
#include "include/tm_alarm.h"
#include "include/cmd_sts.h"
#include "include/admin_sts.h"
#include "include/ap_sts.blt.h"
#include "include/dlog_sts.h"
#include "include/dps_sts.blt.h"
#include "include/dsp_sts.h"
#include "include/ee_sts.h"
#include "include/exc_sts.h"
#include "include/glb_sts.h"
#include "include/ppc603_sts.blt.h"
#include "include/gpib_sts.h"
#include "include/laser_sts.h"
#include "include/intp_sts.h"
#include "include/io_sts.h"
#include "include/math_sts.h"
#include "include/ph_sts.h"
#include "include/pif_sts.h"
#include "include/pm_sts.h"
#include "include/pps_sts.blt.h"
#include "include/sim_sts.h"
#include "include/tc_sts.h"
#include "include/tc_sts.h"
#include "include/tm_sts.h"
#include "include/trp_sts.h"
#include "include/vp_sts.h"
#include "include/cbits_sts.blt.h"
#include "include/sms_sts.blt.h"
#include "include/sms_dist_sts.blt.h"
#include "include/sync_sts.h"
#include "include/thm_sts.h"
#include "include/cex_sts.h"
#include "include/ste_sts.h"
#include "include/aws_sts.blt.h"
#include "include/inventory_sts.h"
#include "include/directed_cal_sts.h"
#include "include/rfp_sts.blt.h"
#include "include/rfmp_sts.blt.h"
#include "include/rfmp_quad_port_sts.blt.h"
#include "include/ta_sts.h"
#include "include/mclk_sts.h"
#include "include/awav_sts.h"

extern const char *get_extm_status_msg (LWORD status);
extern const char *get_extm_cx_status_msg (LWORD status);

/*-h- TEXT *dsp_status_msg (status)
 *
 *      LWORD status - dsp_msg.status to return a msg for
 *
 *      dsp_status_msg returns the message corresponding to status.
 */
const char *dsp_status_msg(LWORD status)
    {
    static TEXT  str[80];

    if (status == STS_OK)
        return (STS_OK_M);

    if ((status & SUBSYS_MASK) == LTX_EXTM_STS)
        return (get_extm_status_msg(status));

    if ((status & SUBSYS_MASK) == LTX_EXTM_CX_STS)
        return (get_extm_cx_status_msg(status));

    if ((status & SUBSYS_MASK) != LTX_SUBSYS)     /* Not an LTX error */
        {
        sprintf(str,"Unknown error code detected: 0x%08x (SUBSYS_MASK != LTX_SUBSYS)",
                 status);
        return (str);
        }

    switch (status & S_MODULE_MASK)                 /* ltx error */ 
        {
            /* from include/status.h */
        case  ANY_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (ANY_STS)", status);
                  return (str);
              }

            /* from include/tm_alarm.h */
        case  DONTMATCH_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (DONTMATCH_STS)", status);
                  return (str);
              }

            /* from include/cmd_sts.h */
        case  CMD_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (CMD_STS)", status);
                  return (str);
              }

            /* from include/admin_sts.h */
        case  ADMIN_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (ADMIN_STS)", status);
                  return (str);
              }

            /* from include/ap_sts.blt.h */
        case  AP_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (AP_STS)", status);
                  return (str);
              }

            /* from include/dlog_sts.h */
        case  DLOG_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (DLOG_STS)", status);
                  return (str);
              }

            /* from include/dps_sts.blt.h */
        case  DPS_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (DPS_STS)", status);
                  return (str);
              }

            /* from include/dsp_sts.h */
        case  DSP_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (DSP_STS)", status);
                  return (str);
              }

            /* from include/ee_sts.h */
        case  EE_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (EE_STS)", status);
                  return (str);
              }

            /* from include/exc_sts.h */
        case  EXC_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (EXC_STS)", status);
                  return (str);
              }

            /* from include/glb_sts.h */
        case  GLB_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (GLB_STS)", status);
                  return (str);
              }

            /* from include/ppc603_sts.blt.h */
        case  PPC603_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (PPC603_STS)", status);
                  return (str);
              }

            /* from include/gpib_sts.h */
        case  GPIB_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (GPIB_STS)", status);
                  return (str);
              }

            /* from include/laser_sts.h */
        case  LASER_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (LASER_STS)", status);
                  return (str);
              }

            /* from include/intp_sts.h */
        case  INTP_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (INTP_STS)", status);
                  return (str);
              }

            /* from include/io_sts.h */
        case  IO_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (IO_STS)", status);
                  return (str);
              }

            /* from include/math_sts.h */
        case  MATH_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (MATH_STS)", status);
                  return (str);
              }

            /* from include/ph_sts.h */
        case  PH_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (PH_STS)", status);
                  return (str);
              }

            /* from include/pif_sts.h */
        case  PIF_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (PIF_STS)", status);
                  return (str);
              }

            /* from include/pm_sts.h */
        case  PM_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (PM_STS)", status);
                  return (str);
              }

            /* from include/pps_sts.blt.h */
        case  PPS_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (PPS_STS)", status);
                  return (str);
              }

            /* from include/sim_sts.h */
        case  SIM_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (SIM_STS)", status);
                  return (str);
              }

            /* from include/tc_sts.h */
        case  TC_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (TC_STS)", status);
                  return (str);
              }

            /* from include/tc_sts.h */
        case  EVX_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (EVX_STS)", status);
                  return (str);
              }

            /* from include/tm_sts.h */
        case  TM_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (TM_STS)", status);
                  return (str);
              }

            /* from include/trp_sts.h */
        case  TRP_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (TRP_STS)", status);
                  return (str);
              }

            /* from include/vp_sts.h */
        case  VP_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (VP_STS)", status);
                  return (str);
              }

            /* from include/cbits_sts.blt.h */
        case  CBITS_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (CBITS_STS)", status);
                  return (str);
              }

            /* from include/sms_sts.blt.h */
        case  SMS_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (SMS_STS)", status);
                  return (str);
              }

            /* from include/sms_dist_sts.blt.h */
        case  SMS_DIST_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (SMS_DIST_STS)", status);
                  return (str);
              }

            /* from include/sync_sts.h */
        case  SYNC_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (SYNC_STS)", status);
                  return (str);
              }

            /* from include/thm_sts.h */
        case  THM_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (THM_STS)", status);
                  return (str);
              }

            /* from include/cex_sts.h */
        case  CEX_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (CEX_STS)", status);
                  return (str);
              }

            /* from include/ste_sts.h */
        case  STE_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (STE_STS)", status);
                  return (str);
              }

            /* from include/aws_sts.blt.h */
        case  AWS_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (AWS_STS)", status);
                  return (str);
              }

            /* from include/inventory_sts.h */
        case  INVENTORY_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (INVENTORY_STS)", status);
                  return (str);
              }

            /* from include/directed_cal_sts.h */
        case  DIR_CAL_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (DIR_CAL_STS)", status);
                  return (str);
              }

            /* from include/rfp_sts.blt.h */
        case  RFP_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (RFP_STS)", status);
                  return (str);
              }

            /* from include/rfmp_sts.blt.h */
        case  RFMP_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (RFMP_STS)", status);
                  return (str);
              }

            /* from include/rfmp_quad_port_sts.blt.h */
        case  RFMP_QUAD_PORT_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (RFMP_QUAD_PORT_STS)", status);
                  return (str);
              }

            /* from include/ta_sts.h */
        case  ARCHIVE_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (ARCHIVE_STS)", status);
                  return (str);
              }

            /* from include/mclk_sts.h */
        case  MCLK_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (MCLK_STS)", status);
                  return (str);
              }

            /* from include/awav_sts.h */
        case  AWAV_STS  : 
          switch(status)
              {
              default:
                  sprintf (str, "unknown error: 0x%08x (AWAV_STS)", status);
                  return (str);
              }

        default:
            sprintf (str, "unknown error: 0x%08x (intnl/sts)", status);
            return (str);
        }
    }

