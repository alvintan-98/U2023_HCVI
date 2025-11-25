#include "ViBoard.h"
#include "SystemInit.h"
#include "InstrumentConfig.h"
#include "IDrivers.h"
#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

void scale_status(char * buff, float value)
{
    double ab;
    ab = fabs((double)value);
    
    if(fabs(value)<0.001)
        sprintf(buff,"%6.3fu",value*1000000);
    else if(fabs(value)<1.0)
        sprintf(buff,"%6.3fm",value*1000);
    else
        sprintf(buff,"%6.3f",value);
}


static void display_ovi(int slot, char * stiCalibrationDir)
{  
    int i, mapBoard, curBoard, curPin;
    char value[15], n_range[15],c_range[15],m_range[15], cmax[15],cmin[15];
    char last_type[15],last_meas[15],last_average[15];
    Ovi ovi;
    ViHardwareStatus * hs;
	char * hsall;
	char sd_buf[32767];
	char filename[512];
	int hex_vi=0;


	sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE >");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>OVI Status Page");
	
	sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center> &nbsp; </td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>FORCE</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center NOSAVE>Last Measurement</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 NOSAVE bgcolor=""#33FF33"" align=center NOSAVE>Clamps</td>\n");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center width=15 >Channel</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Connection</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Gate</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Cbit</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>Mode</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>Value</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>Range</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>C-Range</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>Type</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>Average</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>Measure</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>M-Range</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>max</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>min</td>");
	
	curBoard = slot;
/*	
	for(i=0; i<MaxChannels; i++) {
	  if(!active_chans[i])
	    continue;
		
	  /****** Get board and pin number ****
	  if (hex_vi){

	    if ( i >= MaxHviChannels )
	      break;

			mapBoard = hvi_map[i].slot;
			curPin = hvi_map[i].pin-1; //shoud be 0 based for hs structure 
			if (curBoard != mapBoard){
				if (ovi.GetBoard(mapBoard))
					if(ovi.IsVi16(hvi_map[i].slot))
						hs = ((StiViBoard*)ovi.GetBoard(mapBoard))->GetHs();
					else 
						continue;
				else
					continue;
				
				if ((hs == NULL) || (!ovi.GetBoard(mapBoard)->HardwareStatusValid()))
					continue;
				
				curBoard = mapBoard; //cash the shadow
			}
			
		}else{

		  if ( i >= MaxOviChannels )
		    break;

			mapBoard = ovi_map[i].slot;
			curPin = ovi_map[i].pin-1; //shoud be 0 based for hs structure 
			if (curBoard != mapBoard){
				if (ovi.GetBoard(mapBoard))
					hs = ((StiViBoard*)ovi.GetBoard(mapBoard))->GetHs();
				else
					continue;
				
				if ((hs == NULL) || (!ovi.GetBoard(mapBoard)->HardwareStatusValid()))
					continue;
				
				curBoard = mapBoard; //cash the shadow
			}
		}
*/
	key_t key;
	int shmHsId;
	sprintf(filename,"%stester.oem",stiCalibrationDir);
	key=ftok(filename,1);
