/*******************************************************************************
*             Copyright 2001, Steptech Inc
*/

static const char sccsidname   [] = "@(#) \n@(#)DigHs Status Display - extm_dighs_status.cpp\n";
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

#include "dighs_ops.h"

#include "extm_wrappers.h"
#include "extm_common.h"
#include "DspHs/DigHs.h"
#include "DspHs/GDspHs.h"
#include "DspHs/DspHsIDriver.h"
#include "DspHs/DspHsBoard.h"


#define DEBUG_CODE( c ) c

static char DspHsRange[5][80] = {"1V", "250mV", "62.5mV", "NoChange","None"};

static char DspHsFilter[6][80] = {"65MHz","32MHz","WIDEBAND","NoChange","None"};

static char DspHsTrigg[13][80] = 
{"CPU","Sync1","Sync2","Sync3","Sync4","Sync5","Syn6","Sync7","Sync8","Software","Dual","List","None"};

static char DspHsConnType[21][80] = 
{
"DUT_SE_P_A",
"DUT_SE_N_A",
"DUT_DIFF_A",
"DUT_SE_P_B",
"DUT_SE_N_B",
"DUT_DIFF_B",
"ABUS_SE_P",
"ABUS_SE_N",
"ABUS_DIFF",
"CF_SE_P",
"CF_SE_N",
"CF_DIFF",
"COAX", 
"DUT_SE_P_A_ABUS_1", 
"DUT_SE_N_A_ABUS_3",
"DUT_DIFF_A_ABUS_1_3",
"DUT_SE_P_B_ABUS_1",
"DUT_SE_N_B_ABUS_3",
"DUT_DIFF_B_ABUS_1_3",
"NONE", 
"NONE"
}; 

//static char DspHsOffsetRef[7][80] =  {"LOCAL","GND","DUT_A","DUT_B","NONE", "NO_CHANGE","NONE"};
static char DspHsOffsetRef[7][80]  =   {"DUT_A","DUT_B","GND","NONE","Unknown","",""};    // corresponds to DSPHS_OFFSET_REF

static char DspSyncbusLine[9][80]= 
{"LINE_1","LINE_2","LINE_3","LINE_4","LINE_5","LINE_6","LINE_7","LINE_8","DISABLED"};

static char DspHsClock[17][80] = { "EXT_SYS",	"EXT_DUT",	"REF_DUT",	
	"REF_DDS","REF_SYNC_1","REF_SYNC_2","REF_SYNC_3","REF_SYNC_4","REF_SYNC_5","REF_SYNC_6",
	"REF_SYNC_7","REF_SYNC_8","FIXED_100M","FIXED_80M","FIXED_66M","NONE",	"LAST_ENUM"};

void extm_init_status(void)
{
    DEBUG_CODE(printf("        In extm_dighs_status: init_dighs_status\n");)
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
    DigHS dighs;
    DspHsHardwareStatus* hs;

    char sd_buf[16092];
	
    sprintf(sd_buf,"\n");
	
    char buff[1025];
    int i,x, sze;
    char value[16];	
	
    int curBoard = -1, mapBoard, curPin;
    extern CHANNEL_MAP * wds_map;
	extern unsigned short MaxWdsChannels;
	
	
	sprintf(&sd_buf[strlen(sd_buf)],"</pre><font size=-1></font>&nbsp;\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%%>");
	sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>DigHs Status Page");
	sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");

	//header
	sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center>Pin</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>ClockFr</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>ClockSl</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>SyncBus</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Range</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Filter</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Trigger</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Connection</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Reference</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Offset</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Marker</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Master</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
			
    for ( int x = 0;  x < MaxWdsChannels;  x++ )
    {
		mapBoard = wds_map[x].slot;   
		curPin = wds_map[x].pin - 1;
		
		if ( curBoard != mapBoard ) {
			
			if ( dighs.GetBoard(mapBoard) )
				hs = ((StiDspHsBoard*)dighs.GetBoard(mapBoard))->GetHs();
			else
				continue;
			
			if ( !hs || !((StiDspHsBoard*)dighs.GetBoard(mapBoard))->HardwareStatusValid() )
				continue;
			
			curBoard = mapBoard;
		}
		
		sprintf(&sd_buf[strlen(sd_buf)],"<tr>\n");
		/***** get pin ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%d</font></td>\n",x+1);
		
		/***** get clock Freq ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%f</font></td>\n",hs->dspHsStatus.clockFreq);

		/***** get clock Select ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%s</font></td>\n",DspHsClock[hs->dspHsStatus.clockSelect]);

		/***** get Sync Bus Line in use ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%s</font></td>\n",DspSyncbusLine[hs->channelStatus[curPin].line]);

		/***** get range ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%s</font></td>\n",DspHsRange[hs->channelStatus[curPin].range]);
		
		/***** get filter ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%s</font></td>\n",DspHsFilter[hs->channelStatus[curPin].filter]);
		
		/***** get trigger ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%s</font></td>\n",DspHsTrigg[hs->channelStatus[curPin].trigger]);
		
		/***** get connection ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%s</font></td>\n",DspHsConnType[hs->channelStatus[curPin].connection]);

		/***** get reference ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%s</font></td>\n",DspHsOffsetRef[hs->channelStatus[curPin].reference]);
		
		/***** get offset ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%f</font></td>\n",hs->channelStatus[curPin].offset);
		
		/***** get marker enable ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%d</font></td>\n",hs->channelStatus[curPin].markerEnabled);
		
		/***** get master enable ******/
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%d</font></td>\n",hs->channelStatus[curPin].master);
		
		sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
		
	}
	
	sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");
	strcat(&sd_buf[strlen(sd_buf)],"");/*Terminate w/2 NULLS so status display knows end*/
	
	sze =strlen(sd_buf)+1;
	//printf("DspHs Status Display Size=%d\n",sze);
	add_data_buffer(sd_buf,sze,false);
	
	
	return(0);
}
