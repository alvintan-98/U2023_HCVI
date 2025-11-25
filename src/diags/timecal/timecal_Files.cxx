////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: timecal_Files..cxx
// Created: February 4, 2005
// Description:
//         This file contains the function definitions for the EVc_SystemInfo and EVc_FocusInfo classes.
// History:
//            050204  -mpb- Created from VX6 file.
//            050208  -mpb- SPR  97710  - Add FX1 VCO data.
//            051017  -mpb- SPR 104398  - Add TMU file.
//            070130  -mpb- SPR 112289  - Change max groups to 64.  Comment out VX5 code.
//            071130  -mpb- SPR 117649  - Add new cal member for drive delay to match drive rise/fall
//                                        in differential pairs.  Add board type info.
//
////////////////////////////////////////////////////////////////////////////////////

#include <sys/stat.h>

#if !defined(TIMECAL_FILES_HXX)
#include <timecal_Files.hxx>
#endif

#if !defined(VFILE_HXX)
#endif

#if !defined(TESTER_STRUCT_H)
#include <tester_struct.h>  //For ev_ts
#endif

#if !defined(RUNTIMEDATA_HXX)
#include <RunTimeData.hxx>  //For ev_RunTime
#endif

//There two seperate classes, EVc_TCal_FileInfo and EVc_TCal_BoardInfo, that
//used as bases to make the system info and focus calibration files.  Here is the
//definition from tcalfile_class.hxx:
//
//class EVc_SystemInfo : public EVc_TCal_FileInfo, public EVc_TCal_BoardInfo
//class EVc_FocusInfo : public EVc_TCal_FileInfo, public EVc_TCal_BoardInfo
//
//This allows the the EVc_SystemInfo and EVc_FocusInfo to not have duplicate functions
//and only define the more specialized accessor functions for the cal-type specific data.
//In other words, the EVc_SystemInfo class will have the time search values as oppsed
//to the EVc_FocusInfo class which will have the marker offsets.

/****************************************************************/
/****************************************************************/
/********************** Base Cal File Class *********************/
/****************************************************************/
/****************************************************************/

EVc_TCal_FileInfo::
EVc_TCal_FileInfo():
   date_time(TR_NO_INT),
   tester_type(TR_NO_INT),
   file_rev(EVc_TIMECAL_FILE_REV),
   min_search(999),
   max_lb_length(-999)
{
   memset(calname, (char)0, sizeof(calname));
}


int32 EVc_TCal_FileInfo::
EVc_GetFileInfo(EVc_TCalIntData datatype, int32 brdnum)
{
   switch (datatype)
   {
      case EVc_File_PEC_SN: return(BoardInfo.PEC_SN(brdnum));
      case EVc_PEC_Temp: return (int32)(BoardInfo.PEC_Temp(brdnum));
      case EVc_TMBD_SN: return(BoardInfo.TMBD_SN());
      case EVc_FACB_SN: return(BoardInfo.FACB_SN());
      case EVc_File_BoardType: return(BoardInfo.Board_Type(brdnum));
   }
   return 0;
}

void EVc_TCal_FileInfo::
EVc_StuffFileInfo(EVc_TCalIntData datatype, int32 brdnum, int32 inval)
{
   switch (datatype)
   {
      case EVc_File_PEC_SN: BoardInfo.PEC_SN(brdnum, inval);  break;
      case EVc_PEC_Temp: BoardInfo.PEC_Temp(brdnum, inval); break;
      case EVc_TMBD_SN: BoardInfo.TMBD_SN(inval); break;
      case EVc_FACB_SN: BoardInfo.FACB_SN(inval); break;
      case EVc_File_BoardType: BoardInfo.Board_Type(brdnum, (evC_board_types_t)inval); break;
   }
}


void EVc_TCal_FileInfo::
EVc_WriteFileHeader(VFile *pfile, evK_CalFileType ftype)
{
   tm t;
   fprintf(pfile->file,"/*------------------------------------------------------------------*/\n");
   switch(ftype)
   {
      case EVc_SysInfo:
      fprintf(pfile->file,"/* Fusion SYSTEM INFO FILE                                          */\n");
      break;
      case EVc_Diag_STD_Cal:
      fprintf(pfile->file,"/* Fusion DIAGNOSTIC CALIBRATION FILE                               */\n");
      break;
      case EVc_Diag_MUX_Cal:
      fprintf(pfile->file,"/* Fusion DIAGNOSTIC MUX CALIBRATION FILE                           */\n");
      break;
      case EVc_STD_Cal:
      fprintf(pfile->file,"/* Fusion STANDARD CALIBRATION FILE                                 */\n");
      break;
      case EVc_Focus_Cal:
      fprintf(pfile->file,"/* Fusion FOCUS CALIBRATION FILE                                    */\n");
      break;
      case EVc_FX_TMU_Cal:
      fprintf(pfile->file,"/* Fusion TMU CALIBRATION FILE                                     */\n");
      default:
      break;
   }
   char acb[32];
   fprintf(pfile->file,"/*------------------------------------------------------------------*/\n");
   fprintf(pfile->file,"/*****  Input file name: %s\n", EV_NS(pfile->name));
   fprintf(pfile->file,"/*------------------------------------------------------------------*/\n");
   fprintf(pfile->file,"/*****  BuildId: %s\n", EV_NS(ev_GetBuildId()));
   fprintf(pfile->file,"/*------------------------------------------------------------------*/\n");
   fprintf(pfile->file,"/*\n");
   fprintf(pfile->file,"/*             Creation Date\n");
   fprintf(pfile->file,"/*              %s",  EV_NS(asctime_r(localtime_r(DateTime(), &t), acb)));
   fprintf(pfile->file,"/*\n");
   fprintf(pfile->file,"/*             Tester Type\n");
   fprintf(pfile->file,"/*                 ");

   switch (FileTesterType())
   {
      case EVX_VX6:
      fprintf(pfile->file,"Fusion VX6\n"); 
      break;
      case EVX_FX1:
      fprintf(pfile->file,"Fusion FX1\n"); 
      break;
      default:
      fprintf(pfile->file,"Unknown tester type!\n");
      break;
   }

   fprintf(pfile->file,"/*\n");
   fprintf(pfile->file,"/*------------------------------------------------------------------*/\n\n");
   fprintf(pfile->file,"File Revision %3.1f\n\n", FileRev());
   fprintf(pfile->file,"Timestamp %ld\n\n", TimeStamp());
   fprintf(pfile->file,"TMBD S/N     0x%X\n",  EVc_GetFileInfo(EVc_TMBD_SN, 0));
   fprintf(pfile->file,"FACB S/N     0x%X\n\n",  EVc_GetFileInfo(EVc_FACB_SN, 0));
}  //void EVc_TCal_FileInfo::EVc_WriteFileHeader


static char *GetNextValidLine(FILE *InFile, char *iinline)
{
   char *line_ptr=NULL;
   while (line_ptr = fgets(iinline, 1024, InFile))
   {
      if ((iinline[0] =='B')   //Base Period Offset
          || (iinline[0] =='C')   //Channel header, CT values
          || (iinline[0] =='D')   //Declared Pin / Diff Pin Cal
          || (iinline[0] =='F')   //File / FARMNT PS Caputre Info
          || (iinline[0] =='M')   //Marker DAC values
          || (iinline[0] =='P')   //PS Capture data
          || (iinline[0] =='W')   //Waveform Capture Offset
          || (iinline[0] =='T')   //Time stamp, Drive search data
          || (iinline[0] =='R')   //Revision
          || (iinline[0] =='S')   //Serial number info
          || (iinline[0] =='P')   //PEIBAL / PEPWADJ
          || (iinline[0] =='V'))  //VCO
      {
//printf("###  Found line  %s", iinline);
         return(line_ptr);
      }
   }
   return(NULL);
}  //GetNextValidLine


/****************************************************************/
/****************************************************************/
/************* System Information Cal File Class ****************/
/****************************************************************/
/****************************************************************/
EVc_TCal_SystemInfo::
EVc_TCal_SystemInfo()
{
    int32 pinnum, datnum, mkrnum, grpnum;
    EVc_SysPerPinInfo_t *pinptr;

    TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter -- EVc_SystemInfo::EVc_SystemInfo Default Constructor");

    for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
    {
//       pin_info_ptrs[pinnum] = NULL;
       pinptr = &pin_info[pinnum];

       pinptr->cal_valid = FALSE;
       pinptr->lb_length  = 0;

       pinptr->tcal_lenoff = 0;
       pinptr->tcal_length = 0;

       pinptr->peibal_val = 0x8000;
       pinptr->pepwadj_val = 0x0;
       pinptr->pechv_rf_adj = 0x1F1F;  //Default to full scale value

       //Initialize DRIVE search result arrays
       for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
          for(datnum = 0; datnum < EVc_MAX_DRIVE_SEARCH_INDEX; datnum++)
          {
             pinptr->drive_search_results[mkrnum][datnum] = TR_NO_FLOAT;
             pinptr->drive_mux_search_results[mkrnum][datnum] = TR_NO_FLOAT;
          }

       //Initialize COMP search result arrays
       for (datnum = 0; datnum < EVc_MAX_COMP_SEARCH_INDEX; datnum++)
       {
          pinptr->comp_search_results.CT1_Searches[datnum] = TR_NO_FLOAT;
          pinptr->comp_mux_search_results.CT1_Searches[datnum] = TR_NO_FLOAT;
          pinptr->comp_search_results.CT3_Searches[datnum] = TR_NO_FLOAT;
          pinptr->comp_mux_search_results.CT3_Searches[datnum] = TR_NO_FLOAT;
       }

       for (datnum = 0; datnum < EVc_MAX_COMP_SEARCH_INDEX; datnum++)
       {
          pinptr->comp_search_results.CT2_Searches[datnum] = TR_NO_FLOAT;
          pinptr->comp_mux_search_results.CT2_Searches[datnum] = TR_NO_FLOAT;
          pinptr->comp_search_results.CT4_Searches[datnum] = TR_NO_FLOAT;
          pinptr->comp_mux_search_results.CT4_Searches[datnum] = TR_NO_FLOAT;
       }

    }  //Pin Loop

    for (grpnum = 0; grpnum < EVc_MAX_GROUPS; grpnum++)
    {
       // Default VCO value for control patgen
       brd_info[grpnum].vco_ct = 0x0A;
       // Default VCO value for channel patgen's
       brd_info[grpnum].vco = 0x0A0A0A0A;
    }

    TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Exit -- EVc_SystemInfo::EVc_SystemInfo Default Constructor");
}

#if defined(DO_NOT_USE_THIS)
EVc_TCal_SystemInfo::
EVc_TCal_SystemInfo(int32 *pins_to_cal)
{
   int32 pinnum, datnum, mkrnum;
   EVc_SysPerPinInfo_t *pinptr;

   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter -- EVc_SystemInfo::EVc_SystemInfo(int32*)");

   for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
   {
      pin_info_ptrs[pinnum] = NULL;
      if (pins_to_cal[pinnum] == TRUE)
      {
         TR_DEBUG1(TIMING_CAL, BIT_2, FALSE, "EVc_SystemInfo::EVc_SystemInfo -- Initializing data for pin %d", pinnum);
         pin_info_ptrs[pinnum] = new EVc_SysPerPinInfo_t;
         pinptr = pin_info_ptrs[pinnum];

         pinptr->cal_valid = FALSE;
         pinptr->lb_length  = 0;

         pinptr->tcal_lenoff = 0;
         pinptr->tcal_length = 0;

         //Initialize DRIVE search result array
         for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
            for(datnum = 0; datnum < EVc_MAX_DRIVE_SEARCH_INDEX; datnum++)
            {
               pinptr->drive_search_results[mkrnum][datnum] = TR_NO_FLOAT;
               pinptr->drive_mux_search_results[mkrnum][datnum] = TR_NO_FLOAT;
            }

         //Initialize COMP search result arrays
         for (datnum = 0; datnum < EVc_MAX_COMP_SEARCH_INDEX; datnum++)
         {
            pinptr->comp_search_results.CT1_Searches[datnum] = TR_NO_FLOAT;
            pinptr->comp_mux_search_results.CT1_Searches[datnum] = TR_NO_FLOAT;
            pinptr->comp_search_results.CT3_Searches[datnum] = TR_NO_FLOAT;
            pinptr->comp_mux_search_results.CT3_Searches[datnum] = TR_NO_FLOAT;
         }

         for (datnum = 0; datnum < EVc_MAX_COMP_SEARCH_INDEX; datnum++)
         {
            pinptr->comp_search_results.CT2_Searches[datnum] = TR_NO_FLOAT;
            pinptr->comp_mux_search_results.CT2_Searches[datnum] = TR_NO_FLOAT;
            pinptr->comp_search_results.CT4_Searches[datnum] = TR_NO_FLOAT;
            pinptr->comp_mux_search_results.CT4_Searches[datnum] = TR_NO_FLOAT;
         }
      }
   }
}  //EVc_TCal_SystemInfo::EVc_TCal_SystemInfo
#endif
EVc_TCal_SystemInfo::
~EVc_TCal_SystemInfo()
{
    int32 pinnum;

    TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter -- EVc_SystemInfo::~EVc_SystemInfo");

    for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
    {
//       if (pin_info_ptrs[pinnum] != NULL)
//       {
//          delete pin_info_ptrs[pinnum];
//          pin_info_ptrs[pinnum] = NULL;
//       }
    }

    TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Exit -- EVc_SystemInfo::~EVc_SystemInfo");
}  //EVc_TCal_SystemInfo::~EVc_TCal_SystemInfo


