/************************************************************************************************
	extm_status.c	-	Status code to be implemented
	Copyright 2001-2010, LTX Corporation, Westwood, MA

*************************************************************************************************/

#include "dighsb/extm_wrapper_auto.h"
#include "DigHsb/DigHsb.h"
#include "extm_dighsb.h"
#include "InitTester.h"
#include <math.h>

extern void         IncrementTMCount (void);
static char DigHsbClock[12][80] = { "EXT_SYS",	"EXT_DUT", "DDS", "REF_SYNC_1","REF_SYNC_2", "REF_SYNC_3",
                                    "REF_SYNC_4","REF_SYNC_5","REF_SYNC_6","REF_SYNC_7","REF_SYNC_8","NONE"};
static char DigHsbRange[14][80] = {"NONE","75mV","100mV","150mV","200mV","310mV","400mV","625mV","875mV","1.25V","1.75V",
                                  "2.5V","3.5V","5V"};
static char DigHsbStates[8][80] = { "IDLE","INIT", "LOAD", "FETCH", "WAIT", "ARMED", "RUNNING","ERROR"};
static char DigHsbStatesNewFW[8][80] = { "IDLE","SINGLESTEP", "ARMED", "RUNNING", "STOP", "WAIT","SINGLESTEP_ARM", "MEM_FILL"};
static char DigHsbAtten[6][80] = {"OPEN","0db","3db","6db","9db","12db"};
static char DigHsbGain[4][80] = {"OFF","0db","12db","24db"};
static char DigHsbFilter[5][80] = {"NONE","40MHz","28MHz","22MHz","BYPASS"};
static char DigHsbCalType[3][80] = {"NONE","NOMINAL","ACTUAL"};

static char DigHsbSyncCon[9][80] = {"SYNC1", "SYNC2","SYNC3","SYNC4","SYNC5","SYNC6","SYNC7","SYNC8","DISABLE"};
static char DigHsbTrig[3][80] = {"CPU","SYNC", "DIV"};
static char DigHsbCon[35][80] = 
{
"NONE",
"DUT_SE_P_A",
"DUT_SE_N_A",
"DUT_DIFF_A",
"DUT_AC_COUPLED_A",
"DUT_SE_P_B",
"DUT_SE_N_B",
"DUT_DIFF_B",
"DUT_AC_COUPLED_B",
"ABUS_SE_P",
"ABUS_SE_N",
"ABUS_DIFF",
"ABUS_AC_COUPLED",
"ABUS_SE_P_KV",
"ABUS_SE_N_KV",
"ABUS_DIFF_KV",
"ABUS_AC_COUPLED_KV",
"CAL_SE_P",
"CAL_SE_N",
"CAL_DIFF",
"COAX_SYS",
"COAX_USER",
"COAX_CAL",
"DUT_SE_P_A_ABUS_1", 
"DUT_SE_N_A_ABUS_3",
"DUT_DIFF_A_ABUS_1_3",
"DUT_SE_P_B_ABUS_1",
"DUT_SE_N_B_ABUS_3",
"DUT_DIFF_B_ABUS_1_3",
"DUT_SE_P_A_ABUS_1_KELVIN",
"DUT_SE_N_A_ABUS_3_KELVIN",
"DUT_DIFF_A_ABUS_1_3_KELVIN",
"DUT_SE_P_B_ABUS_1_KELVIN",
"DUT_SE_N_B_ABUS_3_KELVIN",
"DUT_DIFF_B_ABUS_1_3_KELVIN"
}; 

static char DigHsbOffsetRef[6][80] =  {"NONE","DUT_A","DUT_B", "INT_DAC","ABUS", "GND"};
static char DigHsbSyncbusLine[9][80]= 
{"LINE_1","LINE_2","LINE_3","LINE_4","LINE_5","LINE_6","LINE_7","LINE_8","DISABLED"};
int init_extm_status()
{
  // install driver (if simulator)
  if (EXTM_SIM == 1)
    IncrementTMCount();

  return EXTM_PASS;
}

