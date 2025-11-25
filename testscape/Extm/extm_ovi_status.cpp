/*******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 */

static const char sccsidname   [] = "@(#)OVI Status Display - extm_ovi_status.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.14\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 09/24/02\n@(#) ";

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>


#include "ovi.h"

#include "extm_ovi_wrapper.h"

#include "Ovi/Ovi.h"

#define DEBUG_CODE( c ) c

#define OVI_DISP		0x01
#define VI16_DISP		0x02


static void * ovi_data_buff = NULL ;
static unsigned short vi_request = 0;
static BOOL hex_vi = FALSE;

char status_file_name[] ={"/user_data/ovi_status.html"};

static UINT MaxChannels;

void extm_init_status(void)
{
  if ( ovi_data_buff == NULL )
    ovi_data_buff = malloc(OVI_BUFF_SIZE);

  MaxChannels = ( MaxOviChannels < MaxHviChannels ) ? MaxHviChannels : MaxOviChannels;
}


static BOOL ovi_active_chans[HVI_MAX_CHANS];
static BOOL hvi_active_chans[HVI_MAX_CHANS];
static int ovi_num_status_chans;
static char * get_ovi_pins(char *, BOOL *);

int extm_get_status_args(void)
{
    char arg_buff[1000];
    int ab_indx, i;
    BOOL done=0, finished=0;
    unsigned short temp;
	hex_vi = FALSE;
	
    for(ab_indx=0; ab_indx<1000 && done==0; ab_indx+=2)
    {
        temp=getWdFrmAP();
        *((unsigned short *)&arg_buff[ab_indx])=temp;
        if(!(temp&0xff00) || !(temp&0xff))
			done=1;
    }
    ab_indx=0;
	
    /* For back compatibility with old LTX os's (R10_9_0), lets assume
	* that all channels are to be displayed. New LTX sw (CX.WW)
	* will send -chs args which will reset all channels and
	* parse list of channels but we need to make sure that old sw
	* will still display all channels.
	* 
	* After the first CX.WWxxxx release goes out, we can remove
	* this for loop since we should never have to worry about shipping
	* STI software with an R10_9_0.WWxxxx release.
	*/
	/*
    for(i=0;i<MaxChannels;i++)
      active_chans[i]=1;
	*/
    while(!finished) 
	{
      while(1) 
	  {/*Find next arg (-arg) or end of arg_buff)*/
		if(arg_buff[ab_indx]=='-')
			{ab_indx++;break;}
		else if(arg_buff[ab_indx]=='\0')
			{finished=1;break;}
		else
			ab_indx++;
      }
		
      if (finished)
	  {/* All done*/
		continue;
      }
	  else if(!strncmp(&arg_buff[ab_indx],"vi16",4)) 
	  {
		ab_indx+=4;
		vi_request = vi_request|VI16_DISP ;
		hex_vi = TRUE;
      }
	  else if(!strncmp(&arg_buff[ab_indx],"ovi",3)) 
	  {
		ab_indx+=3;
		vi_request = vi_request|OVI_DISP;
		hex_vi = FALSE;
      }
	  else if(!strncmp(&arg_buff[ab_indx],"nvi16",5)) 
	  {
		ab_indx+=5;
		vi_request = vi_request&(~VI16_DISP);
		hex_vi = TRUE;
      }
	  else if(!strncmp(&arg_buff[ab_indx],"novi",4)) 
	  {
		ab_indx+=4;
		vi_request = vi_request&(~OVI_DISP);
		hex_vi = FALSE;
      }
	  else if(!strncmp(&arg_buff[ab_indx],"delete",6)) 
	  {
		ab_indx+=6;
		vi_request = 0;
      }
	  else if(!strncmp(&arg_buff[ab_indx],"chs",3))
	  {
		ab_indx+=3;
		/*Set all chans to inactive (0)*/
		if (hex_vi)
		{
			for(i=0;i<MaxChannels;i++)
                hvi_active_chans[i]=0;
			get_ovi_pins(&arg_buff[ab_indx],hvi_active_chans);
		}
		else
		{
			for(i=0;i<MaxChannels;i++)
                ovi_active_chans[i]=0;
			get_ovi_pins(&arg_buff[ab_indx],ovi_active_chans);
		}
		finished=1;
	  }
    }
    return(EXTM_PASS);
}