int32 EVc_TCal_SystemInfo::
VCO(int32 tchan)
{
   int32 qchan = (tchan / 4) % 4;
   int32 brdnum = tchan / 16;
   switch(qchan)
   {
      case 0: return(brd_info[brdnum].vco & 0x1F);
      case 1: return((brd_info[brdnum].vco & 0x1F00) >> 8);
      case 2: return((brd_info[brdnum].vco & 0x1F0000) >> 16);
      case 3: return((brd_info[brdnum].vco & 0x1F000000) >> 24);
   }
   return 0;
}

void  EVc_TCal_SystemInfo::
VCO(int32 tchan, int32 inval)
{
   int32 qchan = (tchan / 4) % 4;
   int32 orval = inval & 0x1F;
   switch(qchan)
   {
      case 0: brd_info[tchan / 16].vco |= orval;  break;
      case 1: brd_info[tchan / 16].vco |= (orval << 8);  break;
      case 2: brd_info[tchan / 16].vco |= (orval << 16);  break;
      case 3: brd_info[tchan / 16].vco |= (orval << 24);  break;
   }
}


int32 EVc_TCal_SystemInfo::
EVc_GetData(EVc_TCalIntData datatype, int32 tchan)
{
   switch (datatype)
   {
      case EVc_File_PEC_SN:
      case EVc_File_BoardType:
      return (EVc_GetFileInfo(datatype, tchan));
      case EVc_CalValid: 
      return(CalValid(tchan));
      case EVc_PEIBal: return(PEIBal(tchan));
      case EVc_PEPWADJ: return(PEPWADJ(tchan));
      case EVc_VCO_CT: return(VCO_CT(tchan));
      case EVc_VCO: return(VCO(tchan));
      case EVc_PECRFADJ: return(PERFADJ(tchan));
      default: printf("*****ERROR***** EVc_TCal_SystemInfo::EVc_GetData (int) passed invalid data type of %d!\n", datatype);
   }
   return 0;
}


void EVc_TCal_SystemInfo::
EVc_StuffData(EVc_TCalIntData datatype, int32 tchan, int32 inval)
{
   switch (datatype)
   {
      case EVc_File_PEC_SN:
      case EVc_File_BoardType:
      EVc_StuffFileInfo(datatype, tchan, inval);
      break;
      case EVc_CalValid: CalValid(tchan, inval);  break;
      case EVc_TMBD_SN:
      case EVc_FACB_SN:
      EVc_StuffFileInfo(datatype, 0, inval);
      break;
      case EVc_PEIBal:  PEIBal(tchan, inval);   break;
      case EVc_PEPWADJ: PEPWADJ(tchan, inval);  break;
      case EVc_VCO_CT:  VCO_CT(tchan, inval);   break;
      case EVc_VCO:     VCO(tchan, inval);      break;
      case EVc_PECRFADJ: PERFADJ(tchan, inval); break;
      default: printf("*****ERROR***** EVc_TCal_SystemInfo::EVc_StuffData (int) passed invalid data type of %d!\n", datatype);
   }
}


tr_float_t EVc_TCal_SystemInfo::
EVc_GetLength(EVc_TCalFltData datatype, int32 tchan)
{
   switch (datatype)
   {
      case EVc_DUT_Length:       return(LB_Length(tchan));
      case EVc_TP_LengthOffset:  return(TCAL_LenOff(tchan));
      case EVc_TP_Length:        return(TCAL_Length(tchan));
      case EVc_MaxLbLength:      return(MaxLBOffset());
      default:  return(TR_NO_FLOAT);
   }
}


void EVc_TCal_SystemInfo::
EVc_StuffLength(EVc_TCalFltData datatype, int32 tchan, tr_float_t inval)
{
   switch (datatype)
   {
      case EVc_DUT_Length:       LB_Length(tchan, inval);    break;
      case EVc_TP_LengthOffset:  TCAL_LenOff(tchan, inval);  break;
      case EVc_TP_Length:        TCAL_Length(tchan, inval);  break;
      case EVc_MaxLbLength:      MaxLBOffset(inval);         break;
   }
}
tr_float_t EVc_TCal_SystemInfo::
EVc_GetSearch(EVc_MarkerData dattype, int32 tchan, int32 mkrnum, int32 searchnum)
{
   switch (dattype)
   {
      case EVc_DriveSearch:
      return(pin_info[tchan].drive_search_results[mkrnum][searchnum]);
      case EVc_DriveMuxSearch:
      return(pin_info[tchan].drive_mux_search_results[mkrnum][searchnum]);
      case EVc_CompSearch:
      switch(mkrnum)
      {
         case EVc_CT1:
         return (pin_info[tchan].comp_search_results.CT1_Searches[searchnum]);
         case EVc_CT2:                
         return (pin_info[tchan].comp_search_results.CT2_Searches[searchnum]);
         case EVc_CT3:                
         return (pin_info[tchan].comp_search_results.CT3_Searches[searchnum]);
         case EVc_CT4:                
         return (pin_info[tchan].comp_search_results.CT4_Searches[searchnum]);
         default:
         return (TR_NO_FLOAT);
      }
      case EVc_CompMuxSearch:
      switch(mkrnum)
      {
         case EVc_CT1:
         return (pin_info[tchan].comp_mux_search_results.CT1_Searches[searchnum]);
         case EVc_CT2:
         return (pin_info[tchan].comp_mux_search_results.CT2_Searches[searchnum]);
         case EVc_CT3:
         return (pin_info[tchan].comp_mux_search_results.CT3_Searches[searchnum]);
         case EVc_CT4:
         return (pin_info[tchan].comp_mux_search_results.CT4_Searches[searchnum]);
         default:
         return (TR_NO_FLOAT);
      }
      default:
      printf ("***ERROR*** EVc_GetSearch, invalid data type passed\n");
      return (TR_NO_FLOAT);
   }
}  //EVc_TCal_SystemInfo::EVc_GetSearch

void EVc_TCal_SystemInfo::
EVc_StuffSearch(EVc_MarkerData dattype, int32 tchan, int32 mkrnum, int32 searchnum, tr_float_t inval)
{
   switch (dattype)
   {
      case EVc_DriveSearch:
      pin_info[tchan].drive_search_results[mkrnum][searchnum] = inval;
      break;
      case EVc_DriveMuxSearch:
      pin_info[tchan].drive_mux_search_results[mkrnum][searchnum] = inval;
      break;
      case EVc_CompSearch:
      switch(mkrnum)
      {
         case EVc_CT1:
         pin_info[tchan].comp_search_results.CT1_Searches[searchnum] = inval;
         break;               
         case EVc_CT2:        
         pin_info[tchan].comp_search_results.CT2_Searches[searchnum] = inval;
         break;               
         case EVc_CT3:        
         pin_info[tchan].comp_search_results.CT3_Searches[searchnum] = inval;
         break;               
         case EVc_CT4:        
         pin_info[tchan].comp_search_results.CT4_Searches[searchnum] = inval;
         break;
      }
      break;
      case EVc_CompMuxSearch:
      switch(mkrnum)
      {
         case EVc_CT1:
         pin_info[tchan].comp_mux_search_results.CT1_Searches[searchnum] = inval;
         break;
         case EVc_CT2:
         pin_info[tchan].comp_mux_search_results.CT2_Searches[searchnum] = inval;
         break;
         case EVc_CT3:
         pin_info[tchan].comp_mux_search_results.CT3_Searches[searchnum] = inval;
         break;
         case EVc_CT4:
         pin_info[tchan].comp_mux_search_results.CT4_Searches[searchnum] = inval;
         break;
      }
      break;
      default: printf ("***ERROR*** EVc_GetSearch, invalid data type passed\n");
   }
}  //EVc_TCal_SystemInfo::EVc_StuffSearch



int32 EVc_TCal_SystemInfo::
EVc_GetBoardInfo(EVc_TCalIntData datatype, int32 inchan)
{
   switch (datatype)
   {
      case EVc_VCO_CT:      return(brd_info[inchan / 16].vco_ct);
      case EVc_VCO:         return(brd_info[inchan / 16].vco);
   }
   return 0;
}

void EVc_TCal_SystemInfo::
EVc_StuffBoardInfo(EVc_TCalIntData datatype, int32 inchan, int32 inval)
{
   switch (datatype)
   {
      case EVc_VCO_CT:      brd_info[inchan / 16].vco_ct = inval;       break;
      case EVc_VCO:         brd_info[inchan / 16].vco = inval;          break;
   }
}


