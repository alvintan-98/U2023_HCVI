 
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: VX4_ev_load_std_cal.cxx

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

***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <include/ltx_std.h>
#include <include/strlib.h>
#include <stdlib.h>

#if !defined(TESTER_STRUCT_H)
#include <tester_struct.h>
#endif

#if !defined(RTTS_STUBS_H)
#include <rtts_stubs.h>
#endif

#if !defined(PRIMITIVES_H)
#include <primitives.h>
#endif

#if !defined(STD_CAL_H)
#include <std_cal.h>
#endif

#if !defined(WTDTS2070_HXX)
#include <wtdts2070.hxx>
#endif

#if !defined(PACKET_H)
#include <packet.h>
#endif

#if !defined(TPA_H)
#include <tpa.h>
#endif

#if !defined(STATEMENT_ID)
#include <statement_id.h>
#endif

#if !defined(TESTPROG_HXX)
#include <TestProg.hxx>
#endif

#if !defined(EV_BUFF_HXX)
#include <EV_Buf.hxx>
#endif


#if !defined(VX4_TIMECAL_FILES_HXX)
#include <VX4_timecal_Files.hxx>
#endif


#if !defined(UTILITY_MACRO_H)
#include <utility_macros.h>  //For TR_SECURITY_CODE
#endif


#if !defined(RTUS_STUBS_H)
#include <rtus_stubs.h>  //For ev_name_to_reg_name
#endif

#if !defined(TESTHEADSETUP_HXX)
#include <TestHeadSetup.hxx>
#endif
#include <signal.h>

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
void init_levelsMP_array (cal_base_class *cal_array, int size);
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
  {sizeof(EVk_levels_cal_t), 	    PINS_PER_TPA * MAX_TPA, EVk_cal_levels_name,		1},   // LEVELS key
  {sizeof(EVk_timing_full_cal_t),   PINS_PER_TPA * MAX_TPA, EVk_cal_timing_name,		1},   // TIMING key
  {sizeof(EVk_timing_cal_farm_t),   EVc_MAX_GROUPS,         EVk_cal_timing_name,                1},   // FARMNT key
  {sizeof(EVk_timing_cal_tsint_t),  EVc_MAX_TSINTS,         EVk_cal_timing_name,	        1},   // TSINT  key
  {sizeof(EVk_levels_cal_m), 	    PINS_PER_TPA * MAX_TPA, EVk_cal_levelsMP_name,		1},   // LEVELS Multipoint key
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
          if( elements > 0 )
          {
            ct_ptrs.caltable = new EVk_levels_cal_t[elements];
            memset( ct_ptrs.caltable, 0, sizeof( EVk_levels_cal_t ) * elements );
          }
          break;
          case EVk_LEVELSMP_KEY:
          if( elements > 0 )
          {
            ct_ptrs.caltable = new EVk_levels_cal_m[elements];
            memset( ct_ptrs.caltable, 0, sizeof( EVk_levels_cal_m ) * elements );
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
	  case EVk_LEVELSMP_KEY:
	  case EVk_LEVELS2_KEY:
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
   strcpy(bak_path,getenv("CALFILES"));

   FILE * deep_ptr;
   for(int ii = 10; ii>=0; ii--) 
   {
      switch(ii)
      {
         case 10:
         sprintf(buff, "%s/%s.bak.%d", bak_path, leafname(file), ii);
         sprintf(buf, "rm -f %s/%s.bak.10",bak_path, leafname(file));  //just delete it
         break;

         case 0:
         sprintf(buff, "%s", file);
         sprintf(buf, "cp -pf %s %s/%s.bak.1",file ,bak_path,leafname(file)); //copy it in needs to be there in Sol's file      
         break;

         default:     //move the lower to the higher
         sprintf(buff, "%s/%s.bak.%d", bak_path, leafname(file), ii);
         sprintf(buf, "mv -f %s/%s.bak.%d %s/%s.bak.%d",bak_path, leafname(file), ii,bak_path,leafname(file), ii+1);       
         break;	

      }

      if ((deep_ptr = fopen(buff, "r")) != NULL)
      {
         fclose(deep_ptr);
         
         system( buf ); // run command

      }
   }  //Version Loop
}  //TenDeepBackUp


