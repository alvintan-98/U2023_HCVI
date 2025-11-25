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
// Author: Peter Reiter
// Module: TMU_CalValues.hxx
// Created: Feb 2, 2006
// Description:
//         TMU calibration object definition.
//
// History:
//           060202 par Created
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TMU_CALVALUES_HXX)
#define TMU_CALVALUES_HXX

#include <stdio.h>
#include <string.h>
#include <time.h>                             // time_t
#include "EVm_Include.h"
#include "tester_struct.h"                    // ev_ts
#if 0
#endif
#include "myassert.h"


const int FILE_REVISION = 3;
const int TMU_Comparator_Count = 4;
const int TMU_TED_MODE_Count = 4;
const int TMU_ACAM_Count = 4;
const int TMU_Board_Count = 4;
const int TMU_bufSize = 64;
enum TMUEdgeMode { TMUEdgeMode_VOHr, TMUEdgeMode_VOHf, TMUEdgeMode_VOLr, TMUEdgeMode_VOLf, TMUEdgeMode_Count };
enum TMUInput { TMUInput_Start, TMUInput_Stop, TMUInput_Count };
enum TMUTEDEdge { FirstRising_Rising, FirstRising_Falling, FirstFalling_Rising, FirstFalling_Falling, TMUTEDEdge_Count };
static const char *mode_names[] = { "VOH rise", "VOH fall", "VOL rise", "VOL fall" };
static const char *input_names[] = { "Start", "Stop", "Trig" };
      // N/A is always the last board name string!
static const char *boardType_names[] = { "FX1", "HV", "HS", "HD",    "N/A" };


// Constants needed for DC cal
const unsigned int FXTMU_SIGNAL_INPUT_PER_TMU_CHANNEL  = 2; // Start and Stop paths
const unsigned int FXTMU_TRIGGER_INPUT_PER_TMU_CHANNEL = 1; // Trigger  path

const unsigned int FXTMU_CHANNELS_PER_BOARD          =   1;
const unsigned int FXTMU_MAX_BOARDS_PER_TESTER       =   4;
const unsigned int FXTMU_SIGNAL_INPUTS_PER_CHANNEL   =   FXTMU_SIGNAL_INPUT_PER_TMU_CHANNEL;
const unsigned int FXTMU_TRIGGER_INPUTS_PER_CHANNEL  =   FXTMU_TRIGGER_INPUT_PER_TMU_CHANNEL; 
const unsigned int FXTMU_TOTAL_INPUTS_PER_CHANNEL    =   (FXTMU_SIGNAL_INPUTS_PER_CHANNEL+FXTMU_TRIGGER_INPUTS_PER_CHANNEL);
const unsigned int FXTMU_TOTAL_INPUTS_PER_BOARD      =   (FXTMU_TOTAL_INPUTS_PER_CHANNEL*FXTMU_CHANNELS_PER_BOARD);
const unsigned int FXTMU_TOTAL_INPUTS_PER_TESTER     =   (FXTMU_TOTAL_INPUTS_PER_BOARD*FXTMU_MAX_BOARDS_PER_TESTER);
const unsigned int FXTMU_CHANNELS_PER_TESTER         =   (FXTMU_CHANNELS_PER_BOARD * FXTMU_MAX_BOARDS_PER_TESTER);

#if 0
const unsigned int FXTMU_SIGNAL1_A =     1;  // Channel 1, Start Path
const unsigned int FXTMU_SIGNAL1_B =     2;  // Channel 1, Stop Path
const unsigned int FXTMU_TRIGGER1  =     5;  // Channel 1, Trigger Path
#endif
const unsigned int FIRST_INPUT     =     (FXTMU1_A);
const unsigned int LAST_INPUT      =     (FXTMU4_TRIG);

const double FXTMU_MIN_BUFFERED_PATH_25V_VOLTAGE        = (-5.0);
const double FXTMU_MIN_BUFFERED_PATH_100V_VOLTAGE       = (-15.0);
const double FXTMU_MAX_BUFFERED_PATH_25V_VOLTAGE        = (25.0);
const double FXTMU_MAX_BUFFERED_PATH_100V_VOLTAGE       = (100.0);
const unsigned int FXTMU_BUFFERED_PATH_25V_NOM_TRIM     = (169);
const unsigned int FXTMU_BUFFERED_PATH_100V_NOM_TRIM    = (173); // Calculated nominal setting