boolean EVc_TCal_SystemInfo::
EVc_WriteInfoFile()
{
    TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter -- EVc_SystemInfo::EVc_WriteInfoFile");

    boolean retval = TRUE;
    int32 grpnum, pinnum;
    int32 pin_st, pin_sp, loop_sp;
    VFile info(256, "EVc_SystemInfo::EVc_WriteInfoFile", TRUE);
    const int32 hw_baseline = ev_ts->UserConfig.GetBaseline();
    int ttype = ev_ts -> UserConfig.GetTesterType();


    if (!info.fileopen("sys_cal", 1, "wb"))  //leave TH num for now
    {
       retval = FALSE;  // failed to open file
    }
    else
    {
       printf("Saving to file %s\n", EV_NS(info.path));

       FileRev(EVc_TIMECAL_FILE_REV);

       EVc_WriteFileHeader(&info, EVc_SysInfo);

       fprintf(info.file,"Minimum Search %10.5fnS\n", MinSearchValue() * 1e9);
       fprintf(info.file,"Maximum Loadboard Offset %10.5fnS\n", MaxLBOffset() * 1e9);

       fprintf(info.file,"\n#####################################################\n\n");

       int32 max_grps;
       if (ttype == EVX_FX1)
          max_grps = 64;
       else
          max_grps = EVc_MAX_GROUPS;

       for (grpnum = 0; grpnum < max_grps; grpnum++)
       {
          if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

          pin_st = grpnum * 16;
          pin_sp = pin_st + 15;
          loop_sp = pin_sp + 1;
          fprintf(info.file,"Group information\n");
          fprintf(info.file,"\n");
          switch(ev_ts->UserConfig.FX_BoardChan_Map[pin_st])
          {
             case EVb_PECHS:
                fprintf(info.file,"--      PEC-HS Pins\n");
             break;
             case EVb_PECFXHV:
                fprintf(info.file,"--      PEC-HV Pins\n");
             break;
             case EVb_PECFX2:
                fprintf(info.file,"--      PEC-FX2 Pins\n");
             break;
             case EVb_PECFX:
                fprintf(info.file,"--      PEC-FX Pins\n");
             break;
             default:
                fprintf(info.file,"--      PEC Pins\n");
             break;
          }
          fprintf(info.file,"--      %03d - %03d\n", pin_st, pin_sp);
          fprintf(info.file,"Board Type %d\n", EVc_GetFileInfo(EVc_File_BoardType, grpnum));
          fprintf(info.file,"S/N     0x%X\n\n",  EVc_GetFileInfo(EVc_File_PEC_SN, grpnum));

          if (ttype == EVX_FX1)
          {
             fprintf(info.file, "VCO_CT 0x%X\n", EVc_GetBoardInfo(EVc_VCO_CT, pin_st));
             fprintf(info.file, "VCO    0x%X\n", EVc_GetBoardInfo(EVc_VCO, pin_st));
          }

          fprintf(info.file,"\n  -------------------- Per-pin Information -------------------- \n");
          for (pinnum = pin_st; pinnum < loop_sp; pinnum++)
          {
             if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

             fprintf(info.file,"                    Cal     TCAL Length        Load Board         TCAL Length\n");
             fprintf(info.file,"                    Valid   Offset             Length             Measurement\n");
             fprintf(info.file,"Channel  %3d        %d      %10.5fnS      %10.5fnS      %10.5fnS\n\n",
                     pinnum,
                     int32(CalValid(pinnum)),
                     TCAL_LenOff(pinnum) * 1e9,
                     LB_Length(pinnum) * 1e9,
                     TCAL_Length(pinnum) * 1e9);

             if (ev_ts->UserConfig.FX_BoardChan_Map[pinnum] == EVb_PECFXHV)
                fprintf(info.file,"\nPin RiseFall 0x%X\n", PERFADJ(pinnum));

#if NEED_TO_SPEC_THIS
             if (ttype == EVX_VX5)
             {
                fprintf(info.file,"\nPin PWADJ 0x%X\n\n", PEPWADJ(pinnum));
             }
             else if ((ttype == EVX_VX4) && (hw_baseline >= 5))
             {
                fprintf(info.file,"\nPin IBAL 0x%X\n\n", PEIBal(pinnum));
             }
#endif

             fprintf(info.file,"\n  -------------------- Drive Search Values -------------------- \n");
             fprintf(info.file,"          Data Rise        Data Fall        ON Rise          ON Fall          OFF Rise          OFF Fall\n");
             fprintf(info.file,"T1     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T1, EVc_DRIVE_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T1, EVc_DRIVE_FALL_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T1, EVc_DRIVE_ON_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T1, EVc_DRIVE_ON_FALL_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T1, EVc_DRIVE_OFF_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T1, EVc_DRIVE_OFF_FALL_SEARCH) * 1e9);
             fprintf(info.file,"T2     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T2, EVc_DRIVE_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T2, EVc_DRIVE_FALL_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T2, EVc_DRIVE_ON_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T2, EVc_DRIVE_ON_FALL_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T2, EVc_DRIVE_OFF_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T2, EVc_DRIVE_OFF_FALL_SEARCH) * 1e9);
             fprintf(info.file,"T3     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T3, EVc_DRIVE_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T3, EVc_DRIVE_FALL_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T3, EVc_DRIVE_ON_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T3, EVc_DRIVE_ON_FALL_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T3, EVc_DRIVE_OFF_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T3, EVc_DRIVE_OFF_FALL_SEARCH) * 1e9);
             fprintf(info.file,"T4     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T4, EVc_DRIVE_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T4, EVc_DRIVE_FALL_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T4, EVc_DRIVE_ON_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T4, EVc_DRIVE_ON_FALL_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T4, EVc_DRIVE_OFF_RISE_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_DriveSearch, pinnum, EVc_T4, EVc_DRIVE_OFF_FALL_SEARCH) * 1e9);

             if ((pinnum % 2) != 0)  //if ODD pin
             {
                fprintf(info.file,"\n  -------------------- Drive Mux Search Values -------------------- \n");
                fprintf(info.file,"          Data Rise        Data Fall        ON Rise          ON Fall          OFF Rise          OFF Fall\n");
               fprintf(info.file,"MUX_T1 %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T1, EVc_DRIVE_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T1, EVc_DRIVE_FALL_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T1, EVc_DRIVE_ON_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T1, EVc_DRIVE_ON_FALL_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T1, EVc_DRIVE_OFF_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T1, EVc_DRIVE_OFF_FALL_SEARCH) * 1e9);
               fprintf(info.file,"MUX_T2 %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T2, EVc_DRIVE_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T2, EVc_DRIVE_FALL_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T2, EVc_DRIVE_ON_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T2, EVc_DRIVE_ON_FALL_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T2, EVc_DRIVE_OFF_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T2, EVc_DRIVE_OFF_FALL_SEARCH) * 1e9);
               fprintf(info.file,"MUX_T3 %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T3, EVc_DRIVE_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T3, EVc_DRIVE_FALL_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T3, EVc_DRIVE_ON_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T3, EVc_DRIVE_ON_FALL_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T3, EVc_DRIVE_OFF_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T3, EVc_DRIVE_OFF_FALL_SEARCH) * 1e9);
               fprintf(info.file,"MUX_T4 %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T4, EVc_DRIVE_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T4, EVc_DRIVE_FALL_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T4, EVc_DRIVE_ON_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T4, EVc_DRIVE_ON_FALL_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T4, EVc_DRIVE_OFF_RISE_SEARCH) * 1e9,
                       EVc_GetSearch(EVc_DriveMuxSearch, pinnum, EVc_T4, EVc_DRIVE_OFF_FALL_SEARCH) * 1e9);
             }

             fprintf(info.file,"\n  -------------------- Comp Search Values -------------------- \n");
             fprintf(info.file,"                 Edge Mode                          Window Mode                 Edge Mode Invert\n");
             fprintf(info.file,"         ES1 Low           ES1 High        Open Low         Open High       ES1 LowI         ES1 HighI\n");
             fprintf(info.file,"CT1    %10.5fnS      %10.5fnS    %10.5fnS     %10.5fnS    %10.5fnS     %10.5fnS\n\n",
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT1, EVc_COMP_ES_LOW_SEARCH)  * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT1, EVc_COMP_ES_HIGH_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT1, EVc_COMP_WIN_LOW_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT1, EVc_COMP_WIN_HIGH_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT1, EVc_COMP_ES_LOWI_SEARCH)  * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT1, EVc_COMP_ES_HIGHI_SEARCH) * 1e9);
             fprintf(info.file,"                 Edge Mode                          Window Mode                 Edge Mode Invert\n");
             fprintf(info.file,"         ES2 Low           ES2 High        Close Low        Close High       ES2 LowI         ES2 HighI\n");
             fprintf(info.file,"CT2    %10.5fnS      %10.5fnS    %10.5fnS     %10.5fnS    %10.5fnS     %10.5fnS\n\n",
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT2, EVc_COMP_ES_LOW_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT2, EVc_COMP_ES_HIGH_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT2, EVc_COMP_WIN_LOW_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT2, EVc_COMP_WIN_HIGH_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT2, EVc_COMP_ES_LOWI_SEARCH)  * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT2, EVc_COMP_ES_HIGHI_SEARCH) * 1e9);

             fprintf(info.file,"                 Edge Mode                          Window Mode                 Edge Mode Invert\n");
             fprintf(info.file,"         ES1 Low           ES1 High        Open Low         Open High       ES1 LowI         ES1 HighI\n");
             fprintf(info.file,"CT3    %10.5fnS      %10.5fnS    %10.5fnS     %10.5fnS    %10.5fnS     %10.5fnS\n\n",
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT3, EVc_COMP_ES_LOW_SEARCH)  * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT3, EVc_COMP_ES_HIGH_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT3, EVc_COMP_WIN_LOW_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT3, EVc_COMP_WIN_HIGH_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT3, EVc_COMP_ES_LOWI_SEARCH)  * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT3, EVc_COMP_ES_HIGHI_SEARCH) * 1e9);

             fprintf(info.file,"                 Edge Mode                          Window Mode                 Edge Mode Invert\n");
             fprintf(info.file,"         ES2 Low           ES2 High        Close Low        Close High       ES2 LowI         ES2 HighI\n");
             fprintf(info.file,"CT4    %10.5fnS      %10.5fnS    %10.5fnS     %10.5fnS    %10.5fnS     %10.5fnS\n\n",
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT4, EVc_COMP_ES_LOW_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT4, EVc_COMP_ES_HIGH_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT4, EVc_COMP_WIN_LOW_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT4, EVc_COMP_WIN_HIGH_SEARCH) * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT4, EVc_COMP_ES_LOWI_SEARCH)  * 1e9,
                     EVc_GetSearch(EVc_CompSearch, pinnum, EVc_CT4, EVc_COMP_ES_HIGHI_SEARCH) * 1e9);


             if ((pinnum % 2) != 0)  //if ODD pin
             {
                fprintf(info.file,"\n  -------------------- Comp Mux Search Values -------------------- \n");
                fprintf(info.file,"                     Edge Mode                       Window Mode                 Edge Mode Invert\n");
                fprintf(info.file,"             ES1 Low           ES1 High        Open Low         Open High       ES1 LowI         ES1 HighI\n");
                fprintf(info.file,"MUX_CT1    %10.5fnS      %10.5fnS    %10.5fnS     %10.5fnS    %10.5fnS     %10.5fnS\n\n",
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT1, EVc_COMP_ES_LOW_SEARCH)  * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT1, EVc_COMP_ES_HIGH_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT1, EVc_COMP_WIN_LOW_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT1, EVc_COMP_WIN_HIGH_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT1, EVc_COMP_ES_LOWI_SEARCH)  * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT1, EVc_COMP_ES_HIGHI_SEARCH) * 1e9);
                fprintf(info.file,"                     Edge Mode                       Window Mode                 Edge Mode Invert\n");
                fprintf(info.file,"             ES2 Low           ES2 High        Close Low        Close High       ES2 LowI         ES2 HighI\n");
                fprintf(info.file,"MUX_CT2    %10.5fnS      %10.5fnS    %10.5fnS     %10.5fnS    %10.5fnS     %10.5fnS\n\n",
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT2, EVc_COMP_ES_LOW_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT2, EVc_COMP_ES_HIGH_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT2, EVc_COMP_WIN_LOW_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT2, EVc_COMP_WIN_HIGH_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT2, EVc_COMP_ES_LOWI_SEARCH)  * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT2, EVc_COMP_ES_HIGHI_SEARCH) * 1e9);
                fprintf(info.file,"                     Edge Mode                       Window Mode                 Edge Mode Invert\n");
                fprintf(info.file,"             ES1 Low           ES1 High        Open Low         Open High       ES1 LowI         ES1 HighI\n");
                fprintf(info.file,"MUX_CT3    %10.5fnS      %10.5fnS    %10.5fnS     %10.5fnS    %10.5fnS     %10.5fnS\n\n",
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT3, EVc_COMP_ES_LOW_SEARCH)  * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT3, EVc_COMP_ES_HIGH_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT3, EVc_COMP_WIN_LOW_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT3, EVc_COMP_WIN_HIGH_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT3, EVc_COMP_ES_LOWI_SEARCH)  * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT3, EVc_COMP_ES_HIGHI_SEARCH) * 1e9);
                fprintf(info.file,"                     Edge Mode                       Window Mode                 Edge Mode Invert\n");
                fprintf(info.file,"             ES2 Low           ES2 High        Close Low        Close High       ES2 LowI         ES2 HighI\n");
                fprintf(info.file,"MUX_CT4    %10.5fnS      %10.5fnS    %10.5fnS     %10.5fnS    %10.5fnS     %10.5fnS\n\n",
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT4, EVc_COMP_ES_LOW_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT4, EVc_COMP_ES_HIGH_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT4, EVc_COMP_WIN_LOW_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT4, EVc_COMP_WIN_HIGH_SEARCH) * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT4, EVc_COMP_ES_LOWI_SEARCH)  * 1e9,
                        EVc_GetSearch(EVc_CompMuxSearch, pinnum, EVc_CT4, EVc_COMP_ES_HIGHI_SEARCH) * 1e9);
             }
                fprintf(info.file,"#####################################################\n");
          }  //Pin Loop
       }  //Group Loop
    }  //if filed opened OK

    TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Exit -- EVc_SystemInfo::EVc_WriteInfoFile");

    return(retval);

}  //EVc_WriteInfoFile


