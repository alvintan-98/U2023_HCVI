/*******************************************************************************
 *             Copyright 2001, Steptech Inc
 */

static const char sccsidname   [] = "@(#) \n@(#)CX Status Display - extm_cx_status.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.2\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 03/04/02\n@(#) ";

#include <stdio.h>
#include <string.h>
#include <math.h>

//#ifdef HOME_COMPILE
//#include "include/extm_opcodes.h"
//#include "include/extm_tm_types.h"
//#else
//#endif


#include "InstrumentConfig.h"
#include "IDrivers.h"
#include "Sequencer.h"
#include "Sba/SbaIDriver.h"

#include "extm_common.h"
//#include "extm_rf_wrapper.h"

#define DEBUG_CODE( c ) c
//#define DEBUG_CODE( c ) /* (c) */



void extm_init_status(void)
{
    DEBUG_CODE(printf("        In extm_cx_status: init_cx_status\n");)
}

int extm_get_status_args(void)
{
  unsigned short temp;
  BOOL done=0;
  for(int ab_indx=0; ab_indx<1000 && done==0; ab_indx+=2)
      {
      temp=getWdFrmAP();
      if(!(temp&0xff00) || !(temp&0xff))
	  done=1;
      }
  return(EXTM_PASS);
}

//static char * sd_buf;

        

static BOOL FindMaster(UINT syncBusLine, UINT startingSlot, TESTHEAD_SLOT_TYPE* type,
                                     UINT* slot, char* mode)
{
    BOOL master = FALSE;
	int i;

    for (i = startingSlot ; i < ACTUAL_TESTHEAD_SLOTS && ! master ; i++)
    {
        TESTHEAD_SLOT_TYPE slotType = IDriver::GetBoardType(i);
        if (slotType == TH_SLOT_SBA)
		{
			Sba sba;
			SbaHardwareStatus* hs;

			if (sba.GetBoard(i))
				hs=((StiSbaBoard*)sba.GetBoard(i))->GetHs();
			else
				return FALSE;

            master = hs->syncBusMasterEnabled[syncBusLine];
            if (master)
            {
				sprintf(mode, "CPU");
            }
        }
        if (slotType == TH_SLOT_DSQ)
        {
			Dsq dsq;
			DsqHardwareStatus* hs;

			if (dsq.GetBoard(i))
				hs=((StiDsqBoard*)dsq.GetBoard(i))->GetHs();
			else
				return FALSE;

            master = hs->syncMasterState[syncBusLine].master;
            if (master)
            {
				switch  (hs->syncMasterState[syncBusLine].mode)
				{
				case 0:
					sprintf(mode, "T0");
					break;
				case 1:
					sprintf(mode, "A0");
					break;
				case 2:
					sprintf(mode, "A1");
					break;
				case 3:
					sprintf(mode, "C0");
					break;
				default:
					sprintf(mode, "??");
					break;
				}
            }
        }
        if ( (slotType == TH_SLOT_DPC) || (slotType == TH_SLOT_DPC2) )
        {
			Dpc dpc;
			DpcHardwareStatus* hs;

			if (dpc.GetBoard(i))
				hs=((StiDpcBoard*)dpc.GetBoard(i))->GetHs();
			else
				return FALSE;

            master = hs->syncState[syncBusLine].m_master;
            if (master)
            {
                master = TRUE;
				switch  (hs->syncState[syncBusLine].m_mode)
				{
				case 0:
					sprintf(mode, "T0");
					break;
				case 1:
					sprintf(mode, "A0");
					break;
				case 2:
					sprintf(mode, "A1");
					break;
				case 3:
					sprintf(mode, "C0");
					break;
				case 4:
					sprintf(mode, "Chan %d",hs->syncState[syncBusLine].m_channel + 1);
					break;
				case 5:
					sprintf(mode, "Clk %d",hs->syncState[syncBusLine].m_channel + 1);
					break;
				case 6:
					sprintf(mode, "Trig %d",hs->syncState[syncBusLine].m_channel + 1);
					break;
				default:
					sprintf(mode, "??");
					break;
				}

            }
        }
        *type = TH_SLOT_EMPTY;
        *slot = 0;
        if (master)
        {
            *type = slotType;
            *slot = i;
        }
    }
    return master;
}