void scale_status(char * buff, float value)
{
    
    if(fabs(value)<0.001)
        sprintf(buff,"%6.3f u",value*1000000);
    else if(fabs(value)<1.0)
        sprintf(buff,"%6.3f m",value*1000);
    else
        sprintf(buff,"%6.3f ",value);
}
//--------------------------------------------------------------------------------------------------------------------
// GET_EXTM_STATUS
//--------------------------------------------------------------------------------------------------------------------
int gen_extm_status()
{

  DigHsbHardwareStatus* hs;  
  StiDigHsbBoard *DighsbBoard = NULL;
  unsigned short  pin, slot, last_slot;
  char buff[20];
  char fpgaName[32];
  int  rev;
  extern CHANNEL_MAP dighsb_map[DIGHSB_MAX_CHANS];
  extern BOOL DigHsb_Debug;
  extern unsigned short DigHsb_Debug_Chan_Num;
  extern unsigned short DigHsb_Debug_List[DIGHSB_MAX_CHANS];
  BOOL syncStatus = FALSE;

  StiDigHsb *dighsb = (StiDigHsb *)GetIDriverPointer (TH_SLOT_DIGHSB);
  if(dighsb == NULL)
      return DIGHSB_DRIVER_ERROR_STS;

  sd_printf("<caption>DigHsb Status Page</caption>");

  // table header
  sd_printf("<chan_header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;SampleRate&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;ClockSl&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Range&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Atten&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Gain&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;AnaFilter&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;DigFilter&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Connection&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;OffsetRef&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;OffsetDacVal&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Status&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Loop&nbsp</th>");
//  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Marker&nbsp</th>");
//  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Master&nbsp</th>");
//  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;SyncBus&nbsp</th>");
  sd_printf("</chan_header>");  
  last_slot = 0;
  for(int chan = 1; chan <= DIGHSB_MAX_CHANS; chan++)
  {
      if(dighsb_map[chan-1].slot > 0)
      {
          slot = dighsb_map[chan-1].slot;
          pin  = dighsb_map[chan-1].pin;
          if(slot != last_slot)
          {
              DighsbBoard = (StiDigHsbBoard*)dighsb->GetBoard(slot);
              if(DighsbBoard)
              {
                  hs = DighsbBoard->GetHs();   
                  if(!hs)
                      continue;
                  syncStatus = dighsb->SyncShadow(slot); 
                  last_slot = slot;
              }
          }
          if(hs)
          {
      
              // channel number
              sd_printf("<chan id=%d>", chan);  	
              /***** get clock Freq ******/
              sd_printf("<td><center>%6.4f MHz</center></td>",hs->channelStatus[pin - 1].sampleRate/1e6);
              sd_printf("<td><center>%s</center></td>",(hs->digHsbStatus.clockSelect<=DIGHSB_CLKSEL_NONE)?DigHsbClock[hs->digHsbStatus.clockSelect]:"UNKNOWN");
              sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin - 1].range<DIGHSB_RANGE_NO_CHANGE)?
                        ((hs->channelStatus[pin - 1].connection >= DIGHSB_CONN_COAX_SYS && hs->channelStatus[pin - 1].connection <= DIGHSB_CONN_COAX_CAL)?"1.0V":
                        DigHsbRange[hs->channelStatus[pin - 1].range]):"UNKNOWN");
              sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin - 1].atten<=DIGHSB_ATTEN_12DB)?DigHsbAtten[hs->channelStatus[pin - 1].atten]:"UNKNOWN");
              sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin - 1].gain<=DIGHSB_GAIN_X16)?DigHsbGain[hs->channelStatus[pin - 1].gain]:"UNKNOWN");
              sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin - 1].filter<DIGHSB_FILTER_NO_CHANGE)?DigHsbFilter[hs->channelStatus[pin - 1].filter]:"UNKNOWN");
              sprintf(buff,"N/A");
              if(hs->channelStatus[pin - 1].decimationRatio != 0)
                  sprintf(buff,"%6.4f MHz",(hs->channelStatus[pin - 1].clockFreq/hs->channelStatus[pin - 1].decimationRatio)*0.44/1.0e6);
              sd_printf("<td><center>%s</center></td>",buff);
              sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin - 1].connection<DIGHSB_CONN_MAX)?DigHsbCon[hs->channelStatus[pin - 1].connection]:"UNKNOWN");
              sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin - 1].reference<=DIGHSB_OFFSET_GND)?DigHsbOffsetRef[hs->channelStatus[pin - 1].reference]:"UNKNOWN");
              if (hs->channelStatus[pin - 1].reference == DIGHSB_OFFSET_DAC)
              { 
                  scale_status(buff,hs->channelStatus[pin - 1].offsetDac);
                  sprintf(buff,"%sV",buff);
              }
              else
              {
                  sprintf(buff,"");
              }
              sd_printf("<td><center>%s</center></td>",buff);
              dighsb->FPGARev(slot, 0, fpgaName, &rev);
              if(rev >= 40)
                  sd_printf("<td><center>%s</center></td>",syncStatus?DigHsbStatesNewFW[hs->channelStatus[pin - 1].state]:"ERROR");
              else
                  sd_printf("<td><center>%s</center></td>",syncStatus?DigHsbStates[hs->channelStatus[pin - 1].state]:"ERROR");
              sd_printf("<td><center>%d</center></td>",hs->channelStatus[pin - 1].loopCount);

              //sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].markerEnabled?"Enabled":"Disabled");
              //sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].master?"YES":"NO");
              //sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin - 1].line<=SYNCBUS_LINE_DISABLED)?DigHsbSyncbusLine[hs->channelStatus[pin - 1].line]:"UNKNOWN");
              sd_printf("</chan>");
          }
      }
  }

  sd_printf("<caption>DigHsb Misc Page</caption>");

  // table header
  sd_printf("<chan_header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;StartMode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;StartLine&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;StopMode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;StopLine&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;TrigMode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;TrigLine&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;LowClockMode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;ClockFreq&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;LoFreq&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;CarrierFreq&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Divider&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Decimation&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;CalFactor&nbsp</th>");