boolean EVc_TCal_SystemInfo::
EVc_ReadInfoFile(Time_Cal_Type caltype)
{
   boolean retval = TRUE;

   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Enter -- EVc_SystemInfo::EVc_ReadInfoFile");

   //Scan input ASCII file and stuff the appropriate data structure with the values.
   tr_float_t offset, off1, off2, off3, off4, off5, off6;
   int32 misc1, misc2, misc3, misc4, misc5, misc6, misc7, misc8;
   int32 pin = -1, Num, grpcnt = -1, chan = 0;
   int32 hw_baseline = ev_ts->UserConfig.GetBaseline();
   int ttype = ev_ts -> UserConfig.GetTesterType();
   char iinline[1024];
   char rg_name[128];
   char rg_name2[128];
   char rg_name3[128];
   memset(&iinline, (char)0, sizeof(iinline));
   memset(&rg_name, (char)0, sizeof(rg_name));
   memset(&rg_name2, (char)0, sizeof(rg_name2));
   memset(&rg_name3, (char)0, sizeof(rg_name3));
   VFile in(256, "EVc_SystemInfo::ReadInfoFile");

   if (!in.fileopen("sys_cal", 1))  //Leave TH num for now.
   {
      if  ((caltype == EVf_FocusCal) || (caltype == EVf_SysReset))
         printf("***ERROR***  ");
      else
         printf("             ");
      printf("EVc_SystemInfo::EVc_ReadInfoFile Cannot open system information file %s\n", EV_NS(in.path));
      retval = FALSE;
   }
   
   //Look to see if the file is blank (zero length)
   
   struct stat  statme;
   int          file_stat = stat(in.path, &statme);
   int32        file_size = file_stat ? 0 : statme.st_blocks;
   
   TR_DEBUG2(TIMING_CAL, BIT_2, FALSE, "EVc_SystemInfo::EVc_ReadInfoFile -- %s file size = %d", in.name, file_size);
   
   if (file_size == 0)
   {
      if  ((caltype == EVf_FocusCal) || (caltype == EVf_SysReset))
         printf("***ERROR***  ");
      else
         printf("             ");
      printf("EVc_SystemInfo::EVc_ReadInfoFile %s is blank (zero length)\n", EV_NS(in.path));
      retval = FALSE;
   }
   else
   {
      while (GetNextValidLine(in.file,iinline) && (pin < (PINS_PER_TPA * MAX_TPA)))
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         misc1 = misc2 = misc3 = misc4 = misc5 = misc6 = misc7 = misc8 = 0;  //Initialize to know value every time in case of bad scanf.
         offset = off1 = off2 = off3 = off4 = off5 = off6 = 0.0;              //Ditto.

         switch(iinline[0])
         {
            case 'C':  //Compare marker or channel info
            case 'M':  //Min drive search, Max LB offset, Mux mode comp (D50) or Marker DAC (DNT)
            {
               Num = sscanf(iinline, "%127s", rg_name);
               if (strcmp(rg_name, "Channel") == 0)
               {
                  Num = sscanf(iinline,"%127s %d %d %fnS %fnS %fnS", rg_name, &misc1, &misc2, &off1, &off2, &off3);

                  chan = misc1;

                  if ((pin + 1) != misc1)
                  {
                     printf("***ERROR***  pin count (%d) does not equal file info (%d)!\n", pin, misc1);
                     break;
                  }

                  CalValid(chan, boolean(misc2));
                  TCAL_LenOff(chan, off1 * 1e-9);
                  LB_Length(chan, off2 * 1e-9);
                  TCAL_Length(chan, off3 * 1e-9);
                  pin++;  //Increment pin counter
               }
               else
               {
                  Num = sscanf(iinline, "%127s %127s", rg_name, rg_name2);

                  if (strcmp(rg_name, "CT1") == 0)
                  {
                     Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                  rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT1, EVc_COMP_ES_LOW_SEARCH,  off1 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT1, EVc_COMP_ES_HIGH_SEARCH, off2 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT1, EVc_COMP_WIN_LOW_SEARCH,   off3 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT1, EVc_COMP_WIN_HIGH_SEARCH,  off4 * 1e-9); 
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT1, EVc_COMP_ES_LOWI_SEARCH,  off5 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT1, EVc_COMP_ES_HIGHI_SEARCH, off6 * 1e-9);
                  }
                  else if (strcmp(rg_name, "CT2") == 0)
                  {
                     Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                  rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT2, EVc_COMP_ES_LOW_SEARCH,  off1 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT2, EVc_COMP_ES_HIGH_SEARCH, off2 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT2, EVc_COMP_WIN_LOW_SEARCH,   off3 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT2, EVc_COMP_WIN_HIGH_SEARCH,  off4 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT2, EVc_COMP_ES_LOWI_SEARCH,  off5 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT2, EVc_COMP_ES_HIGHI_SEARCH, off6 * 1e-9);
                  }
                  if (strcmp(rg_name, "CT3") == 0)
                  {
                     Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                  rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT3, EVc_COMP_ES_LOW_SEARCH,  off1 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT3, EVc_COMP_ES_HIGH_SEARCH, off2 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT3, EVc_COMP_WIN_LOW_SEARCH,   off3 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT3, EVc_COMP_WIN_HIGH_SEARCH,  off4 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT3, EVc_COMP_ES_LOWI_SEARCH,  off5 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT3, EVc_COMP_ES_HIGHI_SEARCH, off6 * 1e-9);
                  }
                  if (strcmp(rg_name, "CT4") == 0)
                  {
                     Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                  rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT4, EVc_COMP_ES_LOW_SEARCH,  off1 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT4, EVc_COMP_ES_HIGH_SEARCH, off2 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT4, EVc_COMP_WIN_LOW_SEARCH,   off3 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT4, EVc_COMP_WIN_HIGH_SEARCH,  off4 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT4, EVc_COMP_ES_LOWI_SEARCH,  off5 * 1e-9);
                     EVc_StuffSearch(EVc_CompSearch, pin, EVc_CT4, EVc_COMP_ES_HIGHI_SEARCH, off6 * 1e-9);
                  }
                  if (strcmp(rg_name, "MUX_CT1") == 0)
                  {
                     Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                  rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT1, EVc_COMP_ES_LOW_SEARCH,  off1 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT1, EVc_COMP_ES_HIGH_SEARCH, off2 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT1, EVc_COMP_WIN_LOW_SEARCH,   off3 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT1, EVc_COMP_WIN_HIGH_SEARCH,  off4 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT1, EVc_COMP_ES_LOWI_SEARCH,  off5 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT1, EVc_COMP_ES_HIGHI_SEARCH, off6 * 1e-9);
                  }
                  else if (strcmp(rg_name, "MUX_CT2") == 0)
                  {
                     Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                  rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT2, EVc_COMP_ES_LOW_SEARCH,  off1 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT2, EVc_COMP_ES_HIGH_SEARCH, off2 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT2, EVc_COMP_WIN_LOW_SEARCH,   off3 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT2, EVc_COMP_WIN_HIGH_SEARCH,  off4 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT2, EVc_COMP_ES_LOWI_SEARCH,  off5 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT2, EVc_COMP_ES_HIGHI_SEARCH, off6 * 1e-9);
                  }
                  if (strcmp(rg_name, "MUX_CT3") == 0)
                  {
                     Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                  rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT3, EVc_COMP_ES_LOW_SEARCH,  off1 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT3, EVc_COMP_ES_HIGH_SEARCH, off2 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT3, EVc_COMP_WIN_LOW_SEARCH,   off3 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT3, EVc_COMP_WIN_HIGH_SEARCH,  off4 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT3, EVc_COMP_ES_LOWI_SEARCH,  off5 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT3, EVc_COMP_ES_HIGHI_SEARCH, off6 * 1e-9);
                  }
                  if (strcmp(rg_name, "MUX_CT4") == 0)
                  {
                     Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                  rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT4, EVc_COMP_ES_LOW_SEARCH,  off1 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT4, EVc_COMP_ES_HIGH_SEARCH, off2 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT4, EVc_COMP_WIN_LOW_SEARCH,   off3 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT4, EVc_COMP_WIN_HIGH_SEARCH,  off4 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT4, EVc_COMP_ES_LOWI_SEARCH,  off5 * 1e-9);
                     EVc_StuffSearch(EVc_CompMuxSearch, pin, EVc_CT4, EVc_COMP_ES_HIGHI_SEARCH, off6 * 1e-9);
                  }
                  if (strncmp(rg_name, "MUX_T", 5) == 0)
                  {
                     int32 mkrnum(EVc_T1);
                     Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                  rg_name, &off1, &off2, &off3, &off4, &off5, &off6);
                     switch (rg_name[5])
                     {
                        case '1': mkrnum = EVc_T1; break;
                        case '2': mkrnum = EVc_T2; break;
                        case '3': mkrnum = EVc_T3; break;
                        case '4': mkrnum = EVc_T4; break;
                     }
   
                     EVc_StuffSearch(EVc_DriveMuxSearch, chan, mkrnum, EVc_DRIVE_RISE_SEARCH, off1 * 1e-9);
                     EVc_StuffSearch(EVc_DriveMuxSearch, chan, mkrnum, EVc_DRIVE_FALL_SEARCH, off2 * 1e-9);
                     EVc_StuffSearch(EVc_DriveMuxSearch, chan, mkrnum, EVc_DRIVE_ON_RISE_SEARCH, off3 * 1e-9);
                     EVc_StuffSearch(EVc_DriveMuxSearch, chan, mkrnum, EVc_DRIVE_ON_FALL_SEARCH, off4 * 1e-9);
                     EVc_StuffSearch(EVc_DriveMuxSearch, chan, mkrnum, EVc_DRIVE_OFF_RISE_SEARCH, off5 * 1e-9);
                     EVc_StuffSearch(EVc_DriveMuxSearch, chan, mkrnum, EVc_DRIVE_OFF_FALL_SEARCH, off6 * 1e-9);
                  }
                  else if (strcmp(rg_name, "Minimum") == 0)  //Minimum Search
                  {
                     Num = sscanf(iinline,"%127s %127s %fnS", rg_name, rg_name2, &offset);
                     MinSearchValue(offset * 1e-9);
                  }
                  else if (strcmp(rg_name, "Maximum") == 0)  //Maximum Loadboard Offset
                  {
                     Num = sscanf(iinline,"%127s %127s %127s %fnS", rg_name, rg_name2, rg_name3, &offset);
                     MaxLBOffset(offset * 1e-9);
                  }
               }
            }
            break;
            case 'F':  //File Revision, FACB S/N
            // Num = sscanf(iinline,"%s %s %fnS", &rg_name, &rg_name2, &off1);
            if (iinline[1] == 'i')  //File Revision
            {
               if ((Num = sscanf(iinline,"%*s %*s %f", &off1)))
                  FileRev((tr_float_t)off1);
            }
            else if (iinline[1] == 'A')  //FACB S/N
            {
               Num = sscanf(iinline,"%127s %127s %x", rg_name, rg_name2, (unsigned int*)&misc1); //SPR 161389
               EVc_StuffData(EVc_FACB_SN, 0, misc1);
            }
            break;
            case 'S':  //Group serial number data
            Num = sscanf(iinline,"%127s %x", rg_name, (unsigned int*)&misc1);
            grpcnt++;  //This block will always be scanned first, so pre-increment grpcnt.
            EVc_StuffFileInfo(EVc_File_PEC_SN, grpcnt, misc1);
            EVc_StuffFileInfo(EVc_PEC_Temp, grpcnt, 0);
            break;
            case 'T':  //Timestamp, Search Values, TMBD S/N
            {
               if (iinline[1] == 'i')  //Timestamp
               {
                  //Num = sscanf(iinline,"%*s %d", &misc1);
                  if ((Num = sscanf(iinline,"%*s %d", &misc1)))
                     DateTime((time_t)misc1);
               }
               else if (iinline[1] == 'M')  //TMBD S/N
               {
                  Num = sscanf(iinline,"%127s %127s %x", rg_name, rg_name2, (unsigned int*)&misc1);
                  EVc_StuffData(EVc_TMBD_SN, 0, misc1);
               }
               else if ((iinline[1] == '1') || (iinline[1] == '2') || (iinline[1] == '3') || (iinline[1] == '4'))
               {
                  int32 mkrnum(EVc_T1);
                  Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                               rg_name, &off1, &off2, &off3, &off4, &off5, &off6);
                  switch (iinline[1])
                  {
                     case '1': mkrnum = EVc_T1; break;
                     case '2': mkrnum = EVc_T2; break;
                     case '3': mkrnum = EVc_T3; break;
                     case '4': mkrnum = EVc_T4; break;
                  }

                  EVc_StuffSearch(EVc_DriveSearch, chan, mkrnum, EVc_DRIVE_RISE_SEARCH, off1 * 1e-9);
                  EVc_StuffSearch(EVc_DriveSearch, chan, mkrnum, EVc_DRIVE_FALL_SEARCH, off2 * 1e-9);
                  EVc_StuffSearch(EVc_DriveSearch, chan, mkrnum, EVc_DRIVE_ON_RISE_SEARCH, off3 * 1e-9);
                  EVc_StuffSearch(EVc_DriveSearch, chan, mkrnum, EVc_DRIVE_ON_FALL_SEARCH, off4 * 1e-9);
                  EVc_StuffSearch(EVc_DriveSearch, chan, mkrnum, EVc_DRIVE_OFF_RISE_SEARCH, off5 * 1e-9);
                  EVc_StuffSearch(EVc_DriveSearch, chan, mkrnum, EVc_DRIVE_OFF_FALL_SEARCH, off6 * 1e-9);
               }// if T1 -> T4
            }  //if 'T'
            break;
            case 'P':  //Pin IBAL 0xFC00 / Pin RiseFall
            if (ttype == EVX_VX5)
            {
               if (!strncmp (iinline, "Pin PWADJ", 9))
               {
                  Num = sscanf(iinline,"%127s %127s %x", rg_name, rg_name2, (unsigned int*)&misc1);
                  PEPWADJ(chan,  misc1);
               }
            }
            else if ((ttype == EVX_VX4) && (hw_baseline >= 5))
            {
               if (!strncmp (iinline, "Pin IBAL", 8))
               {
                  Num = sscanf(iinline,"%127s %127s %x", rg_name, rg_name2, (unsigned int*)&misc1);
                  PEIBal(chan,  misc1);
               }
            }
            else
            {
               if (!strncmp (iinline, "Pin RiseFall", 12))
               {
                  Num = sscanf(iinline,"%127s %127s %x", rg_name, rg_name2, (unsigned int*)&misc1);
                  PERFADJ(chan,  misc1);
               }
            }
            break;
            //VCO_CT 0x0
            //VCO 0xA0A0A0A
            case 'V':
            if (iinline[1] == 'C')  //VCO
            {
               int32 chnum = chan + 1;  //Add one because chan will always be one behind
               Num = sscanf(iinline,"%127s %x", rg_name, (unsigned int*)&misc1);
               if (!strncmp (iinline, "VCO ", 4))
               {
                  EVc_StuffBoardInfo(EVc_VCO, chnum, misc1 & 0x1F1F1F1F);
               }
               else if (!strncmp (iinline, "VCO_CT", 6))
               {
                  EVc_StuffBoardInfo(EVc_VCO_CT, chnum, misc1 & 0x1F);
               }
            }
            break;
         }  //switch(iinline[0])
      }  //while
   }  //File opened OK

    TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Exit -- EVc_SystemInfo::EVc_ReadInfoFile");
    return(retval);
}  //EVc_ReadInfoFile


/****************************************************************/
/****************************************************************/
/************** Focus Calibration Cal File Class ****************/
/****************************************************************/
/****************************************************************/