void scale_status(char * buff, float value)
{
    //double ab;
    //ab = fabs((double)value);
    
    if(fabs(value)<0.001)
        sprintf(buff,"%6.3fu",value*1000000);
    else if(fabs(value)<1.0)
        sprintf(buff,"%6.3fm",value*1000);
    else
        sprintf(buff,"%6.3f",value);
}
        
static void etxm_display_ovi(char * sd_buf)
{  
    int i, mapBoard, curBoard, curPin;
    char value[15], n_range[15],c_range[15],m_range[15], cmax[15],cmin[15];
    char i_meas_range[15], v_meas_range[25];
    char last_type[15],last_meas[15],last_average[15];
    Ovi ovi;
    ViHardwareStatus * hs;


	sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE >");
	
	if (hex_vi)
		sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>VI16 Status Page");
	else
		sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>OVI Status Page");
	
	sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=5 bgcolor=""#33FF33"" align=center> &nbsp; </td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 bgcolor=""#33FF33"" align=center>FORCE</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 bgcolor=""#33FF33"" align=center>Measure</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 bgcolor=""#33FF33"" align=center>Last Measurement</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 bgcolor=""#33FF33"" align=center>Clamps</td>\n");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center width=15 >Channel</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Connection</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Gate</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Cbit</td>");
        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Extended</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Mode</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Value</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>C-Range</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>I Range</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>V Range</td>");

	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Type</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Average</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Measure</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>M-Range</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>max</td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>min</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
	curBoard = -1;
	
	for(i=0; i<MaxChannels; i++) {
		
	  /****** Get board and pin number *****/
	  if (hex_vi)
	  {
	    if(!hvi_active_chans[i])
		    continue;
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
	
		  if(!ovi_active_chans[i])
		    continue;
		  if ( i >= MaxOviChannels )
		    break;

			mapBoard = ovi_map[i].slot;
			curPin = ovi_map[i].pin-1; //shoud be 0 based for hs structure 
			if (curBoard != mapBoard){
				if (ovi.GetBoard(mapBoard))
				  {
					if(ovi.IsOvi(ovi_map[i].slot))
						hs = ((StiViBoard*)ovi.GetBoard(mapBoard))->GetHs();
					else
					  continue;
				  }
			        else
			        	continue;
				
				if ((hs == NULL) || (!ovi.GetBoard(mapBoard)->HardwareStatusValid()))
					continue;
				
				curBoard = mapBoard; //cash the shadow
			}
		}
		
		sprintf(&sd_buf[strlen(sd_buf)],"<tr>");		sprintf(&sd_buf[strlen(sd_buf)],"<tr>");
		
		/***** get chan # ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%d</font></td>",i+1);
		
		/****** Get connection *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		
		if (hs->channelStatus[curPin].m_connection != VI_DISCONNECTED){
			if(hs->channelStatus[curPin].m_connection == VI_LOCAL)
				sprintf(&sd_buf[strlen(sd_buf)],"LOCAL");
			else if(hs->channelStatus[curPin].m_connection==VI_REMOTE)
				sprintf(&sd_buf[strlen(sd_buf)],"REMOTE");
			else if (hs->channelStatus[curPin].m_connection == VI_VM)
				sprintf(&sd_buf[strlen(sd_buf)],"VM");
			else if (hs->channelStatus[curPin].m_connection == VI_REMOTE_HIZ)
				sprintf(&sd_buf[strlen(sd_buf)],"REMOTE_HIZ");
		}else{
			sprintf(&sd_buf[strlen(sd_buf)],"DISCONNECTED");
		}
		
		if (hs->channelStatus[curPin].m_switchMode == VI_HOT_SWITCH)
			sprintf(&sd_buf[strlen(sd_buf)],":<b color=""#FF0000"">HOTSW</font>");
		
		if (hs->channelStatus[curPin].m_analogConnection != VI_DISCONNECTED){
			sprintf(&sd_buf[strlen(sd_buf)],"<br><font color=""#FF0000"">ABUS</font>");
		}
		
		if (hs->channelStatus[curPin].m_modulation == OVI_NORMAL){
			sprintf(&sd_buf[strlen(sd_buf)],"<br>RIPPLE_BUS");
		}else if (hs->channelStatus[curPin].m_modulation == OVI_INVERTED){
			sprintf(&sd_buf[strlen(sd_buf)],"<br>RIPPLE_BUS");
			sprintf(&sd_buf[strlen(sd_buf)],":<font color=""#FF0000"">INVERT</font>");
		}
		
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		
		/****** get gate *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		if(!hs->channelStatus[curPin].m_gated)//don't know why, but value is reversed
			sprintf(&sd_buf[strlen(sd_buf)],"ON");
		else
			sprintf(&sd_buf[strlen(sd_buf)],"OFF");
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		
		/****** get Cbit *****/ 
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		if (hex_vi)
		        sprintf(&sd_buf[strlen(sd_buf)],"N/A");
		else {
		        if (hs->channelStatus[curPin].m_relays[VI_RELAY_CBITS] ==VI_RELAY_CLOSE)
			        sprintf(&sd_buf[strlen(sd_buf)],"CLOSED");
		        else 
			        sprintf(&sd_buf[strlen(sd_buf)],"OPEN");
		}
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		
		/****** get extended *****/ 
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		if (hex_vi && ovi.IsVi16B(hvi_map[i].slot))
                {
                    if(hs->m_vi16BExtended)
                        sprintf(&sd_buf[strlen(sd_buf)],"YES");
                    else
                        sprintf(&sd_buf[strlen(sd_buf)],"NO");
                }
                else
                    sprintf(&sd_buf[strlen(sd_buf)],"N/A");
		
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		/******  get ranges *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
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
                else if(hs->channelStatus[curPin].m_range == VI_RANGE_44V)
			strcpy(n_range,"44V");
		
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
                else if(hs->channelStatus[curPin].m_clampRange == VI_RANGE_44V)
			strcpy(c_range,"44V");	
		scale_status(cmax,hs->channelStatus[curPin].m_clampADac);
		scale_status(cmin,hs->channelStatus[curPin].m_clampBDac);
		
		if(hs->channelStatus[curPin].m_mode == VI_MODE_VOLTAGE){
			sprintf(&sd_buf[strlen(sd_buf)],"FV");
			strcat(value,"V");
			strcat(cmax,"A");
			strcat(cmin,"A");
		}else if (hs->channelStatus[curPin].m_mode == VI_MODE_CURRENT){
			sprintf(&sd_buf[strlen(sd_buf)],"FI");
			strcat(value,"A");
			strcat(cmax,"V");
			strcat(cmin,"V");
		}
		if(hs->channelStatus[curPin].m_bandWidth == VI_LOBAND)
			sprintf(&sd_buf[strlen(sd_buf)],"<br><font color=""#FF0000"">LARGECAP</font>");
		
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		
		/******get force value *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%s",value);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		
		/******get range value *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%s",n_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");  
		
		/******get clamp range value *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td  align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%s",c_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		
                /****** get measure ranges ******/ 
		strcpy(i_meas_range,"");
		strcpy(v_meas_range,"");
		if(hs->channelStatus[curPin].m_mode == VI_MODE_VOLTAGE){
			strcat(i_meas_range, c_range);
		}else if (hs->channelStatus[curPin].m_mode == VI_MODE_CURRENT){
			strcat(i_meas_range, n_range);
		}

		if(hs->channelStatus[curPin].m_measureRange == VI_RANGE_2V)
			strcpy(v_meas_range,"2V");
		else if(hs->channelStatus[curPin].m_measureRange == VI_RANGE_4V)
			strcpy(v_meas_range,"4V");
		else if(hs->channelStatus[curPin].m_measureRange == VI_RANGE_8V)
			strcpy(v_meas_range,"8V");
		else if(hs->channelStatus[curPin].m_measureRange == VI_RANGE_16V)
			strcpy(v_meas_range,"16V");
		else if(hs->channelStatus[curPin].m_measureRange == VI_RANGE_44V)
			strcpy(v_meas_range,"44V");

		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%s",i_meas_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");

		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"&nbsp;&nbsp;%s&nbsp;&nbsp;&nbsp;",v_meas_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");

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
                else if(hs->channelStatus[curPin].m_lastMeasureRange == VI_RANGE_44V)
			strcpy(m_range,"44V");
		
		if (hs->channelStatus[curPin].m_averageCount > 0 ){
			
			scale_status(last_meas,hs->channelStatus[curPin].m_lastMeasure); 
			
			switch(hs->channelStatus[curPin].m_measureMode){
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

    sprintf(&sd_buf[strlen(sd_buf)],"</table>\n");
	
}

int extm_gen_status(void)
{
	char * sd_buf;
	unsigned long sze;

	sd_buf               = (char *)ovi_data_buff;

	sprintf(sd_buf,"</pre><font size=-1></font>&nbsp;");

	if (vi_request & VI16_DISP){
		hex_vi	= TRUE;
		etxm_display_ovi(&sd_buf[strlen(sd_buf)]); //display vi16
	}

	if (vi_request & OVI_DISP){
		hex_vi	= FALSE;	//display ovi
		etxm_display_ovi(&sd_buf[strlen(sd_buf)]);
	}

	sprintf(&sd_buf[strlen(sd_buf)],"<pre>\n");
    strcat(&sd_buf[strlen(sd_buf)],"");/*Terminate w/2 NULLS so status display knows end*/
    sze =strlen(sd_buf)+1;
	
    add_data_buffer ( ovi_data_buff, sze, false );

	return(0);
}
/*******************************************
* get_ovi_pins
*
* Will parse input buffer looking for a list of channels whose order
* is not significant.
*
* chans must be a pointer to an array of BOOL's that contains 
* OVI_MAX_CHANS elements
*
* It will skip over leading spaces. If it finds anything at beginning
* of buffer other than a space or a digit, it will terminate.
*
* If it finds end of buffer NULL char, or a - (which signifies start
* of next argument) anyplace in the buffer, it will terminate and return 
* any valid channels that it has found up to that point.
*
* All numbers are intrepreted as a list and must be separated by a comma.
* Optional space characters may be inserted between numbers but there must
* be a comma someplace between the two numbers.
*
* If it finds two numbers separated by something other than a comma or space,
* it will terminate and return all valid channels found up to that point.
*
* A special notation allows one to express a range of channels with the
* ".." delimiter. For example 1..4 means channels 1 through 4.
*
* Some valid examples:
*          3,1, 5 ,  9..14, 23
*    This defines channels 2,3,5,9,10,11,12,13,14,23
*
*          32, 1..4, 34, 15..6
*    This defines channels 1,2,3,4,6,7,8,9,10,11,12,13,14,15,32,34
*          
*/
char * get_ovi_pins(char * buf, BOOL * chans)
{

    int chan, first_chan=-1, i;
    BOOL through_in_process=0;
    BOOL comma_found=0, done=0;
    char * ret=NULL;

    while(!done)
    {
        if(isdigit(*buf))
        {
            chan=*buf-'0';
            buf++;
            while(isdigit(*buf))
            {
                chan*=10;
                chan+=*buf-'0';
                buf++;
            }
            if( (chan<=MaxChannels) && (chan >0))
            {
                chans[chan-1]=1;
                if(first_chan==-1)
                    first_chan=chan;
                else if(through_in_process)
                {
                     if(first_chan<chan)
                     {
                         for(i=first_chan-1; i<chan; i++)
                             chans[i]=1;
                     }
                     else if(first_chan > chan)
                     {
                         for(i=chan-1; i<first_chan; i++)
                             chans[i]=1;
                     }
                     through_in_process=0;
                     first_chan=-1;
                }
            }
            if(*buf=='\0')
                done=1;
            else if(*buf=='-')
                {done=1; ret=buf;}
            else if(*buf=='.')
            {
                buf++;
                if(*buf=='.')
                {
                    buf++;
                    if(isdigit(*buf))
                        through_in_process=1;
                    else
                        {done=1; ret=buf;}
                }
            }
            else
            {
                comma_found=0;
                first_chan=-1;
                while( (!isdigit(*buf)) && !done)
                {
                    if(*buf=='\0') 
                        done=1;
                    if(*buf=='-')
                        {done=1; ret=buf;}
                    else if(*buf==',')
                        {comma_found=1; buf++;}
                    else if(*buf==' ')
                        buf++;
                    else
                        {done=1; ret=buf;}
                }
                if(!comma_found)
                    done=1;
            }
        }
        else if(*buf==' ')
            buf++;
        else
            {done=1; /*ret-buf;*/}
    }
    return(ret);
}
