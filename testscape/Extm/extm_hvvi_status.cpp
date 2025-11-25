/*******************************************************************************
*             Copyright 2002, StepTech Inc., Hopkinton, MA
*/

static const char sccsidname   [] = "@(#)Wrapper Default Status Display - extm_status.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.2\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 01/21/03\n@(#) ";

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>


#include "hvvi_ops.h"

#include "extm_common.h"

#include "Hvvi/Hvvi.h"

#define DEBUG_CODE( c ) c


extern CHANNEL_MAP * hvvi_map;

static BOOL active_chans[HVVI_MAX_CHANS];
static int hvvi_num_status_chans;
static char * get_hvvi_pins(char *, BOOL *);

static StiHvvi hvvi;

static void * hvvi_data_buff = NULL ;

char status_file_name[] ={"/user_data/hvvi_status.html"};


void extm_init_status(void)
{
	//  extm_gen_status();
  if ( hvvi_data_buff == NULL )
    hvvi_data_buff = malloc(65536);	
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
	
    for(i=0;i<HVVI_MAX_CHANS;i++)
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
			
            for(i=0;i<HVVI_MAX_CHANS;i++)
                active_chans[i]=0;
			
			get_hvvi_pins(&arg_buff[ab_indx],active_chans);
            finished=1;
			
		}
    }
	
    return(EXTM_PASS);
}