EVc_TCal_FocusInfo::
EVc_TCal_FocusInfo()
{
    int32 pinnum;
    int32 mkrnum, event;
    EVc_FocusPerPinInfo_t *pinptr;

    BasePerOff(0);

    TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Enter -- EVc_FocusInfo::EVc_FocusInfo");

    for (int32 brdnum = 0; brdnum < EVc_MAX_GROUPS; brdnum++)
    {
//       scps_farm_value[brdnum] = 0;
//       fps_farm_value[brdnum] = 128;
//       dwbf_dly_value[brdnum] = 0;
    }  //board loop

    for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
    {
       pinptr = &pin_info[pinnum];

       pinptr->lb_length = 0;

       pinptr->ps_tgen  = 0;
       pinptr->fps_tgen = 40;

       pinptr->decl_pin = 0;

       if (ev_ts->UserConfig.FX_BoardChan_Map[pinnum] == EVb_PECFXHV)
          pinptr->rtd = 25.0e-9;
       else
          pinptr->rtd = 10.0e-9;

       for (mkrnum = 0; mkrnum < EVc_MAX_TG_DRIVE_MARKERS; mkrnum++)
       {
          for(event = 0; event < EVc_MAX_DRIVE_DATA_INDEX; event++)
             pinptr->drive_offsets[mkrnum][event] = -HalfCalLSB;
       }

       for (event = 0; event < EVc_MAX_CT1_DATA_INDEX; event++)
       {
          pinptr->ct1_offsets[event] = -HalfCalLSB;
          pinptr->ct3_offsets[event] = -HalfCalLSB;
       }

       for (event = 0; event < EVc_MAX_CT2_DATA_INDEX; event++)
       {
          pinptr->ct2_offsets[event] = -HalfCalLSB;
          pinptr->ct4_offsets[event] = -HalfCalLSB;
       }

       pinptr->tgen_temp = TR_NO_FLOAT;

       pinptr->wfcapt_comphi = -85.0e-9;  //Empirically dervied default value
       pinptr->wfcapt_complo = -85.0e-9;

       pinptr->psgcapt_signature = 0;

       pinptr->diff_DriveCal = EVc_FINE_MID;

#if 0
//The following is used for source/sync data that is currently
//specific to the VX5 tester type only.  I'm removing them until we have
//some kind of source/sync capability again.
//-mpb- 2007/04/20
       pinptr->ss_comp_H_PathDiff = 0.0;
       pinptr->ss_comp_L_PathDiff = 0.0;
       for (event = 0; event < 3; event++)
       {
          pinptr->ss_Int_clk[event] = 0.0;
          pinptr->ss_Ext_clk[event] = 0.0;
       }

       tr_float_t cval, fval;
       for (event = 0; event < EVc_NUM_SS_VERN_BITS; event++)
       {
          //Initialize the bits to ideal values
          cval = 90e-12 * (1 << event);
          fval = 2.5e-12 * (1 << event);
          pinptr->ss_comp_H_Coarse[event] = cval;
          pinptr->ss_comp_H_Fine[event] = fval;
          pinptr->ss_comp_L_Coarse[event] = cval;
          pinptr->ss_comp_L_Fine[event] = fval;
          pinptr->ss_clk_Coarse[event] = cval;
          pinptr->ss_clk_Fine[event] = fval;
       }
#endif
    }  //Pin Loop

    TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Exit -- EVc_FocusInfo::EVc_FocusInfo");
}  //EVc_TCal_FocusInfo::EVc_TCal_FocusInfo()

int32 EVc_TCal_FocusInfo::
EVc_GetData(EVc_TCalIntData datatype, int32 tchan)
{
   switch (datatype)
   {
      case EVc_File_PEC_SN:
      case EVc_File_BoardType:
      return (EVc_GetFileInfo(datatype, tchan));
//      case EVc_PS_Pin: return(pin_info[tchan].ps_tgen);
      case EVc_FPS_Pin:    return(pin_info[tchan].fps_tgen);
//      case EVc_PS_PinSync: return(pin_info[tchan].ps_sync); break;
//      case EVc_PSCaptSig:  return(pin_info[tchan].psgcapt_signature); break;
//      case EVc_BasePeriodOffset: return (BasePerOff()); break;
      case EVc_DeclaredPin: return(DeclPin(tchan));
      case EVc_DiffDriveRF_Cal: return(DiffDriveCal(tchan));
      default: printf("*****ERROR***** EVc_TCal_FocusInfo::EVc_GetData (int) passed invalid data type of %d!\n", datatype);
   }
   return 0;
}


void EVc_TCal_FocusInfo::
EVc_StuffData(EVc_TCalIntData datatype, int32 tchan, int32 inval)
{
   switch (datatype)
   {
      case EVc_File_PEC_SN:
      case EVc_File_BoardType:
      EVc_StuffFileInfo(datatype, tchan, inval);
      break;
//      case EVc_PS_Pin: pin_info[tchan].ps_tgen = inval; break;
      case EVc_FPS_Pin: pin_info[tchan].fps_tgen = inval; break;
      case EVc_TMBD_SN:
      case EVc_FACB_SN:
      EVc_StuffFileInfo(datatype, 0, inval);
      break;
//      case EVc_PS_PinNorm: PS_Tgen(tchan, inval); break;
//      case EVc_PS_PinSync: PS_Sync(tchan, inval); break;
//      case EVc_PSCaptSig:  PSCaptSig(tchan, inval); break;
//      case EVc_BasePeriodOffset: BasePerOff(inval); break;
      case EVc_DeclaredPin: DeclPin(tchan, inval);  break;
      case EVc_DiffDriveRF_Cal: DiffDriveCal(tchan, inval);  break;
      default: printf("*****ERROR***** EVc_TCal_FocusInfo::EVc_StuffData (int) passed invalid data type %d!\n", datatype);
   }
}

tr_float_t EVc_TCal_FocusInfo::
EVc_GetData(EVc_TCalFltData datatype, int32 tchan)
{
   switch (datatype)
   {
      case EVc_RTD:              return(pin_info[tchan].rtd);
      case EVc_DUT_FocusLength:  return(pin_info[tchan].lb_length);
      case EVc_WFCaptHigh:       return(pin_info[tchan].wfcapt_comphi);
      case EVc_WFCaptLow:        return(pin_info[tchan].wfcapt_complo);
      default: printf("*****ERROR***** EVc_TCal_FocusInfo::EVc_GetData (float) passed invalid data type of %d!\n", datatype);
   }
   return 0;
}


void EVc_TCal_FocusInfo::
EVc_StuffData(EVc_TCalFltData datatype, int32 tchan, tr_float_t inval)
{
   switch (datatype)
   {
      case EVc_RTD:              pin_info[tchan].rtd = inval; break;
      case EVc_DUT_FocusLength:  pin_info[tchan].lb_length = inval; break;
      case EVc_WFCaptHigh:       pin_info[tchan].wfcapt_comphi = inval; break;
      case EVc_WFCaptLow:        pin_info[tchan].wfcapt_complo = inval; break;
      case EVc_MaxLbLength:      MaxLBOffset(inval);  break;
      default: printf("*****ERROR***** EVc_TCal_FocusInfo::EVc_StuffData (float) passed invalid data type %d!\n", datatype);
   }
}


tr_float_t EVc_TCal_FocusInfo::
EVc_GetOffset(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 event)
{
   switch(datatype)
   {
      case EVc_DriveCal:
      return(pin_info[tchan].drive_offsets[mkrnum][event]);
      case EVc_CompCal:
      switch(mkrnum)
      {
         case EVc_CT1:
         return(pin_info[tchan].ct1_offsets[event]);
         case EVc_CT2:
         return(pin_info[tchan].ct2_offsets[event]);
         case EVc_CT3:
         return(pin_info[tchan].ct3_offsets[event]);
         case EVc_CT4:
         return(pin_info[tchan].ct4_offsets[event]);
      }
      default:
      return (TR_NO_FLOAT); 
   }
}  //EVc_TCal_FocusInfo::EVc_GetOffset


void EVc_TCal_FocusInfo::
EVc_StuffOffset(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 event, tr_float_t inval)
{
   switch(datatype)
   {
      case EVc_DriveCal:
      pin_info[tchan].drive_offsets[mkrnum][event] = inval;
      break;
      case EVc_CompCal:
      switch(mkrnum)
      {
         case EVc_CT1:
         pin_info[tchan].ct1_offsets[event] = inval;
         break;
         case EVc_CT2:
         pin_info[tchan].ct2_offsets[event] = inval;
         break;
         case EVc_CT3:
         pin_info[tchan].ct3_offsets[event] = inval;
         break;
         case EVc_CT4:
         pin_info[tchan].ct4_offsets[event] = inval;
         break;
      }
   }
}  //EVc_TCal_FocusInfo::EVc_StuffOffset

#if 0
//The following functions are used for source/sync data that is currently
//specific to the VX5 tester type only.  I'm removing them until we have
//some kind of source/sync capability again.
//-mpb- 2007/01/26
tr_float_t EVc_TCal_FocusInfo::
EVc_GetData(EVc_TCalFltData datatype, int32 tchan, EVc_SS_DataType ss_type)
{
   switch(datatype)
   {
      case EVc_SS_PathDiff:
      switch (ss_type)
      {
         case EVc_SS_CompHigh:
         return(pin_info[tchan].ss_comp_H_PathDiff);
         case EVc_SS_CompLow:
         return(pin_info[tchan].ss_comp_L_PathDiff);
      }
   }
   return(0.0);
}

void EVc_TCal_FocusInfo::
EVc_StuffData(EVc_TCalFltData datatype, int32 tchan, EVc_SS_DataType ss_type, tr_float_t inval)
{
   switch(datatype)
   {
      case EVc_SS_PathDiff:
      switch (ss_type)
      {
         case EVc_SS_CompHigh:
         pin_info[tchan].ss_comp_H_PathDiff = inval;
         break;
         case EVc_SS_CompLow:
         pin_info[tchan].ss_comp_L_PathDiff = inval;
         break;
      }
      break;
   }
}

tr_float_t EVc_TCal_FocusInfo::
EVc_GetData(EVc_TCalFltData datatype, int32 tchan, EVc_SS_DataType ss_type, EVc_DelayType dly_type, int32 dat_num)
{
   int32 channel = tchan;
   if ((tchan % 2) == 1)
      channel -= 1;  //Get data from even channel;

   switch(datatype)
   {
      case EVc_SS_CompDly:
      switch (ss_type)
      {
         case EVc_SS_CompHigh:
         switch(dly_type)
         {
            case EVc_CoarseDelay:
            return(pin_info[channel].ss_comp_H_Coarse[dat_num]);
            case EVc_FineDelay:
            return(pin_info[channel].ss_comp_H_Fine[dat_num]);
         }
         case EVc_SS_CompLow:
         switch(dly_type)
         {
            case EVc_CoarseDelay:
            return(pin_info[channel].ss_comp_L_Coarse[dat_num]);
            case EVc_FineDelay:
            return(pin_info[channel].ss_comp_L_Fine[dat_num]);
         }
      }
      case EVc_SS_ClkDly:
      switch(dly_type)
      {
         case EVc_CoarseDelay:
         return(pin_info[channel].ss_clk_Coarse[dat_num]);
         case EVc_FineDelay:       
         return(pin_info[channel].ss_clk_Fine[dat_num]);
      }
      case EVc_SS_Offset:
      switch (ss_type)
      {
         case EVc_SS_ClockInternal:
         switch(dly_type)
         {
            case EVc_Offset_DDRH:
            return(pin_info[tchan].ss_Int_clk[0]);
            case EVc_Offset_DDRL:
            return(pin_info[tchan].ss_Int_clk[1]);
            case EVc_Offset_SDR:
            return(pin_info[tchan].ss_Int_clk[2]);
         }
         case EVc_SS_ClockExternal:
         switch(dly_type)
         {
            case EVc_Offset_DDRH:
            return(pin_info[tchan].ss_Ext_clk[0]);
            case EVc_Offset_DDRL:
            return(pin_info[tchan].ss_Ext_clk[1]);
            case EVc_Offset_SDR:
            return(pin_info[tchan].ss_Ext_clk[2]);
         }
      }
   }
   return(0.0);
}  //EVc_TCal_FocusInfo::GetData


void EVc_TCal_FocusInfo::
EVc_StuffData(EVc_TCalFltData datatype, int32 tchan, EVc_SS_DataType ss_type, EVc_DelayType dly_type, int32 dat_num, double inval)
{
   int32 channel = tchan;
   if ((tchan % 2) == 1)
      channel -= 1;  //Get data from even channel;

   switch(datatype)
   {
      case EVc_SS_CompDly:
      switch (ss_type)
      {
         case EVc_SS_CompHigh:
         switch(dly_type)
         {
            case EVc_CoarseDelay:
            pin_info[channel].ss_comp_H_Coarse[dat_num] = inval;
            break;
            case EVc_FineDelay:
            pin_info[channel].ss_comp_H_Fine[dat_num] = inval;
            break;
         }
         break;
         case EVc_SS_CompLow:
         switch(dly_type)
         {
            case EVc_CoarseDelay:
            pin_info[channel].ss_comp_L_Coarse[dat_num] = inval;
            break;
            case EVc_FineDelay:
            pin_info[channel].ss_comp_L_Fine[dat_num] = inval;
            break;
         }
         break;
      }
      break;
      case EVc_SS_ClkDly:
      switch(dly_type)
      {
         case EVc_CoarseDelay:
         pin_info[channel].ss_clk_Coarse[dat_num] = inval;
         break;
         case EVc_FineDelay:
         pin_info[channel].ss_clk_Fine[dat_num] = inval;
         break;
      }
      break;
      case EVc_SS_Offset:
      switch (ss_type)
      {
         case EVc_SS_ClockInternal:
         switch(dly_type)
         {
            case EVc_Offset_DDRH:
            pin_info[tchan].ss_Int_clk[0] = inval;
            break;
            case EVc_Offset_DDRL:
            pin_info[tchan].ss_Int_clk[1] = inval;
            break;
            case EVc_Offset_SDR:
            pin_info[tchan].ss_Int_clk[2] = inval;
            break;
         }
         break;
         case EVc_SS_ClockExternal:
         switch(dly_type)
         {
            case EVc_Offset_DDRH:
            pin_info[tchan].ss_Ext_clk[0] = inval;
            break;
            case EVc_Offset_DDRL:
            pin_info[tchan].ss_Ext_clk[1] = inval;
            break;
            case EVc_Offset_SDR:
            pin_info[tchan].ss_Ext_clk[2] = inval;
            break;
         }
      }
      break;
   }
}  //EVc_TCal_FocusInfo::StuffData
//End of source/sync spicific info
#endif

