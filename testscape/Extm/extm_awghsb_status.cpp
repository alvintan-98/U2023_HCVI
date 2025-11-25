/************************************************************************************************
	extm_status.c	-	Status code to be implemented
	Copyright 2001-2010, LTX Corporation, Westwood, MA

*************************************************************************************************/

#include "awghsb/extm_wrapper_auto.h"
#include "AwgHsb/AwgHsb.h"
#include "extm_awghsb.h"
#include "InitTester.h"
#include <math.h>
extern void         IncrementTMCount (void);
static char AwgHsbStates[8][80] = { "IDLE","INIT", "LOAD", "FETCH", "WAIT", "ARMED", "RUNNING","UNKNOWN"};
static char AwgHsbClock[12][80] = { "EXT_SYS",	"EXT_DUT", "DDS", "REF_SYNC_1","REF_SYNC_2", "REF_SYNC_3",
                                    "REF_SYNC_4","REF_SYNC_5","REF_SYNC_6","REF_SYNC_7","REF_SYNC_8","NONE"};
//static char AwgHsbRange[10][80] = {"NONE","150mV","210mV","310mV","400mV","625mV","875mV","1.25V","1.75V","2.5V"};
static char AwgHsbFilter[6][80] = {"NONE","100MHz","70MHz","50MHz","10MHz","ByPass"};
static char AwgHsbAtten[5][80] = {"OPEN","0db","3db","6db","9db"};
static char AwgHsbTrig[3][80] = {"CPU","Sync", "DIV"};
static char AwgHsbSyncCon[9][80] = {"Sync1", "Sync2","Sync3","Sync4","Sync5","Sync6","Sync7","Sync8","Disable"};
static char AwgHsbCon[31][80] = 
{
"NONE",
"DUT_SE_P_A",
"DUT_SE_N_A",
"DUT_DIFF_A",
"DUT_SE_P_B",
"DUT_SE_N_B",
"DUT_DIFF_B",
"ABUS_SE_P",
"ABUS_SE_N",
"ABUS_DIFF",
"ABUS_SE_P_KV",
"ABUS_SE_N_KV",
"ABUS_DIFF_KV",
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
"DUT_SE_P_A_ABUS_1_KV",
"DUT_SE_N_A_ABUS_3_KV",
"DUT_DIFF_A_ABUS_1_3_KV",
"DUT_SE_P_B_ABUS_1_KV",
"DUT_SE_N_B_ABUS_3_KV",
"DUT_DIFF_B_ABUS_1_3_KV"
}; 

