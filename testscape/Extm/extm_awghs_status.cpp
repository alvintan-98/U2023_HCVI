/*******************************************************************************
*             Copyright 2001, Steptech Inc
*/

static const char sccsidname   [] = "@(#) \n@(#)AwgHs Status Display - extm_awghs_status.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.4\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 02/19/03\n@(#) ";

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

#include "awghs_ops.h"

#include "extm_wrappers.h"
#include "extm_common.h"
#include "AwgHs/AwgHs.h"
#include "AwgHs/GAwgHs.h"
#include "AwgHs/AwgHsIDriver.h"
#include "AwgHs/AwgHsBoard.h"


#define DEBUG_CODE( c ) c

static char AwgHsRange[5][80] = {"1V", "250mV", "None", "NoChange","None"};

static char AwgHsFilter[6][80] = {"22MHz","10MHz","WIDEBAND","None", "NoChange","None"};

static char AwgHsTrigg[13][80] = 
{"CPU","Sync1","Sync2","Sync3","Sync4","Sync5","Syn6","Sync7","Sync8","Software","Dual","List","None"};

static char AwgHsConnType[16][80] = 
{"DUT_SE_P_A","DUT_SE_N_A","DUT_DIFF_A","DUT_SE_P_B","DUT_SE_N_B","DUT_DIFF_B","ABUS_SE_P",
"ABUS_SE_N","ABUS_DIFF","CF_SE_P","CF_SE_N","CF_DIFF","COAX_SYS", "COAX_USR", "NONE", "NONE"}; 

static char AwgHsOffsetRef[7][80] =  {"LOCAL","GND","DUT_A","DUT_B","NONE", "NO_CHANGE","NONE"};

static char DspSyncbusLine[9][80]= 
{"LINE_1","LINE_2","LINE_3","LINE_4","LINE_5","LINE_6","LINE_7","LINE_8","DISABLED"};

static char AwgHsClock[17][80] = { "EXT_SYS",	"EXT_DUT",	"REF_DUT",	
	"INTERNAL","SYNC_1","SYNC_2","SYNC_3","SYNC_4","SYNC_5","SYNC_6",
	"SYNC_7","SYNC_8","FIXED_100M","FIXED_80M","FIXED_66M","NONE",	"LAST_ENUM"};

static char AwgHsListFunc[7][80] = { "Start at End - Out of Phase", "Start at Immediate - Out of Phase",	"Start at End - In Phase",	
	"Start at Immediate - In Phase","Stop at End","Stop Immediate", "LAST_ENUM"};