// ***** StuffCalFactors *****
//Stuff the cal factors the current object into grpinfo
void EVc_TCal_FocusInfo::
EVc_StuffCalFactors(int32 channel, EVk_timing_full_cal_t *calinfo)
{
   int32 eventnum;

   for (eventnum = 0; eventnum < EVc_MAX_DRIVE_DATA_INDEX; eventnum++)
   {
      calinfo->t1_cal[eventnum] = EVc_GetOffset(EVc_DriveCal, channel, EVc_T1, eventnum);
      calinfo->t2_cal[eventnum] = EVc_GetOffset(EVc_DriveCal, channel, EVc_T2, eventnum);
      calinfo->t3_cal[eventnum] = EVc_GetOffset(EVc_DriveCal, channel, EVc_T3, eventnum);
      calinfo->t4_cal[eventnum] = EVc_GetOffset(EVc_DriveCal, channel, EVc_T4, eventnum);
   }

   for (eventnum = 0; eventnum < EVc_MAX_CT1_DATA_INDEX; eventnum++)
      calinfo->ct1_cal[eventnum] = EVc_GetOffset(EVc_CompCal, channel, EVc_CT1, eventnum);

   //Set CT1 OW_FLOAT and OW_VALID to an average of OW_HIGH and OW_LOW
   float open_ct1 = (EVc_GetOffset(EVc_CompCal, channel, EVc_CT1, EVc_COMP_OW_HIGH_DATA) + EVc_GetOffset(EVc_CompCal, channel, EVc_CT1, EVc_COMP_OW_LOW_DATA)) / 2;
   calinfo->ct1_cal[EVc_COMP_OW_FLOAT_DATA] = open_ct1;
   calinfo->ct1_cal[EVc_COMP_OW_VALID_DATA] = open_ct1;

   for (eventnum = 0; eventnum < EVc_MAX_CT2_DATA_INDEX; eventnum++)
      calinfo->ct2_cal[eventnum] = EVc_GetOffset(EVc_CompCal, channel, EVc_CT2, eventnum);

   //Set CT2 CW_FLOAT and CW_VALID to an average of CW_HIGH and CW_LOW
   float close_ct2 = (EVc_GetOffset(EVc_CompCal, channel, EVc_CT2, EVc_COMP_CW_HIGH_DATA) + EVc_GetOffset(EVc_CompCal, channel, EVc_CT2, EVc_COMP_CW_LOW_DATA)) / 2;
   calinfo->ct2_cal[EVc_COMP_CW_FLOAT_DATA] = close_ct2;
   calinfo->ct2_cal[EVc_COMP_CW_VALID_DATA] = close_ct2;
	

   for (eventnum = 0; eventnum < EVc_MAX_CT1_DATA_INDEX; eventnum++)
      calinfo->ct3_cal[eventnum] = EVc_GetOffset(EVc_CompCal, channel, EVc_CT3, eventnum);

   //Set CT3 OW_FLOAT and OW_VALID to an average of OW_HIGH and OW_LOW
   float open_ct3 = (EVc_GetOffset(EVc_CompCal, channel, EVc_CT3, EVc_COMP_OW_HIGH_DATA) + EVc_GetOffset(EVc_CompCal, channel, EVc_CT3, EVc_COMP_OW_LOW_DATA)) / 2;
   calinfo->ct3_cal[EVc_COMP_OW_FLOAT_DATA] = open_ct1;
   calinfo->ct3_cal[EVc_COMP_OW_VALID_DATA] = open_ct1;

   for (eventnum = 0; eventnum < EVc_MAX_CT2_DATA_INDEX; eventnum++)
      calinfo->ct4_cal[eventnum] = EVc_GetOffset(EVc_CompCal, channel, EVc_CT4, eventnum);

   //Set CT4 CW_FLOAT and CW_VALID to an average of CW_HIGH and CW_LOW
   float close_ct4 = (EVc_GetOffset(EVc_CompCal, channel, EVc_CT4, EVc_COMP_CW_HIGH_DATA) + EVc_GetOffset(EVc_CompCal, channel, EVc_CT4, EVc_COMP_CW_LOW_DATA)) / 2;
   calinfo->ct4_cal[EVc_COMP_CW_FLOAT_DATA] = close_ct2;
   calinfo->ct4_cal[EVc_COMP_CW_VALID_DATA] = close_ct2;

   calinfo->wf_capt_cal_hi = WFCapt_HighComp(channel);
   calinfo->wf_capt_cal_lo = WFCapt_LowComp(channel);

   calinfo->decl_pin = DeclPin(channel);

   calinfo->ps_tgen =  PS_Tgen(channel);
   calinfo->fps_tgen = FPS_Tgen(channel);

   calinfo->rtd = RTD(channel);

   calinfo->diff_DriveCal = DiffDriveCal(channel);
#if 0
//The following functions are used for source/sync data that is currently
//specific to the VX5 tester type only.  I'm removing them until we have
//some kind of source/sync capability again.
//-mpb- 2007/01/26
   if (ev_ts ->UserConfig.GetTesterType() == EVX_VX5)  //if Javelin tester
   {
      calinfo->ss_CompPathDiffH = EVc_GetData(EVc_SS_PathDiff, channel, EVc_SS_CompHigh);
      calinfo->ss_CompPathDiffL = EVc_GetData(EVc_SS_PathDiff, channel, EVc_SS_CompLow);
      calinfo->ss_InternalClkOff[0] = EVc_GetData(EVc_SS_Offset, channel, EVc_SS_ClockInternal, EVc_Offset_DDRH, 0);
      calinfo->ss_InternalClkOff[1] = EVc_GetData(EVc_SS_Offset, channel, EVc_SS_ClockInternal, EVc_Offset_DDRL, 0);
      calinfo->ss_InternalClkOff[2] = EVc_GetData(EVc_SS_Offset, channel, EVc_SS_ClockInternal, EVc_Offset_SDR, 0);
      calinfo->ss_ExternalClkOff[0] = EVc_GetData(EVc_SS_Offset, channel, EVc_SS_ClockExternal, EVc_Offset_DDRH, 0);
      calinfo->ss_ExternalClkOff[1] = EVc_GetData(EVc_SS_Offset, channel, EVc_SS_ClockExternal, EVc_Offset_DDRL, 0);
      calinfo->ss_ExternalClkOff[2] = EVc_GetData(EVc_SS_Offset, channel, EVc_SS_ClockExternal, EVc_Offset_SDR, 0);
      for (eventnum = 0; eventnum < EVc_NUM_SS_VERN_BITS; eventnum++)
      {
         calinfo->ss_CompHighDlyCoarse[eventnum] = EVc_GetData(EVc_SS_CompDly, channel, EVc_SS_CompHigh, EVc_CoarseDelay, eventnum);
         calinfo->ss_CompHighDlyFine[eventnum]   = EVc_GetData(EVc_SS_CompDly, channel, EVc_SS_CompHigh, EVc_FineDelay, eventnum);
         calinfo->ss_CompLowDlyCoarse[eventnum] = EVc_GetData(EVc_SS_CompDly, channel, EVc_SS_CompLow, EVc_CoarseDelay, eventnum);
         calinfo->ss_CompLowDlyFine[eventnum]   = EVc_GetData(EVc_SS_CompDly, channel, EVc_SS_CompLow, EVc_FineDelay, eventnum);
         calinfo->ss_ClkDlyCoarse[eventnum] = EVc_GetData(EVc_SS_ClkDly, channel, EVc_SS_CompHigh, EVc_CoarseDelay, eventnum);
         calinfo->ss_ClkDlyFine[eventnum]   = EVc_GetData(EVc_SS_ClkDly, channel, EVc_SS_CompHigh, EVc_FineDelay, eventnum);
      }
   }
#endif
}  //EVc_FocusInfo::EVc_StuffCalFactors


