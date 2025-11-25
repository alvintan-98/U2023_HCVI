/*******************************************************************************
 *             Copyright 2002, StepTech Inc., Hopkinton, MA
 */

static const char sccsidname   [] = "@(#)Wrapper Default Status Display - extm_status.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.2\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 03/19/02\n@(#) ";

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#include "extm_opcodes.h"
#include "extm_tm_types.h"

#include "MSVSDefs.h"
#include "sti.h"
#include "ppvi_ops.h"
//#include "ppvi.h"

#include "extm_wrappers.h"
#include "extm_common.h"

#include "Ppvi/Ppvi.h"

#define DEBUG_CODE( c ) c


extern CHANNEL_MAP * ppvi_map;

static BOOL active_chans[PPVI_MAX_CHANS];
static int ppvi_num_status_chans;
static char * get_ppvi_pins(char *, BOOL *);

static Ppvi ppvi;

char status_file_name[] ={"/user_data/ppvi_status.html"};

void extm_init_status(void)
{
  //  extm_gen_status();
}

int extm_get_status_args(void)
{
	char arg_buff[1000];
    int ab_indx, i;
    BOOL done=0, finished=0;
    unsigned short temp;
	
    for(ab_indx=0; ab_indx<1000 && done==0; ab_indx+=2){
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
	
    for(i=0;i<PPVI_MAX_CHANS;i++)
        active_chans[i]=1;
	
    while(!finished){
        while(1) { /*Find next arg (-arg) or end of arg_buff)*/
			if(arg_buff[ab_indx]=='-')
				{ab_indx++;break;}
			else if(arg_buff[ab_indx]=='\0')
				{finished=1;break;}
			else
				ab_indx++;
		}

		if(finished)/* All done*/
			continue;
        else if(!strncmp(&arg_buff[ab_indx],"chs",3)){
			ab_indx+=3;
			
			/*Set all chans to inactive (0)*/
			
            for(i=0;i<PPVI_MAX_CHANS;i++)
                active_chans[i]=0;
			
			get_ppvi_pins(&arg_buff[ab_indx],active_chans);
            finished=1;
			
		}
    }

    return(EXTM_PASS);
}

static void get_ppvi_range(PPVI_RANGES range, char * buff)
{
		switch (range){
		case PPVI_RANGE_100V:
			sprintf(buff,"100V");
			break;
		case PPVI_RANGE_X50_MOD_POS:
			sprintf(buff,"X50_MOD_POS");
			break;
		case PPVI_RANGE_X50_MOD_NEG:
			sprintf(buff,"X50_MOD_NEG");
			break;
		case PPVI_RANGE_X5_MOD_POS:
			sprintf(buff,"X5_MOD_POS");
			break;
		case PPVI_RANGE_X5_MOD_NEG:
			sprintf(buff,"X5_MOD_NEG");
			break;
		case PPVI_RANGE_50V:
			sprintf(buff,"50V");
			break;
		case PPVI_RANGE_25V:
			sprintf(buff,"25V");
			break;
		case PPVI_RANGE_10V:
			sprintf(buff,"10V");
			break;
		case PPVI_RANGE_5V:
			sprintf(buff,"5V");
			break;
		case PPVI_RANGE_2P5V:
			sprintf(buff,"2.5V");
			break;
		case PPVI_RANGE_10A:
			sprintf(buff,"10A");
			break;
		case PPVI_RANGE_500MA:
			sprintf(buff,"500mA");
			break;
		case PPVI_RANGE_50MA:
			sprintf(buff,"50mA");
			break;
		case PPVI_RANGE_5MA:
			sprintf(buff,"5mA");
			break;
		case PPVI_RANGE_500UA:
			sprintf(buff,"500uA");
			break;
		case PPVI_RANGE_50UA:
			sprintf(buff,"50uA");
			break;
		case PPVI_RANGE_5UA:
			sprintf(buff,"5uA");
			break;
		case PPVI_RANGE_AUTO:
			sprintf(buff,"AUTO");
			break;
		default:
			sprintf(buff,"Unknown");
			break;
		}

}

static void get_ppvi_V_range(PPVI_RANGES range, char * buff)
{
  if ( range > PPVI_RANGE_2P5V )
    sprintf(buff,"Unknown");
  else
    get_ppvi_range (range, buff);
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

void scale_unit(char * buff, PPVI_CHANNEL_MODE mode)
{
  if (mode == PPVI_MODE_VOLTAGE)
    sprintf(buff,"V");
  else if (mode == PPVI_MODE_CURRENT)
    sprintf(buff,"A");
  else if (mode == PPVI_MODE_DIFFERENTIAL)
    sprintf(buff,"V");
}

void relay_status(PpviHardwareStatus * hs, int pin, PPVI_RELAY_SET relay, char * buff)
{
  if (hs->channelStatus[pin].m_relays[relay] == PPVI_RELAY_OPEN) {
    if (relay = PPVI_RELAY_FORCE)
      sprintf(buff,"<td align=center><font color = red>O</font></td>");
    else
      sprintf(buff,"<td align=center>O</td>");
  }
  else
    sprintf(buff,"<td align=center>C</td>");
}

int extm_gen_status(void)
{
    int i, mapBoard, curBoard, curPin;
    unsigned long sze;
    char value[15], b_range[15];
    char last_type[15],last_meas[15],last_average[15];
    char sd_buf[16092];
    PpviHardwareStatus * hs;
    
    sprintf(sd_buf,"</pre><font size=-1></font>&nbsp;");

    sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE >");

	sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>Ppvi Status Page");
    sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");

    // Header, line 1
    sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=1 NOSAVE bgcolor=""#33FF33"" align=center>Chan</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>Relays</td>");   
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=1 NOSAVE bgcolor=""#33FF33"" align=center>Gate</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>Force</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=3 NOSAVE bgcolor=""#33FF33"" align=center>V clamps (V)</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 NOSAVE bgcolor=""#33FF33"" align=center>Rail Voltage</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=3 NOSAVE bgcolor=""#33FF33"" align=center>I clamps</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>Measure</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 NOSAVE bgcolor=""#33FF33"" align=center>Sequence</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 NOSAVE bgcolor=""#33FF33"" align=center>Sync</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"</tr>");

	// Header, line 2
    sprintf(&sd_buf[strlen(sd_buf)],"<tr>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>");    // Chan

    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>HF</td>");     // Relays 
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>HS</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>MS</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>RI</td>");
    

    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>"); // Gate

    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Mode</td>");   // Force
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Value</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>BW (KHz)</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>");

    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Max</td>");    // V clamps
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Min</td>");       
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>+</td>");      // Rail Voltage
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>-</td>");

    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Max</td>");    // I clamps
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Min</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>");

    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Mode</td>");   // Measure
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Value</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Count</td>");

    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Start</td>");  // Sequence
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Stop</td>");

    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Line</td>");   // Sync
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Level</td>");
    sprintf(&sd_buf[strlen(sd_buf)],"</tr>");

     curBoard = -1;
    
    for(i=0; i<PPVI_MAX_CHANS; i++)
    {
        if(!active_chans[i])
            continue;
	/****** Get board and pin number *****/
	mapBoard = ppvi_map[i].slot;
	curPin = ppvi_map[i].pin-1; //shoud be 0 based for hs structure 
	if (curBoard != mapBoard){
	  if (ppvi.GetBoard(mapBoard))
	    hs = ((StiPpviBoard*)ppvi.GetBoard(mapBoard))->GetHs();
	  else
	    continue;

	  if ((hs == NULL) || (!ppvi.GetBoard(mapBoard)->HardwareStatusValid()))
	    continue;

	  curBoard = mapBoard;
	}

        sprintf(&sd_buf[strlen(sd_buf)],"<tr>");
        
     /***** get chan # ******/
     sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%d</font></td>",i+1);

	/***** get relays *****/
	relay_status(hs, curPin, PPVI_RELAY_FORCE, &sd_buf[strlen(sd_buf)]);
	relay_status(hs, curPin, PPVI_RELAY_SENSE, &sd_buf[strlen(sd_buf)]);
	relay_status(hs, curPin, PPVI_RELAY_MEASURE_SENSE, &sd_buf[strlen(sd_buf)]);

	if (hs->channelStatus[curPin].m_modulationSource == PPVI_MODULATION_DISC)
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>C</td>");
	else
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>O</td>");
	
     /****** get gate status*****/
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	if ( hs->channelStatus[curPin].m_gated == TRUE )
	  sprintf(&sd_buf[strlen(sd_buf)],"OFF");
	else
	  sprintf(&sd_buf[strlen(sd_buf)],"ON");
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");

    /****** get mode*****/
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
    if (hs->channelStatus[curPin].m_mode == PPVI_MODE_VOLTAGE)
	  sprintf(&sd_buf[strlen(sd_buf)],"V");
	else if (hs->channelStatus[curPin].m_mode == PPVI_MODE_CURRENT)
	  sprintf(&sd_buf[strlen(sd_buf)],"I");
	else if (hs->channelStatus[curPin].m_mode == PPVI_MODE_DIFFERENTIAL)
	  sprintf(&sd_buf[strlen(sd_buf)],"Diff.");
	else
	  sprintf(&sd_buf[strlen(sd_buf)],"Unknown");
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");

	/****** get force value*****/
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	scale_status(&sd_buf[strlen(sd_buf)],hs->channelStatus[curPin].m_forceDac);
	scale_unit(&sd_buf[strlen(sd_buf)],hs->channelStatus[curPin].m_mode);
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");
        
	/****** get bandwidth*****/
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	sprintf(&sd_buf[strlen(sd_buf)],"%6.0f",hs->channelStatus[curPin].m_bandWidth / 1000.0);
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");

	/****** get force range *****/
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	get_ppvi_range(hs->channelStatus[curPin].m_range, b_range);
	sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");

	/****** V clamps *****/ 
	if (hs->channelStatus[curPin].m_mode == PPVI_MODE_CURRENT){
		/****** get Hi V Clamp*****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%6.3f",hs->channelStatus[curPin].m_clampVHiDac);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		
		/****** get Lo V Clamp*****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%6.3f",hs->channelStatus[curPin].m_clampVLoDac);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		
		/****** get clamp range *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		get_ppvi_V_range(hs->channelStatus[curPin].m_vClampRange, b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	}
	else {  // if not forcing current, the clamps should be grayed out as not applicable
		/****** get Hi V Clamp*****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
		sprintf(&sd_buf[strlen(sd_buf)],"%6.3f",hs->channelStatus[curPin].m_clampVHiDac);
		sprintf(&sd_buf[strlen(sd_buf)],"</font></td>");
		
		/****** get Lo V Clamp*****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
		sprintf(&sd_buf[strlen(sd_buf)],"%6.3f",hs->channelStatus[curPin].m_clampVLoDac);
		sprintf(&sd_buf[strlen(sd_buf)],"</font></td>");
		
		/****** get clamp range *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
		get_ppvi_V_range(hs->channelStatus[curPin].m_vClampRange, b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</font></td>");
	}
	
	/****** power rail voltage *****/
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	switch (hs->channelStatus[curPin].m_posRail){
	case PPVI_RAIL_40V:
		sprintf(&sd_buf[strlen(sd_buf)],"+40");
		break;
	case PPVI_RAIL_100V:
		sprintf(&sd_buf[strlen(sd_buf)],"+100");
		break;
	default:
		sprintf(&sd_buf[strlen(sd_buf)],"Unknown");
		break;
	}
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	switch (hs->channelStatus[curPin].m_negRail){
	case PPVI_RAIL_40V:
		sprintf(&sd_buf[strlen(sd_buf)]," -40");
		break;
	case PPVI_RAIL_100V:
		sprintf(&sd_buf[strlen(sd_buf)]," -100");
		break;
	default:
		sprintf(&sd_buf[strlen(sd_buf)]," Unknown");
		break;
	}
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	
	
	/****** I clamps *****/
	if (hs->channelStatus[curPin].m_mode == PPVI_MODE_VOLTAGE){
		/****** get Hi I Clamp*****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td  align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%6.0f",hs->channelStatus[curPin].m_clampIHiDac);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		
		/****** get Lo I Clamp*****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%6.0f",hs->channelStatus[curPin].m_clampILoDac);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
		
		/****** get clamp range *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		get_ppvi_range(hs->channelStatus[curPin].m_iClampRange, b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	}
	else {
		/****** get Hi I Clamp*****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
		sprintf(&sd_buf[strlen(sd_buf)],"%6.0f",hs->channelStatus[curPin].m_clampIHiDac);
		sprintf(&sd_buf[strlen(sd_buf)],"</font></td>");
		
		/****** get Lo I Clamp*****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
		sprintf(&sd_buf[strlen(sd_buf)],"%6.0f",hs->channelStatus[curPin].m_clampILoDac);
		sprintf(&sd_buf[strlen(sd_buf)],"</font></td>");
		
		/****** get clamp range *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
		get_ppvi_range(hs->channelStatus[curPin].m_iClampRange, b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</font></td>");
	}
	
	/****** get measure mode*****/
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	switch (hs->channelStatus[curPin].m_measureMode) {
	case PPVI_MODE_VOLTAGE:
		sprintf(&sd_buf[strlen(sd_buf)],"V");
		break;
	case PPVI_MODE_CURRENT:
		sprintf(&sd_buf[strlen(sd_buf)],"I");
		break;
	case PPVI_MODE_DIFFERENTIAL:
		sprintf(&sd_buf[strlen(sd_buf)],"DIFF");
		break;
	case PPVI_MODE_VMETER_LS:
		sprintf(&sd_buf[strlen(sd_buf)],"MS LS");
		break;
	case PPVI_MODE_VMETER_HS:
		sprintf(&sd_buf[strlen(sd_buf)],"MS HS");
		break;
	case PPVI_MODE_POS_RAIL:
		sprintf(&sd_buf[strlen(sd_buf)],"Rail +");
		break;
	case PPVI_MODE_NEG_RAIL:
		sprintf(&sd_buf[strlen(sd_buf)],"Rail -");
		break;
	default:
		sprintf(&sd_buf[strlen(sd_buf)],"Unknown");
	}
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	
	/****** get last measure*****/
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	scale_status(&sd_buf[strlen(sd_buf)],hs->channelStatus[curPin].m_lastMeasure);
	scale_unit(&sd_buf[strlen(sd_buf)],hs->channelStatus[curPin].m_measureMode);
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	
	/****** get last measure range *****/
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	get_ppvi_range(hs->channelStatus[curPin].m_lastMeasureRange, b_range);
	sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	
	/****** get average count *****/
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	sprintf(&sd_buf[strlen(sd_buf)],"%d", hs->channelStatus[curPin].m_averageCount);
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	
	/****** get sequence data *****/
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	sprintf(&sd_buf[strlen(sd_buf)],"&nbsp;");
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	sprintf(&sd_buf[strlen(sd_buf)],"&nbsp;");
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	
	/****** get syncbus status data *****/
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	sprintf(&sd_buf[strlen(sd_buf)],"&nbsp;");
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
	sprintf(&sd_buf[strlen(sd_buf)],"&nbsp;");
	sprintf(&sd_buf[strlen(sd_buf)],"</td>");

	}
		
	sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");
    strcat(&sd_buf[strlen(sd_buf)],"");/*Terminate w/2 NULLS so status display
                                         knows end*/
    sze =strlen(sd_buf)+1;

    add_data_buffer ( sd_buf, sze, false );

    return(0);
}

/*******************************************
* get_ppvi_pins
*
* Will parse input buffer looking for a list of channels whose order
* is not significant.
*
* chans must be a pointer to an array of BOOL's that contains 
* PPVI_MAX_CHANS elements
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
char * get_ppvi_pins(char * buf, BOOL * chans)
{
	
    int chan, first_chan=-1, i;
    BOOL through_in_process=0;
    BOOL comma_found=0, done=0;
    char * ret=NULL;
	
    while(!done) {
        if(isdigit(*buf)) {
            chan=*buf-'0';
            buf++;
            while(isdigit(*buf)) {
                chan*=10;
                chan+=*buf-'0';
                buf++;
            }

            if( (chan<=PPVI_MAX_CHANS) && (chan >0)) {
                chans[chan-1]=1;
                if(first_chan==-1)
                    first_chan=chan;
                else if(through_in_process) {
					if(first_chan<chan){
						for(i=first_chan-1; i<chan; i++)
							chans[i]=1;
					}
					else if(first_chan > chan){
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
            else if(*buf=='.'){
                buf++;
                if(*buf=='.'){
                    buf++;
                    if(isdigit(*buf))
                        through_in_process=1;
                    else
						{done=1; ret=buf;}
                }
            }else {
                comma_found=0;
                first_chan=-1;
                while( (!isdigit(*buf)) && !done){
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
        }else if(*buf==' ')
            buf++;
        else
		{done=1; ret-buf;}
    }
    return(ret);
}
