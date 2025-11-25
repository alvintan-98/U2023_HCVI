 
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: FX1_ev_load_std_cal.cxx

	Created: 4-2-91 Mark Deome

	Purpose: This routine is used to load the aegis standard calibration
		files into the enVision TPA.

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
            4-2-91  .MED.  New file.
	   3-19-93   vas   Revised EVk_AEGIS_cal_file() for Delta Series
	   6-24-93   vas   Revised #ifdef DS/MM for multiple TPAs
	  10-01-93  -bed-  Added Levels calfile load capability for D100/D50.
	  10-17-93  -bed-  Added generic calfile disk-load/save for D100/D50.
	  11-05-93  -bed-  Fixed some caltable pointer problems.
          11-15-93  -bed-  Fixed file permission with UMASK.  Created calfile
                           is now R/W for everyone.
           3-30-94  -wrc-  Added two test head support for DS
	   9-07-94  -shn-  fixed loading into 2nd TPA problem for calfiles using 0-255 & 0-255 instead of 0-511
	  12-15-94  -shn-  updated init_timing_array to use CAL_MARKER_OFFSET from std_cal.h
	   4/03/95  -mpb-  Added a file name input argument to functions evK_diskload_std_cal
                           and evK_save_std_cal for multiple cal file support.
           10/09/95 -mpb-  Added function EVc_GetCalFilePath.
           12/04/95 -mpb-  Fixed file permission problems when files are originaly created.
                           Made EVc_GetCalFilePath accesable to all tester types.
           12/30/95 -mm-   Added Aspuhr stuff.
           02/27/96 -mm-   Adding Aspuhr default loader.  This is necessary
                           PowerTool and FlexFiles are incompatible.
            3/26/96 -mpb-  Moved error printouts out from behind TR_DEBUG bits.  Modified several
                           functions to skip EVk_LENGTH_KEY as it is currently unused.
                           Removed function EVc_GetCalFilePath as it is no longer used.
           05/04/96 -mpb-  Changed file open error message to a warning message.
           11/14/97 -nbg-  Added loading of ASPUHR calfiles
            7/16/97 -mpb-  Removed code that uses EVk_timing_length_cal_t.
                           Added DNT and removed D100 and MM code.
            8/01/97  MWS   Remove `#ifdef S_TPA #else' code.
                           Remove unneeded S_TPA #defines.
            4/01/97 -mpb-  Updated EVk_diskload_std_cal  to use new ASCII files for timing.
	    2/05/99 -deg-  Added code to store ten sequential backups of cal files  Fcn:TenDeepBackUp 
                            Note: files named in non-standard way by orig. author 
            3/24/99 -mpb-  Added code to read DWRDLY and FATGREFCK values and set up the tester.
            4/10/99 -mpb-  Added code to deal with new FARMNT and TSINT structures.
             000125 -mpb-  LTXun08709 - Update evK_load_timing_cal to include loading of per-pin
                           PS capture values.
             000301 -mpb-  LTXun09633 - Update evK_load_timing_cal fuction for VX500.  Removed
                           D50 version of evK_diskload_std_cal.
             000418 -mpb-  LTXun09633 - More VX500 updates.  Removed more D50 code.  Removed
                           function init_levels2_array.
             080425 -mpb-  SPR 120108 - Fix issue with upper pins of PECFX2 cards having default VCO data loaded.

***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <include/strlib.h>
#include <signal.h>
#include "PinToSlot.h"  //for PinToTestHeadSlot

#include <HsioBoardCalData.hxx>

#if !defined(TESTER_STRUCT_H)
#endif

#if !defined(RTTS_STUBS_H)
#endif

#if !defined(EVE_WRITE_INT_HXX)
#endif

#if !defined(PRIMITIVES_H)
#endif

#if !defined(STD_CAL_H)
#endif

#if !defined(PACKET_H)
#endif

#if !defined(TPA_H)
#endif

#if !defined(STATEMENT_ID)
#endif

#if !defined(TESTPROG_HXX)
#endif

#if !defined(EV_BUFF_HXX)
#endif

#if !defined(TIMECAL_FILES_HXX)
#include <timecal_Files.hxx>
#endif

#if !defined(TMU_CALVALUES_HXX)
#include <TMU_CalValues.hxx>
#include "msd/etic/EVm_TMU.h"
#endif

#if !defined(EVM_TMU_HXX)
#endif

#if !defined(UTILITY_MACRO_H)
#endif

#if !defined(RTUS_STUBS_H)
#endif

#if !defined(TESTHEADSETUP_HXX)
#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "stdarg.h"
#endif

#if !defined(FX1_TESTER_SPECIFIC_HXX)
#include <FX1_tester_specific.hxx>
#endif


struct evK_caltable_ptrs
{
      cal_base_class *caltable;
      char *filename;
};

static evK_caltable_ptrs ct_ptrs;
static int PtrsMemNew = 0;

evK_caltable_ptrs evK_set_ptrs(cal_base_class *cal_array, evK_std_cal_indexes type, int32 head);
void init_array( cal_base_class *cal_array, evK_std_cal_indexes key);
void init_adcu_array (cal_base_class *cal_array, int size);
void init_cpmu_array (cal_base_class *cal_array, int size);
void init_dutp_array (cal_base_class *cal_array, int size);
void init_levels_array (cal_base_class *cal_array, int size);
void init_fsu_array (cal_base_class *cal_array, int size);
void init_timing_array (cal_base_class *cal_array, int size);
int ev_load_std_cal (void *parameter_ptr, fifo_ptr );

const static int32 BLOCK_WRITE_BUFFER_SIZE = 1000;
static ev_block_struct_t   BUFFER_BLOCK[BLOCK_WRITE_BUFFER_SIZE];
static int                 BUFFER_CNT  = 0;
static ev_block_array      BUFFER_PTR  = &(BUFFER_BLOCK[0]);


static void FILL_BUFFER(reg_names reg_name, int pin_def, int32 i_value)
  {
    BUFFER_BLOCK[BUFFER_CNT].reg_name = reg_name;
    BUFFER_BLOCK[BUFFER_CNT].pin_def = pin_def;
    BUFFER_BLOCK[BUFFER_CNT].i_value = i_value;
    BUFFER_BLOCK[BUFFER_CNT++].f_value = TR_NO_FLOAT;
    if (BUFFER_CNT >= BLOCK_WRITE_BUFFER_SIZE) {
      tr_block_write(BUFFER_PTR,BUFFER_CNT*sizeof(ev_block_struct_t),TR_SECURITY_CODE);
      BUFFER_CNT = 0;
      }
  }


static void FLUSH_BUFFER()
  {
    if (BUFFER_CNT > 0) {
      tr_block_write(BUFFER_PTR,BUFFER_CNT*sizeof(ev_block_struct_t),TR_SECURITY_CODE);
      BUFFER_CNT = 0;
      }
  }

/* ***************************************************************************** */
/* array of std calibration structure info ************************************* */

struct evK_caltable_info
{
  int size;
  int elements;
  const char *name;
  int required;
} ct_info[] = {
  {sizeof(EVk_levels_cal_t), 	    MAX_TESTER_PINS_ARRAYSIZE,         EVk_cal_levels_name,		1},   // LEVELS key
  {sizeof(EVk_timing_full_cal_t),   MAX_TESTER_PINS_ARRAYSIZE,         EVk_cal_timing_name,		1},   // TIMING key
  {sizeof(EVk_timing_cal_farm_t),   MAX_TESTER_PINS_ARRAYSIZE/16,      EVk_cal_timing_name,                1},   // FARMNT key
  {sizeof(EVk_timing_cal_tsint_t),  EVc_MAX_TSINTS,   EVk_cal_timing_name,	        1},   // TSINT  key
  {1, 	   0, NULL,		0},   // HSIO key
  {1, 	   0, NULL,		0},   // HSIO_LVDS key
  {1, 	   0, NULL,		0},   // MAX key
  {1, 	   0, NULL,		0},   // ADCU key
  {1, 	   0, NULL,		0},   // CPMU key
  {1, 	   0, NULL,		0},   // DUTP key
  {1, 	   0, NULL,		0},   // FSU key
  {1,      0, NULL,		0},   // ASPUHR key
  {1, 	   0, NULL,		0}    // LEVELS2 key
};


static void DeletePtrs()
{
    if (PtrsMemNew)
	{
	    PtrsMemNew = 0;
	    if( ct_ptrs.caltable ) delete [] ct_ptrs.caltable;
            ct_ptrs.caltable = 0;
	}
}

/* ********************************************************************************** */
/* Func: evK_set_ptrs()  If array ptr is NULL, allocate array of cal structs. Return */
/* pointers to both the cal struct array and the filename corresponding to the array. */
/* ********************************************************************************** */

evK_caltable_ptrs evK_set_ptrs(cal_base_class *cal_array, evK_std_cal_indexes type, int32 head)
{
    static char fname[512];  
    head += 1; // name cal files th1 & th2 instead of th0 & th1
    
    ct_ptrs.filename = fname;
    
    if (cal_array == NULL)
    {
       DeletePtrs();
        PtrsMemNew = 1;
        ct_ptrs.caltable = NULL;
        int elements = ct_info[type].elements;
        switch(type)
        {
          case EVk_ADCU_KEY:
            break;
          case EVk_CPMU_KEY:
            break;
          case EVk_DUTP_KEY:
            break;
          case EVk_LEVELS_KEY:
          case EVk_DCL_PPMU_KEY:
          if( elements > 0 )
          {
            ct_ptrs.caltable = new EVk_levels_cal_t[elements];
            memset( ct_ptrs.caltable, 0, sizeof( EVk_levels_cal_t ) * elements );
          }
            break;
          case EVk_FSU_KEY:
            break;
           case EVk_TIMING_KEY:
           if( elements > 0 )
           {
            ct_ptrs.caltable = new EVk_timing_full_cal_t[elements];
            memset( ct_ptrs.caltable, 0, sizeof( EVk_timing_full_cal_t ) * elements );
           }
            break;
           case EVk_FARMNT_KEY:
           if( elements > 0 )
           {
           ct_ptrs.caltable = new EVk_timing_cal_farm_t[elements];
           memset( ct_ptrs.caltable, 0, sizeof( EVk_timing_cal_farm_t ) * elements );
           }
           break;
           case EVk_TSINT_KEY:
           if( elements > 0 )
           {
           ct_ptrs.caltable = new EVk_timing_cal_tsint_t[elements];
           memset( ct_ptrs.caltable, 0, sizeof( EVk_timing_cal_tsint_t ) * elements );
           }
           break;
          case EVk_ASPUHR_KEY:
            break;
          case EVk_LEVELS2_KEY:
            break;
          case EVk_MAX_KEY:
            break;
        }
    }
    else
    {
        PtrsMemNew = 0;
        ct_ptrs.caltable = cal_array;
    }
    
    switch(type)
	{
	  case EVk_ADCU_KEY:
	  case EVk_CPMU_KEY:
	  case EVk_DUTP_KEY:
	    sprintf(fname,"%s", EV_NS(ct_info[type].name));
	    break;
	  case EVk_LEVELS_KEY:
	  case EVk_DCL_PPMU_KEY:
	  case EVk_LEVELS2_KEY:
             sprintf(fname,"%s",EV_NS(ct_info[type].name));
             break;            
          case EVk_FSU_KEY:
          case EVk_TIMING_KEY:
            sprintf(fname,"%s_th%d",EV_NS(ct_info[type].name), head);
	    break;            
          case EVk_ASPUHR_KEY:
	    sprintf(fname,"%s%d",EV_NS(ct_info[type].name), head);
	    break;   
	  case EVk_MAX_KEY:
	    sprintf(fname,"%s", EV_NS(""));
	    break;
	}
    return(ct_ptrs);
}

/* ***************************************************************************** */
/* load instance of standard caltable structure to tpa memory ****************** */
/* In the case of timing calibraton data, this would be one pin worth */

void evK_load_std_cal( evK_std_cal_indexes key, int32 instance, cal_base_class *cal_struct, int32 size, int32 head )
{
    struct EVk_std_cal_rpc_t *param_ptr = (struct EVk_std_cal_rpc_t * ) alloca(sizeof( struct EVk_std_cal_rpc_t ) 
									       - sizeof(cal_base_class *) + size);
    param_ptr->key	= key;
    param_ptr->instance	= instance;
    param_ptr->head = head;
    param_ptr->byte_size = size;
    memcpy( &param_ptr->data_start, cal_struct, size );
    //  printf("sending simulate tr_send_packet which key: %d\n", key);
    ev_load_std_cal(param_ptr, NULL);
}


// This is the code for saving the ten back-ups of the various cal files.


static void TenDeepBackUp (char * file) 
{
   char buf[4096];
   char buff[4096];
   char bak_path[4096];
   strncpy(bak_path, getenv("CALFILES"), 4096);

   FILE * deep_ptr;
   for(int ii = 10; ii>=0; ii--) 
   {
      switch(ii)
      {
         case 10:
         snprintf(buff, 4096, "%s/%s.bak.%d", bak_path, leafname(file), ii);
         snprintf(buf, 4096, "rm -f %s/%s.bak.10",bak_path, leafname(file));  //just delete it
         break;

         case 0:
         snprintf(buff, 4096,  "%s", file);
         snprintf(buf, 4096, "cp -pf %s %s/%s.bak.1",file ,bak_path,leafname(file)); //copy it in needs to be there in Sol's file      
         break;

         default:     //move the lower to the higher
         snprintf(buff, 4096, "%s/%s.bak.%d", bak_path, leafname(file), ii);
         snprintf(buf, 4096, "mv -f %s/%s.bak.%d %s/%s.bak.%d",bak_path, leafname(file), ii,bak_path,leafname(file), ii+1);       
         break;	

      }

      if ((deep_ptr = fopen(buff, "r")) != NULL)
      {
         fclose(deep_ptr);
         system( buf ); // run command

      }
   }  //Version Loop
}  //TenDeepBackUp


//evK_load_timing_cal
//This function does two things:
// 1) It opens a focus_cal type file specified by the 'fname' argument (defaults to "timing"
//    and loads the timing offsets from the file into the TPA.
// 2) It opens the sys_cal_th1 file and loads the span DAC values, PS capture values, etc.
//    into the tester.
//
static int evK_load_timing_cal (int32 head, const char *fname)
{
  TR_DEBUG0(STD_CAL, BIT_0, FALSE, "Enter -- evK_load_timing_cal");

     int retval = 0;
     cal_base_class *cal_index = NULL;
     int num_elements, size;
     int load_elements, farm_elements, tsint_elements;
     evK_caltable_ptrs ct_pointers;
     cal_base_class *cal_array;

     EVc_TCal_SystemInfo SysInfo;  //Instantiate system information file class (for serial numbers)
     EVc_TCal_FocusInfo FocInfo;   //Instantiate focus information file class

     int err, ii;
     int *errptr = &err;
     //boolean fileOK = TRUE;
     boolean SysFileOK = TRUE;
     int32 pinnum;
     int32 tempdat, strtpin, stppin;
     boolean brdvalid;
     EVk_timing_full_cal_t *timecal_index;

     // Check to see if this is a CX tester
     if (tr_sp->cx_tester)
     {
         DeletePtrs();
         return(TRUE);
     }
        
     num_elements = ct_info[ EVk_TIMING_KEY ].elements;
     size = ct_info[ EVk_TIMING_KEY ].size;
     ct_pointers = evK_set_ptrs( NULL, EVk_TIMING_KEY, head );  //Allocate new timing data structure
     cal_array = ct_pointers.caltable;
     load_elements = farm_elements = tsint_elements = 0;

     if (fname != NULL)
        FocInfo.CalName(fname);
     else
        FocInfo.CalName("timing");  //The _thx is apended by the ReadFocusFile function

     TR_DEBUG1(STD_CAL, BIT_0, FALSE, "evK_diskload_std_cal -- timing file %s", EV_NS(FocInfo.CalName()));
     FocInfo.HeadNum(head + 1);

     if (!(tr_sp->hwp_to_hw) && (!(TR_DEBUG(STD_CAL, BIT_31, FALSE))))
     {
        DeletePtrs();
        return(TRUE);
     }

     boolean samepec[EVc_MAX_GROUPS];
     int32 pecbd;

     if (FocInfo.EVc_ReadFocusFile())  //Read file into structure.
     {
//        if (FocInfo.FileRev() != EVc_TIMECAL_FILE_REV)
//        {
//           printf("\n***ERROR*** evK_diskload_std_cal -- File %s/timing_th%d revision of %3.1f does not match expected revision of %3.1f\n", 
//                  EV_NS(getenv(EVk_cal_path)), head + 1, FocInfo.FileRev(), EVc_TIMECAL_FILE_REV);
//           retval = 1;
//           fileOK = FALSE;
//        }
//        else
        {
           timecal_index = (EVk_timing_full_cal_t *) cal_array;
           for (ii = 0; ii < num_elements; ii++)
           {
              FocInfo.EVc_StuffCalFactors(ii,  timecal_index);  //Stuff cal factors into timecal_index structure
              if (ii < 16)
              {
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "evK_diskload_std_cal -- channel %d", ii);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "T1 Rise = %g", timecal_index->t1_cal[EVc_DRIVE_RISE_DATA]);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "T2 Rise = %g", timecal_index->t2_cal[EVc_DRIVE_RISE_DATA]);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "T3 Rise = %g", timecal_index->t3_cal[EVc_DRIVE_RISE_DATA]);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "T4 Rise = %g", timecal_index->t4_cal[EVc_DRIVE_RISE_DATA]);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "CT1 ES1H = %g", timecal_index->ct1_cal[EVc_COMP_ES1_HIGH_DATA]);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "CT2 ES2H = %g", timecal_index->ct2_cal[EVc_COMP_ES2_HIGH_DATA]);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "CT3 ES1H = %g", timecal_index->ct3_cal[EVc_COMP_ES1_HIGH_DATA]);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "CT4 ES2H = %g", timecal_index->ct4_cal[EVc_COMP_ES2_HIGH_DATA]);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "WFCapture High = %g", timecal_index->wf_capt_cal_hi);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "WFCapture Low  = %g", timecal_index->wf_capt_cal_lo);
                 TR_DEBUG1(STD_CAL, BIT_0, FALSE, "RTD = %g\n", timecal_index->rtd);
              }
//              cal_index = (char *)cal_index + size;
              timecal_index++;
              load_elements++;
           }

           evK_load_caltable( EVk_TIMING_KEY, cal_array, size, load_elements, head );  //Send per-pin cal info to TPA
           DeletePtrs();

        }
     }
     else
     {
        if ((tr_sp->hwp_to_hw) || (TR_DEBUG(STD_CAL, BIT_26, FALSE)))
        {
           if (fname != NULL)
              printf("\n***ERROR*** evK_diskload_std_cal -- Cannot open file %s/%s_th%d\n", EV_NS(getenv(EVk_cal_path)), EV_NS(fname), head + 1);
           else
              printf("\n***ERROR*** evK_diskload_std_cal -- Cannot open file %s/timing_th%d\n", EV_NS(getenv(EVk_cal_path)), head + 1);
           printf("Default values will be loaded\n\n");
        }
        init_array(cal_array, EVk_TIMING_KEY);
        load_elements = num_elements;
        retval = 1;
        //fileOK = FALSE;
        evK_load_caltable( EVk_TIMING_KEY, cal_array, size, load_elements, head );  //Send per-pin cal info to TPA
        DeletePtrs();

#if NO_LONGER_NEEDED
        int32 tempPS;
        for (pecbd = 0; pecbd < EVc_MAX_GROUPS; pecbd++)
        {
           strtpin = pecbd * 16;
           stppin = strtpin + 16;
           brdvalid = samepec[pecbd];

           for (pinnum = strtpin; pinnum < stppin; pinnum += 2)
           {
              tempPS = 0;
              TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d Marker DLL = %d (Default value)", pinnum, tempPS);
              FILL_BUFFER(TGMODE, ~pinnum, tempPS | 0x20);
           }
        }
        FLUSH_BUFFER();
#endif
     }
//Add DNT code for PS Capture, DAC, and other loading here

     if (SysInfo.EVc_ReadInfoFile(1, EVf_SysReset))//Read file into structure.
     {
//Removed temporarily.  -mpb- 5/07/98
//        if (SysInfo.FileRev() != EVc_TIMECAL_FILE_REV)
//        {
//           printf("\n***ERROR*** evK_diskload_std_cal -- File %s/sys_cal_th1 revision of %3.1f does not match expected revision of %3.1f\n", 
//                  EV_NS(getenv(EVk_cal_path)), SysInfo.FileRev(), EVc_TIMECAL_FILE_REV);
//           SysFileOK = FALSE;
//        }
     }
     else
     {
        printf("\n***ERROR*** evK_diskload_std_cal -- Cannot open file %s/sys_cal_th1\n", EV_NS(getenv(EVk_cal_path)));
        printf("Default values will be loaded\n\n");
        SysFileOK = FALSE;
     }


     int instBd;
     int32 stPin;
     if (SysFileOK)
     {
        for (pecbd = 0; pecbd < EVc_MAX_GROUPS; pecbd++)
        {
           stPin = pecbd * 16;
           instBd = ((pecbd > 31) && (ev_ts->UserConfig.FX_BoardChan_Map[stPin] == EVb_PECFX2)) ? pecbd - 32 : pecbd;
           if (ev_ts->GetUserBdStatus(PEXBID, ~0, instBd) == INSTALLED)
           {
              tempdat = tr_sp->hwp_to_hw ? ev_ts->GetBdSerialNum(PEXBID, 0, instBd) : PEXBID * 10000 + instBd;

              if (tempdat == SysInfo.EVc_GetData(EVc_File_PEC_SN, instBd))
                 samepec[instBd] = TRUE;
              else
              {
                 strtpin = pecbd * 16;
                 stppin = strtpin + 15;
                 samepec[instBd] = FALSE;
                 int slot = PinToTestHeadSlot(strtpin);

                 printf("***WARNING*** system_reset -- PEC S/N 0x%X for pins %d - %d (slot %d) does not match PEC S/N 0x%X stored in file!\n",
                        tempdat, strtpin, stppin, slot, SysInfo.EVc_GetData(EVc_File_PEC_SN, pecbd));
                 printf("              Default values will be loaded for pins %d - %d\n\n", strtpin, stppin);
              }
           }
           else
              samepec[pecbd] = FALSE;
        }
     }
     else
     {
        for (pecbd = 0; pecbd < EVc_MAX_GROUPS; pecbd++)
           samepec[pecbd] = FALSE;
     }
     
     int32 tempVCO = 0;
     int32 hw_baseline = ev_ts->UserConfig.GetBaseline();
     int32 tempRF = 0, wrdat = 0;
     for (pecbd = 0; pecbd < EVc_MAX_GROUPS; pecbd++)
     {
        strtpin = pecbd * 16;
        stppin = strtpin + 16;
        instBd = ((pecbd > 31) && (ev_ts->UserConfig.FX_BoardChan_Map[strtpin] == EVb_PECFX2)) ? pecbd - 32 : pecbd;
        brdvalid = samepec[instBd];

         if (ev_ts->UserConfig.FX_BoardChan_Map[strtpin] == EVb_BD_NOT_INSTALLED)
            continue;

        //Write control PATI VCO value
        if ((SysFileOK) && brdvalid)
        {
           tempVCO = SysInfo.EVc_GetData(EVc_VCO_CT, strtpin);
           TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d VCO_CT = 0x%X", strtpin, tempVCO);
        }
        else
        {
              tempVCO = 0xA;
              TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d VCO_CT = 0x%X (Default value)", strtpin, tempVCO);
        }
        FILL_BUFFER(VXAMVCO16, ~strtpin, tempVCO);

        //Write channel PATI VCO values
        for (pinnum = strtpin; pinnum < stppin; pinnum += 4)
        {
           if ((SysFileOK) && brdvalid)
           {
              tempVCO = SysInfo.EVc_GetData(EVc_VCO, pinnum);
              TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d VCO = 0x%X", pinnum, tempVCO);
           }
           else
           {
              tempVCO = 0xA;
              TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d VCO = 0x%X (Default value)", pinnum, tempVCO);
           }
           FILL_BUFFER(VXAMVCO4, ~pinnum, tempVCO);
        }  //Pin loop

        FLUSH_BUFFER();

        for (pinnum = strtpin; pinnum < stppin; pinnum++)
        {
           if (ev_ts->UserConfig.FX_BoardChan_Map[strtpin] == EVb_PECFXHV)
           {
              if ((SysFileOK) && brdvalid)
              {
                 tempRF = SysInfo.EVc_GetData(EVc_PECRFADJ, pinnum);
                 TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d Rise/Fall adjust = 0x%X", pinnum, tempRF);
              }
              else
              {
                 tempRF = 0x1F1F;
                 TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d Rise/Fall adjust = 0x%X (Default value)", pinnum, tempRF);
              }
              wrdat = (((tempRF & 0x1F00) << 8) | 0x10000000) | ((tempRF & 0x1F) | 0x1000);
              FILL_BUFFER(DCLCALRF, ~pinnum, wrdat);
           }  //if PECHV
        }  //pin loop
        
        if (ev_ts->UserConfig.FX_BoardChan_Map[strtpin] == EVb_PECFXHV)
           FLUSH_BUFFER();
     }  //board loop
     //
     // Begin Code for Loading CTMU Calibration Factors
     //
     // Get board revisions, etc.
     char board_SN[TMU_Board_Count][TMU_bufSize];
     char board_rev[TMU_Board_Count][TMU_bufSize];
     char board_partNum[TMU_Board_Count][TMU_bufSize];
     char board_version[TMU_Board_Count][TMU_bufSize];
     bool installedTMU[TMU_Board_Count];
     
     EVm_InstalledTMUs(installedTMU);
     
     if (installedTMU[0] || installedTMU[1] || installedTMU[2] || installedTMU[3]) 
     {
        EVm_ReadBoardInfo(board_SN, board_rev, board_partNum, board_version);

        VFile  cal(512, "TimeCal::CTMU_Calibration", TRUE);
        TMU_CalValues ctmuCalFactors;
        if (cal.fileopen("CTMU", 1, "r")) 
        {
           ctmuCalFactors.ascii_read(cal.file);
           //
           // Check to see that the Serial Numbers match
           for (int tmuBoard = 0; tmuBoard < TMU_Board_Count; tmuBoard++)
           {
               if (installedTMU[tmuBoard] && strncmp (board_SN[tmuBoard], ctmuCalFactors.board_SN[tmuBoard], TMU_bufSize))
                  printf("***WARNING*** system_reset -- TMU S/N %s for crate%d does not match TMU S/N %s stored in TMU calibration file!\n",
                         board_SN[tmuBoard], tmuBoard, ctmuCalFactors.board_SN[tmuBoard]);
           }
           // Pass calibration values into the TMU Driver
           EVm_LoadTMUCalFactors(&ctmuCalFactors);
           cal.fileclose();
        }
        else
           printf ("TMU found, but TMU calibration file not present\n");
     }
     else
        TR_DEBUG0(STD_CAL, BIT_0, FALSE, "CTMU Not Found. CTMU Calibration Factors not loaded.");
       
     //End Code for Loading CTMU Calibration Factors

     if (fname == NULL) {			// fix WFCapture offsets upon load of standard timing
	float rise_dummy = 0.0, fall_dummy = 0.0;
        //	(void) ev_capture_cal(-2, 0, rise_dummy, fall_dummy); // PAR UDIG - replace this with a call to code in the new driver
     }


     return retval;
}  //evK_load_timing_cal


//evK_load_default_vco
//This function is similar to evK_load_timing_cal, but loads only the analog
//module VCO value for the FX digital family.  It's intended specifically for
//use by evK_load_default_cal, where no cal file is available.
//
static int evK_load_default_vco (int32 head)
{
    TR_DEBUG0(STD_CAL, BIT_0, FALSE, "Enter -- evK_load_default_vco");

    int retval = 0;
    int32 pinnum=0;
    int32 strtpin=0, stppin=0;
    //boolean brdvalid=0;

    /*boolean samepec[EVc_MAX_GROUPS];
    {
      for (int pecbd = 0; pecbd < EVc_MAX_GROUPS; pecbd++)
         samepec[pecbd] = FALSE;
    }*/

    int32 tempVCO = 0;
    for (int pecbd = 0; pecbd < EVc_MAX_GROUPS; pecbd++)
    {
        strtpin = pecbd * 16;
        stppin = strtpin + 16;
        int instBd = ((pecbd > 31) && (ev_ts->UserConfig.FX_BoardChan_Map[strtpin] == EVb_PECFX2)) ? pecbd - 32 : pecbd;
        //brdvalid = samepec[instBd];

        if (ev_ts->UserConfig.FX_BoardChan_Map[strtpin] == EVb_BD_NOT_INSTALLED)
          continue;

        //Write control PATI VCO value
        {
            tempVCO = 0xA;
            TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d VCO_CT = 0x%X (Default value)", strtpin, tempVCO);
        }
        FILL_BUFFER(VXAMVCO16, ~strtpin, tempVCO);

        //Write channel PATI VCO values
        for (pinnum = strtpin; pinnum < stppin; pinnum += 4)
        {
         {
            tempVCO = 0xA;
            TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d VCO = 0x%X (Default value)", pinnum, tempVCO);
         }
         FILL_BUFFER(VXAMVCO4, ~pinnum, tempVCO);
        }  //Pin loop

        FLUSH_BUFFER();
    }  //board loop

    return retval;
}  //evK_load_default_vco

static int evK_load_levels_cal (int32 head)
{
//check status of calfiles and set flag
   char buff[256];
   char filenm[256];
   struct stat buff1;
   struct stat buff2;
   boolean newfilefound = FALSE;
   write_int(SWCALMODE, 0x3);

   snprintf(filenm, 256, EVk_cal_levels_name);
   snprintf (buff, 256, "%s/%s",getenv(EVk_cal_path), EVk_cal_levels_name);
   
   if( !stat(buff, &buff2) ) {//look for new calfile
      //new calfile found
      newfilefound = TRUE;
   }
   
    snprintf (buff, 256, "%s/%s",getenv(EVk_cal_path), EVk_dcl_ppmu_name);

 
   if( !stat(buff, &buff1) ) { //found old calfile
      if( newfilefound ){ //do comparison
         if( buff2.st_mtime < buff1.st_mtime ){//old calfile is newer
            sprintf(filenm, EVk_dcl_ppmu_name); 
            write_int(SWCALMODE, 0x2);
         }
      }else{ //use old calfile
         sprintf(filenm, EVk_dcl_ppmu_name); 
         write_int(SWCALMODE, 0x2);
      }
   }
   
    int retval = 0;
    evC_LevelsCalFile CalFile (head + 1);
    if (CalFile.OpenForRead (EV_NS(filenm), NULL)) {
    	EVk_levels_cal_t CalData[MAX_TESTER_PINS_ARRAYSIZE];
	init_levels_array (CalData, MAX_TESTER_PINS_ARRAYSIZE); // this initializes the array, use MAX_TESTER_PINS_ARRAYSIZE

	int NumPins = CalFile.LoadData (CalData, MAX_TESTER_PINS);
	for (int ii = 0; ii < NumPins; ii++)
	    evK_load_std_cal (EVk_LEVELS_KEY, ii, &CalData[ii], sizeof (EVk_levels_cal_t), head);
	retval = 1;
    }
    return retval;
}

static int evK_load_levels_cal (int32 head, EVk_levels_cal_t *CalData, evK_std_cal_indexes key = EVk_LEVELS_KEY, boolean autoselect = TRUE)
{
//check status of calfiles and set flag
   char buff[256];
   char filenm[256];
   struct stat buff1;
   struct stat buff2;
   
   if (autoselect){
      boolean newfilefound = FALSE;
      write_int(SWCALMODE, 0x3);
      
      snprintf(filenm, 256, EVk_cal_levels_name);
      sprintf (buff, "%s/%s",getenv(EVk_cal_path), EVk_cal_levels_name);
      
      if( !stat(buff, &buff2) ) {//look for new calfile
         //new calfile found
         newfilefound = TRUE;
      }
      
      snprintf (buff, 256, "%s/%s",getenv(EVk_cal_path), EVk_dcl_ppmu_name);
      if( !stat(buff, &buff1) ) { //found old calfile
         if( newfilefound ){ //do comparison
            if( buff2.st_mtime < buff1.st_mtime ){//old calfile is newer
               sprintf(filenm, EVk_dcl_ppmu_name); 
               write_int(SWCALMODE, 0x2);
            }
         }else{ //use old calfile
            sprintf(filenm, EVk_dcl_ppmu_name); 
            write_int(SWCALMODE, 0x2);
         }
      }
   }else{
      switch (key) {
         case EVk_LEVELS_KEY:
            write_int(SWCALMODE, 0x3);
            sprintf(filenm, EVk_cal_levels_name);
         break;
         case EVk_DCL_PPMU_KEY:
            write_int(SWCALMODE, 0x2);
            sprintf(filenm, EVk_dcl_ppmu_name); 
         break;  
         default:
         break;
      }
   }
   
   
    int retval = 0;
    init_levels_array (CalData, MAX_TESTER_PINS_ARRAYSIZE); // this initializes the array, use MAX_TESTER_PINS_ARRAYSIZE

    evC_LevelsCalFile CalFile (head + 1);
    if (CalFile.OpenForRead (EV_NS(filenm), NULL)) {
	int NumPins = CalFile.LoadData (CalData, MAX_TESTER_PINS);
	retval = 1;
    }
    return retval;
}

static int evK_save_levels_cal (int head, EVk_levels_cal_t *CalData, int NumPins, const char *fname = EVk_cal_levels_name)
{
    char buff[256];
    snprintf (buff, 256, "%s/%s", getenv(EVk_cal_path), fname);
    int retval = 1;
    evC_LevelsCalFile CalFile (head + 1);
    TenDeepBackUp(buff);  // saves the backup files
    retval = CalFile.OpenForWrite (fname, NULL);
    if (retval) {
	CalFile.SaveData (CalData, NumPins);
    }
    return retval;
}
#define HSIO_INST_PIN_QTY 32
static int evK_load_hsio_cal (bool file )
{
    UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();
    extern int UTL_GetFirstHsioResource ();
    extern int UTL_GetLastHsioResource ();
	int lastChn = UTL_GetLastHsioResource ();

    for (int tcn = UTL_GetFirstHsioResource () ; tcn <= lastChn; tcn += HSIO_INST_PIN_QTY)
		{
                HsioBoardCalData cal;
                if (file)
                    cal.setRegisters(tcn);
                else
                    cal.defaultRegisters(tcn);
        }
    return TRUE;
}
int evK_diskload_std_cal( evK_std_cal_indexes key, int32 head, const char *fname )
{
    int retval = 0;
    switch (key) {
	case EVk_LEVELS_KEY:
	case EVk_DCL_PPMU_KEY:
	    retval = evK_load_levels_cal (head);
	    break;
	case EVk_TIMING_KEY:
	    retval = evK_load_timing_cal (head, fname);
	    break;
    case EVk_HSIO_KEY: 
        retval = evK_load_hsio_cal (true);
        break;
	default:
	    break;
    }
    return retval;
}


/* ***************************************************************************** */
/* load standard calfile from disk to caller-allocated cal_struct_array ******** */


int evK_diskloadinit_std_cal( evK_std_cal_indexes key, cal_base_class *cal_array, int32 head, boolean autoselect)
{
    int retval = 0;
    switch (key) {
	case EVk_LEVELS_KEY:
	case EVk_DCL_PPMU_KEY:
	    retval = evK_load_levels_cal (head, (EVk_levels_cal_t *) cal_array, key, autoselect);
	    break;
	case EVk_TIMING_KEY:
	    break;
	default:
	    break;
    }
    return retval;
}


/* ***************************************************************************** */
/* load default caltable structure array to tpa memory ************************* */

void evK_load_default_cal( evK_std_cal_indexes key, int32 head )
{
   int16 num_elements = ct_info[(int)key].elements;
   evK_caltable_ptrs ct_pointers;
   cal_base_class *cal_array;
   int size = ct_info[ key ].size;

   ct_pointers = evK_set_ptrs( NULL, key, head ); //Allocate new data structure
   cal_array = ct_pointers.caltable;

   init_array(cal_array, key);

   TR_DEBUG0(STD_CAL, BIT_1, FALSE, "Enter -- evK_load_default_cal RTLS");

   if (cal_array != NULL)
   {
      TR_DEBUG1(STD_CAL, BIT_26, FALSE, "evK_load_default_cal -- key = %3d ",int(key));
      for (int ii = 0; ii < num_elements; ii++) {
	 evK_load_std_cal( key, ii, cal_array, size, head );
	 cal_array = (cal_base_class *)cal_array + size;
      }
   }
    if ( EVk_TIMING_KEY == key) 
        evK_load_default_vco(head);

    if ( EVk_HSIO_KEY == key) 
        evK_load_hsio_cal (false);
   TR_DEBUG0(STD_CAL, BIT_1, FALSE, "Exit -- evK_load_default_cal RTLS");
}


/* ***************************************************************************** */
/* load standard levels caltable structure array to tpa memory ***************** */

void evK_load_caltable( evK_std_cal_indexes key, cal_base_class *caltable, int32 size, int16 num_elements, int32 head )
{
   switch (key) {
      case EVk_LEVELS_KEY:
         write_int(SWCALMODE, 0x3);
      break;
      case EVk_DCL_PPMU_KEY:
         write_int(SWCALMODE, 0x2);    
      break;
      case EVk_TIMING_KEY:
      break;
      default:
      break;
   }
   
    cal_base_class *cal_array = caltable;
    // printf("evK_load_caltable with key: %d\n", key);

    TR_DEBUG0(STD_CAL, BIT_1, FALSE, "Enter -- evK_load_caltable RTLS");
    if (cal_array != NULL)
    {
        TR_DEBUG1(STD_CAL, BIT_26, FALSE, "evK_load_caltable -- key = %3d ",int(key));
        //  printf("key = %3d \n",int(key));
        for (int ii = 0; ii < num_elements; ii++) {
            evK_load_std_cal( key, ii, cal_array, size, head );
            cal_array = (cal_base_class *)cal_array + size;
        }
    }
    TR_DEBUG0(STD_CAL, BIT_1, FALSE, "Exit -- evK_load_caltable RTLS");
}

/* ***************************************************************************** */
/* save standard levels calfile to disk from caltable at pointer    ************ */

int evK_save_std_cal( evK_std_cal_indexes key, cal_base_class *caltable, int32 head )  //support old interface.
{
    return(evK_save_std_cal(key, caltable, head, NULL));
}

int evK_save_std_cal( evK_std_cal_indexes key, cal_base_class *caltable, int32 head, char * )
{
    int retval = 0;
    switch (key) {
	case EVk_LEVELS_KEY:
	    retval = evK_save_levels_cal (head, (EVk_levels_cal_t *) caltable, MAX_TESTER_PINS);
	    break;
	case EVk_DCL_PPMU_KEY:
	    retval = evK_save_levels_cal (head, (EVk_levels_cal_t *) caltable, MAX_TESTER_PINS, EVk_dcl_ppmu_name);
	    break;
	case EVk_TIMING_KEY:
	    break;
	default:
	    break;
    }
    return retval;
}

void init_array( cal_base_class *cal_array, evK_std_cal_indexes key)
{
  int16 num_elements = ct_info[(int)key].elements;

  switch(key) {
    case EVk_ADCU_KEY	: init_adcu_array ( cal_array, num_elements); 
                          break;

    case EVk_CPMU_KEY	: init_cpmu_array ( cal_array, num_elements);
                          break;

    case EVk_DUTP_KEY	: init_dutp_array ( cal_array, num_elements);
                          break;

    case EVk_DCL_PPMU_KEY :
    case EVk_LEVELS_KEY : init_levels_array ( cal_array, num_elements);
                          break;

    case EVk_FSU_KEY	: init_fsu_array ( cal_array, num_elements);
                          break;

    case EVk_TIMING_KEY : init_timing_array ( cal_array, num_elements);
      break;

    case EVk_ASPUHR_KEY : break;

    case EVk_LEVELS2_KEY : break;

    case EVk_MAX_KEY	: break;
  };
}

void init_adcu_array (cal_base_class *cal_array, int size)
{
  int ii, jj;
  EVk_ad_cal_t *adcu_array = (EVk_ad_cal_t *)cal_array;
  
  for (ii=0; ii<size; ii++) {
      for (jj=0; jj<5; jj++) {
	  adcu_array->meas_v[jj].gain   = 1.0;
	  adcu_array->meas_v[jj].offset = 0.0;
      };
      for (jj=0; jj<5; jj++)
	  adcu_array->meas_v_cmr[jj] = 0.0;
      adcu_array->resistors[0] = 10.0;
      adcu_array->resistors[1] = 100.0;
      adcu_array->resistors[2] = 1000.0;
      adcu_array->resistors[3] = 10000.0;
      adcu_array->resistors[4] = 100000.0;
      adcu_array->resistors[5] = 1000000.0;
      adcu_array->resistors[6] = 10000000.0;
      adcu_array->resistors[7] = 100000000.0;
      adcu_array++;
  };
}

void init_cpmu_array (cal_base_class *cal_array, int size)
{
  int ii, jj;
  EVk_vi_cal_t *cpmu_array = (EVk_vi_cal_t *)cal_array;
  
  for (ii=0; ii<size; ii++) {
      for (jj=0; jj<5; jj++) {
	  cpmu_array->force_v[jj].gain   = 1.0;
	  cpmu_array->force_v[jj].offset = 0.0;
      };
      for (jj=0; jj<11; jj++) {
	  cpmu_array->force_c[jj].gain   = 1.0;
	  cpmu_array->force_c[jj].offset = 0.0;
      };
      for (jj=0; jj<5; jj++) {
	  cpmu_array->measure_v[jj].gain   = 1.0;
	  cpmu_array->measure_v[jj].offset = 0.0;
      };
      for (jj=0; jj<11; jj++) {
	  cpmu_array->measure_c[jj].gain   = 1.0;
	  cpmu_array->measure_c[jj].offset = 0.0;
      };
      for (jj=0; jj<2; jj++) {
	  cpmu_array->v_clamp[jj].gain   = 1.0;
	  cpmu_array->v_clamp[jj].offset = 0.0;
      };
      for (jj=0; jj<2; jj++) {
	  cpmu_array->c_clamp[jj].gain   = 1.0;
	  cpmu_array->c_clamp[jj].offset = 0.0;
      };
      cpmu_array++;
  };
}

void init_dutp_array (cal_base_class *cal_array, int size)
{
  int ii, jj;
  EVk_ps_cal_t *dutp_array = (EVk_ps_cal_t *)cal_array;
  
  for (ii=0; ii<size; ii++) {
      dutp_array->force_v.gain   = 1.0;
      dutp_array->force_v.offset = 0.0;
      dutp_array->c_clamp.gain   = 1.0;
      dutp_array->c_clamp.offset = 0.0;
      for (jj=0; jj<9; jj++) {
	  dutp_array->i_meas_static[jj].gain   = 1.0;
	  dutp_array->i_meas_static[jj].offset = 0.0;
      };
      for (jj=0; jj<9; jj++) {
	  dutp_array->i_meas_dynamic[jj].gain   = 1.0;
	  dutp_array->i_meas_dynamic[jj].offset = 0.0;
      };
      for (jj=0; jj<2; jj++) {
	  dutp_array->cal_resistor[jj].gain   = 1.0;
	  dutp_array->cal_resistor[jj].offset = 6.0*jj + 2.0;
      };      
      dutp_array++;
  };
}

void init_levels_array (cal_base_class *cal_array, int size)
{
  EVk_levels_cal_t *levels_array = (EVk_levels_cal_t *)cal_array;
    
  for (int ii=0; ii<size; ii++) {
    levels_array->Valid       =  0;	/* 0 if cal is bad, 1 if good */
    levels_array->dvl.gain    =  1.0;
    levels_array->dvl.offset  =  0.0;
    levels_array->dvh.gain    =  1.0;
    levels_array->dvh.offset  =  0.0;

    levels_array->cvl.gain    =  1.0;
    levels_array->cvl.offset  =  0.0;
    levels_array->cvh.gain    =  1.0;
    levels_array->cvh.offset  =  0.0;
    levels_array->attnGain.gain   =  1.0;
    levels_array->attnGain.offset =  0.0;  //Not used but init anyway.

    levels_array->isrc.gain   =  1.0;
    levels_array->isrc.offset =  0.0;
    levels_array->isnk.gain   =  1.0;
    levels_array->isnk.offset =  0.0;
    levels_array->isrc_hi.gain   =  1.0;
    levels_array->isrc_hi.offset =  0.0;
    levels_array->isnk_hi.gain   =  1.0;
    levels_array->isnk_hi.offset =  0.0;
    levels_array->pglMult =0;

    levels_array->ref.gain   =  1.0;
    levels_array->ref.offset =  0.0;
    levels_array->slew_dvl.gain   =  1.0;
    levels_array->slew_dvl.offset =  0.0;
    levels_array->slew_dvh.gain   =  1.0;
    levels_array->slew_dvh.offset =  0.0;
    levels_array->lvl.gain   =  1.0;
    levels_array->lvl.offset =  0.0;
    levels_array->lvsl.gain   =  1.0;
    levels_array->lvsl.offset =  0.0;
    levels_array->lvh.gain   =  1.0;
    levels_array->lvh.offset =  0.0;
    levels_array->lvsh.gain   =  1.0;
    levels_array->lvsh.offset =  0.0;
    levels_array->lvv.gain   =  1.0;
    levels_array->lvv.offset =  0.0;
    levels_array->lvsv.gain   =  1.0;
    levels_array->lvsv.offset =  0.0;
    levels_array->lvs.gain   =  1.0;
    levels_array->lvs.offset =  0.0;

    //Diff compare
    levels_array->diffl.gain   =  1.0;
    levels_array->diffl.offset =  0.0;
    levels_array->diffh.gain   =  1.0;
    levels_array->diffh.offset =  0.0;

    levels_array->vref.gain     =  1.0;
    levels_array->vref.offset   =  0.0;
    levels_array->vrefL.gain    =  1.0;
    levels_array->vrefL.offset  =  0.0;
    levels_array->vrefH.gain    =  1.0;
    levels_array->vrefH.offset  =  0.0;
    levels_array->vtrm.offset   =  0.0;
    levels_array->vtrm.gain     =  1.0;
    levels_array->vtrmHV.offset =  0.0;
    levels_array->vtrmHV.gain   =  1.0;
    levels_array->vtt.offset  =  0.0;
    levels_array->vtt.gain    =  1.0;

    levels_array->tcl.gain    =  1.0;
    levels_array->tcl.offset  =  0.0;
    levels_array->tch.gain    =  1.0;
    levels_array->tch.offset  =  0.0;

    //Initialize PPMU factors
    levels_array->ppmufv.gain    =  1.0;
    levels_array->ppmufv.offset  =  0.0;

    for (int jj = 0; jj < EV_PEPPMUFI_MAX_INDEX; jj++) {
       levels_array->ppmufi[jj].gain =  1.0;
       levels_array->ppmufi[jj].offset  =  0.0;
    }	
    for (int zz = 0; zz < EV_PEPMEM_MAX_INDEX; zz++) {
    	levels_array->ppmum[zz].gain    =  1.0;
    	levels_array->ppmum[zz].offset  =  0.0;
    }
    for (int kk = 0; kk < EV_PEPPMUFI_MAX_INDEX; kk++) {
       levels_array->ppmucm[kk].offset  =  0.0;
    }	
    levels_array->ppch.gain    =  1.0;
    levels_array->ppch.offset  =  0.0;
    levels_array->ppcl.gain    =  1.0;
    levels_array->ppcl.offset  =  0.0;

    //Initialize cal resistor values
    levels_array->calR1.offset =  1.0e6;
    levels_array->calR2.offset =  1.0e5;
    levels_array->calR3.offset =  1.0e4;
    levels_array->calR4.offset =  1.0e3;
    if(( ev_ts->UserConfig.FX_BoardChan_Map[ii] == EVb_PECHS ) || ( ev_ts->UserConfig.FX_BoardChan_Map[ii] == EVb_PECFX2 ))  levels_array->calR5.offset = 61.9;
    else if( ev_ts->UserConfig.FX_BoardChan_Map[ii] == EVb_PECFXHV )  levels_array->calR5.offset = 80.6;
    else  levels_array->calR5.offset = 80.6;

    //Initialize PECHV DAC gains and offsets
    for (int segCnt = 0; segCnt < evR_MAX_DAC_SEGMENTS; segCnt++)
    {
       levels_array->GainDAC[segCnt].gain = 1.0;
       levels_array->GainDAC[segCnt].offset = 0.0;
       levels_array->OffsDAC[segCnt].gain = 1.0;
       levels_array->OffsDAC[segCnt].offset = 0.0;
    }

    //Initialize PECHV DAC cal bits
    levels_array->DAC_Bits = 0x0;

    levels_array++;
  }  //size loop
}

void init_fsu_array (cal_base_class *cal_array, int size)
{
    int ii, jj;
    EVk_fsu_cal_t *fsu_array = (EVk_fsu_cal_t *)cal_array;
    
    for (ii=0; ii<size; ii++) {
	for (jj=0; jj<16; jj++) {
	    fsu_array->force_v[jj].gain   = 1.0;
	    fsu_array->force_v[jj].offset = 0.0;
	};
	for (jj=0; jj<7; jj++) {
	    fsu_array->force_c[jj].gain   = 1.0;
	    fsu_array->force_c[jj].offset = 0.0;
	};
	for (jj=0; jj<4; jj++) {
	    fsu_array->measure_v[jj].gain   = 1.0;
	    fsu_array->measure_v[jj].offset = 0.0;
	};
	for (jj=0; jj<7; jj++) {
	    fsu_array->measure_c[jj].gain   = 1.0;
	    fsu_array->measure_c[jj].offset = 0.0;
	};
	for (jj=0; jj<2; jj++) {
	    fsu_array->v_clamp[jj].gain   = 1.0;
	    fsu_array->v_clamp[jj].offset = 0.0;
	};
        fsu_array++;
    };
}

void init_timing_array (cal_base_class *cal_array, int size)
{
    EVk_timing_full_cal_t *timing_array	= (EVk_timing_full_cal_t *)cal_array;
    
    tr_float_t local_HalfCalLSB = 4.8828125e-12;

    tr_float_t default_drive_cal   = -(CAL_MARKER_OFFSET + local_HalfCalLSB);
    tr_float_t default_compare_cal = -(55e-9) + default_drive_cal;
    
    for ( int i = 0; i < size; i++ )
    {
        int32 eventnum;


        for (eventnum = 0; eventnum < EVc_MAX_DRIVE_DATA_INDEX; eventnum++)
        {
           timing_array->t1_cal[eventnum] = local_HalfCalLSB;
           timing_array->t2_cal[eventnum] = local_HalfCalLSB;
           timing_array->t3_cal[eventnum] = local_HalfCalLSB;
           timing_array->t4_cal[eventnum] = local_HalfCalLSB;
        }

        for (eventnum = 0; eventnum < EVc_MAX_CT1_DATA_INDEX; eventnum++)
           timing_array->ct1_cal[eventnum] = local_HalfCalLSB;

        for (eventnum = 0; eventnum < EVc_MAX_CT2_DATA_INDEX; eventnum++)
           timing_array->ct2_cal[eventnum] = local_HalfCalLSB;

        for (eventnum = 0; eventnum < EVc_MAX_CT1_DATA_INDEX; eventnum++)
           timing_array->ct3_cal[eventnum] = local_HalfCalLSB;

        for (eventnum = 0; eventnum < EVc_MAX_CT2_DATA_INDEX; eventnum++)
           timing_array->ct4_cal[eventnum] = local_HalfCalLSB;

        timing_array->wf_capt_cal_hi = local_HalfCalLSB;
        timing_array->wf_capt_cal_lo = local_HalfCalLSB;

        if (ev_ts->UserConfig.FX_BoardChan_Map[i] == EVb_PECFXHV)
           timing_array->rtd = 25.0e-9;
        else
           timing_array->rtd = 10.0e-9;

	timing_array++;
    }
}