class TMU_CalValues
{
public:
   time_t sys_cal_timestamp; // timestamp of the system cal file associated with this file
   // Each digital input takes a different path to the ACAM devices. These Cal factors
   // deskew those paths
   double digital_input[TMU_Board_Count][TMUInput_Count][TMUEdgeMode_Count][PINS_PER_TPA];
   //
   // Edge offset for TED mode, does not get applied to first edge. Offset varies based on whether
   // the edge is rising or falling and whether the first edge measured was rising or falling
   // In mux mode (aka 160 MB/s mode), there is one offset per ACAM device.
   double TED_offset[TMU_Board_Count][TMUTEDEdge_Count];
   double TED160_offset[TMU_Board_Count][TMUTEDEdge_Count][TMU_ACAM_Count];
   char board_SN[TMU_Board_Count][TMU_bufSize];
   char board_rev[TMU_Board_Count][TMU_bufSize];
   char board_partNum[TMU_Board_Count][TMU_bufSize];
   char board_version[TMU_Board_Count][TMU_bufSize];
   bool installedTMU[TMU_Board_Count];

   // DC cal values
   int    Trimpot_25V[FXTMU_TOTAL_INPUTS_PER_TESTER];
   int    Trimpot_100V[FXTMU_TOTAL_INPUTS_PER_TESTER];
   double Level_gain       [FXTMU_TOTAL_INPUTS_PER_TESTER][MSD_TMU_INVALID_DAC][MSD_TMU_DISCONNECTED_PATH][MSD_TMU_FILTER_NOT_SPECIFIED];
   double Level_offset     [FXTMU_TOTAL_INPUTS_PER_TESTER][MSD_TMU_INVALID_DAC][MSD_TMU_DISCONNECTED_PATH][MSD_TMU_FILTER_NOT_SPECIFIED];
   double Hysteresis_gain  [FXTMU_TOTAL_INPUTS_PER_TESTER][MSD_TMU_INVALID_DAC][MSD_TMU_DISCONNECTED_PATH][MSD_TMU_FILTER_NOT_SPECIFIED];
   double Hysteresis_offset[FXTMU_TOTAL_INPUTS_PER_TESTER][MSD_TMU_INVALID_DAC][MSD_TMU_DISCONNECTED_PATH][MSD_TMU_FILTER_NOT_SPECIFIED];

   // DC Cal member functions
   void  SetTrimpot25VCal(unsigned int pin, int value);
   void  SetTrimpot100VCal(unsigned int pin, int value);
   int  GetTrimpot25VCal(unsigned int pin);
   int  GetTrimpot100VCal(unsigned int pin);
   double GetLevelGain(unsigned int chan, MSD_TMU_PATH path,
         MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC);
   double GetLevelOffset(unsigned int chan, MSD_TMU_PATH path,
         MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC);
   void  SetLevelGain(unsigned int chan, MSD_TMU_PATH path,
         MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC, double gain);
   void  SetLevelOffset(unsigned int chan, MSD_TMU_PATH path,
         MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC, double offset);
   double GetHystGain(unsigned int chan, MSD_TMU_PATH path,
         MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC);
   double GetHystOffset(unsigned int chan, MSD_TMU_PATH path,
         MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC);
   void  SetHystGain(unsigned int chan, MSD_TMU_PATH path,
         MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC, double gain);
   void  SetHystOffset(unsigned int chan, MSD_TMU_PATH path,
         MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC, double offset);

   void setTimeStamp (time_t sys_cal_timestamp_arg) { sys_cal_timestamp = sys_cal_timestamp_arg; };

// Returns the nominal (uncalibrated) TMU cal value based on digital channel
// type.
double getNominal(evC_board_types_t boardType)
{
   double nominal = 0.0;

   switch (boardType) {
   case EVb_PECFXHV:
      nominal =  -17.0e-09;
      break;
   case EVb_PECHS:
      nominal =  -10.0e-09;
      break;
   case EVb_PECFX:
   case EVb_PECFX2:
   default:
      nominal = 0.0;
      break;
   }

   return(nominal);
}

// Set nominal cal values according to PEC channel type.  This is not done in
// init(), because that function is called at build time (by trans_tbl_gen),
// before the ev_ts struct is defined.
void setNominalCalValues()
{
   double nominal = 0.0;
   myassert(ev_ts != 0);

   for (int tmu = 0; tmu < TMU_Board_Count; tmu++) {
      for (int input = 0; input < TMUInput_Count; input++) {
         for (int mode = 0; mode < TMUEdgeMode_Count; mode++) {
            for (int channel = 0; channel < PINS_PER_TPA; channel++) {
               nominal = getNominal((ev_ts->TesterHWConfig.tester_config.FX_BoardChan_Map[channel]));
               digital_input[tmu][input][mode][channel] = nominal;
            }  // for channel
         }  // for mode
      }  // for input
   }  // for tmu
}

