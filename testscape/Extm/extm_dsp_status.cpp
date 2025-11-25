/*******************************************************************************
 *             Copyright 2001, Steptech Inc.
 */

static const char sccsidname   [] = "@(#) /n@(#)DSP Status Display - extm_dsp_status.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.1\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 02/15/02\n@(#) ";

#include <stdio.h>
#include <string.h>
#include <math.h>

//#ifdef HOME_COMPILE
//#include "include/extm_opcodes.h"
//#include "include/extm_tm_types.h"
//#else
#include "extm_opcodes.h"
#include "extm_tm_types.h"
//#endif

#include "MSVSDefs.h"

#include "sti.h"
#include "dsp_ops.h"
#include "dsp.h"
#include "Dsp/Awg.h"
#include "Dsp/Dig.h"

#include "extm_wrappers.h"
#include "extm_common.h"
//#include "extm_dsp_status.h"
#include "extm_dsp_wrapper.h"

#define DEBUG_CODE( c ) c
//#define DEBUG_CODE( c ) /* (c) */

extern CHANNEL_MAP * dig_map;
extern CHANNEL_MAP * awg_map;

EXTM_BUFF * dsp_data_buff = NULL;


void extm_init_status(void)
{
	if ( dsp_data_buff == NULL )
		dsp_data_buff =(EXTM_BUFF *) malloc(DSP_BUFF_SIZE);
}