//	if (key!=(key_t)-1)
	shmHsId=shmget(key,sizeof(char[SLOT_SHADOW_SIZE * OEM_TOTAL_SLOTS]),0);
	if (shmHsId==-1)
		return;
	hsall=(char *)shmat(shmHsId,0,0);
	hs=(ViHardwareStatus*)(hsall+sizeof(char)*SLOT_SHADOW_SIZE * slot);
	for (curPin=0;curPin<8;curPin++)		
	{
		i=curPin;
		sprintf(&sd_buf[strlen(sd_buf)],"<tr>");
		
		/***** get chan # ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%d</font></td>",i+1);
		
		/****** Get connection *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td><center>");
		
		if (hs->channelStatus[curPin].m_connection != VI_DISCONNECTED)
		{
			if(hs->channelStatus[curPin].m_connection == VI_LOCAL)
				sprintf(&sd_buf[strlen(sd_buf)],"LOCAL");
			else if(hs->channelStatus[curPin].m_connection==VI_REMOTE)
				sprintf(&sd_buf[strlen(sd_buf)],"REMOTE");
			else if (hs->channelStatus[curPin].m_connection == VI_VM)
				sprintf(&sd_buf[strlen(sd_buf)],"VM");
		}else{
			sprintf(&sd_buf[strlen(sd_buf)],"DISCONNECTED");
		}
		
		if (hs->channelStatus[curPin].m_switchMode == VI_HOT_SWITCH)
			sprintf(&sd_buf[strlen(sd_buf)],":<font color=""#FF0000"">HOTSW</font>");
		
		if (hs->channelStatus[curPin].m_analogConnection != VI_DISCONNECTED)
		{
			sprintf(&sd_buf[strlen(sd_buf)],"<br><font color=""#FF0000"">ABUS</font>");
		}
		
		if (hs->channelStatus[curPin].m_modulation == OVI_NORMAL)
		{
			sprintf(&sd_buf[strlen(sd_buf)],"<br>RIPPLE_BUS");
		}else if (hs->channelStatus[curPin].m_modulation == OVI_INVERTED)
		{
			sprintf(&sd_buf[strlen(sd_buf)],"<br>RIPPLE_BUS");
			sprintf(&sd_buf[strlen(sd_buf)],":<font color=""#FF0000"">INVERT</font>");
		}
		
		sprintf(&sd_buf[strlen(sd_buf)],"</center></td>");
		
		/****** get gate *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td><center>");
		if(!hs->channelStatus[curPin].m_gated)//don't know why, but value is reversed
			sprintf(&sd_buf[strlen(sd_buf)],"ON");
		else
			sprintf(&sd_buf[strlen(sd_buf)],"OFF");
		sprintf(&sd_buf[strlen(sd_buf)],"</center></td>");
		
		/****** get Cbit *****/ 
		sprintf(&sd_buf[strlen(sd_buf)],"<td><center>");

		if (hs->channelStatus[curPin].m_relays[VI_RELAY_CBITS] ==VI_RELAY_CLOSE)
			        sprintf(&sd_buf[strlen(sd_buf)],"CLOSED");
		        else 
			        sprintf(&sd_buf[strlen(sd_buf)],"OPEN");

		sprintf(&sd_buf[strlen(sd_buf)],"</center></td>");
		
		
		/******  get ranges *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td><center>");
		strcpy(value,""); 
		strcpy(cmax,"");
		strcpy(cmin,"");
		strcpy(n_range,"");
		strcpy(c_range,"");
		
		scale_status(value,hs->channelStatus[curPin].m_forceDac);
		
		if(hs->channelStatus[curPin].m_range == VI_RANGE_0V)
			strcpy(n_range,"0V");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_5UA)
			strcpy(n_range,"5uA");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_50UA)
			strcpy(n_range,"50uA");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_500UA)
			strcpy(n_range,"500uA");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_5MA)
			strcpy(n_range,"5mA");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_50MA)
			strcpy(n_range,"50mA");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_100MA)
			strcpy(n_range,"100mA");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_1A)
			strcpy(n_range,"1A");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_2V)
			strcpy(n_range,"2V");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_4V)
			strcpy(n_range,"4V");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_8V)
			strcpy(n_range,"8V");
		else if(hs->channelStatus[curPin].m_range == VI_RANGE_16V)
			strcpy(n_range,"16V");
		
		if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_0V)
			strcpy(c_range,"0V");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_5UA)
			strcpy(c_range,"5uA");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_50UA)
			strcpy(c_range,"50uA");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_500UA)
			strcpy(c_range,"500uA");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_5MA)
			strcpy(c_range,"5mA");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_50MA)
			strcpy(c_range,"50mA");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_100MA)
			strcpy(c_range,"100mA");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_1A)
			strcpy(c_range,"1A");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_2V)
			strcpy(c_range,"2V");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_4V)
			strcpy(c_range,"4V");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_8V)
			strcpy(c_range,"8V");
		else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_16V)
			strcpy(c_range,"16V");
		
		scale_status(cmax,hs->channelStatus[curPin].m_clampADac);
		scale_status(cmin,hs->channelStatus[curPin].m_clampBDac);
		
		if(hs->channelStatus[curPin].m_mode == VI_MODE_VOLTAGE)
		{
			sprintf(&sd_buf[strlen(sd_buf)],"FV");
			strcat(value,"V");
			strcat(cmax,"A");
			strcat(cmin,"A");
		}
		else if (hs->channelStatus[curPin].m_mode == VI_MODE_CURRENT)
		{
			sprintf(&sd_buf[strlen(sd_buf)],"FI");
			strcat(value,"A");
			strcat(cmax,"V");
			strcat(cmin,"V");
		}
		if(hs->channelStatus[curPin].m_bandWidth == VI_LOBAND)
			sprintf(&sd_buf[strlen(sd_buf)],"<br><font color=""#FF0000"">LARGECAP</font>");
		
		sprintf(&sd_buf[strlen(sd_buf)],"</center></td>");
		
		/******get force value *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td><center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%s",value);
		sprintf(&sd_buf[strlen(sd_buf)],"</center></td>");
		
		/******get range value *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td><center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%s",n_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</center></td>");  
		
		/******get clamp range value *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td><center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%s",c_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</center></td>");
		
		/****** get last measurement data *****/
		strcpy(last_type,"");
		strcpy(last_meas,"");
		strcpy(last_average,"");
		strcpy(m_range,"");
		
		if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_0V)
			strcpy(m_range,"0V");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_5UA)
			strcpy(m_range,"5uA");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_50UA)
			strcpy(m_range,"50uA");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_500UA)
			strcpy(m_range,"500uA");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_5MA)
			strcpy(m_range,"5mA");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_50MA)
			strcpy(m_range,"50mA");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_100MA)
			strcpy(m_range,"100mA");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_1A)
			strcpy(m_range,"1A");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_2V)
			strcpy(m_range,"2V");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_4V)
			strcpy(m_range,"4V");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_8V)
			strcpy(m_range,"8V");
		else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_16V)
			strcpy(m_range,"16V");
		
		if (hs->channelStatus[curPin].m_averageCount > 0 )
		{
			
			scale_status(last_meas,hs->channelStatus[curPin].m_lastMeasure); 
			
			switch(hs->channelStatus[curPin].m_measureMode)
			{
			case VI_MODE_VOLTAGE:
				strcpy(last_type,"Meas V");
				strcat(last_meas,"V");
				break;
			case VI_MODE_DIFFERENTIAL:
				strcpy(last_type,"Meas DIFF");
				strcat(last_meas,"V");
				break;
			case VI_MODE_CURRENT:
				strcpy(last_type,"Meas I");
				strcat(last_meas,"A");
				break;
			default:
				break;
			}
			sprintf(last_average,"%d",hs->channelStatus[curPin].m_averageCount);
		}
		
		sprintf(&sd_buf[strlen(sd_buf)], "<td><center>%s</center></td>", last_type);
		sprintf(&sd_buf[strlen(sd_buf)], "<td><center>%s</center></td>", last_average);
		sprintf(&sd_buf[strlen(sd_buf)], "<td><center>%s</center></td>", last_meas);
		sprintf(&sd_buf[strlen(sd_buf)], "<td><center>%s</center></td>", m_range);
		sprintf(&sd_buf[strlen(sd_buf)], "<td><center>%s</center></td>", cmax);
		sprintf(&sd_buf[strlen(sd_buf)], "<td><center>%s</center></td>", cmin);
		sprintf(&sd_buf[strlen(sd_buf)], "</tr>\n");
    } //for OVI_MAX_CHANS

    sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");
	printf("%s",sd_buf);
	shmdt(hsall);
}


main (int argc , char *argv[])
{
	char tester_name[128];
	char dir_name[256];
	int slot;
	char entry_name[128];

  if (argc<2)
  {
		printf("Not enough arguments.Aborting.\n");
		return -1;
  }

  strcpy (tester_name, argv[1]);

  if (sscanf(argv[2],"%d",&slot)==0)
  {
	  printf("Cannot read slot number. Aborting.\n");
	  return 0;
  }
  sprintf(dir_name,"/ltx/testers/%s/calfiles/",tester_name);
  display_ovi(slot,dir_name);
  return 1;
}