   void init()
{

      sys_cal_timestamp = 0;
      for (int tmu = 0; tmu < TMU_Board_Count; tmu++) {
         for (int input = 0; input < TMUInput_Count; input++) {
            for (int mode = 0; mode < TMUEdgeMode_Count; mode++) {
               for (int channel = 0; channel < PINS_PER_TPA; channel++) {
                  digital_input[tmu][input][mode][channel] = TR_NO_FLOAT;
               }  // for channel
            }  // for mode
         }  // for input
      }  // for tmu

      for (int crate = 0; crate < TMU_Board_Count; crate++)
      {
#if 1
	 installedTMU[crate] = FALSE;
#endif
	 memset(board_SN[crate], 0, TMU_bufSize);
	 memset(board_rev[crate], 0, TMU_bufSize);
	 memset(board_partNum[crate], 0, TMU_bufSize);
	 memset(board_version[crate], 0, TMU_bufSize);
	 for (int edge = 0; edge < TMUTEDEdge_Count; edge++)
	 {
	    TED_offset[crate][edge] = TR_NO_FLOAT;
	    for (int acam = 0; acam < TMU_ACAM_Count; acam++)
	       TED160_offset[crate][edge][acam] = TR_NO_FLOAT;
	 }
      }
#if 0
      // I can't enable this until K. Graham has updated EVm_TMU.h to avoid
      // circular references.
      EVm_InstalledTMUs(installedTMU);
#endif

      for (unsigned int i = 0; i < FXTMU_TOTAL_INPUTS_PER_TESTER; i++)
      {
         // Init all DC cal values to TR_NO_FLOAT.
         Trimpot_25V[i]  = TR_NO_INT;
         Trimpot_100V[i] = TR_NO_INT;
         for (int range = MSD_TMU_DIRECT_PATH;
            range < MSD_TMU_DISCONNECTED_PATH; range++) {
            for (int filter = MSD_TMU_FILTER_NONE;
               filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++) {
               for (int dac = MSD_TMU_INPUT_A_START;
                  dac < MSD_TMU_INVALID_DAC; dac++) {

                  MYASSERT(i < FXTMU_TOTAL_INPUTS_PER_TESTER);
                  MYASSERT(dac < MSD_TMU_INVALID_DAC);
                  MYASSERT(range < MSD_TMU_DISCONNECTED_PATH);
                  MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);
                  Level_gain       [i][dac][range][filter] = TR_NO_FLOAT;
                  Level_offset     [i][dac][range][filter] = TR_NO_FLOAT;
                  Hysteresis_gain  [i][dac][range][filter] = TR_NO_FLOAT;
                  Hysteresis_offset[i][dac][range][filter] = TR_NO_FLOAT;
               }   // for dac
            }   // for filter
         }   // for range
      }
}

   TMU_CalValues() { init(); };

   void ascii_write (FILE *out) 
{
      char tb[32];
      time_t currentTime;
      time (&currentTime);

      // First write header
      fprintf (out, "/*------------------------------------------------------------------*/\n");
      fprintf (out, "/* Fusion TMU Calibration FILE                                      */\n");
      fprintf (out, "/*------------------------------------------------------------------*/\n");
      fprintf (out, "/*****  Input file name: FXTMU_th1                                  */\n");
      fprintf (out, "/*------------------------------------------------------------------*/\n");
      fprintf (out, "/*****  BuildId: %s\n", EV_NS(ev_GetBuildId()));
      fprintf (out, "/*------------------------------------------------------------------*/\n");
      fprintf (out, "/*\n");
      fprintf (out, "/*             Last update\n");
      fprintf (out, "/*              %s\n", EV_NS(ctime_r(&currentTime, tb)));
      fprintf (out, "/*\n");
      fprintf (out, "/*------------------------------------------------------------------*/\n");
      fprintf (out, "File Revision %d\n", FILE_REVISION);
      fprintf (out, "System Cal timestamp: %d\n", (int)sys_cal_timestamp);
      fprintf (out, "\n");
      if (installedTMU[0] || installedTMU[1] || installedTMU[2] || installedTMU[3])
      {
	 fprintf (out, "S/N ");
	 for (int crate = 0; crate < TMU_Board_Count; crate++)
	    if (installedTMU[crate] && strlen(board_SN[crate]))
	       fprintf (out, "Crate[%d]=%s ", crate, board_SN[crate]);
	 fprintf (out, "\n");
      }
      //
      // Now write calibration factors
      fprintf (out, "/*  Digital input path deskew  */\n"); 
      fprintf (out, "/* Channel Input VOHr      VOHf      VOLr      VOLf */\n");
      for (int tmu = 0; tmu < TMU_Board_Count; tmu++)
         for (int channel = 0; channel < PINS_PER_TPA; channel++)
            for (int input = 0; input < TMUInput_Count; input++)
               if (digital_input[tmu][input][0][channel] != TR_NO_FLOAT && 
                   digital_input[tmu][input][1][channel] != TR_NO_FLOAT && 
                   digital_input[tmu][input][2][channel] != TR_NO_FLOAT && 
                   digital_input[tmu][input][3][channel] != TR_NO_FLOAT)
                  fprintf (out, "TMU%d CH%04d  %5s  %7.3fnS %7.3fnS %7.3fnS %7.3fnS\n", tmu, channel, input_names[input],
                           digital_input[tmu][input][0][channel]*1e9, digital_input[tmu][input][1][channel]*1e9, 
                           digital_input[tmu][input][2][channel]*1e9, digital_input[tmu][input][3][channel]*1e9);
      fprintf (out, "/*  ACAM path deskew  */\n");
      for (int crate = 0; crate < TMU_Board_Count; crate++)
      {
	 for (int edge = 0; edge < TMUTEDEdge_Count; edge++)
	 {
	   if (TED_offset[crate][edge] == TR_NO_FLOAT &&
	       TED160_offset[crate][edge][0] == TR_NO_FLOAT &&
	       TED160_offset[crate][edge][1] == TR_NO_FLOAT &&
	       TED160_offset[crate][edge][2] == TR_NO_FLOAT &&
	       TED160_offset[crate][edge][3] == TR_NO_FLOAT) continue;

       // TODO:  Is now the time to enable this?

	   /* Don't put this in just yet, as it will create an incompatability in the cal file. 
	    fprintf (out, "Crate %d, Edge %d Common:% 12gnS Acam0:% 12gnS Acam1:% 12gnS Acam2:% 12gnS Acam3:%7.3fns\n",
		     crate, edge,
		     TED_offset[crate][edge]*1e9,
		     TED160_offset[crate][edge][0]*1e9, 
		     TED160_offset[crate][edge][1]*1e9, 
		     TED160_offset[crate][edge][2]*1e9, 
		     TED160_offset[crate][edge][3]*1e9); 
	    */
	   /* this one lies about what the numbers mean, but at least it won't generate an error on an older release,
	      and it still works. */
              // Change from %7.3f to % 12g format, so any value can be
              // displayed correctly.  The space after the % is used to force
              // a space in front of positive numbers, so negative and postive 
              // numbers will align in coumnar output.     BJW, 2007-apr-12.
	       fprintf (out, "Crate %d, Acam %d % 12gnS % 12gnS % 12gnS % 12gnS % 12gnS\n",
		     crate, edge,
		     TED_offset[crate][edge]*1e9,
		     TED160_offset[crate][edge][0]*1e9, 
		     TED160_offset[crate][edge][1]*1e9, 
		     TED160_offset[crate][edge][2]*1e9, 
		     TED160_offset[crate][edge][3]*1e9); 

	 }
      }

// Don't write out the DC cal data yet, until we have tested an older software
// release, to make sure the file format is compatible.
#if 1
      // Store DC cal values
      fprintf (out, "/*  Direct Path DC Cal Values  */\n");
           
           // Each data section must begin with a unique keyword, so the
           // ascii_read parser can parse the input file correctly.
           // The following code outputs cal values for all 4 crates,
           // regardless of how many TMU are actually installed.
	       fprintf (out, "/*  Trimpot_25V cal values, all crates  */\n");
	       fprintf (out, "Trimpot_25V = ");
           for (unsigned int input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++) {
              MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
              fprintf (out, " %5d ", Trimpot_25V[input] );
           }
	       fprintf (out, "\n");

	       fprintf (out, "/*  Trimpot_100V cal values, all crates  */\n");
	       fprintf (out, "Trimpot_100V = ");
           for (unsigned int input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++) {
              MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
              fprintf (out, " %5d ", Trimpot_100V[input] );
           }
	       fprintf (out, "\n");

	       fprintf (out, "/*  DC_Level_Gain[INPUT][DAC][PATH][FILTER], all crates  */ \n");
	       fprintf (out, "DC_Level_Gain = ");
           for (unsigned int input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++) {
              MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
              if (! installedTMU[input / FXTMU_TOTAL_INPUTS_PER_BOARD]) {
                 continue;
              }
              for (unsigned int dac = 0; dac < MSD_TMU_INVALID_DAC; dac++) {
                 for (unsigned int path = 0; path < MSD_TMU_DISCONNECTED_PATH; path++) {
                    fprintf (out, "/*    [%d][%d][%d][Filters 0 - N]  */\n",
                       input, dac, path);
                    for (unsigned int filter = 0; filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++) {
                       fprintf (out, " % 12g ",
                          Level_gain[input][dac][path][filter]);
                    }
                    fprintf(out, "\n");
                 }
              }
           }
	       fprintf (out, "\n");

	       fprintf (out, "/*  DC_Level_Offset[INPUT][DAC][PATH][FILTER], all crates  */ \n");
	       fprintf (out, "DC_Level_Offset = ");
           for (unsigned int input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++) {
              MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
              if (! installedTMU[input / FXTMU_TOTAL_INPUTS_PER_BOARD]) {
                 continue;
              }
              for (unsigned int dac = 0; dac < MSD_TMU_INVALID_DAC; dac++) {
                 for (unsigned int path = 0; path < MSD_TMU_DISCONNECTED_PATH; path++) {
                    fprintf (out, "/*    [%d][%d][%d][Filters 0 - N]  */\n",
                       input, dac, path);
                    for (unsigned int filter = 0; filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++) {
                       fprintf (out, " % 12g ",
                          Level_offset[input][dac][path][filter]);
                    }
                    fprintf(out, "\n");
                 }
              }
           }
	       fprintf (out, "\n");

	       fprintf (out, "/*  DC_Hysteresis_Gain[INPUT][DAC][PATH][FILTER], all crates  */ \n");
	       fprintf (out, "DC_Hysteresis_Gain = ");
           for (unsigned int input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++) {
              MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
              if (! installedTMU[input / FXTMU_TOTAL_INPUTS_PER_BOARD]) {
                 continue;
              }
              for (unsigned int dac = 0; dac < MSD_TMU_INVALID_DAC; dac++) {
                 for (unsigned int path = 0; path < MSD_TMU_DISCONNECTED_PATH; path++) {
                    fprintf (out, "/*    [%d][%d][%d][Filters 0 - N]  */\n",
                       input, dac, path);
                    for (unsigned int filter = 0; filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++) {
                       fprintf (out, " % 12g ",
                          Hysteresis_gain[input][dac][path][filter]);
                    }
                    fprintf(out, "\n");
                 }
              }
           }
	       fprintf (out, "\n");

	       fprintf (out, "/*  DC_Hysteresis_Offset[INPUT][DAC][PATH][FILTER], all crates  */ \n");
	       fprintf (out, "DC_Hysteresis_Offset = ");
           for (unsigned int input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++) {
              MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
              if (! installedTMU[input / FXTMU_TOTAL_INPUTS_PER_BOARD]) {
                 continue;
              }
              for (unsigned int dac = 0; dac < MSD_TMU_INVALID_DAC; dac++) {
                 for (unsigned int path = 0; path < MSD_TMU_DISCONNECTED_PATH; path++) {
                    fprintf (out, "/*    [%d][%d][%d][Filters 0 - N]  */\n",
                       input, dac, path);
                    for (unsigned int filter = 0; filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++) {
                       fprintf (out, " % 12g ",
                          Hysteresis_offset[input][dac][path][filter]);
                    }
                    fprintf(out, "\n");
                 }
              }
           }
	       fprintf (out, "\n");
     // end of DC cal values
#endif

}   // end ascii_write

   void ascii_read (FILE *in) 
{
      const unsigned int BUFSIZE = 32767;
      char buffer[BUFSIZE+1];
      char *bufptr = NULL;
      const unsigned int intBuffSize = BUFSIZE;
      float VOHr = TR_NO_FLOAT, VOHf = TR_NO_FLOAT, VOLr = TR_NO_FLOAT, VOLf = TR_NO_FLOAT;
      int channel = -1;
      char* l;
      while (!feof(in))
      {
	 if (fgets (buffer, BUFSIZE, in))
	 {
	    if (strcmp (buffer, "\n") == 0)
	       continue;
	    if (strncmp (buffer, "/*", 2) == 0)
	       continue;
	    if (strncmp (buffer, "File Revision", 13) == 0) // File revision
	    {
	       int revision = TR_NO_INT;
	       sscanf (buffer, "File Revision %d", &revision);
	       if (revision == TR_NO_INT || revision > FILE_REVISION)
		 printf ("FX-TMU Calibration file: unknown revision. TMU not calibrated\n");
	    }
	    if (strncmp (buffer, "System Cal", 10) == 0)    // Sys cal timestamp
	       continue;
	    if (strncmp (buffer, "Channel", 7) == 0)       // Channel header
	       continue;
	    if (strncmp (buffer, "S/N", 3) == 0)            // Board serial numbers
	    {
	       strtok_r (buffer, " ", &l);                        // should strip off the S/N
	       int flag = 0;
	       char *field, sn[TMU_bufSize];
	       while ((field = strtok_r (NULL, " ", &l)) && !flag)
	       {
		  int crate = TR_NO_INT;
		  memset (sn, 0, TMU_bufSize);
		  {
		     int count = sscanf (field, "Crate[%d]=%63s", &crate, sn);
		     if (count == 2 && crate >= 0 && crate < TMU_Board_Count)
		     {
			strncpy (board_SN[crate], sn, TMU_bufSize);
#if 0
                        // We now call EVm_InstalledTMUs() to find out which
                        // boards are installed.
#else
			installedTMU[crate] = TRUE;
#endif
		     }
		  }
	       }
	       continue;
	    }
	    //
	    // Backwards compatability with old files, this can be deleted someday
	    if (strncmp (buffer, "CH", 2) == 0)
	    {
	       int input, tmu = 0;
	       char input_name[128];
	       sscanf (buffer, "CH%d %127s %fnS %fnS %fnS %fnS", &channel, input_name, &VOHr, &VOHf, &VOLr, &VOLf);
	       for (input = 0; input < TMUInput_Count; input++)
		  if (!strcmp (input_name, input_names[input]))
		     break;
	       if (input == TMUInput_Count)
	       {
		  printf ("Problem reading file line: %s\n", buffer);
		  input = 0;
	       }

	       if (channel >= 0 && channel < PINS_PER_TPA)
	       {
		  digital_input[tmu][input][0][channel] = VOHr/1e9;
		  digital_input[tmu][input][1][channel] = VOHf/1e9;
		  digital_input[tmu][input][2][channel] = VOLr/1e9;
		  digital_input[tmu][input][3][channel] = VOLf/1e9;
	       }
	       continue;
	    }
	    if (strncmp (buffer, "TMU", 2) == 0)
	    {
	       int input, tmu;
	       char input_name[128];
	       sscanf (buffer, "TMU%d CH%d %127s %fnS %fnS %fnS %fnS", &tmu, &channel, input_name, &VOHr, &VOHf, &VOLr, &VOLf);
	       for (input = 0; input < TMUInput_Count; input++)
		  if (!strcmp (input_name, input_names[input]))
		     break;
	       if (input == TMUInput_Count)
	       {
		  printf ("Problem reading file line: %s\n", buffer);
		  input = 0;
	       }


		   
	       if (channel >= 0 && channel < PINS_PER_TPA)
	       {
			  digital_input[tmu][input][0][channel] = VOHr/1e9;
			  digital_input[tmu][input][1][channel] = VOHf/1e9;
			  digital_input[tmu][input][2][channel] = VOLr/1e9;
			  digital_input[tmu][input][3][channel] = VOLf/1e9;
	       }
	       continue;
	    }
        // Read in TED cal values
	    if (strncmp (buffer, "Crate", 5) == 0)
	    {
	       int crate=-1, edge=-1;
	       double TED_offset_in = TR_NO_FLOAT;
	       double TED160_offset_0_in = TR_NO_FLOAT;
	       double TED160_offset_1_in = TR_NO_FLOAT;
	       double TED160_offset_2_in = TR_NO_FLOAT;
	       double TED160_offset_3_in = TR_NO_FLOAT;
	       sscanf (buffer, "Crate %d, Edge %d Common:%lfnS Acam0:%lfnS Acam1:%lfnS Acam2:%lfnS Acam3:%lfns\n",
		       &crate, &edge,
		       &TED_offset_in,
		       &TED160_offset_0_in,
		       &TED160_offset_1_in,
		       &TED160_offset_2_in,
		       &TED160_offset_3_in);
 
	       //

          // TODO:  Is now the time to disable this?

	       // Try to read legacy file (we can delete this eventually)
	       if (crate == -1 || edge == -1 || TED160_offset_0_in == TR_NO_FLOAT|| TED160_offset_1_in == TR_NO_FLOAT || 
		   TED160_offset_2_in == TR_NO_FLOAT || TED160_offset_3_in == TR_NO_FLOAT)
	       {
		 sscanf (buffer, "Crate %d, Acam %d %lfnS %lfnS %lfnS %lfnS %lfnS\n",
			  &crate, &edge,
			  &TED_offset_in,
			  &TED160_offset_0_in,
			  &TED160_offset_1_in,
			  &TED160_offset_2_in,
			  &TED160_offset_3_in);
	       }
	       if (crate >= 0 && crate < TMU_Board_Count && edge >= 0 && edge < TMUTEDEdge_Count)
	       {
		  TED_offset[crate][edge] = TED_offset_in/1e9;
		  TED160_offset[crate][edge][0] = TED160_offset_0_in/1e9;
		  TED160_offset[crate][edge][1] = TED160_offset_1_in/1e9;
		  TED160_offset[crate][edge][2] = TED160_offset_2_in/1e9;
		  TED160_offset[crate][edge][3] = TED160_offset_3_in/1e9;
	       }
	       continue;
	    }   // end of TED cal values

            // Read in DC cal values
            if (strncmp (buffer, "Trimpot_25V", 11) == 0) {
               unsigned int input;
               int charCount;
               bufptr = static_cast<char *>(buffer);
               // Break the string into tokens separated by spaces, equal sign, or
               // commas.  Discard the 1st token, which is merely the
               // "Trimpot_25V" constant.
               // %*s means scan the string, and discard it (do not assign to a
               // variable).  The intent here is to discard "Trimpot_25V" and the
               // "=".  %n returns the number of characters read thus far from
               // buffer.
               sscanf(bufptr, "%*s %*s%n", (int*)&charCount); //SPR 161389
               bufptr = bufptr + charCount;
               for (input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++) {
                 int scan_count = sscanf(bufptr, "%d%n", &Trimpot_25V[input], 
                       &charCount);
				 

                 bufptr = bufptr + charCount;
                 MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
                 MYASSERT(scan_count != EOF);
                 MYASSERT(scan_count == 1);
               }   // for (input)
               if (input > FXTMU_TOTAL_INPUTS_PER_TESTER)
               {
                  printf ("Problem reading file line: %s\n", buffer);
                  input = 0;
               }
            }   // if ( ... Trimpot_25V ... )

            if (strncmp (buffer, "Trimpot_100V", 11) == 0) {
               unsigned int input;
               int charCount;
               bufptr = static_cast<char *>(buffer);
               // Break the string into tokens separated by spaces, equal sign, or
               // commas.  Discard the 1st token, which is merely the
               // "Trimpot_100V" constant.
               // %*s means scan the string, and discard it (do not assign to a
               // variable).  The intent here is to discard "Trimpot_100V" and the
               // "=".  %n returns the number of characters read thus far from
               // buffer.
               sscanf(bufptr, "%*s %*s%n", (int*)&charCount);
               bufptr = bufptr + charCount;
               for (input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++) {
                 int scan_count = sscanf(bufptr, "%d%n", (int*)&Trimpot_100V[input], 
                       &charCount);
                 bufptr = bufptr + charCount;
                 MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
                 MYASSERT(scan_count != EOF);
                 MYASSERT(scan_count == 1);
               }   // for (input)
               if (input > FXTMU_TOTAL_INPUTS_PER_TESTER)
               {
                   printf ("Problem reading file line: %s\n", buffer);
                   input = 0;
               }
            }   // if ( ... Trimpot_100V ... )


            if (strncmp (buffer, "DC_Level_Gain", 13) == 0) {
              double       value;
              int          charCount;

              // Skip "DC_Level_Gain = ", plus the trailing file comment, and go
              // to the next line.
              fgets (buffer, BUFSIZE, in);
              bufptr = static_cast<char *>(buffer);
              for (unsigned int input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++)  {
                 if (! installedTMU[input / FXTMU_TOTAL_INPUTS_PER_BOARD]) {
                    continue;
                 }
                 for (unsigned int dac = 0; dac < MSD_TMU_INVALID_DAC; dac++)  {
                    for (unsigned int path = 0; path <MSD_TMU_DISCONNECTED_PATH; path++)  {
                       for (unsigned int filter = 0; filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++)  {

                          //printf("buffer = %s\n", bufptr);
                          int scan_count = sscanf(bufptr, "%lg%n", &value, (int*)&charCount);
                          bufptr = bufptr + charCount;
#if 0
                          printf("inp=%d dac=%d path=%d filt=%d  value=%g scan_count = %d\n",
                             input, dac, path, filter, value, scan_count);
#endif
                          MYASSERT(scan_count != EOF);
                          MYASSERT(scan_count == 1);
                          MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
                          MYASSERT(dac < MSD_TMU_INVALID_DAC);
                          MYASSERT(path < MSD_TMU_DISCONNECTED_PATH);
                          MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

                          Level_gain[input][dac][path][filter] = value;
                       }  // for filter
                       // Read twice to skip comments in the input file
                       fgets (buffer, BUFSIZE, in);
                       if (strncmp (buffer, "/*", 2) == 0) {
                          fgets (buffer, BUFSIZE, in);
                       }
                       bufptr = static_cast<char *>(buffer);
                    }  // for path
                 }  // for dac
              }  // for input

              continue;
            }   // end of DC_Level_Gain cal values

            if (strncmp (buffer, "DC_Level_Offset", 15) == 0) {
              double       value;
              int          charCount;

              // Skip "DC_Level_Offset = ", plus the trailing file comment, and go
              // to the next line.
              fgets (buffer, BUFSIZE, in);
              bufptr = static_cast<char *>(buffer);
              for (unsigned int input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++)  {
                 if (! installedTMU[input / FXTMU_TOTAL_INPUTS_PER_BOARD]) {
                    continue;
                 }
                 for (unsigned int dac = 0; dac < MSD_TMU_INVALID_DAC; dac++)  {
                    for (unsigned int path = 0; path <MSD_TMU_DISCONNECTED_PATH; path++)  {
                       for (unsigned int filter = 0; filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++)  {

                          int scan_count = sscanf(bufptr, "%lg%n", &value, (int*)&charCount);
                          bufptr = bufptr + charCount;
                          MYASSERT(scan_count != EOF);
                          MYASSERT(scan_count == 1);
                          MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
                          MYASSERT(dac < MSD_TMU_INVALID_DAC);
                          MYASSERT(path < MSD_TMU_DISCONNECTED_PATH);
                          MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

                          Level_offset[input][dac][path][filter] = value;
                       }  // for filter
                       // Read twice to skip comments in the input file
                       fgets (buffer, BUFSIZE, in);
                       if (strncmp (buffer, "/*", 2) == 0) {
                          fgets (buffer, BUFSIZE, in);
                       }
                       bufptr = static_cast<char *>(buffer);
                    }  // for path
                 }  // for dac
              }  // for input

              continue;
            }   // end of DC_Level_Offset cal values

            if (strncmp (buffer, "DC_Hysteresis_Gain", 18) == 0) {
              double       value;
              int          charCount;

              // Skip "DC_Hysteresis_Gain = ", plus the trailing file comment, and go
              // to the next line.
              fgets (buffer, BUFSIZE, in);
              bufptr = static_cast<char *>(buffer);
              for (unsigned int input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++)  {
                 if (! installedTMU[input / FXTMU_TOTAL_INPUTS_PER_BOARD]) {
                    continue;
                 }
                 for (unsigned int dac = 0; dac < MSD_TMU_INVALID_DAC; dac++)  {
                    for (unsigned int path = 0; path <MSD_TMU_DISCONNECTED_PATH; path++)  {
                       for (unsigned int filter = 0; filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++)  {

                          int scan_count = sscanf(bufptr, "%lg%n", &value, (int*)&charCount);
                          bufptr = bufptr + charCount;
                          MYASSERT(scan_count != EOF);
                          MYASSERT(scan_count == 1);
                          MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
                          MYASSERT(dac < MSD_TMU_INVALID_DAC);
                          MYASSERT(path < MSD_TMU_DISCONNECTED_PATH);
                          MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

                          Hysteresis_gain[input][dac][path][filter] = value;
                       }  // for filter
                       // Read twice to skip comments in the input file
                       fgets (buffer, BUFSIZE, in);
                       if (strncmp (buffer, "/*", 2) == 0) {
                          fgets (buffer, BUFSIZE, in);
                       }
                       bufptr = static_cast<char *>(buffer);
                    }  // for path
                 }  // for dac
              }  // for input

              continue;
            }   // end of DC_Hysteresis_Gain cal values

            if (strncmp (buffer, "DC_Hysteresis_Offset", 20) == 0) {
              double       value;
              int          charCount;

              // Skip "DC_Hysteresis_Offset = ", plus the trailing file comment, and go
              // to the next line.
              fgets (buffer, BUFSIZE, in);
              bufptr = static_cast<char *>(buffer);
              for (unsigned int input = 0; input < FXTMU_TOTAL_INPUTS_PER_TESTER; input++)  {
                 if (! installedTMU[input / FXTMU_TOTAL_INPUTS_PER_BOARD]) {
                    continue;
                 }
                 for (unsigned int dac = 0; dac < MSD_TMU_INVALID_DAC; dac++)  {
                    for (unsigned int path = 0; path <MSD_TMU_DISCONNECTED_PATH; path++)  {
                       for (unsigned int filter = 0; filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++)  {

                          int scan_count = sscanf(bufptr, "%lg%n", &value, (int*)&charCount);
                          bufptr = bufptr + charCount;
                          MYASSERT(scan_count != EOF);
                          MYASSERT(scan_count == 1);
                          MYASSERT(input < FXTMU_TOTAL_INPUTS_PER_TESTER);
                          MYASSERT(dac < MSD_TMU_INVALID_DAC);
                          MYASSERT(path < MSD_TMU_DISCONNECTED_PATH);
                          MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

                          Hysteresis_offset[input][dac][path][filter] = value;
                       }  // for filter
                       // Read twice to skip comments in the input file
                       fgets (buffer, BUFSIZE, in);
                       if (strncmp (buffer, "/*", 2) == 0) {
                          fgets (buffer, BUFSIZE, in);
                       }
                       bufptr = static_cast<char *>(buffer);
                    }  // for path
                 }  // for dac
              }  // for input

              continue;
            }   // end of DC_Hysteresis_Offset cal values

	 }   // if (fgets)
      }   // while (!eof)
}   // end ascii_read
}; // class TMU_CalValues

#endif // if !defined(TMU_CALVALUES_HXX)