static BOOL FindSlave(UINT syncBusLine, UINT startingSlot, TESTHEAD_SLOT_TYPE* type,
                                    UINT* slot, char * mode)
{
    BOOL slave = FALSE;
	int i;
    for (i = startingSlot ; i < ACTUAL_TESTHEAD_SLOTS && ! slave ; i++)
    {
        TESTHEAD_SLOT_TYPE slotType = IDriver::GetBoardType(i);
        if (slotType == TH_SLOT_SBA)
        {
			Sba sba;
			SbaHardwareStatus* hs;

			if (sba.GetBoard(i))
				hs=((StiSbaBoard*)sba.GetBoard(i))->GetHs();
			else
				return FALSE;

            slave  = hs->syncBusSlaveEnabled [syncBusLine];
            if (slave)
            {
                sprintf(mode,"");
            }
        }
        if (slotType == TH_SLOT_DSQ)
        {
			Dsq dsq;
			DsqHardwareStatus* hs;

			if (dsq.GetBoard(i))
				hs=((StiDsqBoard*)dsq.GetBoard(i))->GetHs();
			else
				return FALSE;

            for (int j = 0 ; j < 3 ; j++)
                if (hs->syncSlaveState[j] == syncBusLine)
                {
                    slave = TRUE;
					if (j==0)
						sprintf(mode,"A1");
					if (j==1)
						sprintf(mode,"A0");
					if (j==2)
						sprintf(mode,"EXT");
                }
        }
        if (slotType == TH_SLOT_OVI)
        {
			Ovi ovi;
			ViHardwareStatus* hs;

			if (ovi.GetBoard(i))
				hs=((StiViBoard*)ovi.GetBoard(i))->GetHs();
			else
				return FALSE;

            for (int j = 0 ; j < VI16_PINS ; j++)
                if (hs->channelStatus[j].m_measureSetupMode != VI_INTERNAL &&
                    hs->channelStatus[j].m_syncbusLine == syncBusLine)
                {
                    slave = TRUE;
                    if (hs->channelStatus[j].m_measureSetupMode == VI_SYNC)
                        sprintf(mode,"Sync %d", j + 1);
                    else if (hs->channelStatus[j].m_measureSetupMode == VI_ASYNC_TRIGGER)
                        sprintf(mode,"ASync %d", j + 1);
                }
        }
        *type = TH_SLOT_EMPTY;
        *slot = ACTUAL_TESTHEAD_SLOTS;
        if (slave)
        {
            *type = slotType;
            *slot = i;
        }
    }
    return slave;
}