int extm_get_status_args(void)
{
    char arg_buff[1000];
    int ab_indx, i;
    BOOL done=0, finished=0;
    unsigned short temp;
    
    for(ab_indx=0; ab_indx<1000 && done==0; ab_indx+=2) {
        temp=getWdFrmAP();
        *((unsigned short *)&arg_buff[ab_indx])=temp;
        if(!(temp&0xff00) || !(temp&0xff)) done=1;
    }
        
    return EXTM_PASS;
}

        
int gen_awg_status(char * sd_buf)
{
	Awg instrument;
	DspHardwareStatus* hs;

	instrument.SyncShadow();

    sprintf(&sd_buf[strlen(sd_buf)],"</pre><font size=-1></font>&nbsp;\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE >");
    sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>AWG Status Page");
    sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=7 NOSAVE bgcolor=""#33FF33"" align=center> </td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"CLOCK INFO</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 bgcolor=""#33FF33"" align=center NOSAVE>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 bgcolor=""#33FF33"" align=center NOSAVE>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"Active waveform</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center width=15 >Channel</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Connection</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Filter</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>DC offset</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Gain</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Status</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Clock</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Frequency</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>PClock mode</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>PClock frequency</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Marker enabled</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Trigger</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Start Address</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Num points</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");

    int curBoard = -1, mapBoard, curPin;
	extern CHANNEL_MAP * awg_map;

    for ( int x = 0;  x < MaxAwgChannels;  x++ )
    {
		/****** Get board and pin number *****/
		mapBoard = awg_map[x].slot;
		curPin = awg_map[x].pin - 1;

		if ( curBoard != mapBoard ) {

			if ( instrument.GetBoard(mapBoard) )
				hs = ((StiAwgBoard*)instrument.GetBoard(mapBoard))->GetHs();
			else
				continue;

			if ( !hs || !((StiAwgBoard*)instrument.GetBoard(mapBoard))->HardwareStatusValid() )
				continue;

			curBoard = mapBoard;
		}
        
        /***** get chan # ******/
        sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center><font size=-1>%d</font></td>\n",x+1);

        /****** get connection*****/
        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");

		switch ( hs->channelStatus[curPin].connection )	{
		case AWG_DISCONNECTED:
			sprintf(&sd_buf[strlen(sd_buf)],"Disconnected ");
			break;
		case AWG_SINGLE_ENDED_POS:
			sprintf(&sd_buf[strlen(sd_buf)],"Single Ended+ ");
			break;
		case AWG_SINGLE_ENDED_NEG:
			sprintf(&sd_buf[strlen(sd_buf)],"Single Ended- ");
			break;
		case AWG_DIFFERENTIAL:
			sprintf(&sd_buf[strlen(sd_buf)],"Balanced ");
			break;
		case AWG_AUX_J1:
			sprintf(&sd_buf[strlen(sd_buf)],"Coaxial 1 ");
			break;
		case AWG_AUX_J2:
			sprintf(&sd_buf[strlen(sd_buf)],"Coaxial 2 ");
			break;
		case AWG_ABUS_SINGLE_ENDED_POS:
			sprintf(&sd_buf[strlen(sd_buf)],"Abus Single Ended+ ");
			break;			
		case AWG_ABUS_SINGLE_ENDED_NEG:
			sprintf(&sd_buf[strlen(sd_buf)],"Abus Single Ended- ");
					break;
		case AWG_ABUS_DIFFERENTIAL:
			sprintf(&sd_buf[strlen(sd_buf)],"Abus Balanced ");
			break;
                case AWG_CALBUS_SINGLE_ENDED_POS:
			sprintf(&sd_buf[strlen(sd_buf)],"Calbus Single Ended+ ");
			break;			
		case AWG_CALBUS_SINGLE_ENDED_NEG:
			sprintf(&sd_buf[strlen(sd_buf)],"Calbus Single Ended- ");
					break;
		case AWG_CALBUS_DIFFERENTIAL:
			sprintf(&sd_buf[strlen(sd_buf)],"Calbus Balanced ");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"Unknown ");
		}

		if (hs->channelStatus[curPin].coax1Connect && hs->channelStatus[curPin].connection!=AWG_AUX_J1)
			sprintf(&sd_buf[strlen(sd_buf)],"&amp Coaxial 1 ");

		if (hs->channelStatus[curPin].coax2Connect && hs->channelStatus[curPin].connection != AWG_AUX_J2)
			sprintf(&sd_buf[strlen(sd_buf)],"&amp Coaxial 2 ");

		sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");


        /****** Get Filter *****/
		switch ( hs->channelStatus[curPin].filter.a ) {
		case AWG_FILTER_2MHZ:
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>2 MHz</td>\n");
			break;
		case AWG_FILTER_5MHZ:
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>5 MHz</td>\n");
			break;
		case AWG_FILTER_BYPASS:
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Bypass</td>\n");
			break;
		case AWG_FILTER_NOT_CONNECTED:
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>None</td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Unknown</td>\n");
		}

	    char value[16];

        /****** get range *****/
		switch ( hs->channelStatus[curPin].range.a ) {
		case AWG_RANGE_4V:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>4 V</center></td>\n");
			break;
		case AWG_RANGE_2V:
			sprintf( &sd_buf[strlen(sd_buf)], "<td><center>2 V</center></td>\n" );
			sprintf( value, "%6.3f", 0.5*hs->channelStatus[curPin].fullScale );
			break;
		case AWG_RANGE_1V:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>1 V</center></td>\n");
			break;
		case AWG_RANGE_0_5V:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>0.5 V</center></td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
		}

		/***** get DC offset *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%6.3f</center></td>\n", hs->channelStatus[curPin].offset);

		/***** get gain *****/
		if ( hs->channelStatus[curPin].range.a != AWG_RANGE_2V )
			sprintf( value, "%6.3f", 2.0*hs->channelStatus[curPin].fullScale );

		sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%s</center></td>\n",value);
 
		/***** get status - how??? *****/
		if ( hs->channelStatus[curPin].isRunning )
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Running</center></td>\n");
		else
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Stopped</center></td>\n");

		/***** get clock *****/
		switch ( hs->channelStatus[curPin].clock ) {
		case AWG_CLOCK_A:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Clock A</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f Hz</center></td>\n", hs->dspStatus.clockFreqs[DSP_DDS_A] );
			break;
		case AWG_CLOCK_B:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Clock B</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f Hz</center></td>\n", hs->dspStatus.clockFreqs[DSP_DDS_B] );
			break;
		case AWG_CLOCK_SYNC_1:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 1</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case AWG_CLOCK_SYNC_2:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 2</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case AWG_CLOCK_SYNC_3:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 3</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case AWG_CLOCK_SYNC_4:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 4</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case AWG_CLOCK_SYNC_5:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 5</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case AWG_CLOCK_SYNC_6:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 6</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case AWG_CLOCK_SYNC_7:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 7</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case AWG_CLOCK_SYNC_8:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 8</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
		}

		/***** get PClock *****/
		switch ( hs->dspStatus.pClockMode ) {
		case AWG_PCLOCK_SINE:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>SINE</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f Hz</center></td>\n", hs->dspStatus.clockFreqs[DSP_DDS_P] );
			break;
		case AWG_PCLOCK_SQUARE:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>SQUARE</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f Hz</center></td>\n", hs->dspStatus.clockFreqs[DSP_DDS_P] );
			break;
		case AWG_PCLOCK_OFF:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>OFF</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f Hz</center></td>\n", hs->dspStatus.clockFreqs[DSP_DDS_P] );
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
		}
		
		/***** get marker *****/
		switch ( hs->channelStatus[curPin].marker ) {
		case AWG_MARKER_NONE:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>None</center></td>\n");
			break;
		case AWG_MARKER_1:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>1</center></td>\n");
			break;
		case AWG_MARKER_2:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>2</center></td>\n");
			break;
		case AWG_MARKER_BOTH:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>1 & 2</center></td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
		}

		/***** get trigger *****/
		switch ( hs->channelStatus[curPin].trigger.a ) {
		case AWG_TRIGGER_CPU:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>CPU</center></td>\n");
			break;
		case AWG_TRIGGER_SW:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Software</center></td>\n");
			break;
		case AWG_TRIGGER_SYNC_1:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 1</center></td>\n");
			break;
		case AWG_TRIGGER_SYNC_2:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 2</center></td>\n");
			break;
		case AWG_TRIGGER_SYNC_3:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 3</center></td>\n");
			break;
		case AWG_TRIGGER_SYNC_4:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 4</center></td>\n");
			break;
		case AWG_TRIGGER_SYNC_5:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 5</center></td>\n");
			break;
		case AWG_TRIGGER_SYNC_6:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 6</center></td>\n");
			break;
		case AWG_TRIGGER_SYNC_7:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 7</center></td>\n");
			break;
		case AWG_TRIGGER_SYNC_8:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 8</center></td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
		}

		/***** Waveform Info *****/
        sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%d</center></td>\n", hs->channelStatus[curPin].startAddress );
        sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%d</center></td>\n", hs->channelStatus[curPin].numPoints);
        
        sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
    }

    sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");

    return 0;
}