static char AwgHsbOffsetRef[6][80] =  {"NONE","DUT_A","DUT_B", "INT_DAC","ABUS", "GND"};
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
        sprintf(buff,"%6.3fu",value*1000000);
    else if(fabs(value)<1.0)
        sprintf(buff,"%6.3fm",value*1000);
    else
        sprintf(buff,"%6.3f",value);
}
//--------------------------------------------------------------------------------------------------------------------
// GET_EXTM_STATUS
//--------------------------------------------------------------------------------------------------------------------
int gen_extm_status()
{

  AwgHsbHardwareStatus* hs;  
  StiAwgHsbBoard *AwghsbBoard = NULL;
  unsigned short  pin, slot, last_slot;
  char buff[128];
  extern BOOL AwgHsb_Debug;
  extern unsigned short AwgHsb_Debug_Chan_Num;
  extern unsigned short AwgHsb_Debug_List[AWGHSB_MAX_CHANS];
  extern CHANNEL_MAP awghsb_map[AWGHSB_MAX_CHANS];
  BOOL syncStatus = FALSE;

  StiAwgHsb *awghsb = (StiAwgHsb *)GetIDriverPointer (TH_SLOT_AWGHSB);
  if(awghsb == NULL)
      return AWGHSB_DRIVER_ERROR_STS;

  sd_printf("<caption>AwgHsb Status Page</caption>");

  // table header
  sd_printf("<chan_header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;SampleRate&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;SampleRateMode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;ClockSl&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Range&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;OffsetRef&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;OffsetDacVal &nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Status&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Loop&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;PatternGain&nbsp</th>");
  sd_printf("</chan_header>");  
  last_slot = 0;
  for(int chan = 1; chan <= AWGHSB_MAX_CHANS; chan++)
      if(awghsb_map[chan-1].slot > 0)
      {
          slot = awghsb_map[chan-1].slot;
          pin  = awghsb_map[chan-1].pin;
          if(slot != last_slot)
          {
              AwghsbBoard = (StiAwgHsbBoard*)awghsb->GetBoard(slot);
              if(AwghsbBoard)
              {
                  hs = AwghsbBoard->GetHs();   
                  if(!hs)
                      continue;
                  syncStatus = awghsb->SyncShadow(slot);   
                  last_slot = slot;
              }
          }
          if(hs)
          {
              
              // channel number
              sd_printf("<chan id=%d>", chan);  	
              /***** get clock Freq ******/
              sd_printf("<td><center>%6.4f MHz</center></td>",hs->channelStatus[pin - 1].sampleRate/1e6);
              sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin -1].sampleRateModeFlag?"Complex":"Real");
              sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin -1].sampleClock<=AWGHSB_CLKSEL_NONE)?AwgHsbClock[hs->channelStatus[pin -1].sampleClock]:"UNKNOWN");
              if(buff,hs->channelStatus[pin - 1].range == AWGHSB_RANGE_NONE)
              {
                  sprintf(buff,"%s","");
                  sd_printf("<td><center>%s</center></td>",buff);
              }
              else
              {
                  scale_status(buff,hs->channelStatus[pin - 1].range);
                  sd_printf("<td><center>%sV</center></td>",buff);
              }
              sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin - 1].reference<=AWGHSB_OFFSET_GND)?AwgHsbOffsetRef[hs->channelStatus[pin - 1].reference]:"UNKNOWN");
              scale_status(buff,hs->channelStatus[pin - 1].offsetDac);
              sd_printf("<td><center>%sV</center></td>",buff);
              sd_printf("<td><center>%s</center></td>",syncStatus?AwgHsbStates[hs->channelStatus[pin - 1].state]:"UNKNOWN");
              sd_printf("<td><center>%d</center></td>",hs->channelStatus[pin - 1].loopCount);
              sd_printf("<td><center>%f</center></td>",hs->channelStatus[pin - 1].patternGain);
              sd_printf("</chan>");
          }
      }

  //connections table
  sd_printf("<caption>AwgHsb Connections</caption>");   
  sd_printf("<chan_header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;AnaFilter&nbsp</th>");
 // sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;IntpFilter&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Connection&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;CoaxSys&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;CoaxUser&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;InAtten&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;OutDutAtten&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;OutUsrCoaxAtten&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;OutSysCoaxAtten&nbsp</th>");
  sd_printf("</chan_header>");  
  last_slot = 0;
  for(int chan = 1; chan <= AWGHSB_MAX_CHANS; chan++)
  {
      if(awghsb_map[chan-1].slot > 0)
      {
          slot = awghsb_map[chan-1].slot;
          pin  = awghsb_map[chan-1].pin;
          if(slot != last_slot)
          {
              AwghsbBoard = (StiAwgHsbBoard*)awghsb->GetBoard(slot);
              if(AwghsbBoard)
              {
                  hs = AwghsbBoard->GetHs();   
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
              sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin - 1].filter<AWGHSB_FILTER_NO_CHANGE)?AwgHsbFilter[hs->channelStatus[pin - 1].filter]:"UNKNOWN");
              sprintf(buff,"N/A");
             // if(hs->channelStatus[pin - 1].DUCFlag)
             //     sprintf(buff,"%6.4f MHz",(hs->channelStatus[pin - 1].sampleRate/(hs->channelStatus[pin - 1].interpolationRatio * 2))/1.0e6);
             // sd_printf("<td><center>%s</center></td>",buff);
              sd_printf("<td><center>%s</center></td>",(hs->channelStatus[pin - 1].connection<AWGHSB_CONN_MAX)?AwgHsbCon[hs->channelStatus[pin - 1].connection]:"UNKNOWN");
              sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].sysCoaxConnected?"TRUE":"FALSE");
              sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].usrCoaxConnected?"TRUE":"FALSE");
              sd_printf("<td><center>%s</center></td>",AwgHsbAtten[hs->channelStatus[pin - 1].atten[AWGHSB_ATTEN_IN]]);
              sd_printf("<td><center>%s</center></td>",AwgHsbAtten[hs->channelStatus[pin - 1].atten[AWGHSB_ATTEN_OUT]]);
              sd_printf("<td><center>%s</center></td>",AwgHsbAtten[hs->channelStatus[pin - 1].atten[AWGHSB_ATTEN_USER]]);
              sd_printf("<td><center>%s</center></td>",AwgHsbAtten[hs->channelStatus[pin - 1].atten[AWGHSB_ATTEN_SYS]]);
              sd_printf("</chan>");
          }
      }
  }


   //Misc and Debug table
      
  sd_printf("<caption>AwgHsb Misc Page</caption>");
  // table header
  sd_printf("<chan_header>");
  //sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Marker&nbsp</th>");
  //sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Master&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;StartMode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;StartLine&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;StopMode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;StopLine&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;TrigMode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;TrigLine&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;ExtendedMode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;LowClockMode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;ClockFreq&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Divider&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;HwIntp&nbsp</th>");
  if(AwgHsb_Debug)
  {
      sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Vcomp(+)&nbsp</th>");
      sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Vcomp(-)&nbsp</th>");
      sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;GainCode&nbsp</th>");
      sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;I_FS&nbsp</th>");
  }
  sd_printf("</chan_header>");  
  last_slot = 0;
  for(int chan = 1; chan <= AWGHSB_MAX_CHANS; chan++)
      if(awghsb_map[chan-1].slot > 0)
      {
          slot = awghsb_map[chan-1].slot;
          pin  = awghsb_map[chan-1].pin;
          if(slot != last_slot)
          {
              AwghsbBoard = (StiAwgHsbBoard*)awghsb->GetBoard(slot);
              if(AwghsbBoard)
              {
                  hs = AwghsbBoard->GetHs();   
                  if(!hs)
                      continue;
                  last_slot = slot;
              }
          }
          if(hs)
          {
              // channel number
              sd_printf("<chan id=%d>", chan);  	
              //sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].markerEnabled?"Enabled":"Disabled");
              //sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].master?"YES":"NO");
              sd_printf("<td><center>%s</center></td>",AwgHsbTrig[hs->channelStatus[pin - 1].trigger[AWGHSB_START_MUX]]);
              sd_printf("<td><center>%s</center></td>",AwgHsbSyncCon[hs->channelStatus[pin - 1].syncCon[AWGHSB_SYNC_START]]);
              sd_printf("<td><center>%s</center></td>",AwgHsbTrig[hs->channelStatus[pin - 1].trigger[AWGHSB_STOP_MUX]]);
              sd_printf("<td><center>%s</center></td>",AwgHsbSyncCon[hs->channelStatus[pin - 1].syncCon[AWGHSB_SYNC_STOP]]);
              sd_printf("<td><center>%s</center></td>",AwgHsbTrig[hs->channelStatus[pin - 1].trigger[AWGHSB_TRIG_MUX]]);
              sd_printf("<td><center>%s</center></td>",AwgHsbSyncCon[hs->channelStatus[pin - 1].syncCon[AWGHSB_SYNC_SINGLESTEP]]);
              sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].extendedModeFlag?"Enable":"Disable");
              sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].clockMode?"Enable":"Disable");
              sd_printf("<td><center>%6.4f MHz</center></td>",hs->channelStatus[pin - 1].clockFreq/1e6);
              sd_printf("<td><center>%d</center></td>",hs->channelStatus[pin - 1].divVal);
              sprintf(buff,"%d",hs->channelStatus[pin - 1].interpolationRatio);
              sd_printf("<td><center>%s</center></td>",hs->channelStatus[pin - 1].interpolationRatio?buff:"N/A");
              if(AwgHsb_Debug)
              {
                  scale_status(buff,hs->channelStatus[pin - 1].compDac[AWGHSB_COMPDAC_P]);
                  sd_printf("<td><center>%sV</center></td>",buff);
                  scale_status(buff,hs->channelStatus[pin - 1].compDac[AWGHSB_COMPDAC_N]);
                  sd_printf("<td><center>%sV</center></td>",buff);
                  sd_printf("<td><center>%d</center></td>",hs->channelStatus[pin - 1].gain);
                  scale_status(buff,I_FS(hs->channelStatus[pin - 1].gain));
                  sd_printf("<td><center>%sA</center></td>",buff);
              }
              sd_printf("</chan>");
              if(AwgHsb_Debug && (AwgHsb_Debug_Chan_Num == 0)) //print relay info out for all boards
              {
                  unsigned short ch = chan;
                  execute_awghsb_ltx_rly_dump_s(&ch, 1, NULL);
              }
          }
      } 

        //waveform table
  sd_printf("<caption>AwgHsb Loaded Waveforms</caption>");   
  sd_printf("<chan_header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;WaveformName&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;WaveformType&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;StartAddress&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;NumberofPoints&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;HwInterpolation&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;SwInterpolation&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Scaling&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;DacRate&nbsp</th>");
  sd_printf("</chan_header>");  
  last_slot = 0;
  for(int chan = 1; chan <= AWGHSB_MAX_CHANS; chan++)
  {
      if(awghsb_map[chan-1].slot > 0)
      {
          slot = awghsb_map[chan-1].slot;
          pin  = awghsb_map[chan-1].pin;
          if(slot != last_slot)
          {
              AwghsbBoard = (StiAwgHsbBoard*)awghsb->GetBoard(slot);
              if(AwghsbBoard)
              {
                  hs = AwghsbBoard->GetHs();   
                  if(!hs)
                      continue;
                  last_slot = slot;
              }
          }
          if(hs)
          {
              AwgHsbWaveformList::iterator  index,begin,end;
              AWGHSB_WAVEFORM_TYPE	    thisWave;
              AwgHsbWaveformList waveformList = AwghsbBoard->GetWaveformList(pin);
              begin = waveformList.begin();
              end = waveformList.end();
              for (index = begin; index != end; index++)
              {
                  thisWave = *index;
                  // channel number
                  sd_printf("<chan id=%d>", chan);  	
                  sd_printf("<td><center>%s</center></td>",thisWave.name);
                  sd_printf("<td><center>%s</center></td>",thisWave.complex?"Complex":"Real");
                  sd_printf("<td><center>%d</center></td>",thisWave.exAddress);
                  sd_printf("<td><center>%d</center></td>",thisWave.numPoints);
                  sprintf(buff,"%d",thisWave.hwIntpRatio);
                  sd_printf("<td><center>%s</center></td>",thisWave.hwIntpRatio?buff:"N/A");
                  sprintf(buff,"%d",thisWave.swIntpRatio);
                  sd_printf("<td><center>%s</center></td>",thisWave.swIntpRatio?buff:"N/A");
                  sd_printf("<td><center>%f</center></td>",thisWave.scaleVal);
                  sd_printf("<td><center>%6.4f MHz</center></td>",thisWave.dacRate/1.0e6);
                  sd_printf("</chan>");
              }
          }
      }
  }
      if(AwgHsb_Debug && AwgHsb_Debug_Chan_Num)
          execute_awghsb_ltx_rly_dump_s(AwgHsb_Debug_List,AwgHsb_Debug_Chan_Num, NULL);
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// EXTM_SWITCHES
//--------------------------------------------------------------------------------------------------------------------
int extm_switches(char */*ap*/)
{ 
  return EXTM_PASS;
}