int extm_gen_status()
{
	Sba sba;
	SbaHardwareStatus* hs;
	SequencerStatus*  hs_seq;

    if (!(sba.GetBoard(1)))
      return 0;

    if (!(hs = ((StiSbaBoard*)sba.GetBoard(1))->GetHs()))
      return 0;
    hs_seq = SeqGetTestHeadBoard (SEQSLOT)->GetHs();

    char sd_buf[16092];

    sprintf(sd_buf,"\n");

    char buff[1025];
    int i,x, port;
    unsigned long sze;
    char value[16];
	char max[15], cmax[15],cmin[15];
    char last_type[15],last_meas[15],last_average[15],last_sample[15];  

    sprintf(&sd_buf[strlen(sd_buf)],"</pre><font size=-1></font>&nbsp;\n");

    sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE >");
    sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>CX Status Page");
    sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");

    sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>\n");

    sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=3 NOSAVE bgcolor=""#33FF33"" align=center>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"Sequencer status</td>\n");

    sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center width=15 >Handle</td>\n");  
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Length</td>\n");
    sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Name</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
	UINT lastLocation = 0;

	for(i=0; i<MAX_SEQUENCES ; i++)
	{
		if (hs_seq->sequenceState[i].m_handle)
		{
			sprintf(&sd_buf[strlen(sd_buf)],"<tr>\n");
			SequenceState& seq = hs_seq->sequenceState[i];
			sprintf(&sd_buf[strlen(sd_buf)], "<td align=center>0x%08X</td>\n", seq.m_handle);
			sprintf(&sd_buf[strlen(sd_buf)], "<td align=center>%d</td>\n", seq.m_length);
			sprintf(&sd_buf[strlen(sd_buf)], "<td align=center>%s</td>\n", seq.m_name);

			if ((seq.m_handle & 0x0003FFFF) + seq.m_length > lastLocation)
					lastLocation = (seq.m_handle & 0x0003FFFF) + seq.m_length;

			sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");

		}

	}
	

	sprintf(&sd_buf[strlen(sd_buf)],"</table>\n");	
	sprintf(&sd_buf[strlen(sd_buf)],"\n");
	
	UINT freeSpace = ::SeqGetMemSize() - lastLocation;
	
	//sprintf(&sd_buf[strlen(sd_buf)],"<br>IDriver::_bus_type %d \n", IDriver::_bus_type ); // debug spr114555_droth
	//sprintf(&sd_buf[strlen(sd_buf)],"<br>SequencerMemSize %d [0x%08x].\n", IDriver::SequencerMemSize(), IDriver::SequencerMemSize() ); // debug spr114555_droth
	//sprintf(&sd_buf[strlen(sd_buf)],"<br>lastLocation %d [0x%08x].\n", lastLocation, lastLocation ); // debug spr114555_droth
	sprintf(&sd_buf[strlen(sd_buf)],"<br>Free sequencer memory %d [0x%08x].\n",freeSpace,freeSpace);
	sprintf(&sd_buf[strlen(sd_buf)],"<br><br>\n\n");

	sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE >");
	sprintf(&sd_buf[strlen(sd_buf)],"<caption>Sync Bus Status</caption>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=1 NOSAVE bgcolor=""#33FF33""></td>");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=3 NOSAVE bgcolor=""#33FF33"" align=center>");
	sprintf(&sd_buf[strlen(sd_buf)],"	Master</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=3 bgcolor=""#33FF33"" align=center NOSAVE>");
	sprintf(&sd_buf[strlen(sd_buf)],"Slave 1</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=3 bgcolor=""#33FF33"" align=center NOSAVE>");
	sprintf(&sd_buf[strlen(sd_buf)],"Slave 2</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=3 bgcolor=""#33FF33"" align=center NOSAVE>");
	sprintf(&sd_buf[strlen(sd_buf)],"Slave 3</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<tr><td></td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td>Type</td><td>Slot</td><td>Mode</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td>Type</td><td>Slot</td><td>Mode</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td>Type</td><td>Slot</td><td>Mode</td>\n");
	sprintf(&sd_buf[strlen(sd_buf)],"<td>Type</td><td>Slot</td><td>Mode</td></tr>\n");

	UINT syncSlot = 0;
	char string[512];
	TESTHEAD_SLOT_TYPE type;

    for (i = 0 ; i <= SYNCBUS_LINE_8 ; i++)
    {
		sprintf(&sd_buf[strlen(sd_buf)],"<tr>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td>%d</td>\n",i+1);

        sprintf(string,"%d",i+1);
           
        if (FindMaster (i, 0, &type, &syncSlot, string))
                sprintf(&sd_buf[strlen(sd_buf)],"<td>%s</td><td>%d</td><td>%s</td>\n",StiInstrumentConfig::GetBoardTypeString(type),syncSlot,string);
			else
			    sprintf(&sd_buf[strlen(sd_buf)],"<td></td><td></td><td></td>\n");

		if (FindSlave  (i, 0, &type, &syncSlot, string))
                sprintf(&sd_buf[strlen(sd_buf)],"<td>%s</td><td>%d</td><td>%s</td>\n",StiInstrumentConfig::GetBoardTypeString(type),syncSlot,string);
			else
			    sprintf(&sd_buf[strlen(sd_buf)],"<td></td><td></td><td></td>\n");

        if (FindSlave  (i, syncSlot + 1, &type, &syncSlot, string))
                sprintf(&sd_buf[strlen(sd_buf)],"<td>%s</td><td>%d</td><td>%s</td>\n",StiInstrumentConfig::GetBoardTypeString(type),syncSlot,string);
			else
			    sprintf(&sd_buf[strlen(sd_buf)],"<td></td><td></td><td></td>\n");

        if (FindSlave  (i, syncSlot + 1, &type, &syncSlot, string))
                sprintf(&sd_buf[strlen(sd_buf)],"<td>%s</td><td>%d</td><td>%s</td>\n",StiInstrumentConfig::GetBoardTypeString(type),syncSlot,string);
			else
			    sprintf(&sd_buf[strlen(sd_buf)],"<td></td><td></td><td></td>\n");
	
		sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
    }

    sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");
	
	
	
    strcat(&sd_buf[strlen(sd_buf)],"");/*Terminate w/2 NULLS so status display
                                         knows end*/

    sze =strlen(sd_buf)+1;
    //printf("CX Status Display Size=%d\n",sze);
	add_data_buffer(sd_buf,sze,false);
    return(0);    

}