//  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Marker&nbsp</th>");
//  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Master&nbsp</th>");
//  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;SyncBus&nbsp</th>");
  sd_printf("</chan_header>");  
  last_slot = 0;
  for(int chan = 1; chan <= DIGHSB_MAX_CHANS; chan++)
  {
      if(dighsb_map[chan-1].slot > 0)
      {
          slot = dighsb_map[chan-1].slot;
          pin  = dighsb_map[chan-1].pin;
          if(slot != last_slot)
          {
              DighsbBoard = (StiDigHsbBoard*)dighsb->GetBoard(slot);
              if(DighsbBoard)
              {
                  hs = DighsbBoard->GetHs();   
                  if(!hs)
                      continue;
                  last_slot = slot;
              }
          }
          if(hs)
          {
      
              // channel number
              sd_printf("<chan id=%d>", chan);  	
              /***** get clock Freq ******/
              sd_printf("<td><center>%s</center></td>",DigHsbTrig[hs->channelStatus[pin - 1].trigger[DIGHSB_START_MUX]]);
              sd_printf("<td><center>%s</center></td>",DigHsbSyncCon[hs->channelStatus[pin - 1].syncCon[DIGHSB_SYNC_START]]);
              sd_printf("<td><center>%s</center></td>",DigHsbTrig[hs->channelStatus[pin - 1].trigger[DIGHSB_STOP_MUX]]);
              sd_printf("<td><center>%s</center></td>",DigHsbSyncCon[hs->channelStatus[pin - 1].syncCon[DIGHSB_SYNC_STOP]]);
              sd_printf("<td><center>%s</center></td>",DigHsbTrig[hs->channelStatus[pin - 1].trigger[DIGHSB_TRIG_MUX]]);
              sd_printf("<td><center>%s</center></td>",DigHsbSyncCon[hs->channelStatus[pin - 1].syncCon[DIGHSB_SYNC_SINGLESTEP]]);
              sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].clockMode?"Enable":"Disable");
              sd_printf("<td><center>%6.4f MHz</center></td>",hs->channelStatus[pin -1].clockFreq/1e6);
              sprintf(buff,"%6.4f MHz",hs->channelStatus[pin - 1].loFrequency/1.0e6);
              sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin-1].DDCFlag?buff:"N/A");
              sprintf(buff,"%6.4f MHz",hs->channelStatus[pin - 1].carrierFrequency/1.0e6);
              sd_printf("<td><center>%s</center></td>",buff);
              sd_printf("<td><center>%d</center></td>",hs->channelStatus[pin - 1].divVal);
              sprintf(buff,"%d",hs->channelStatus[pin - 1].decimationRatio);
              sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].decimationRatio?buff:"N/A");
              sd_printf("<td><center>%s</center></td>",DigHsbCalType[DighsbBoard->GetCalType(pin)]);
              sd_printf("</chan>");
              if(DigHsb_Debug && (DigHsb_Debug_Chan_Num == 0)) //print relay info out for all boards
              {
                  unsigned short ch = chan;
                  execute_dighsb_ltx_rly_dump_s(&ch, 1, NULL);
              }
          }
      }
  }
  if(DigHsb_Debug && DigHsb_Debug_Chan_Num)
      execute_dighsb_ltx_rly_dump_s(DigHsb_Debug_List,DigHsb_Debug_Chan_Num, NULL);
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// EXTM_SWITCHES
//--------------------------------------------------------------------------------------------------------------------
int extm_switches(char */*ap*/)
{ 
  return EXTM_PASS;
}