static boolean gto_Board(int32 inchan)
{
   if ((ev_ts->UserConfig.GetPECType(0, inchan) == EVb_PECVX_GTO) ||
       (ev_ts->UserConfig.GetPECType(0, inchan) == EVb_PECVX_GTO_PIN) ||
       (ev_ts->UserConfig.GetPECType(0, inchan) == EVb_JPEC_GTO) ||
       (ev_ts->UserConfig.GetPECType(0, inchan) == EVb_JPEC_GTO_PIN))
      return(TRUE);

   return(FALSE);
}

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

     EVc_TCal_SystemInfo *SysInfo = new EVc_TCal_SystemInfo;  // Instantiate system information file class (for serial numbers)
     EVc_TCal_FocusInfo *FocInfo = new EVc_TCal_FocusInfo;    // Instantiate focus information file class

     int err, ii;
     int *errptr = &err;
     boolean fileOK = TRUE;
     boolean SysFileOK = TRUE;
     int32 pinnum;
     int32 tempdat, strtpin, stppin;
     boolean brdvalid;
     EVk_timing_full_cal_t *timecal_index;

     // Check to see if this is a CX tester
     if (tr_sp->cx_tester)
     {
         DeletePtrs();
         delete SysInfo;
         delete FocInfo;
         return(TRUE);
     }
        
     num_elements = ct_info[ EVk_TIMING_KEY ].elements;
     size = ct_info[ EVk_TIMING_KEY ].size;
     ct_pointers = evK_set_ptrs( NULL, EVk_TIMING_KEY, head );  //Allocate new timing data structure
     cal_array = ct_pointers.caltable;
     load_elements = farm_elements = tsint_elements = 0;

     if (fname != NULL)
        FocInfo->CalName(fname);
     else
        FocInfo->CalName("timing");  //The _thx is apended by the ReadFocusFile function

     TR_DEBUG1(STD_CAL, BIT_0, FALSE, "evK_diskload_std_cal -- timing file %s", EV_NS(FocInfo->CalName()));
     FocInfo->HeadNum(head + 1);

     if (!(tr_sp->hwp_to_hw) && (!(TR_DEBUG(STD_CAL, BIT_31, FALSE))))
     {
        DeletePtrs();
        delete SysInfo;
        delete FocInfo;
        return(TRUE);
     }

     boolean samepec[EVc_MAX_GROUPS];
     int32 pecbd;

     if (FocInfo->EVc_ReadFocusFile())  //Read file into structure.
     {
//        if (FocInfo->FileRev() != EVc_TIMECAL_FILE_REV)
//        {
//           printf("\n***ERROR*** evK_diskload_std_cal -- File %s/timing_th%d revision of %3.1f does not match expected revision of %3.1f\n", 
//                  EV_NS(getenv(EVk_cal_path)), head + 1, FocInfo->FileRev(), EVc_TIMECAL_FILE_REV);
//           retval = 1;
//           fileOK = FALSE;
//        }
//        else
        {
           timecal_index = (EVk_timing_full_cal_t *) cal_array;
           for (ii = 0; ii < num_elements; ii++)
           {
              FocInfo->EVc_StuffCalFactors(ii,  timecal_index);  //Stuff cal factors into timecal_index structure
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

           int32 tempPS;
           for (pecbd = 0; pecbd < EVc_MAX_GROUPS; pecbd++)
           {
              strtpin = pecbd * 16;
              stppin = strtpin + 16;
              brdvalid = samepec[pecbd];

              if ((ev_ts->GetUserBdStatus(PEXBID, ~0, pecbd) == INSTALLED) && !gto_Board(strtpin))
              {
                 for (pinnum = strtpin; pinnum < stppin; pinnum += 2)
                 {
                    tempPS = FocInfo->EVc_GetData(EVc_PS_Pin, pinnum);
                    TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d pin PS capture = 0x%X", pinnum, tempPS);
                    FILL_BUFFER(TGMODE, ~pinnum, tempPS | 0x20);
                 }
              }
           }
           FLUSH_BUFFER();
        }
     }
     else
     {
        if ((tr_sp->hwp_to_hw) || (TR_DEBUG(STD_CAL, BIT_26, FALSE)))
        {
           printf("\n***ERROR*** evK_diskload_std_cal -- Cannot open file %s/timing_th%d\n", EV_NS(getenv(EVk_cal_path)), head + 1);
           printf("Default values will be loaded\n\n");
        }
        init_array(cal_array, EVk_TIMING_KEY);
        load_elements = num_elements;
        retval = 1;
        fileOK = FALSE;
        int32 tempPS;
        evK_load_caltable( EVk_TIMING_KEY, cal_array, size, load_elements, head );  //Send per-pin cal info to TPA
        DeletePtrs();

        for (pecbd = 0; pecbd < EVc_MAX_GROUPS; pecbd++)
        {
           strtpin = pecbd * 16;
           stppin = strtpin + 16;
           brdvalid = samepec[pecbd];

           if ((ev_ts->GetUserBdStatus(PEXBID, ~0, pecbd) == INSTALLED) && !gto_Board(strtpin))
           {
              for (pinnum = strtpin; pinnum < stppin; pinnum += 2)
              {
                 tempPS = 0;
                 TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d Marker DLL = %d (Default value)", pinnum, tempPS);
                 FILL_BUFFER(TGMODE, ~pinnum, tempPS | 0x20);
              }
           }
        }
        FLUSH_BUFFER();
     }
//Add DNT code for PS Capture, DAC, and other loading here

     if (SysInfo->EVc_ReadInfoFile(1, EVf_SysReset))//Read file into structure.
     {
//Removed temporarily.  -mpb- 5/07/98
//        if (SysInfo->FileRev() != EVc_TIMECAL_FILE_REV)
//        {
//           printf("\n***ERROR*** evK_diskload_std_cal -- File %s/sys_cal_th1 revision of %3.1f does not match expected revision of %3.1f\n", 
//                  EV_NS(getenv(EVk_cal_path)), SysInfo->FileRev(), EVc_TIMECAL_FILE_REV);
//           SysFileOK = FALSE;
//        }
     }
     else
     {
        printf("\n***ERROR*** evK_diskload_std_cal -- Cannot open file %s/sys_cal_th1\n", EV_NS(getenv(EVk_cal_path)));
        printf("Default values will be loaded\n\n");
        SysFileOK = FALSE;
     }


     if (SysFileOK)
     {
        int32 channel = 0;
        for (pecbd = 0; pecbd < EVc_MAX_GROUPS; pecbd++)
        {
           channel = pecbd * 16;
           if (ev_ts->GetUserBdStatus(PEXBID, ~0, pecbd) == INSTALLED)
           {
              if (ev_ts->UserConfig.GetPECType(head, channel) == EVb_PECVX_GTO_PIN)
                 TR_DEBUG1(STD_CAL, BIT_15, FALSE, "Found PECVX_GTO_PIN for PEC %d", pecbd);
              else if (ev_ts->UserConfig.GetPECType(head, channel) == EVb_JPEC_GTO_PIN)
                 TR_DEBUG1(STD_CAL, BIT_15, FALSE, "Found JPEC_GTO_PIN for PEC %d", pecbd);
              else if (ev_ts->UserConfig.GetPECType(head, channel) == EVb_PECVX_GTO)
                 TR_DEBUG1(STD_CAL, BIT_15, FALSE, "Found PECVX_GTO for PEC %d", pecbd);
              else if (ev_ts->UserConfig.GetPECType(head, channel) == EVb_JPEC_GTO)
                 TR_DEBUG1(STD_CAL, BIT_15, FALSE, "Found JPEC_GTO for PEC %d", pecbd);
              else if (ev_ts->UserConfig.GetPECType(head, channel) == EVb_JPEC)
                 TR_DEBUG1(STD_CAL, BIT_15, FALSE, "Found JPEC for PEC %d", pecbd);
              else
                 TR_DEBUG1(STD_CAL, BIT_15, FALSE, "Found PECVX for PEC %d", pecbd);

              if (gto_Board(channel))
                 continue;

              tempdat = tr_sp->hwp_to_hw ? ev_ts->GetBdSerialNum(PEXBID, 0, pecbd) : PEXBID * 10000 + pecbd;

              if (tempdat == SysInfo->EVc_GetData(EVc_File_PEC_SN, pecbd))
                 samepec[pecbd] = TRUE;
              else
              {
                 strtpin = pecbd * 16;
                 stppin = strtpin + 15;
                 samepec[pecbd] = FALSE;
                 int slot = PinToTestHeadSlot(strtpin);

                 printf("***WARNING*** system_reset -- PECVX S/N 0x%X for pins %d - %d (slot %d) does not match PECVX S/N 0x%X stored in file!\n",
                        tempdat, strtpin, stppin, slot, SysInfo->EVc_GetData(EVc_File_PEC_SN, pecbd));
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
     
     int32 tempdll = 0;
     int32 tempibal = 0;
     int32 temppwadj = 0;
     int32 hw_baseline = ev_ts->UserConfig.GetBaseline();
     for (pecbd = 0; pecbd < EVc_MAX_GROUPS; pecbd++)
     {
        strtpin = pecbd * 16;
        stppin = strtpin + 16;
        brdvalid = samepec[pecbd];

        if ((ev_ts->GetUserBdStatus(PEXBID, ~0, pecbd) == INSTALLED) && !gto_Board(strtpin))
        {
           for (pinnum = strtpin; pinnum < stppin; pinnum++)
           {
              if ((SysFileOK) && brdvalid)
              {
                 tempdll = SysInfo->EVc_GetData(EVc_Span_DLL, pinnum);
                 TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d Marker DLL = 0x%X", pinnum, tempdll);
                 tempibal = SysInfo->EVc_GetData(EVc_PEIBal, pinnum);
                 TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d PEIBAL = 0x%X", pinnum, tempibal);

                 temppwadj = SysInfo->EVc_GetData(EVc_PEPWADJ, pinnum);
                 TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d PEPWADJ = 0x%X", pinnum, temppwadj);
              }
              else if (ev_ts->GetUserBdStatus(PEXBID, ~0, pinnum / 16) == INSTALLED)
              {
                 tempdll = 0;
                 TR_DEBUG1(STD_CAL, BIT_15, FALSE, "Channel %d Marker DLL = 0 (Default value)", pinnum);
                 tempibal = 0x8000;
                 TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d PEIBAL = 0x%X (Default value)", pinnum, tempibal);

                 temppwadj = 0x0;
                 TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d PEPWADJ = 0x%X (Default value)", pinnum, temppwadj);
              }

              FILL_BUFFER(TGMODE, ~pinnum, tempdll | 0x280);
              FILL_BUFFER(PEIBAL, ~pinnum, tempibal);
              FILL_BUFFER(PEPWADJ, ~pinnum, temppwadj << 10);

              int dacnum;
              for (dacnum = 0; dacnum < EVc_MARKER_DACS_PER_PIN; dacnum++)
              {
                 if ((SysFileOK) && brdvalid)
                 {
                    tempdat = SysInfo->EVc_GetDAC(EVc_Span_DAC, pinnum, dacnum);
                    TR_DEBUG3(STD_CAL, BIT_15, FALSE, "Channel %d Marker DAC #%d = 0x%X", pinnum, dacnum, SysInfo->EVc_GetDAC(EVc_Span_DAC, pinnum, dacnum));
                 }
                 else if (ev_ts->GetUserBdStatus(PEXBID, ~0, pinnum / 16) == INSTALLED)
                 {
                    tempdat = 0x40;
                    TR_DEBUG2(STD_CAL, BIT_15, FALSE, "Channel %d Marker DAC #%d = 0x40 (Default value)", pinnum, dacnum);
                 }

                 if (ev_ts->GetUserBdStatus(PEXBID, ~0, pinnum / 16) == INSTALLED)
                 {
                    tempdat |= (dacnum << 8) | 0x880;
                    TR_DEBUG3(STD_CAL, BIT_15, FALSE, "Channel %d Marker DAC #%d write value = 0x%X", pinnum, dacnum, tempdat);
                    FILL_BUFFER(FATGSPAN, ~pinnum, tempdat);
                 }
              }
           }  //Pin loop
        }

        FLUSH_BUFFER();

     }  //Farm board loop

     //Begin Code for Loading CTMU Calibration Factors
     int32 status;  //Dummy var ctmu
     
     if (ev_ts->TesterHWConfig.GetCTMUStatus()) {
            eVt_wtdts* EV_TMU_pointer = eVt_wtdts::allocateTmu();  //Get pointer to the global DTS measure box object.
            if (EV_TMU_pointer != NULL)
                status = EV_TMU_pointer->load_calfile_into_object(FALSE);
       }
     else
       TR_DEBUG0(STD_CAL, BIT_0, FALSE, "CTMU Not Found. CTMU Calibration Factors not loaded.");
       
     //End Code for Loading CTMU Calibration Factors


     delete SysInfo;
     delete FocInfo;
     return retval;
}  //evK_load_timing_cal

static int evK_load_levels_cal (int32 head)
{
//check status of calfiles and set flag
   char buff[256];
   char filenm[256];
   struct stat buff1;
   struct stat buff2;
   boolean newfilefound = FALSE;
   write_int(SWCALMODE, 0x3);
   
   sprintf(filenm, EVk_cal_levelsMP_name);
   sprintf (buff, "%s/%s_th%d",getenv(EVk_cal_path), EVk_cal_levelsMP_name, head+1);
   
   if( !stat(buff, &buff2) ) {//look for new calfile
      //new calfile found
      newfilefound = TRUE;
   }
   
   sprintf (buff, "%s/%s_th%d",getenv(EVk_cal_path), EVk_cal_levels_name, head+1);
   
   
   if( !stat(buff, &buff1) ) { //found old calfile
      if( newfilefound ){ //do comparison
         if( buff2.st_mtime < buff1.st_mtime ){//old calfile is newer
            sprintf(filenm, EVk_cal_levels_name); 
            write_int(SWCALMODE, 0x2);
         }
      }else{ //use old calfile
         sprintf(filenm, EVk_cal_levels_name); 
         write_int(SWCALMODE, 0x2);
      }
   }
   
//   initialize and load old calfactor data
   EVk_levels_cal_t *CalData = new EVk_levels_cal_t[MAX_TESTER_PINS_ARRAYSIZE]; 
   init_levels_array (CalData, MAX_TESTER_PINS_ARRAYSIZE); // this initializes the array, use MAX_TESTER_PINS_ARRAYSIZE
   for (int ii = 0; ii < MAX_TESTER_PINS_ARRAYSIZE; ii++)
      evK_load_std_cal (EVk_LEVELS_KEY, ii, &CalData[ii], sizeof (EVk_levels_cal_t), head);
   
   EVk_levels_cal_m *CalDataMP = new EVk_levels_cal_m[MAX_TESTER_PINS_ARRAYSIZE]; 
   init_levelsMP_array (CalDataMP, MAX_TESTER_PINS_ARRAYSIZE); // this initializes the array, use MAX_TESTER_PINS_ARRAYSIZE
   
   int retval = 0, NumPins = 0;
//    evC_LevelsCalFile CalFile (head + 1);
//    if (CalFile.OpenForRead (EV_NS(filenm), NULL)) {
//    	EVk_levels_cal_t CalData[MAX_TESTER_PINS_ARRAYSIZE];
//	init_levels_array (CalData, MAX_TESTER_PINS_ARRAYSIZE); // this initializes the array, use MAX_TESTER_PINS_ARRAYSIZE
   if( read_int(SWCALMODE) & 0x1 ){
      evC_LevelsCalFileMP CalFileMP (head + 1);
      if (CalFileMP.OpenForRead (EV_NS(filenm), NULL)) {
         NumPins = CalFileMP.LoadData (CalDataMP, MAX_TESTER_PINS);
         for (int ii = 0; ii < NumPins; ii++)
            evK_load_std_cal (EVk_LEVELSMP_KEY, ii, &CalDataMP[ii], sizeof (EVk_levels_cal_m), head);
         retval = 1;
      }else //set default cal factors
         for (int ii = 0; ii < MAX_TESTER_PINS_ARRAYSIZE; ii++)
            evK_load_std_cal (EVk_LEVELSMP_KEY, ii, &CalDataMP[ii], sizeof (EVk_levels_cal_m), head);

   }else{
      evC_LevelsCalFile CalFile (head + 1);
      if (CalFile.OpenForRead (EV_NS(filenm), NULL)) {
         NumPins = CalFile.LoadData (CalData, MAX_TESTER_PINS);
         for (int ii = 0; ii < NumPins; ii++)
            evK_load_std_cal (EVk_LEVELS_KEY, ii, &CalData[ii], sizeof (EVk_levels_cal_t), head);
         retval = 1;
      }		
   }
   delete [] CalData;
   delete [] CalDataMP;
   return retval;
}	
   
static int evK_load_levels_cal (int32 head, EVk_levels_cal_t *CalData)
{
   int retval = 0;
   init_levels_array (CalData, MAX_TESTER_PINS_ARRAYSIZE); // this initializes the array, use MAX_TESTER_PINS_ARRAYSIZE
   evC_LevelsCalFile CalFile (head + 1);
   if (CalFile.OpenForRead (EVk_cal_levels_name, NULL)) {
      int NumPins = CalFile.LoadData (CalData, MAX_TESTER_PINS);
      retval = 1;
   }else
      for (int ii = 0; ii < MAX_TESTER_PINS_ARRAYSIZE; ii++)
         evK_load_std_cal (EVk_LEVELS_KEY, ii, &CalData[ii], sizeof (EVk_levels_cal_t), head);
   
   return retval;
}

static int evK_load_levels_cal (int32 head, EVk_levels_cal_m *CalData)
{
   int retval = 0;
   write_int(SWCALMODE, 0x3);

   //initialize and load defaults for old calfactors
   EVk_levels_cal_t *CalDataOld = new  EVk_levels_cal_t[MAX_TESTER_PINS_ARRAYSIZE]; 
   init_levels_array (CalDataOld, MAX_TESTER_PINS_ARRAYSIZE); // this initializes the array, use MAX_TESTER_PINS_ARRAYSIZE
   for (int ii = 0; ii < MAX_TESTER_PINS_ARRAYSIZE; ii++)
      evK_load_std_cal (EVk_LEVELS_KEY, ii, &CalDataOld[ii], sizeof (EVk_levels_cal_t), head);

   init_levelsMP_array (CalData, MAX_TESTER_PINS_ARRAYSIZE); // this initializes the array, use MAX_TESTER_PINS_ARRAYSIZE
   evC_LevelsCalFileMP CalFile (head + 1);
   if (CalFile.OpenForRead (EVk_cal_levelsMP_name, NULL)) {
      int NumPins = CalFile.LoadData (CalData, MAX_TESTER_PINS);
      retval = 1;
   }else
      for (int ii = 0; ii < MAX_TESTER_PINS_ARRAYSIZE; ii++)
         evK_load_std_cal (EVk_LEVELSMP_KEY, ii, &CalData[ii], sizeof (EVk_levels_cal_m), head);

   delete [] CalDataOld;
   return retval;
}

static int evK_save_levels_cal (int head, EVk_levels_cal_t *CalData, int NumPins)
{
    char buff[256];
    sprintf (buff, "%s/%s_th%d",getenv(EVk_cal_path), EVk_cal_levels_name, head+1);
    int retval = 0;
    evC_LevelsCalFile CalFile (head + 1);
    TenDeepBackUp(buff);  // saves the backup files
    if (CalFile.OpenForWrite (EVk_cal_levels_name, NULL)) {
	CalFile.SaveData (CalData, NumPins);
    }
    return retval;
}

static int evK_save_levels_cal (int head, EVk_levels_cal_m *CalData, int NumPins)
{
    char buff[256];
    sprintf (buff, "%s/%s_th%d",getenv(EVk_cal_path), EVk_cal_levelsMP_name, head+1);
    int retval = 0;
    evC_LevelsCalFileMP CalFile (head + 1);
    TenDeepBackUp(buff);  // saves the backup files
    if (CalFile.OpenForWrite (EVk_cal_levelsMP_name, NULL)) {
	CalFile.SaveData (CalData, NumPins);
    }
    return retval;
}

int evK_diskload_std_cal( evK_std_cal_indexes key, int32 head, const char *fname )
{
    int retval = 0;
    switch (key) {
	case EVk_LEVELS_KEY:
	    retval = evK_load_levels_cal (head);
	    break;
	case EVk_LEVELSMP_KEY:
	    retval = evK_load_levels_cal (head);
	    break;
	case EVk_TIMING_KEY:
	    retval = evK_load_timing_cal (head, fname);
	    break;
	default:
	    break;
    }
    return retval;
}


/* ***************************************************************************** */
/* load standard calfile from disk to caller-allocated cal_struct_array ******** */


int evK_diskloadinit_std_cal( evK_std_cal_indexes key, cal_base_class *cal_array, int32 head )
{
    int retval = 0;
    switch (key) {
	case EVk_LEVELS_KEY:
	    retval = evK_load_levels_cal (head, (EVk_levels_cal_t *) cal_array);
	    break;
	case EVk_LEVELSMP_KEY:
	    retval = evK_load_levels_cal (head, (EVk_levels_cal_m *) cal_array);
	    break;
	case EVk_TIMING_KEY:
	    break;
	default:
	    break;
    }
    return retval;
}

/* ***************************************************************************** */
/* load standard levels caltable structure array to tpa memory ***************** */

void evK_load_caltable( evK_std_cal_indexes key, cal_base_class *caltable, int32 size, int16 num_elements, int32 head )
{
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
	case EVk_LEVELSMP_KEY:
	    retval = evK_save_levels_cal (head, (EVk_levels_cal_m *) caltable, MAX_TESTER_PINS);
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

    case EVk_LEVELS_KEY : init_levels_array ( cal_array, num_elements);
                          break;

    case EVk_LEVELSMP_KEY : init_levelsMP_array ( cal_array, num_elements);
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
    levels_array->dvh.gain    =  1.0;
    levels_array->dvh.offset  =  0.0;
    levels_array->dvl.gain    =  1.0;
    levels_array->dvl.offset  =  0.0;
    levels_array->cvh.gain    =  1.0;
    levels_array->cvh.offset  =  0.0;
    levels_array->cvl.gain    =  1.0;
    levels_array->cvl.offset  =  0.0;
    levels_array->ref.gain    =  1.0;
    levels_array->ref.offset  =  0.0;
    levels_array->isnk.gain   =  1.0;
    levels_array->isnk.offset =  0.0;
    levels_array->isrc.gain   =  1.0;
    levels_array->isrc.offset =  0.0;
    levels_array->isnk_hi.gain   =  1.0;
    levels_array->isnk_hi.offset =  0.0;
    levels_array->isrc_hi.gain   =  1.0;
    levels_array->isrc_hi.offset =  0.0;
    levels_array->tch.gain    =  1.0;
    levels_array->tch.offset  =  0.0;
    levels_array->tcl.gain    =  1.0;
    levels_array->tcl.offset  =  0.0;
    levels_array->slew_dvh.gain    =  1.0;
    levels_array->slew_dvh.offset  =  0.0;
    levels_array->slew_dvl.gain    =  1.0;
    levels_array->slew_dvl.offset  =  0.0;
    levels_array->lvh.gain         =  1.0;
    levels_array->lvh.offset       =  0.0;
    levels_array->lvl.gain         =  1.0;
    levels_array->lvl.offset       =  0.0;
    levels_array->lvv.gain         =  1.0;
    levels_array->lvv.offset       =  0.0;
    levels_array->lvs.gain         =  1.0;
    levels_array->lvs.offset       =  0.0;
    levels_array->lvsh.gain        =  1.0;
    levels_array->lvsh.offset      =  0.0;
    levels_array->lvsl.gain        =  1.0;
    levels_array->lvsl.offset      =  0.0;
    levels_array->lvsv.gain        =  1.0;
    levels_array->lvsv.offset      =  0.0;
    levels_array->diffh.gain       =  1.0;
    levels_array->diffh.offset     =  0.0;
    levels_array->diffl.gain       =  1.0;
    levels_array->diffl.offset     =  0.0;
    for (int zz = 0; zz < ev_pe_max_index; zz++) {
    	levels_array->ppmum[zz].gain    =  1.0;
    	levels_array->ppmum[zz].offset  =  0.0;
    }
    levels_array->diffh.gain    =  0.1;
    levels_array->diffh.offset  =  0.0;
    levels_array->diffl.gain    =  0.1;
    levels_array->diffl.offset  =  0.0;
    for (int jj = 0; jj < ev_pe_max_index; jj++) {
       levels_array->ppmucm[jj].offset  =  0.0;
    }	

    for (int kk = 0; kk < ev_peppmu_max_index; kk++) {
    	levels_array->ppmuf[kk].gain    =  1.0;
    	levels_array->ppmuf[kk].offset  =  0.0;
    }
    levels_array->vtt.gain    =  1.0;
    levels_array->vtt.offset  =  0.0;

    levels_array->ppch.gain    =  1.0;
    levels_array->ppch.offset  =  0.0;
    levels_array->ppcl.gain    =  1.0;
    levels_array->ppcl.offset  =  0.0;
    levels_array++;
  };
}

void init_levelsMP_array (cal_base_class *cal_array, int size)
{
  EVk_levels_cal_m *levels_array = (EVk_levels_cal_m *)cal_array;
    
  for (int ii=0; ii<size; ii++) {
    levels_array->Valid           =  0;	/* 0 if cal is bad, 1 if good */
    levels_array->dvh.cal_A       =  0.0;
    levels_array->dvh.cal_B       =  1.0;
    levels_array->dvh.cal_C       =  0.0;
    levels_array->dvl.cal_A       =  0.0;
    levels_array->dvl.cal_B       =  1.0;
    levels_array->dvl.cal_C       =  0.0;
    levels_array->cvh.cal_A       =  0.0;
    levels_array->cvh.cal_B       =  1.0;
    levels_array->cvh.cal_C       =  0.0;
    levels_array->cvl.cal_A       =  0.0;
    levels_array->cvl.cal_B       =  1.0;
    levels_array->cvl.cal_C       =  0.0;
    levels_array->ref.cal_A       =  0.0;
    levels_array->ref.cal_B       =  1.0;
    levels_array->ref.cal_C       =  0.0;
    levels_array->isnk.cal_A      =  0.0;
    levels_array->isnk.cal_B      =  1.0;
    levels_array->isnk.cal_C      =  0.0;
    levels_array->isrc.cal_A      =  0.0;
    levels_array->isrc.cal_B      =  1.0;
    levels_array->isrc.cal_C      =  0.0;
    levels_array->isnk_hi.cal_A   =  0.0;
    levels_array->isnk_hi.cal_B   =  1.0;
    levels_array->isnk_hi.cal_C   =  0.0;
    levels_array->isrc_hi.cal_A   =  0.0;
    levels_array->isrc_hi.cal_B   =  1.0;
    levels_array->isrc_hi.cal_C   =  0.0;
    levels_array->tch.cal_A       =  0.0;
    levels_array->tch.cal_B       =  1.0;
    levels_array->tch.cal_C       =  0.0;
    levels_array->tcl.cal_A       =  0.0;
    levels_array->tcl.cal_B       =  1.0;
    levels_array->tcl.cal_C       =  0.0;
    levels_array->slew_dvh.gain   =  1.0;
    levels_array->slew_dvh.offset =  0.0;
    levels_array->slew_dvl.gain   =  1.0;
    levels_array->slew_dvl.offset =  0.0;
    levels_array->lvh.gain        =  1.0;
    levels_array->lvh.offset      =  0.0;
    levels_array->lvl.gain        =  1.0;
    levels_array->lvl.offset      =  0.0;
    levels_array->lvv.gain        =  1.0;
    levels_array->lvv.offset      =  0.0;
    levels_array->lvs.cal_A       =  0.0;
    levels_array->lvs.cal_B       =  1.0;
    levels_array->lvs.cal_C       =  0.0;
    levels_array->lvsh.gain       =  1.0;
    levels_array->lvsh.offset     =  0.0;
    levels_array->lvsl.gain       =  1.0;
    levels_array->lvsl.offset     =  0.0;
    levels_array->lvsv.gain       =  1.0;
    levels_array->lvsv.offset     =  0.0;
    levels_array->diffh.gain      =  1.0;
    levels_array->diffh.offset    =  0.0;
    levels_array->diffl.gain      =  1.0;
    levels_array->diffl.offset    =  0.0;

    for (int zz = 0; zz < ev_pe_max_index; zz++) {
    	levels_array->ppmum[zz].gain    =  1.0;
    	levels_array->ppmum[zz].offset  =  0.0;
    }
    for (int jj = 0; jj < ev_pe_max_index; jj++) {
       levels_array->ppmucm[jj].offset  =  0.0;
    }	

    for (int kk = 0; kk < ev_peppmu_max_index; kk++) {
    	levels_array->ppmuf[kk].cal_A   =  0.0;
    	levels_array->ppmuf[kk].cal_B   =  1.0;
    	levels_array->ppmuf[kk].cal_C   =  0.0;
    }

    levels_array->vtt.cal_A       =  0.0;
    levels_array->vtt.cal_B       =  1.0;
    levels_array->vtt.cal_C       =  0.0;
    levels_array->ppch.cal_A      =  0.0;
    levels_array->ppch.cal_B      =  1.0;
    levels_array->ppch.cal_C      =  0.0;
    levels_array->ppcl.cal_A      =  0.0;
    levels_array->ppcl.cal_B      =  1.0;
    levels_array->ppcl.cal_C      =  0.0;
    levels_array++;
  };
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

        timing_array->ss_CompPathDiffH = 0.0;
        timing_array->ss_CompPathDiffL = 0.0;

        for (eventnum = 0; eventnum < EVc_NUM_SS_CLK_VALS; eventnum++)
        {
           timing_array->ss_InternalClkOff[eventnum] = 0.0;
           timing_array->ss_ExternalClkOff[eventnum] = 0.0;
        }

        for (eventnum = 0; eventnum < EVc_NUM_SS_VERN_BITS; eventnum++)
        {
           timing_array->ss_CompHighDlyCoarse[eventnum] = 0.0;
           timing_array->ss_CompHighDlyFine[eventnum] = 0.0;
           timing_array->ss_CompLowDlyCoarse[eventnum] = 0.0;
           timing_array->ss_CompLowDlyFine[eventnum] = 0.0;
           timing_array->ss_ClkDlyCoarse[eventnum] = 0.0;
           timing_array->ss_ClkDlyFine[eventnum] = 0.0;
        }

        timing_array->comp_reclock_RawMax = 0.0;
        timing_array->comp_reclock_Offset = 0.0;
        timing_array->drive_reclock_Offset = 0.0;
	timing_array++;
    }
}

void evK_load_default_cal( evK_std_cal_indexes key, int32 head ){ evK_diskload_std_cal( key, head ); }