void extm_init_status(void)
{
    DEBUG_CODE(printf("        In extm_awghs_status: init_awghs_status\n");)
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

int extm_gen_status()
{
	StiAwgHs awghs;
	AwgHsHardwareStatus* hs;
	
    char sd_buf[16092];
	
    sprintf(sd_buf,"\n");
	
    char buff[1025];
    int i,x, sze;
    char value[16];
	char lines[128];
	BOOL first;
	
	
    int curBoard = -1, mapBoard, curPin;
	extern CHANNEL_MAP * awghs_map;
	extern unsigned short MaxAwgHsChannels;
	
	
	sprintf(&sd_buf[strlen(sd_buf)],"</pre><font size=-1></font>&nbsp;\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%%>");
	sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>AwgHs Status Page");
	sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");

	//header
	sprintf(&sd_buf[strlen(sd_buf)],"<tr><td bgcolor=""#33FF33"" align=center>Pin</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center>Clock Frequency</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center>Clock Select</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center>Gain</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Range </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Filter </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Trigger </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Connection </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Coax Sys </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Coax User </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Reference </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Offset </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Marker</td>\n");
	//sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Last Start Address</td>\n");
   // sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Last # Points</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Master </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Status </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> Loop </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td bgcolor=""#33FF33"" align=center> SyncBus </td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
			
	
    for ( int x = 0;  x < MaxAwgHsChannels;  x++ )
    {
		/****** Get board and pin number *****/
		mapBoard = awghs_map[x].slot;
		curPin = awghs_map[x].pin - 1;
		
		if ( curBoard != mapBoard ) {
			
			if ( awghs.GetBoard(mapBoard) )
				hs = ((StiAwgHsBoard*)awghs.GetBoard(mapBoard))->GetHs();
			else
				continue;
			
			if ( !hs || !((StiAwgHsBoard*)awghs.GetBoard(mapBoard))->HardwareStatusValid() )
				continue;
			
			curBoard = mapBoard;
		}

		sprintf(&sd_buf[strlen(sd_buf)],"<tr>\n");		
		/***** get pin ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%d</font></td>\n",x+1);
		
		/***** get clock Freq ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%6.4f MHz</font></td>\n",hs->awgHsStatus.clockFreq/1e6);

		/***** get clock Select ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n",AwgHsClock[hs->awgHsStatus.clockSelect]);
		
		/***** get gain ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %6.4f </font></td>\n",hs->channelStatus[curPin].gain);
   
		/***** get range ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n",AwgHsRange[hs->channelStatus[curPin].range]);
		
		/***** get filter ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n",AwgHsFilter[hs->channelStatus[curPin].filter]);
		
		/***** get trigger ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n",AwgHsTrigg[hs->channelStatus[curPin].trigger]);
		
		/***** get connection ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n",AwgHsConnType[hs->channelStatus[curPin].connection]);

		if (hs->channelStatus[curPin].sysCoaxConnected == TRUE)
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n","TRUE");
		else
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n","FALSE");

		if (hs->channelStatus[curPin].usrCoaxConnected == TRUE)
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n","TRUE");
		else
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n","FALSE");

		/***** get reference ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n",AwgHsOffsetRef[hs->channelStatus[curPin].reference]);
		
		/***** get offset ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %6.4f </font></td>\n",hs->channelStatus[curPin].offset);
		
		/***** get marker enable ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %d </font></td>\n",hs->channelStatus[curPin].markerEnabled);
		
		/***** get last start entered ******/
	//	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %d </font></td>\n",hs->channelStatus[curPin].lastStartAddrEntered);

		/***** get last number of points entered ******/
	//	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %d </font></td>\n",hs->channelStatus[curPin].lastNumPointsEntered);

		/***** get master enable ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %d </font></td>\n",hs->channelStatus[curPin].master);
		
		/***** get status ******/
		if (hs->channelStatus[curPin].running == TRUE)
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> RUNNING </font></td>\n");	
		else
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> IDLE </font></td>\n");	

		/***** get loop count ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %d </font></td>\n",hs->channelStatus[curPin].loopCount);

        /***** get Sync Bus Lines in use ******/
		first = TRUE;
		sprintf(lines,"NONE");
		for (i=0; i < (SYNCBUS_LINE_8 +1); i++){
			if (hs->awgHsStatus.syncBusLinesInUse[i] > 0)
				if (first == TRUE){
					sprintf(lines,"%s",DspSyncbusLine[i]);
					first = FALSE;
				} else {
					sprintf(&lines[strlen(lines)],",%s",DspSyncbusLine[i]);
				}
		}
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1> %s </font></td>\n",lines);

		
		sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
		
	}

	sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");


// Wave Pattern Status
 //header
	    sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%%>");
	    sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>AwgHs Waveform Pattern Memory");
	    sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");

    for ( int x = 0;  x < MaxAwgHsChannels;  x++ )
    {
		/****** Get board and pin number *****/
        mapBoard = awghs_map[x].slot;
    	curPin = awghs_map[x].pin - 1;
		
		if ( curBoard != mapBoard )
        {
			
			if ( awghs.GetBoard(mapBoard) )
				hs = ((StiAwgHsBoard*)awghs.GetBoard(mapBoard))->GetHs();
			else
				continue;
			
			if ( !hs || !((StiAwgHsBoard*)awghs.GetBoard(mapBoard))->HardwareStatusValid() )
				continue;
			
			curBoard = mapBoard;
		}
       
         int count = hs->channelStatus[curPin].patternCount;
	    sprintf(&sd_buf[strlen(sd_buf)],"<tr>");
        sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=3 NOSAVE bgcolor=""#33FF33"" align=center>");
	    sprintf(&sd_buf[strlen(sd_buf)],"	Channel %d  --  %d Waveform Pattern(s) Loaded</td>\n",x+1,count);
	    sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
     
        if (count > 0)
        {
	        sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center>Waveform Name</td>\n");
	        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Start Address</td>\n");
	        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Number of Points</td>\n");
            sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
       
            for ( int i = 0 ; i < count; i++)
            {

                sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center>%s</td>\n",hs->channelStatus[curPin].patternList[i].name);
	            sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%u</td>\n",hs->channelStatus[curPin].patternList[i].address);
	            sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%u</td>\n",hs->channelStatus[curPin].patternList[i].numPoints);
                sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
            
            }
        }
    }
    
    sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");	


 // Wave List Status
 //header
	    sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%%>");
	    sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>AwgHs Waveform Pattern List Stack");
	    sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");

    for ( int x = 0;  x < MaxAwgHsChannels;  x++ )
    {
		/****** Get board and pin number *****/
        mapBoard = awghs_map[x].slot;
    	curPin = awghs_map[x].pin - 1;
		
		if ( curBoard != mapBoard )
        {
			
			if ( awghs.GetBoard(mapBoard) )
				hs = ((StiAwgHsBoard*)awghs.GetBoard(mapBoard))->GetHs();
			else
				continue;
			
			if ( !hs || !((StiAwgHsBoard*)awghs.GetBoard(mapBoard))->HardwareStatusValid() )
				continue;
			
			curBoard = mapBoard;
		}
       
        int count = hs->channelStatus[curPin].stackCount;
	    sprintf(&sd_buf[strlen(sd_buf)],"<tr>");
        sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>");
	    sprintf(&sd_buf[strlen(sd_buf)],"	Channel %d  --  %d Waveform Pattern(s)Added To Stack</td>\n",x+1,count);
	    sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
     
        if (count > 0)
        {
	        sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center>Waveform Name</td>\n");
	        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Loop Count</td>\n");
	        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Trigger Source</td>\n");
	        sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>List Function</td>\n");
            sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
       
            for ( int i = count-1 ; i >= 0; i--)
            {

                sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center>%s</td>\n",hs->channelStatus[curPin].listStack[i].name);
	            sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%u</td>\n",hs->channelStatus[curPin].listStack[i].loopCount);
                sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%s</td>\n",AwgHsTrigg[hs->channelStatus[curPin].listStack[i].trigger]);
                sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%s</td>\n",AwgHsListFunc[hs->channelStatus[curPin].listStack[i].listFunction]);
                sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
            
            }
        }
    }
    
    sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");	
    
	strcat(&sd_buf[strlen(sd_buf)],"");/*Terminate w/2 NULLS so status display knows end*/
	
	sze =strlen(sd_buf)+1;
	//printf("AwgHs Status Display Size=%d\n",sze);
	add_data_buffer(sd_buf,sze,false);
	
	
	return(0);
}