boolean EVc_TCal_FocusInfo::
EVc_WriteFocusFile(boolean append_thnum, evK_CalFileType file_type)
{
    TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Enter -- EVc_FocusInfo::EVc_WriteFocusFile");

    boolean retval = TRUE;  //Assume OK
    int32 pinnum, grpnum;
    int32 pin_st, pin_sp, loop_sp;
    int ttype = ev_ts -> UserConfig.GetTesterType();
    VFile focus(256, "EVc_FocusInfo::EVc_WriteFocusFile", TRUE);

    if (!focus.fileopen(CalName(), append_thnum ? 1 : -1, "wb"))
    {
       retval = FALSE;  // failed to open file
    }
    else
    {      
       //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
          printf("Saving to file %s\n", EV_NS(focus.path));

       FileRev(EVc_FOCUSCAL_FILE_REV);

       EVc_WriteFileHeader(&focus, file_type);

       fprintf(focus.file,"Base Period Offset  %d\n\n", BasePerOff());

       fprintf(focus.file,"Minimum Search %10.5fnS\n", MinSearchValue() * 1e9);
       fprintf(focus.file,"Maximum Loadboard Offset %10.5fnS\n", MaxLBOffset() * 1e9);

       fprintf(focus.file,"\n#####################################################\n\n");

       int32 max_grps;
       if (ttype == EVX_FX1)
          max_grps = 64;
       else
          max_grps = EVc_MAX_GROUPS;

       for (grpnum = 0; grpnum < max_grps; grpnum++)
       {
          if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

          pin_st = grpnum * 16;
          pin_sp = pin_st + 15;
          loop_sp = pin_sp + 1;
          fprintf(focus.file,"Group information\n");
          fprintf(focus.file,"\n");
          switch(ev_ts->UserConfig.FX_BoardChan_Map[pin_st])
          {
             case EVb_PECHS:
                fprintf(focus.file,"--      PEC-HS Pins\n");
             break;
             case EVb_PECFXHV:
                fprintf(focus.file,"--      PEC-HV Pins\n");
             break;
             case EVb_PECFX2:
                fprintf(focus.file,"--      PEC-FX2 Pins\n");
             break;
             case EVb_PECFX:
                fprintf(focus.file,"--      PEC-FX Pins\n");
             break;
             default:
                fprintf(focus.file,"--      PEC Pins\n");
             break;
          }
          fprintf(focus.file,"--      %03d - %03d\n", pin_st, pin_sp);
          fprintf(focus.file,"Board Type %d\n", EVc_GetFileInfo(EVc_File_BoardType, grpnum));
          fprintf(focus.file,"S/N     0x%X\n\n", EVc_GetFileInfo(EVc_File_PEC_SN, grpnum));

          fprintf(focus.file,"\n  -------------------- Per-pin Information -------------------- \n");
          for (pinnum = pin_st; pinnum < loop_sp; pinnum++)
          {
             if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

             fprintf(focus.file, "                    Loadboard\n");  //     PEC\n");
             fprintf(focus.file, "                    Length\n");     //     Temp\n");
             fprintf(focus.file, "Channel  %3d        %10.5fnS\n\n",   //      %7.3fnS\n\n",
                     pinnum,
                     LB_Length(pinnum) * 1e9);

             if ((file_type != EVc_Focus_Cal) && (file_type != EVc_Focus_Cal_DCV))
             {
                fprintf(focus.file,"             \n");
                fprintf(focus.file,"         Norm\n");
                fprintf(focus.file,"Pin PS    %3d\n\n",
                        PS_Tgen(pinnum));
             }

             if ((file_type != EVc_Focus_Cal) && (file_type != EVc_Focus_Cal_DCV))
             {
                fprintf(focus.file,"                         \n");
                fprintf(focus.file,"PS Signature    %3d\n\n", PSCaptSig(pinnum));
             }

             if ((file_type == EVc_Focus_Cal) || (file_type == EVc_Focus_Cal_DCV))
             {
                if (file_type != EVc_Focus_Cal_DCV)
                {
                    fprintf(focus.file,"                         \n");
                    fprintf(focus.file,"Declared Pin    %d\n\n", DeclPin(pinnum));
                }

                if ((ev_ts->UserConfig.FX_BoardChan_Map[pinnum] == EVb_PECFX2) ||
                    (ev_ts->UserConfig.FX_BoardChan_Map[pinnum] == EVb_PECHS))
                {
                   fprintf(focus.file,"                         \n");
                   fprintf(focus.file,"Diff Pin Cal    0x%X\n\n", DiffDriveCal(pinnum));
                }
             }

             fprintf(focus.file,"     RTD Value     FPS Offset\n");
             fprintf(focus.file,"RTD  %7.3fnS     %d\n\n",
                     RTD(pinnum) * 1e9, 
                     FPS_Tgen(pinnum));

             fprintf(focus.file,"\n  -------------------- Drive Offset Values -------------------- \n");
             fprintf(focus.file,"          Data Rise       Data Fall       ON                OFF\n");
             fprintf(focus.file,"T1     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T1, EVc_DRIVE_RISE_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T1, EVc_DRIVE_FALL_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T1, EVc_DRIVE_ON_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T1, EVc_DRIVE_OFF_DATA) * 1e9);
             fprintf(focus.file,"T2     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T2, EVc_DRIVE_RISE_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T2, EVc_DRIVE_FALL_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T2, EVc_DRIVE_ON_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T2, EVc_DRIVE_OFF_DATA) * 1e9);
             fprintf(focus.file,"T3     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T3, EVc_DRIVE_RISE_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T3, EVc_DRIVE_FALL_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T3, EVc_DRIVE_ON_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T3, EVc_DRIVE_OFF_DATA) * 1e9);
             fprintf(focus.file,"T4     %10.5fnS     %10.5fnS     %10.5fnS     %10.5fnS\n",
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T4, EVc_DRIVE_RISE_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T4, EVc_DRIVE_FALL_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T4, EVc_DRIVE_ON_DATA) * 1e9,
                     EVc_GetOffset(EVc_DriveCal, pinnum, EVc_T4, EVc_DRIVE_OFF_DATA) * 1e9);

             if (file_type != EVc_Focus_Cal)  //Add compare offsets to non-focus_cal files.
             {
                fprintf(focus.file,"\n  -------------------- Comp Offsets -------------------- \n");
                fprintf(focus.file,"                 Edge Mode                          Window Mode                    Edge Mode Invert\n");
                fprintf(focus.file,"         ES1 Low           ES1 High           Open Low         Open High          ES1 LowI          ES1 HighI\n");
                fprintf(focus.file,"CT1   %10.5fnS      %10.5fnS       %10.5fnS     %10.5fnS      %10.5fnS     %10.5fnS\n\n",
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_ES1_LOW_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_ES1_HIGH_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_OW_LOW_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_OW_HIGH_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_ES1_LOWI_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_ES1_HIGHI_DATA) * 1e9);
                fprintf(focus.file,"                 Edge Mode                          Window Mode                    Edge Mode Invert\n");
                fprintf(focus.file,"         ES2 Low           ES2 High           Close Low        Close High         ES2 LowI          ES2 HighI\n");
                fprintf(focus.file,"CT2   %10.5fnS      %10.5fnS       %10.5fnS     %10.5fnS      %10.5fnS     %10.5fnS\n\n",
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_ES2_LOW_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_ES2_HIGH_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_CW_LOW_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_CW_HIGH_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_ES2_LOWI_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_ES2_HIGHI_DATA) * 1e9);
                fprintf(focus.file,"                 Edge Mode                          Window Mode                    Edge Mode Invert\n");
                fprintf(focus.file,"         ES1 Low           ES1 High           Open Low         Open High          ES1 LowI          ES1 HighI\n");
                fprintf(focus.file,"CT3   %10.5fnS      %10.5fnS       %10.5fnS     %10.5fnS      %10.5fnS     %10.5fnS\n\n",
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_ES1_LOW_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_ES1_HIGH_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_OW_LOW_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_OW_HIGH_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_ES1_LOWI_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_ES1_HIGHI_DATA) * 1e9);
                   ;
                fprintf(focus.file,"                 Edge Mode                          Window Mode                    Edge Mode Invert\n");
                fprintf(focus.file,"         ES2 Low           ES2 High           Close Low        Close High         ES2 LowI          ES2 HighI\n");
                fprintf(focus.file,"CT4   %10.5fnS      %10.5fnS       %10.5fnS     %10.5fnS      %10.5fnS     %10.5fnS\n\n",
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_ES2_LOW_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_ES2_HIGH_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_CW_LOW_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_CW_HIGH_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_ES2_LOWI_DATA) * 1e9,
                        EVc_GetOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_ES2_HIGHI_DATA) * 1e9);

                fprintf(focus.file,"\n  -------------------- WF Capture Offsets -------------------- \n");
                fprintf(focus.file,"WFC_High  %10.5fnS\n", WFCapt_HighComp(pinnum) * 1e9);
                fprintf(focus.file,"WFC_Low  %10.5fnS\n\n", WFCapt_LowComp(pinnum) * 1e9);
             }  //if not focus_cal file

#if 0
//The following data is used for the source/sync function that is currently
//specific to the VX5 tester type only.  I'm removing them until we have
//some kind of source/sync capability again.
             if (ev_ts ->UserConfig.GetTesterType() == EVX_VX5)  //if Javelin tester
             {
                //Source / Sync data goes here
                fprintf(focus.file,"\n  -------------------- Source / Sync Data -------------------- \n");
                if (file_type != EVc_Focus_Cal)  //Add S/S path delay values to non-focus_cal files.
                {
                   fprintf(focus.file,"             High          Low\n");
                   fprintf(focus.file,"Comp Path  %10.5fnS  %10.5fnS\n\n",
                           EVc_GetData(EVc_SS_PathDiff, pinnum, EVc_SS_CompHigh) * 1e9,
                           EVc_GetData(EVc_SS_PathDiff, pinnum, EVc_SS_CompLow) * 1e9);
                }

                fprintf(focus.file,"                         DDRH           DDRL           SDR\n");
                fprintf(focus.file,"Clock Offset Internal %10.5fnS   %10.5fnS   %10.5fnS\n",
                        EVc_GetData(EVc_SS_Offset, pinnum, EVc_SS_ClockInternal, EVc_Offset_DDRH, 0) * 1e9,
                        EVc_GetData(EVc_SS_Offset, pinnum, EVc_SS_ClockInternal, EVc_Offset_DDRL, 0) * 1e9,
                        EVc_GetData(EVc_SS_Offset, pinnum, EVc_SS_ClockInternal, EVc_Offset_SDR, 0) * 1e9);
                fprintf(focus.file,"Clock Offset External %10.5fnS   %10.5fnS   %10.5fnS\n",
                        EVc_GetData(EVc_SS_Offset, pinnum, EVc_SS_ClockExternal, EVc_Offset_DDRH, 0) * 1e9,
                        EVc_GetData(EVc_SS_Offset, pinnum, EVc_SS_ClockExternal, EVc_Offset_DDRL, 0) * 1e9,
                        EVc_GetData(EVc_SS_Offset, pinnum, EVc_SS_ClockExternal, EVc_Offset_SDR, 0) * 1e9);

                if (file_type != EVc_Focus_Cal)  //Add S/S delay cal values to non-focus_cal files.
                {
                   if ((pinnum % 2) == 0)  //if EVEN pin
                   {
                      fprintf(focus.file,"\n");
                      //Bits             0        1        2        3        4        5
                      //Comp H Coarse    0.0000   1.1111   2.2222   3.3333   4.4444   5.5555
                      //Comp H Fine      0.0000   1.1111   2.2222   3.3333   4.4444   5.5555
                      //Comp L Coarse    0.0000   1.1111   2.2222   3.3333   4.4444   5.5555
                      //Comp L Fine      0.0000   1.1111   2.2222   3.3333   4.4444   5.5555
                      int tmpcnt;
                      fprintf(focus.file,"Comp Delay Bit Values\n");
                      fprintf(focus.file,"            Bit      0            1            2            3            4            5\n");
                      fprintf(focus.file,"Comp High Coarse ");
                      for (tmpcnt = 0; tmpcnt < 6; tmpcnt++)
                         fprintf(focus.file,"%10.5fnS ", EVc_GetData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, tmpcnt) * 1e9);
                      fprintf(focus.file,"\nComp High Fine   ");
                      for (tmpcnt = 0; tmpcnt < 6; tmpcnt++)
                         fprintf(focus.file,"%10.5fnS ", EVc_GetData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, tmpcnt) * 1e9);
                      fprintf(focus.file,"\nComp Low Coarse  ");
                      for (tmpcnt = 0; tmpcnt < 6; tmpcnt++)
                         fprintf(focus.file,"%10.5fnS ", EVc_GetData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_CoarseDelay, tmpcnt) * 1e9);
                      fprintf(focus.file,"\nComp Low Fine    ");
                      for (tmpcnt = 0; tmpcnt < 6; tmpcnt++)
                         fprintf(focus.file,"%10.5fnS ", EVc_GetData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_FineDelay, tmpcnt) * 1e9);
                      fprintf(focus.file,"\n\n");
                      fprintf(focus.file,"\nClock Delay Bit Values\n");
                      fprintf(focus.file,"            Bit      0            1            2            3            4            5\n");
                      fprintf(focus.file,"Clock Coarse     ");
                      for (tmpcnt = 0; tmpcnt < 6; tmpcnt++)
                         fprintf(focus.file,"%10.5fnS ", EVc_GetData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, tmpcnt) * 1e9);
                      fprintf(focus.file,"\nClock Fine       ");
                      for (tmpcnt = 0; tmpcnt < 6; tmpcnt++)
                         fprintf(focus.file,"%10.5fnS ", EVc_GetData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, tmpcnt) * 1e9);
                      fprintf(focus.file,"\n");
                   }  //if EVEN pin
                }
             }  //if Javelin tester
#endif
             fprintf(focus.file,"\n#####################################################\n\n");
          }  //Pin Loop
       }  //Group Loop
    }  //else file opened OK

    TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Exit -- EVc_FocusInfo::EVc_WriteFocusFile");

    return(retval);
}  //EVc_WriteFocusFile