static void get_hvvi_range(HVVI_RANGES range, char * buff)
{
	switch (range){
	case HVVI_RANGE_100V:
		sprintf(buff,"100V");
		break;
	case HVVI_RANGE_X50_MOD_POS:
		sprintf(buff,"+X50_MOD");
		break;
	case HVVI_RANGE_X50_MOD_NEG:
		sprintf(buff,"-X50_MOD");
		break;
	case HVVI_RANGE_X5_MOD_POS:
		sprintf(buff,"+X5_MOD");
		break;
	case HVVI_RANGE_X5_MOD_NEG:
		sprintf(buff,"-X5_MOD");
		break;
	case HVVI_RANGE_50V:
		sprintf(buff,"50V");
		break;
	case HVVI_RANGE_25V:
		sprintf(buff,"25V");
		break;
	case HVVI_RANGE_10V:
		sprintf(buff,"10V");
		break;
	case HVVI_RANGE_5V:
		sprintf(buff,"5V");
		break;
 	case HVVI_RANGE_2P5V:
		sprintf(buff,"2.5V");
		break;
	case HVVI_RANGE_500MA:
		sprintf(buff,"500mA");
		break;
	case HVVI_RANGE_50MA:
		sprintf(buff,"50mA");
		break;
	case HVVI_RANGE_5MA:
		sprintf(buff,"5mA");
		break;
	case HVVI_RANGE_500UA:
		sprintf(buff,"500uA");
		break;
	case HVVI_RANGE_50UA:
		sprintf(buff,"50uA");
		break;
	case HVVI_RANGE_5UA:
		sprintf(buff,"5uA");
		break;
	case HVVI_RANGE_AUTO:
		sprintf(buff,"AUTO");
		break;
	default:
		sprintf(buff,"No Change");
		break;
	}
	
}
static void get_hvvi_V_range(HVVI_RANGES range, char * buff)
{
	switch (range){
	case HVVI_RANGE_100V:
		sprintf(buff,"100");
		break;
	case HVVI_RANGE_X50_MOD_POS:
		sprintf(buff,"+X50_MOD");
		break;
	case HVVI_RANGE_X50_MOD_NEG:
		sprintf(buff,"-X50_MOD");
		break;
	case HVVI_RANGE_X5_MOD_POS:
		sprintf(buff,"+X5_MOD");
		break;
	case HVVI_RANGE_X5_MOD_NEG:
		sprintf(buff,"-X5_MOD");
		break;
	case HVVI_RANGE_50V:
		sprintf(buff,"50");
		break;
	case HVVI_RANGE_25V:
		sprintf(buff,"25");
		break;
	case HVVI_RANGE_10V:
		sprintf(buff,"10");
		break;
	case HVVI_RANGE_5V:
		sprintf(buff,"5");
		break;
 	case HVVI_RANGE_2P5V:
		sprintf(buff,"2.5");
		break;
	default:
		sprintf(buff,"Unknown");
		break;
	}
	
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

void scale_unit(char * buff, HVVI_CHANNEL_MODE mode)
{
	if (mode == HVVI_MODE_VOLTAGE)
		sprintf(buff,"V");
	else if (mode == HVVI_MODE_CURRENT)
		sprintf(buff,"A");
	else if (mode == HVVI_MODE_DIFFERENTIAL)
		sprintf(buff,"V");
}

void relay_status(HvviHardwareStatus * hs, int pin, HVVI_RELAY_SET relay, char * buff)
{
	if (hs->channelStatus[pin].relays[relay] == HVVI_RELAY_OPEN) {
		if (relay = HVVI_RELAY_FORCE)
			sprintf(buff,"<td align=center><font color = red>O</font></td>\n");
		else
			sprintf(buff,"<td align=center>O</td>\n");
	}
	else
		sprintf(buff,"<td align=center>C</td>\n");
}

int extm_gen_status(void)
{
    int i, mapBoard, curBoard, curPin;
    unsigned long sze;
    char value[15], b_range[15];
    char last_type[15],last_meas[15],last_average[15];
    char *sd_buf;
    HvviHardwareStatus * hs;
    sd_buf               = (char *)hvvi_data_buff;
    
    sprintf(sd_buf,"</pre><font size=-1></font>&nbsp;");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE >");
	
	sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>Hvvi Status Page");
    sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");
	
    // Header, line 1
    sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=1 NOSAVE bgcolor=""#33FF33"" align=center>Chan</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>Relays</td>\n");   
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=1 NOSAVE bgcolor=""#33FF33"" align=center>Gate</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>Force</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=3 NOSAVE bgcolor=""#33FF33"" align=center>V clamps</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=3 NOSAVE bgcolor=""#33FF33"" align=center>I clamps</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>Measure</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 NOSAVE bgcolor=""#33FF33"" align=center>Sequence</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 NOSAVE bgcolor=""#33FF33"" align=center>Sync</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
	
    // Header, line 2
    sprintf(&sd_buf[strlen(sd_buf)],"<tr>");
    sprintf(&sd_buf[strlen(sd_buf)],"<td ROWSPAN=2 align=center>&nbsp;</td>\n");    // Chan
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>HF</td>\n");     // Relays 
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>HS</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>AB</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>RI</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n"); // Gate
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Mode</td>\n");   // Force
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Value</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>BW</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Max</td>\n");    // V clamps
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Min</td>\n");       
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Max</td>\n");    // I clamps
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Min</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Mode</td>\n");   // Measure
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Value</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Count</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Start</td>\n");  // Sequence
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Stop</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Line</td>\n");   // Sync
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Level</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"</tr>");
	
    // Header, line 3
    sprintf(&sd_buf[strlen(sd_buf)],"<tr>");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");     // Relays 
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n"); // Gate
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");   // Force
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>KHz</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>V</td>\n");    // V clamps
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>V</td>\n");       
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>V</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%%</td>\n");    // I clamps  //SPR 161389
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%%</td>\n");                 //SPR 161389
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");  
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");   // Measure
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Count</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");  // Sequence
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");
	
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");   // Sync
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>&nbsp;</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
	
	
	
    curBoard = -1;
    
    for(i=0; i<HVVI_MAX_CHANS; i++) {
        if(!active_chans[i]) continue;
		/****** Get board and pin number *****/
		mapBoard = hvvi_map[i].slot;
		curPin = hvvi_map[i].pin-1; //shoud be 0 based for hs structure 
		if (curBoard != mapBoard){
			if (hvvi.GetBoard(mapBoard))
				hs = ((StiHvviBoard*)hvvi.GetBoard(mapBoard))->GetHs();
			else
				continue;
			
			if ((hs == NULL) || (!hvvi.GetBoard(mapBoard)->HardwareStatusValid()))
				continue;
			
			curBoard = mapBoard;
		}

        sprintf(&sd_buf[strlen(sd_buf)],"<tr>");
        
        /***** get chan # ******/
        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%d</font></td>\n",i+1);
		
		/***** get relays *****/
		relay_status(hs, curPin, HVVI_RELAY_FORCE, &sd_buf[strlen(sd_buf)]);
		relay_status(hs, curPin, HVVI_RELAY_SENSE, &sd_buf[strlen(sd_buf)]);
		relay_status(hs, curPin, HVVI_RELAY_CALIBRATION, &sd_buf[strlen(sd_buf)]);
		relay_status(hs, curPin, HVVI_RELAY_OUTPUT, &sd_buf[strlen(sd_buf)]); 
	
        /****** get gate status*****/
        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		if ( hs->channelStatus[curPin].gated == TRUE )
			sprintf(&sd_buf[strlen(sd_buf)],"OFF");
		else
			sprintf(&sd_buf[strlen(sd_buf)],"ON");
		sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
		
        /****** get mode*****/
        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
        if (hs->channelStatus[curPin].mode == HVVI_MODE_VOLTAGE)
			sprintf(&sd_buf[strlen(sd_buf)],"V");
		else if (hs->channelStatus[curPin].mode == HVVI_MODE_CURRENT)
			sprintf(&sd_buf[strlen(sd_buf)],"I");
		else if (hs->channelStatus[curPin].mode == HVVI_MODE_DIFFERENTIAL)
			sprintf(&sd_buf[strlen(sd_buf)],"Diff.");
		else
			sprintf(&sd_buf[strlen(sd_buf)],"Unknown");
		sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
		
        /****** get force value*****/
        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		scale_status(&sd_buf[strlen(sd_buf)],hs->channelStatus[curPin].forceDac);
		scale_unit(&sd_buf[strlen(sd_buf)],hs->channelStatus[curPin].mode);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
        
        /****** get bandwidth*****/
        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
        sprintf(&sd_buf[strlen(sd_buf)],"%6.0f",hs->channelStatus[curPin].bandWidth / 1000.0);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
		
		/****** get force range *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
        get_hvvi_range(hs->channelStatus[curPin].range, b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
		
        /****** V clamps *****/ 
		if (hs->channelStatus[curPin].mode == HVVI_MODE_CURRENT){
			/****** get Hi V Clamp*****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
			sprintf(&sd_buf[strlen(sd_buf)],"%6.3f",hs->channelStatus[curPin].clampVHiDac);
			sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
			
			/****** get Lo V Clamp*****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
			sprintf(&sd_buf[strlen(sd_buf)],"%6.3f",hs->channelStatus[curPin].clampVLoDac);
			sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
			
			/****** get clamp range *****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
			get_hvvi_V_range(hs->channelStatus[curPin].vClampRange, b_range);
			sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
			sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
		}
		else {  // if not forcing current, the clamps should be grayed out as not applicable
			/****** get Hi V Clamp*****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
			sprintf(&sd_buf[strlen(sd_buf)],"%6.3f",hs->channelStatus[curPin].clampVHiDac);
			sprintf(&sd_buf[strlen(sd_buf)],"</font></td>\n");
			
			/****** get Lo V Clamp*****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
			sprintf(&sd_buf[strlen(sd_buf)],"%6.3f",hs->channelStatus[curPin].clampVLoDac);
			sprintf(&sd_buf[strlen(sd_buf)],"</font></td>\n");
			
			/****** get clamp range *****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
			get_hvvi_V_range(hs->channelStatus[curPin].vClampRange, b_range);
			sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
			sprintf(&sd_buf[strlen(sd_buf)],"</font></td>\n");
		}
		
		/****** I clamps *****/
		if (hs->channelStatus[curPin].mode == HVVI_MODE_VOLTAGE){
			/****** get Hi I Clamp*****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
			sprintf(&sd_buf[strlen(sd_buf)],"%6.0f",hs->channelStatus[curPin].clampIHiDac);
			sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
			
			/****** get Lo I Clamp*****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
			sprintf(&sd_buf[strlen(sd_buf)],"%6.0f",hs->channelStatus[curPin].clampILoDac);
			sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
			
			/****** get clamp range *****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
			get_hvvi_range(hs->channelStatus[curPin].iClampRange, b_range);
			sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
			sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
		}
		else {
			/****** get Hi I Clamp*****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
			sprintf(&sd_buf[strlen(sd_buf)],"%6.0f",hs->channelStatus[curPin].clampIHiDac);
			sprintf(&sd_buf[strlen(sd_buf)],"</font></td>\n");
			
			/****** get Lo I Clamp*****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
			sprintf(&sd_buf[strlen(sd_buf)],"%6.0f",hs->channelStatus[curPin].clampILoDac);
			sprintf(&sd_buf[strlen(sd_buf)],"</font></td>\n");
			
			/****** get clamp range *****/
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font color=silver>");
			get_hvvi_range(hs->channelStatus[curPin].iClampRange, b_range);
			sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
			sprintf(&sd_buf[strlen(sd_buf)],"</font></td>\n");
		}
		
        /****** get measure mode*****/
        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		switch (hs->channelStatus[curPin].measureMode) {
		case HVVI_MODE_VOLTAGE:
			sprintf(&sd_buf[strlen(sd_buf)],"V");
			break;
		case HVVI_MODE_CURRENT:
			sprintf(&sd_buf[strlen(sd_buf)],"I");
			break;
		case HVVI_MODE_DIFFERENTIAL:
			sprintf(&sd_buf[strlen(sd_buf)],"DIFF");
			break;
		case HVVI_MODE_POS_RAIL:
			sprintf(&sd_buf[strlen(sd_buf)],"Rail +");
			break;
		case HVVI_MODE_NEG_RAIL:
			sprintf(&sd_buf[strlen(sd_buf)],"Rail -");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"Unknown");
		}
		sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
		
		/****** get last measure*****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		scale_status(&sd_buf[strlen(sd_buf)],hs->channelStatus[curPin].lastMeasure);
		scale_unit(&sd_buf[strlen(sd_buf)],hs->channelStatus[curPin].measureMode);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
		
		/****** get last measure range *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		get_hvvi_range(hs->channelStatus[curPin].lastMeasureRange, b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"%s", b_range);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
		
		/****** get average count *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"%d", hs->channelStatus[curPin].averageCount);
		sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
		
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
    strcat(&sd_buf[strlen(sd_buf)],"");/*Terminate w/2 NULLS so status display knows end*/
    sze =strlen(sd_buf)+1;
	
    add_data_buffer ( hvvi_data_buff, sze, false );
	
    return(0);
}

/*******************************************
* get_hvvi_pins
*
* Will parse input buffer looking for a list of channels whose order
* is not significant.
*
* chans must be a pointer to an array of BOOL's that contains 
* HVVI_MAX_CHANS elements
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
char * get_hvvi_pins(char * buf, BOOL * chans)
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

            if( (chan<=HVVI_MAX_CHANS) && (chan >0)) {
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
		{done=1; /*ret-buf;*/}
    }
    return(ret);
}