int gen_dig_status(char * sd_buf)
{
	Dig instrument;
	DspHardwareStatus* hs;

    sprintf(&sd_buf[strlen(sd_buf)],"</pre><font size=-1></font>&nbsp;\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE >");
    sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>DIG Status Page");
    sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=7 NOSAVE bgcolor=""#33FF33"" align=center> </td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"CLOCK INFO</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 bgcolor=""#33FF33"" align=center NOSAVE>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=2 bgcolor=""#33FF33"" align=center NOSAVE>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"Last read</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center width=15 >Chan/Ver</td>\n");  
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Connection</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Filter</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Impedance</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Coupler coax path</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Timeout</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Clock</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Frequency</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>PClock mode</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>PClock frequency</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Marker enabled</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Trigger</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Start Address</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Num points</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");

    int curBoard = -1, mapBoard, curPin;
	extern CHANNEL_MAP * dig_map;

    for ( int x = 0;  x < MaxDigChannels;  x++ )
    {
		/****** Get board and pin number *****/
		mapBoard = dig_map[x].slot;
		curPin = dig_map[x].pin - 1;

		if ( curBoard != mapBoard ) {

			if ( instrument.GetBoard(mapBoard) )
				hs = ((StiDigBoard*)instrument.GetBoard(mapBoard))->GetHs();
			else
				continue;

			if ( !hs || !((StiDigBoard*)instrument.GetBoard(mapBoard))->HardwareStatusValid() )
				continue;

			curBoard = mapBoard;
		}
        
        /***** get chan and version# ******/
		if (hs->version == 0){
		  sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center><font size=-1>%d/12-bit</font></td>\n",x+1);
		} else if (hs->version == 1){
		  sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center><font size=-1>%d/14-bit</font></td>\n",x+1);
		} else {
		  sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center><font size=-1>%d</font></td>\n",x+1);
		}
	

        /****** get connection*****/
        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>");

		switch ( hs->channelStatus[curPin].connection )	{
		case DIG_DISCONNECTED:
			sprintf(&sd_buf[strlen(sd_buf)],"Not connected</td>\n");
			break;
		case DIG_SINGLE_ENDED_POS:
			sprintf(&sd_buf[strlen(sd_buf)],"Connection Single Ended+</td>\n");
			break;
		case DIG_SINGLE_ENDED_NEG:
			sprintf(&sd_buf[strlen(sd_buf)],"Connection Single Ended-</td>\n");
			break;
		case DIG_DIFFERENTIAL:
			sprintf(&sd_buf[strlen(sd_buf)],"Connection Diff</td>\n");
			break;
		case DIG_AUX_J1:
			sprintf(&sd_buf[strlen(sd_buf)],"Connection AUX J1</td>\n");
			break;
		case DIG_AUX_J2:
			sprintf(&sd_buf[strlen(sd_buf)],"Connection AUX J2</td>\n");
			break;
		case DIG_ABUS_SINGLE_ENDED_POS:
			sprintf(&sd_buf[strlen(sd_buf)],"Abus Single Ended+</td>\n");
			break;			
		case DIG_ABUS_SINGLE_ENDED_NEG:
			sprintf(&sd_buf[strlen(sd_buf)],"Abus Single Ended-</td>\n");
			break;
		case DIG_ABUS_DIFFERENTIAL:
			sprintf(&sd_buf[strlen(sd_buf)],"Abus Diff</td>\n");
			break;
                case DIG_CALBUS_SINGLE_ENDED_POS:
			sprintf(&sd_buf[strlen(sd_buf)],"Calbus Single Ended+</td>\n");
			break;			
		case DIG_CALBUS_SINGLE_ENDED_NEG:
			sprintf(&sd_buf[strlen(sd_buf)],"Calbus Single Ended-</td>\n");
			break;
		case DIG_CALBUS_DIFFERENTIAL:
			sprintf(&sd_buf[strlen(sd_buf)],"Calbus Diff</td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"Unknown</td>\n");
		}

        /****** Get Filter *****/
		switch ( hs->channelStatus[curPin].filter.d ) {
		case DIG_FILTER_7MHZ:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>7 MHz</center></td>\n");
			break;
		case DIG_FILTER_2_5MHZ:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>2.5 MHz</center></td>\n");
			break;
		case DIG_NO_FILTER:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>None</center></td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
		}

        /****** get range *****/
		switch ( hs->channelStatus[curPin].range.d ) {
		case DIG_RANGE_4V:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>4 V</center></td>\n");
			break;
		case DIG_RANGE_1V:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>1 V</center></td>\n");
			break;
		case DIG_RANGE_250MV:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>250 mV</center></td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
		}

		/***** get impedance *****/
		switch ( hs->channelStatus[curPin].imped ) {
		case DIG_IMPED_HIGH:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>High</center></td>\n");
			break;
		case DIG_50OHM:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>50 Ohm</center></td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
		}

		/***** get coupler *****/
		if ( hs->channelStatus[curPin].coupler == DIG_AC_COUPLED )
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>AC</center></td>\n");
		else
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>DC</center></td>\n");

		/***** get timeout *****/
		sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f s</center></td>\n", ((StiDigBoard*)instrument.GetBoard(mapBoard))->GetChanTimeout(curPin) );

		/***** get clock *****/
		switch ( hs->channelStatus[curPin].clock ) {
		case DIG_CLOCK_A:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Clock A</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f Hz</center></td>\n", hs->dspStatus.clockFreqs[DSP_DDS_A] );
			break;
		case DIG_CLOCK_B:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Clock B</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f Hz</center></td>\n", hs->dspStatus.clockFreqs[DSP_DDS_B] );
			break;
		case DIG_CLOCK_SYNC_1:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 1</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case DIG_CLOCK_SYNC_2:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 2</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case DIG_CLOCK_SYNC_3:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 3</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case DIG_CLOCK_SYNC_4:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 4</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case DIG_CLOCK_SYNC_5:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 5</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case DIG_CLOCK_SYNC_6:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 6</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case DIG_CLOCK_SYNC_7:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 7</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		case DIG_CLOCK_SYNC_8:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 8</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center> </center></td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
			break;
		}

		/***** get PClock *****/
		switch ( hs->dspStatus.pClockMode )	{
		case DIG_PCLOCK_SINE:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>SINE</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f Hz</center></td>\n", hs->dspStatus.clockFreqs[DSP_DDS_P] );
			break;
		case DIG_PCLOCK_SQUARE:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>SQUARE</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f Hz</center></td>\n", hs->dspStatus.clockFreqs[DSP_DDS_P] );				
			break;
		case DIG_PCLOCK_OFF:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>OFF</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%.3f Hz</center></td>\n", hs->dspStatus.clockFreqs[DSP_DDS_P] );
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
			break;
		}
		
		/***** get marker *****/
		switch ( hs->channelStatus[curPin].marker )	{
		case DIG_MARKER_NONE:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>None</center></td>\n");
			break;
		case DIG_MARKER_1:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>1</center></td>\n");
			break;
		case DIG_MARKER_2:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>2</center></td>\n");
			break;
		case DIG_MARKER_BOTH:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>1 & 2</center></td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
		}

		/***** get trigger *****/
		switch ( hs->channelStatus[curPin].trigger.d ) {
		case DIG_TRIGGER_CPU:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>CPU</center></td>\n");
			break;
		case DIG_TRIGGER_SW:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Software</center></td>\n");
			break;
		case DIG_TRIGGER_SYNC_1:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 1</center></td>\n");
			break;
		case DIG_TRIGGER_SYNC_2:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 2</center></td>\n");
			break;
		case DIG_TRIGGER_SYNC_3:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 3</center></td>\n");
			break;
		case DIG_TRIGGER_SYNC_4:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 4</center></td>\n");
			break;
		case DIG_TRIGGER_SYNC_5:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 5</center></td>\n");
			break;
		case DIG_TRIGGER_SYNC_6:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 6</center></td>\n");
			break;
		case DIG_TRIGGER_SYNC_7:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 7</center></td>\n");
			break;
		case DIG_TRIGGER_SYNC_8:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Sync 8</center></td>\n");
			break;
		default:
			sprintf(&sd_buf[strlen(sd_buf)],"<td><center>Unknown</center></td>\n");
		}

		/***** Waveform Info *****/
        sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%d</center></td>\n", hs->channelStatus[curPin].startAddress );
        sprintf(&sd_buf[strlen(sd_buf)],"<td><center>%d</center></td>\n", hs->channelStatus[curPin].numPoints);

        sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
    }

    sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");

	return 0;
}

int extm_gen_status(void)
{
    dsp_data_buff->ptr.c = dsp_data_buff->data;
    unsigned int *sze = dsp_data_buff->ptr.l;
    char *sd_buf = (char*)&dsp_data_buff->data[4];

    sprintf(sd_buf,""); //Start with empty buffer
	gen_awg_status(sd_buf);
	sprintf(&sd_buf[strlen(sd_buf)],"\n");
	gen_dig_status(sd_buf);

    strcat(&sd_buf[strlen(sd_buf)],"");	//Terminate w/2 NULLS so status display knows end

    *sze = strlen(sd_buf)+1;
    //printf("DSP Status Display Size=%d\n",*sze);
    add_data_buffer(sd_buf,*sze,false);

    return 0;
}