//boolean EVc_FocusInfo::ReadFocusFile()
//Loads from focus file into the board_info array.
boolean EVc_TCal_FocusInfo::
EVc_ReadFocusFile()
{
    const int32 LOCBUFSIZE = 256;
    boolean retval = TRUE;  //Assume OK

    TR_DEBUG1(TIMING_CAL, BIT_0, FALSE, "Enter -- EVc_FocusInfo::EVc_ReadFocusFile %s", CalName());

    //Scan input ASCII file and stuff the appropriate data structure with the values.
    tr_float_t /*offset,*/ off1, off2, off3, off4, off5, off6;
    int32 misc1, misc2, misc3, misc4, misc5, misc6, misc7, misc8;
    int32 pinnum = -1, Num, grpcnt = -1;
    char iinline[1024];
    char rg_name[128];
    char rg_name2[128];
    char rg_name3[128];
    memset(&iinline, (char)0, sizeof(iinline));
    memset(&rg_name, (char)0, sizeof(rg_name));
    memset(&rg_name2, (char)0, sizeof(rg_name2));
    memset(&rg_name3, (char)0, sizeof(rg_name3));

    VFile focus(256, "EVc_FocusInfo::EVc_ReadFocusFile");

    bool fopenStat = FALSE;

//    //If we're being passes 'timing' for a file name append the
//    //TH number to maintain backwards compatability.
    if ((strcmp(CalName(), "timing") == 0) ||
	(strcmp(CalName(), "diag_STD") == 0) ||
	(strcmp(CalName(), "diag_MUX") == 0))
       fopenStat = focus.fileopen(CalName(), 1, "r");
    else
	fopenStat = focus.fileopen(CalName(), -1, "r");  //don't use TH num

   if (!fopenStat)
    {
       printf("EVc_FocusInfo::EVc_ReadFocusFile Cannot open focus calibration file %s\n", EV_NS(CalName()));
       retval = FALSE;
    }
    else
    {
       FileRev(1.0);  //default_value

       while (GetNextValidLine(focus.file, iinline) && (pinnum < (PINS_PER_TPA * MAX_TPA)))
       {
          misc1 = misc2 = misc3 = misc4 = misc5 = misc6 = misc7 = misc8 = 0;  //Initialize to know value every time in case of bad scanf.
          /*offset =*/ off1 = off2 = off3 = off4 = off5 = off6 = 0.0;             //Ditto.

          switch(iinline[0])
          {
             case 'B':  //Base Period Offset
             if (iinline[1] == 'a')
             {
                Num = sscanf(iinline, "%127s, %127s, %127s, %d", rg_name, rg_name2, rg_name3, &misc1);
                BasePerOff(misc1);
             }
             break;
             case 'C':  //Compare marker or channel info
             Num = sscanf(iinline, "%127s", rg_name);
             if (strcmp(rg_name, "Channel") == 0)
             {
                Num = sscanf(iinline,"%127s %d %fnS", rg_name, &misc1, &off1);

                if ((pinnum + 1) != misc1)
                {
                   printf("***ERROR***  pin count (%d) does not equal file info (%d)!\n", pinnum, misc1);
                   break;
                }

                pinnum++;  //Increment pin counter
                LB_Length(pinnum, off1 * 1e-9);
             }
#if 0
//The following functions are used for source/sync data that is currently
//specific to the VX5 tester type only.  I'm removing them until we have
//some kind of source/sync capability again.
             else if (strcmp(rg_name, "Comp") == 0)
             {
                if (iinline[5] == 'P')
                {
                   //Comp Path
                   Num = sscanf(iinline, "%s %s %fnS %fnS",
                                rg_name, rg_name2, &off1, &off2);
                   EVc_StuffData(EVc_SS_PathDiff, pinnum, EVc_SS_CompHigh, off1 * 1e-9);
                   EVc_StuffData(EVc_SS_PathDiff, pinnum, EVc_SS_CompLow, off2 * 1e-9);
                }
                else if ((iinline[5] == 'H') || (iinline[5] == 'L'))
                {
                   //Comp High/Low Coarse/Fine
                   Num = sscanf(iinline, "%s %s %s %fnS %fnS %fnS %fnS %fnS %fnS",
                                rg_name, rg_name2, rg_name3, &off1, &off2, &off3, &off4, &off5, &off6);
                   if (strcmp(rg_name2, "High") == 0)
                   {
                      if (strcmp(rg_name3, "Coarse") == 0)
                      {
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 0, off1 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 1, off2 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 2, off3 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 3, off4 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 4, off5 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 5, off6 * 1e-9);
                      }
                      else if (strcmp(rg_name3, "Fine") == 0)
                      {
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 0, off1 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 1, off2 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 2, off3 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 3, off4 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 4, off5 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 5, off6 * 1e-9);
                      }
                   }
                   else if (strcmp(rg_name2, "Low") == 0)
                   {
                      if (strcmp(rg_name3, "Coarse") == 0)
                      {
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_CoarseDelay, 0, off1 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_CoarseDelay, 1, off2 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_CoarseDelay, 2, off3 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_CoarseDelay, 3, off4 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_CoarseDelay, 4, off5 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_CoarseDelay, 5, off6 * 1e-9);
                      }
                      else if (strcmp(rg_name3, "Fine") == 0)
                      {
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_FineDelay, 0, off1 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_FineDelay, 1, off2 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_FineDelay, 2, off3 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_FineDelay, 3, off4 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_FineDelay, 4, off5 * 1e-9);
                         EVc_StuffData(EVc_SS_CompDly, pinnum, EVc_SS_CompLow, EVc_FineDelay, 5, off6 * 1e-9);
                      }
                   }
                }
             }
             else if (strcmp(rg_name, "Clock") == 0)
             {
                if (iinline[6] == 'O')
                {
                   //Clock Offsets
                   Num = sscanf(iinline, "%s %s %s %fnS %fnS %fnS", rg_name, rg_name2, rg_name3, &off1, &off2, &off3);
                   if (iinline[13] == 'I')
                   {
                      EVc_StuffData(EVc_SS_Offset, pinnum, EVc_SS_ClockInternal, EVc_Offset_DDRH, 0, off1 * 1e-9);
                      EVc_StuffData(EVc_SS_Offset, pinnum, EVc_SS_ClockInternal, EVc_Offset_DDRL, 0, off2 * 1e-9);
                      EVc_StuffData(EVc_SS_Offset, pinnum, EVc_SS_ClockInternal, EVc_Offset_SDR,  0, off3 * 1e-9);
                   }
                   else if (iinline[13] == 'E')
                   {
                      EVc_StuffData(EVc_SS_Offset, pinnum, EVc_SS_ClockExternal, EVc_Offset_DDRH, 0, off1 * 1e-9);
                      EVc_StuffData(EVc_SS_Offset, pinnum, EVc_SS_ClockExternal, EVc_Offset_DDRL, 0, off2 * 1e-9);
                      EVc_StuffData(EVc_SS_Offset, pinnum, EVc_SS_ClockExternal, EVc_Offset_SDR,  0, off3 * 1e-9);
                   }
                }
                else if ((iinline[6] == 'C') || (iinline[6] == 'F'))
                {
                   //Clock Coarse/Fine
                   Num = sscanf(iinline, "%s %s %fnS %fnS %fnS %fnS %fnS %fnS",
                                rg_name, rg_name2, &off1, &off2, &off3, &off4, &off5, &off6);
                   if (strcmp(rg_name2, "Coarse") == 0)
                   {
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 0, off1 * 1e-9);
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 1, off2 * 1e-9);
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 2, off3 * 1e-9);
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 3, off4 * 1e-9);
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 4, off5 * 1e-9);
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_CoarseDelay, 5, off6 * 1e-9);
                   }
                   else if (strcmp(rg_name2, "Fine") == 0)
                   {
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 0, off1 * 1e-9);
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 1, off2 * 1e-9);
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 2, off3 * 1e-9);
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 3, off4 * 1e-9);
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 4, off5 * 1e-9);
                      EVc_StuffData(EVc_SS_ClkDly, pinnum, EVc_SS_CompHigh, EVc_FineDelay, 5, off6 * 1e-9);
                   }
                }
             }
//End of source/sync spicific info
#endif
             else
             {
                if (strcmp(rg_name, "CT1") == 0)
                {
                   Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_ES1_LOW_DATA, off1 * 1e-9);
                   //Set ES1 float value to average of high/low
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_ES1_FLOAT_DATA, ((off1 + off2) / 2) * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_ES1_HIGH_DATA, off2 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_OW_LOW_DATA, off3 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_OW_HIGH_DATA, off4 * 1e-9);
                   //Set OW float value to average of high/low
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_OW_FLOAT_DATA, ((off3 + off4) / 2) * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_ES1_LOWI_DATA, off5 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT1, EVc_COMP_ES1_HIGHI_DATA, off6 * 1e-9);
                }
                else if (strcmp(rg_name, "CT2") == 0)
                {
                   Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_ES2_LOW_DATA, off1 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_ES2_HIGH_DATA, off2 * 1e-9);
                   //Set ES2 float value to average of high/low
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_ES2_FLOAT_DATA, ((off1 + off2) / 2) * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_CW_LOW_DATA, off3 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_CW_HIGH_DATA, off4 * 1e-9);
                   //Set CW float value to average of high/low
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_CW_FLOAT_DATA, ((off3 + off4) / 2) * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_ES2_LOWI_DATA, off5 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT2, EVc_COMP_ES2_HIGHI_DATA, off6 * 1e-9);
                }
                else if (strcmp(rg_name, "CT3") == 0)
                {
                   Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_ES1_LOW_DATA, off1 * 1e-9);
                   //Set ES1 float value to average of high/low
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_ES1_FLOAT_DATA, ((off1 + off2) / 2) * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_ES1_HIGH_DATA, off2 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_OW_LOW_DATA, off3 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_OW_HIGH_DATA, off4 * 1e-9);
                   //Set OW float value to average of high/low
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_OW_FLOAT_DATA, ((off3 + off4) / 2) * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_ES1_LOWI_DATA, off5 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT3, EVc_COMP_ES1_HIGHI_DATA, off6 * 1e-9);
                }
                else if (strcmp(rg_name, "CT4") == 0)
                {
                   Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS %fnS %fnS",
                                rg_name, &off1, &off2, &off3, &off4, &off5, &off6);

                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_ES2_LOW_DATA, off1 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_ES2_HIGH_DATA, off2 * 1e-9);
                   //Set ES2 float value to average of high/low
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_ES2_FLOAT_DATA, ((off1 + off2) / 2) * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_CW_LOW_DATA, off3 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_CW_HIGH_DATA, off4 * 1e-9);
                   //Set CW float value to average of high/low
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_CW_FLOAT_DATA, ((off3 + off4) / 2) * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_ES2_LOWI_DATA, off5 * 1e-9);
                   EVc_StuffOffset(EVc_CompCal, pinnum, EVc_CT4, EVc_COMP_ES2_HIGHI_DATA, off6 * 1e-9);
                }
             }
             break;
             case 'D':  //Declared Pin, Diff Pin Cal
             if (iinline[1] == 'e')  //Declared Pin
             {
                Num = sscanf(iinline,"%127s %127s %x", rg_name, rg_name2, &misc1);
                EVc_StuffData(EVc_DeclaredPin, pinnum, misc1);
             }
             else if (iinline[1] == 'i')  //Diff Pin Cal
             {
                Num = sscanf(iinline,"%127s %127s %127s %x", rg_name, rg_name2, rg_name3, (unsigned int*)&misc1);  //SPR 161389
                EVc_StuffData(EVc_DiffDriveRF_Cal, pinnum, misc1);
             }
             break;
             case 'F':  //File info and FARM PS
             if (iinline[1] == 'i')
             {
                // Num = sscanf(iinline,"%s %s %fnS", rg_name, rg_name2, &off1);
                if ((Num = sscanf(iinline,"%*s %*s %f", &off1)))
                   FileRev((tr_float_t)off1);
             }
             else if (iinline[1] == 'A')  //FACB S/N
             {
                Num = sscanf(iinline,"%127s %127s %x", rg_name, rg_name2, (unsigned int*)&misc1);
                EVc_StuffData(EVc_FACB_SN, 0, misc1);
             }
             break;
             case 'M':  //Min drive search, Max LB offset
             Num = sscanf(iinline, "%127s", rg_name);
             if (strcmp(rg_name, "Minimum") == 0)  //Minimum Search
             {
                Num = sscanf(iinline,"%127s %127s %fnS", rg_name, rg_name2, &off1);
                MinSearchValue(off1 * 1e-9);
             }
             else if (strcmp(rg_name, "Maximum") == 0)  //Maximum Loadboard Offset
             {
                Num = sscanf(iinline,"%127s %127s %127s %fnS", rg_name, rg_name2, rg_name3, &off1);
                MaxLBOffset(off1 * 1e-9);
             }
             break;
             case 'P':
             if (iinline[1] == 'i')  //Pin PS
             {
                Num = sscanf(iinline,"%127s %127s %d", rg_name, rg_name2, &misc1);
                PS_Tgen(pinnum, misc1);
             }
             else if (iinline[1] == 'S')  //PS Signature
             {
                Num = sscanf(iinline,"%127s %127s %d", rg_name, rg_name2, &misc1);
                PSCaptSig(pinnum, misc1);
             }
             break;
             case 'R':  //RTD
             if (iinline[1] == 'T')  //Floating point RTD and Fail PS
             {
                Num = sscanf(iinline,"%127s %fnS %d", rg_name, &off1, &misc1);
                RTD(pinnum, off1 * 1e-9); 
                FPS_Tgen(pinnum, misc1);
             }
             break;
             case 'S':  //Serial number data
             Num = sscanf(iinline,"%127s %x", rg_name, (unsigned int*)&misc1);
             grpcnt++;  //This block will always be scanned first, so pre-increment grpcnt.
             EVc_StuffFileInfo(EVc_File_PEC_SN, grpcnt, misc1);
             EVc_StuffFileInfo(EVc_PEC_Temp, grpcnt, 0);
             break;
             case 'W':  //Waveform Capture Offsets
             Num = sscanf(iinline,"%127s %f", rg_name, &off1);
             if (strcmp(rg_name, "WFC_High") == 0)
                WFCapt_HighComp(pinnum, off1 * 1e-9);
             else if  (strcmp(rg_name, "WFC_Low") == 0)
                WFCapt_LowComp(pinnum, off1 * 1e-9);
             break;
             case 'T':  //Delta NT offsets
             {
                int32 mkrnum(EVc_T1);
                if (iinline[1] == 'i')
                {
                   if ((Num = sscanf(iinline,"%*s %d", &misc1)))
                      DateTime((time_t)misc1);
                }
                else if (iinline[1] == 'M')  //TMBD S/N
                {
                   Num = sscanf(iinline,"%127s %127s %x", rg_name, rg_name2, (unsigned int*)&misc1);  //SPR 161389
                   EVc_StuffData(EVc_TMBD_SN, 0, misc1); 
                }
                else if ((iinline[1] == '1') || (iinline[1] == '2') || (iinline[1] == '3') || (iinline[1] == '4'))
                {
//                  Num = sscanf(iinline, "%s %fnS %fnS %fnS %fnS %fnS %fnS %fnS",
//                               &rg_name, &offset, &off1, &off2, &off3, &off4, &off5, &off6);
                   Num = sscanf(iinline, "%127s %fnS %fnS %fnS %fnS",
                                rg_name, &off1, &off2, &off3, &off4);
                   switch (iinline[1])
                   {
                      case '1': mkrnum = EVc_T1; break;
                      case '2': mkrnum = EVc_T2; break;
                      case '3': mkrnum = EVc_T3; break;
                      case '4': mkrnum = EVc_T4; break;
                   }

                   EVc_StuffOffset(EVc_DriveCal, pinnum, mkrnum, EVc_DRIVE_RISE_DATA, off1 * 1e-9);
                   EVc_StuffOffset(EVc_DriveCal, pinnum, mkrnum, EVc_DRIVE_FALL_DATA, off2 * 1e-9);
                   EVc_StuffOffset(EVc_DriveCal, pinnum, mkrnum, EVc_DRIVE_ON_DATA, off3 * 1e-9);
                   EVc_StuffOffset(EVc_DriveCal, pinnum, mkrnum, EVc_DRIVE_OFF_DATA, off4 * 1e-9);
                   EVc_StuffOffset(EVc_DriveCal, pinnum, mkrnum, EVc_DRIVE_ON_HIGH_DATA, off3 * 1e-9);  //off5 * 1e-9);
                   EVc_StuffOffset(EVc_DriveCal, pinnum, mkrnum, EVc_DRIVE_ON_LOW_DATA, off3 * 1e-9);   //off6 * 1e-9);
                }// if T1 -> T4
             }  //if 'T'
             break;
          }  //switch(iinline[0])
       }  //while
    }  //if InFile opened OK

    TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Exit -- EVc_FocusInfo::EVc_ReadFocusFile");
    return(retval);
}  //EVc_ReadFocusFile


