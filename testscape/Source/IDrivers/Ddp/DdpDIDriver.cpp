

/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "../Sequencer.h"
#include "DdpDIDriver.h"
#include "DdpPinList.h"
#include "DdpDsqList.h"
#include "../../IDrivers/Hvdp/HvdpIDriver.h"

//-----------------------------------------------------------------------------
// Ddp primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

/*static const char *channelValue[] =
{
     "0",
     "1",
     "L",
     "H",
     "W",
     "V",
     "M",
     "T",
     "S",
     "-",
     NULL        // Leave last;
};*/


extern unsigned char pinValTbl[];
extern BOOL DDP_INIT_STATUS;

void TraceDdpDriver (const char * messageText)
{
    if (!DDP_INIT_STATUS)
      return;

#ifdef WIN32
    StiMessageList* messageList = GetMessageList();
    if (messageList)
    {
        if (messageList->GetTransportFilter() & MESSAGE_FILTER_IDRIVER)
        {
            StiTraceMessage message;
            message.SetMessage(messageText);
            message.SetModule("Ddp Instrument Driver");
            message.SetObjectId("Ddp Driver");
            message.SetType(MESSAGE_TYPE_IDRIVER);
            messageList->AddMessage(message);
        }
    }
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_DDP, STITRACE_STATUS_ERROR );
#endif
}


STISTATUS DdpBoardInit (UINT slot)
{
  DDP_INIT_STATUS = TRUE;

  if (DdpIsDsq(TRUE, FALSE, TRUE) == FALSE) return STISTATUS_ERROR;
  
  STISTATUS status = STISTATUS_OK;

  
//  DdpCleanPatternList(); is called by DdpInit anyway

  VPinMap::UnMap();  
  
  DdpInit(DDP_ALL_BOARDS);
  
  return status;
}
//**************************************************************************
//
// FUNCTION:    Ddp::GetErrorMessage
//
// PARAMETERS: const int code	
//              
//
// RETURN VALUE: char * 
//                        
//
// PURPOSE:	string representation of error code	
//              
//
//**************************************************************************
const char * DdpGetErrorMessage(const int code)
{
 unsigned short i;

	const char * DdpErrorMsg[] =
	{
		"DDP_SUCCESS",
		"DDP_ERROR",
		"DDP_WARNING",
		"DDP_ERROR_SITE_NUMBER",
		"DDP_ERROR_UNIT_NUMBER",
		"DDP_ERROR_SLOT_NUMBER",
		"DDP_ERROR_PIN_NUMBER",
		"DDP_ERROR_CHANNEL_NUMBER",
		"DDP_ERROR_TSET_NAME",
		"DDP_ERROR_CHANNEL_MAP_NAME",
		"DDP_ERROR_PATTERN_NOT_LOADED",
		"DDP_ERROR_PATTERN_RUNNING",
		"DDP_ERROR_PATTERN_NAME",
		"DDP_ERROR_FILE_NAME",
		"DDP_ERROR_LABEL_NAME",
		"DDP_ERROR_VECTOR_ID",
		"DDP_ERROR_FILE_ACCESS",
		"DDP_ERROR_SVM_ALLOC",
		"DDP_ERROR_LVM_ALLOC",
		"DDP_ERROR_SRAM_ALLOC",
		"DDP_ERROR_RRAM_ALLOC",
		"DDP_ERROR_NUMARG",
		"DDP_ERROR_WAVEFORM_IO",
		"DDP_ERROR_WAVEFORM_PARAM",
		"DDP_ERROR_WAVEFORM_ALREADY_DEFINED",
		"DDP_ERROR_WAVEFORM_NOT_DEFINED",
		"DDP_ERROR_WAVEFORM_INVALID_MODE",
		"DDP_ERROR_WAVEFORM_ALLOCATION_FAILED",
		"DDP_ERROR_WAVEFORM_BLOCK_OUT_OF_RANGE",
		"DDP_ERROR_WAVEFORM_INVALID_TRIGGER",
		"DDP_ERROR_WAVEFORM_ACQUIRE_IN_PROGRESS",
		"DDP_ERROR_BREAK_NOT_REACHED",
		"DDP_ERROR_DUMP_MEMORY_ALLOCATION_FAILED",
		"DDP_ERROR_ARAM_ALLOC",
		"DDP_ERROR_BOARD_NOT_FOUND",
		"DDP_ERROR_HRAM_INVALID_MODE",
		"DDP_ERROR_HRAM_ROLL_OVER",
		"DDP_ERROR_NO_SEQUENCER",
		"DDP_ERROR_SITE_CONFLICT",
		"DDP_ERROR_ALREADY_MAPPED",
		"DDP_ERROR_CAGE_NUMBER",
		"DDP_ERROR_DPC_COMPLIANCE",
		0
	};
	i = 0;
    while (DdpErrorMsg[i] != 0)
		i++;
	if (code >= i)
		return "UNRECOGNIZED ERROR CODE";
	return DdpErrorMsg[code];
}

//**************************************************************************
//
// FUNCTION:    DdpPrintHRAMDump
//
// PARAMETERS:	const char * chanMap,  const int offset, const int count
//              
//
// RETURN VALUE: error Code
//                        
//
// PURPOSE:		print out HRAM data - pin and seq
//              
//
//**************************************************************************
STISTATUS DdpPrintHRAMDump(const char * chanMap,  const int offset, const int in_count, char * in, char ** out, int b_size)
{
	if (DdpIsDsq() == FALSE) return STISTATUS_ERROR;
	int	i, size, p, shift;		
	unsigned short	tdata, mask, val;
	unsigned short	* pin_data;
	DDP_HRAM_RECORD		* seq_data;
	FILE *			stream;
	const char *	pin_val;
	bool testMode = false;
	unsigned short status;
	int line = 0;
	int count, sites;

	if (b_size < 16384) {
		if (in != NULL){
			*out = &in[sprintf(in, "%s", "</pre>EOB<pre>\n")];
			return STISTATUS_OK;
		}
	}

	if ( (IsSeqRunning() == TRUE) || (IsSeqRecording() == TRUE) )  {
		if (in != NULL){
			*out = &in[sprintf(in, "%s", "</pre>Sequence is in progress.<pre>\n")];
			return STISTATUS_OK;
		}
	}


	count = in_count;
	
	sites = VPinMap::MaxSite();
	
	errorCode = DDP_SUCCESS;

	DsqList dsqList;
	dsqInstance = dsqList.Dsq();
	if (!dsqInstance) return STISTATUS_ERROR;
	
	if (in == NULL) 
	{  //we in the win32 mode
		if (DdpBurstInProgress(&status) == TRUE)
		{
			stream = fopen("hram_dump.html","w");
			fprintf(stream, "<html>\n<body bgcolor=#cccccc>\n<center><h2>Channel Map: %s</h2></center>\n", chanMap);
			fprintf(stream, "<b>Pattern Burst In Progress.</b>\n");
			fprintf(stream, "</body>\n</html>");
			fclose(stream);
			return STISTATUS_OK;
		}
		
		VPinList chanList = VPinList( chanMap );
		if (!chanList)
		{
			errorCode = DDP_ERROR_CHANNEL_MAP_NAME;
			if (m_ErrorHandler) m_ErrorHandler ( errorCode, "PrintHRAMDump", chanMap );
			return STISTATUS_ERROR;
		}
		
		if ( chanList.Size() == chanList() )
			sites = 1;
		
		size = ((chanList() - 1)/4 + 1); //each channel need 4 bits to store. ie. 5 channels = 2 unsigned short
		pin_data = (unsigned short *)malloc(size*sites*count*sizeof(unsigned short));
		seq_data = (DDP_HRAM_RECORD *)malloc(count*sizeof(DDP_HRAM_RECORD));
		
		if ((pin_data == NULL)||(seq_data == NULL))
		{
			errorCode = DDP_ERROR_DUMP_MEMORY_ALLOCATION_FAILED;
			if (m_ErrorHandler) m_ErrorHandler ( errorCode, "PrintHRAMDump", chanMap );
			
			     free(pin_data);
			     free(seq_data);
			     
			return STISTATUS_ERROR;
		}
		
		stream = fopen("hram_dump.html","w");
		fprintf(stream, "<html>\n<body bgcolor=#cccccc>\n<center><h2>Channel Map: %s</h2></center>\n", chanMap);
		
		if (dsqInstance->Control()->GetStoreType() == DDP_HRAM_STORE_ALL)
			fprintf(stream, "Store <b>All</b>");
		else 
			fprintf(stream, "Store <b>Failures</b> in the");
		
		if (dsqInstance->Control()->GetDataMode() == DDP_HRAM_STORE_VECTORS)
			fprintf(stream, " <b> Vectors</b>");
		else 
			fprintf(stream, " <b> Cycles</b>");
		
		if (dsqInstance->Control()->GetStorageMode() == DDP_HRAM_FIRST)
			fprintf(stream, " for the <b>First 32k</b>");
		else 
			fprintf(stream, " for the </b>Last 32k</b>");
		
		fprintf(stream, " from <b>%d</b> to <b>%d</b><br>", offset, offset+count);
		
		const int hcount = DdpHRAMCounter();
		unsigned short HRAM_NE = dsqInstance->Control()->Control1() & DSQ_CONTROL_1_HRAM_NE;
		
		if (dsqInstance->Control()->GetStorageMode() == DDP_HRAM_FIRST)
		{
			if (HRAM_NE)
			{ //HRAM_NE = 1
				if (hcount == 0)
				{ //COUNT = 0
					fprintf(stream, "<b>HRAMCounter: %u; Counter Roll Over<br>\n", hcount);
				}
				else
				{ //COUNT = 1
					fprintf(stream, "<b>HRAMCounter: %u<br>\n", hcount);
					if (hcount < (offset+count)) count = hcount - offset;
				}
			}
			else
			{ //HRAM_NE = 1
				fprintf(stream, "<b>HRAMCounter: %u<br>\n", hcount);
				if (hcount < (offset+count)) count = hcount - offset;
			}
		}
		else
		{ //LAST 32k Mode
			if (status & DSQ_STATUS_HCNTRO)
			{ //HCNTRO = 1
				fprintf(stream, "<b>HRAMCounter: %u; Counter Roll Over<br>\n", hcount);
			}
			else
			{ //HCNTRO = 0
				if (HRAM_NE)
				{ //HRAM_NE = 1
					if (hcount == 0) //COUNT = 0
						fprintf(stream, "<b>HRAMCounter: %u; Counter Roll Over<br>\n", hcount);
					else
					{
						fprintf(stream, "<b>HRAMCounter: %u<br>\n", hcount);
						if (hcount < (offset+count)) count = hcount - offset;
					}
				}
				else
				{//HRAM_NE = 0
					fprintf(stream, "<b>HRAMCounter: %u<br>\n", hcount);
					if (hcount < (offset+count)) count = hcount - offset;
				}
			}
		}
		
		fprintf(stream, "HRAMNumberFailures: %u<br><br></b>\n", DdpHRAMNumberFailures() );
		
		fprintf(stream, "<table border=1>\n");
		
		/////////////////////start seq table////////////////////////////////////
		DdpHRAMReadSeqData( seq_data, offset, count );
		DdpHRAMReadPinData( chanMap, pin_data, offset, count );
		
		val = dsqInstance->BaseBoard()->GetReg (DSQ_CONTROL_2); 
		if ((val & DSQ_CONTROL_2_TESTMODE) == DSQ_CONTROL_2_TESTMODE)
			testMode = true;
		
		fprintf(stream, "<tr style='font-weight:bold'>\n");
		fprintf(stream,"<td>line</td>");
		fprintf(stream,"<td>vector</td>");
		fprintf(stream,"<td>label</td>");
		fprintf(stream,"<td>offset</td>");
		fprintf(stream,"<td>cycle</td>");
		fprintf(stream,"<td>repeat</td>");
		fprintf(stream,"<td>loop</td>");
		
		fprintf(stream,"<td>AF</td>");
		fprintf(stream,"<td>C1</td>");
		fprintf(stream,"<td>C2</td>");
		fprintf(stream,"<td>DM</td>");
		fprintf(stream,"<td>A0</td>");
		fprintf(stream,"<td>A1</td>");
		fprintf(stream,"<td>PF</td>");
		fprintf(stream,"<td>SM</td>");
		fprintf(stream,"<td>SDM</td>");		//15 static lines for dsq dump
		
		VPinList printList = chanList;
		printList.Reset();
		if (!printList)
		{
			free(seq_data);
		        free(pin_data);
			return STISTATUS_ERROR;
		}
		
		if ( chanList.Size() == chanList() )
			sites = 1;
		
		do
		{			//npins lines for dpc damp
			if (sites == 1)
			{
				fprintf(stream,"<td>%02d</td>", &printList);
			}
			else
			{
				fprintf(stream,"<td>%02d:%d</td>", &printList, printList.site);
			}
		}
		while (++printList);
		
		fprintf(stream, "</tr>\n");
		
		for (i = 0; i < count; i++)
		{
			fprintf(stream, "<tr>\n");
			fprintf(stream,"<td>%2d</td>", i);
			fprintf(stream,"<td>%2d</td>", seq_data[i].vecNumber);
			fprintf(stream,"<td>%s</td>" , seq_data[i].vecLabel);
			fprintf(stream,"<td>%2d</td>", seq_data[i].offset);
			fprintf(stream,"<td>%2d</td>", seq_data[i].cycleCount);
			
			if (testMode)
				fprintf(stream,"<td>%s</td>", "N/A");
			else
				fprintf(stream,"<td>%2d</td>", seq_data[i].repeatCount);
			
			fprintf(stream,"<td>%2d</td>", seq_data[i].loopCount);
			
			fprintf(stream,"<td>%1d</td>", seq_data[i].seqFlags.AF);
			fprintf(stream,"<td>%1d</td>", seq_data[i].seqFlags.C1);
			fprintf(stream,"<td>%1d</td>", seq_data[i].seqFlags.C2);
			fprintf(stream,"<td>%1d</td>", seq_data[i].seqFlags.DM);
			fprintf(stream,"<td>%1d</td>", seq_data[i].seqFlags.A0);
			fprintf(stream,"<td>%1d</td>", seq_data[i].seqFlags.A1);
			fprintf(stream,"<td>%1d</td>", seq_data[i].seqFlags.PF);
			fprintf(stream,"<td>%1d</td>", seq_data[i].seqFlags.SM);
			fprintf(stream,"<td>%1d</td>", seq_data[i].seqFlags.SDM);	
			
			printList.Reset();
			
			int addrInc = (printList() +3 ) >>2;
			
			do
			{
				// HRAM data has 4 bis per pin, hence 4 pins per array element
				// each HRAM cycle starts at its own element. For chan map {16..3} 
				// the order of data for pins would
				// [13 14 15 16] [9 10 11 12] [5 6 7 8] [x x 3 4]
				
				shift = ((printList()-printList.GetPos()-1) & 0x3) << 2;			// 4 bits per channel
				mask = 0xf << shift;
				p = (printList()-printList.GetPos()-1) >> 2;
				tdata = pin_data [addrInc*i+ p + ((chanList.site-1)*addrInc*count)];
				val = tdata & mask;
				val = val >> shift;
				
				switch ( val) 
				{
				case 0: {pin_val = "0"; break;}
				case 1: {pin_val = "1"; break;}
				case 2: {pin_val = "L"; break;}
				case 3: {pin_val = "H"; break;}
				case 4: {pin_val = "T"; break;}
				case 5: {pin_val = "M"; break;}
				case 6: {pin_val = "V"; break;}
					//fails:
				case 8: {pin_val = "<font color=brown>F0</font>"; break;}
				case 9: {pin_val = "<font color=brown>F1</font>"; break;}
				case 10: {pin_val = "<font color=brown>FL</font>"; break;}
				case 11: {pin_val = "<font color=brown>FH</font>"; break;}
				case 12: {pin_val = "<font color=brown>FT</font>"; break;}
				case 13: {pin_val = "<font color=brown>FM</font>"; break;}
				case 14: {pin_val = "<font color=brown>FV</font>"; break;}
				default: {pin_val = "<font color=red>FF</font>";}
				}
				
				fprintf(stream, "<td>%s</td>", pin_val);
			}
			while (++printList);
			
			fprintf(stream, "</tr>\n");
		}
		
		/////////////////////////////end pin table////////////////////////
		fprintf(stream, "</table>\n");
		fprintf(stream, "</body>\n</html>");
		
		fclose(stream);
		free(seq_data);
		free(pin_data);
		
		return STISTATUS_OK;
		
  }
  else
  {  // we in the unix mode
	  if (DdpBurstInProgress(&status) == TRUE)
	  {
		  line += sprintf(in, "</pre>\n<center><h2>Channel Map: %s</h2></center>\n", chanMap);
		  line += sprintf(&in[line], "<b>Pattern Burst In Progress.</b>\n");
		  line += sprintf(&in[line], "<pre>\n");
		  *out = &in[line];
		  return STISTATUS_OK;
	  }
	  
	  VPinList chanList = VPinList ( chanMap );
	  if (!chanList)
	  {
		  *out = in;
		  errorCode = DDP_ERROR_CHANNEL_MAP_NAME;
		  if (m_ErrorHandler) m_ErrorHandler ( errorCode, "PrintHRAMDump", chanMap );
          return STISTATUS_ERROR;
	  }
	  
	  if ( chanList.Size() == chanList() )
		  sites = 1;
	  
	  size = ((chanList() - 1)/4 + 1); //each channel need 4 bits to store. ie. 5 channels = 2 unsigned short
	  pin_data = (unsigned short *)malloc(size*sites*count*sizeof(unsigned short));
	  seq_data = (DDP_HRAM_RECORD *)malloc(count*sizeof(DDP_HRAM_RECORD));
	  
	  if ((pin_data == NULL)||(seq_data == NULL))
	  {
		  errorCode = DDP_ERROR_DUMP_MEMORY_ALLOCATION_FAILED;
		  if (m_ErrorHandler) m_ErrorHandler ( errorCode, "PrintHRAMDump", chanMap );
		  
			 free(pin_data);
			 free(seq_data);
			     
		  return STISTATUS_ERROR;
	  }
	  
	  line += sprintf(in, "</pre>\n<center><h2>Channel Map: %s</h2></center>\n", chanMap);
	  
	  if (dsqInstance->Control()->GetStoreType() == DDP_HRAM_STORE_ALL)
		  line += sprintf(&in[line], "Store <b>All</b>");
	  else 
		  line += sprintf(&in[line], "Store <b>Failures</b> in the");
	  
	  if (dsqInstance->Control()->GetDataMode() == DDP_HRAM_STORE_VECTORS)
		  line += sprintf(&in[line], " <b> Vectors</b>");
	  else 
		  line += sprintf(&in[line], " <b> Cycles</b>");
	  
	  if (dsqInstance->Control()->GetStorageMode() == DDP_HRAM_FIRST)
		  line += sprintf(&in[line], " for the <b>First 32k</b>");
	  else 
		  line += sprintf(&in[line], " for the </b>Last 32k</b>");
	  
	  line += sprintf(&in[line], " from <b>%d</b> to <b>%d</b><br>", offset, offset+count);
	  
	  const int hcount = DdpHRAMCounter();
	  unsigned short HRAM_NE = dsqInstance->Control()->Control1() & DSQ_CONTROL_1_HRAM_NE;
	  
	  if (dsqInstance->Control()->GetStorageMode() == DDP_HRAM_FIRST)
	  {
		  if (HRAM_NE){ //HRAM_NE = 1
			  if (hcount == 0){ //COUNT = 0
				  line += sprintf(&in[line], "<b>HRAMCounter: %u; Counter Roll Over<br>\n", hcount);
			  }else {//COUNT = 1
				  line += sprintf(&in[line], "<b>HRAMCounter: %u<br>\n", hcount);
				  if (hcount < (offset+count)) count = hcount - offset;
			  }
		  }else{ //HRAM_NE = 1
			  line += sprintf(&in[line], "<b>HRAMCounter: %u<br>\n", hcount);
			  if (hcount < (offset+count)) count = hcount - offset;
		  }
	  }
	  else
	  { //LAST 32k Mode
		  if (status & DSQ_STATUS_HCNTRO){ //HCNTRO = 1
			  line += sprintf(&in[line], "<b>HRAMCounter: %u; Counter Roll Over<br>\n", hcount);
		  }else{ //HCNTRO = 0
			  if (HRAM_NE){ //HRAM_NE = 1
				  if (hcount == 0){ //COUNT = 0
					  line += sprintf(&in[line], "<b>HRAMCounter: %u; Counter Roll Over<br>\n", hcount);
				  }else{
					  line += sprintf(&in[line], "<b>HRAMCounter: %u<br>\n", hcount);
					  if (hcount < (offset+count)) count = hcount - offset;
				  }
			  }else{//HRAM_NE = 0
				  line += sprintf(&in[line], "<b>HRAMCounter: %u<br>\n", hcount);
				  if (hcount < (offset+count)) count = hcount - offset;
			  }
		  }
	  }
	  
	  line += sprintf(&in[line], "HRAMNumberFailures: %u<br><br></b>\n", DdpHRAMNumberFailures());
	  
	  line += sprintf(&in[line], "<table border=1>\n");
	  /////////////////////start seq table////////////////////////////////////
	  DdpHRAMReadSeqData( seq_data, offset, count );
	  DdpHRAMReadPinData( chanMap, pin_data, offset, count );
	  
	  val = dsqInstance->BaseBoard()->GetReg (DSQ_CONTROL_2); 
	  if ((val & DSQ_CONTROL_2_TESTMODE) == DSQ_CONTROL_2_TESTMODE)
		  testMode = true;
	  
	  line += sprintf(&in[line], "<tr>\n");
	  line += sprintf(&in[line],"<td>line</td>");
	  line += sprintf(&in[line],"<td>vector</td>");
	  line += sprintf(&in[line],"<td>label</td>");
	  line += sprintf(&in[line],"<td>offset</td>");
	  line += sprintf(&in[line],"<td>cycle</td>");
	  line += sprintf(&in[line],"<td>loop</td>\n");
	  
	  line += sprintf(&in[line],"<td>AF</td>");
	  line += sprintf(&in[line],"<td>C1</td>");
	  line += sprintf(&in[line],"<td>C2</td>");
	  line += sprintf(&in[line],"<td>DM</td>");
	  line += sprintf(&in[line],"<td>A0</td>");
	  line += sprintf(&in[line],"<td>A1</td>");
	  line += sprintf(&in[line],"<td>PF</td>");
	  line += sprintf(&in[line],"<td>SM</td>");
	  line += sprintf(&in[line],"<td>SDM</td>\n");		//15 static lines for dsq dump
	  
	  VPinList printList = chanList;
	  printList.Reset();
	  if (!printList)
	  {
	          free(seq_data);
	          free(pin_data);
		  return STISTATUS_ERROR;
          }
	  
	  if ( chanList.Size() == chanList() )
		  sites = 1;
	  
	  do
	  {			//npins lines for dpc damp
		  if (sites == 1)
		  {
			  line += sprintf(&in[line],"<td>%02d</td>", &printList);
		  }
		  else
		  {
			  line += sprintf(&in[line],"<td>%02d:%d</td>", &printList, printList.site);
		  }
	  }
	  while (++printList);
	  
	  line += sprintf(&in[line], "</tr>\n");
	  
	  for (i = 0; i < count; i++)
	  {
	  		if ( b_size<(line + 5000) ) { //the buffer size running low
				line += sprintf(&in[line],"<tr><td COLSPAN=%u><b><font color=red>EOB</font></b></td></tr>\n", printList.Size() +2);
				break;
			}

		  line += sprintf(&in[line], "<tr>\n");
		  line += sprintf(&in[line],"<td>%2d</td>", i);
		  line += sprintf(&in[line],"<td>%2d</td>", seq_data[i].vecNumber);
		  line += sprintf(&in[line],"<td>%s</td>" , seq_data[i].vecLabel);
		  line += sprintf(&in[line],"<td>%2d</td>", seq_data[i].offset);
		  line += sprintf(&in[line],"<td>%2lu</td>", seq_data[i].cycleCount);
		  /*
		  if (testMode)
		  line += sprintf(&in[line],"<td>%s</td>", "N/A");
		  else
		  line += sprintf(&in[line],"<td>%2d</td>", seq_data[i].repeatCount);
		  */
		  line += sprintf(&in[line],"<td>%2lu</td>", seq_data[i].loopCount);
		  
		  line += sprintf(&in[line],"<td>%1d</td>", seq_data[i].seqFlags.AF);
		  line += sprintf(&in[line],"<td>%1d</td>", seq_data[i].seqFlags.C1);
		  line += sprintf(&in[line],"<td>%1d</td>", seq_data[i].seqFlags.C2);
		  line += sprintf(&in[line],"<td>%1d</td>", seq_data[i].seqFlags.DM);
		  line += sprintf(&in[line],"<td>%1d</td>", seq_data[i].seqFlags.A0);
		  line += sprintf(&in[line],"<td>%1d</td>", seq_data[i].seqFlags.A1);
		  line += sprintf(&in[line],"<td>%1d</td>", seq_data[i].seqFlags.PF);
		  line += sprintf(&in[line],"<td>%1d</td>", seq_data[i].seqFlags.SM);
		  line += sprintf(&in[line],"<td>%1d</td>", seq_data[i].seqFlags.SDM);
		  
		  
		  printList.Reset();
		  int addrInc = (printList() +3 ) >>2;
		  
		  do
		  {
			  // HRAM data has 4 bis per pin, hence 4 pins per array element
			  // each HRAM cycle starts at its own element. For chan map {16..3} 
			  // the order of data for pins would
			  // [13 14 15 16] [9 10 11 12] [5 6 7 8] [x x 3 4]
			  shift = ((printList()-printList.GetPos()-1) & 0x3) << 2;			// 4 bits per channel
			  mask = 0xf << shift;
			  p = (printList()-printList.GetPos()-1) >> 2;
			  tdata = pin_data [addrInc*i+ p + ((chanList.site-1)*addrInc*count)];
			  val = tdata & mask;
			  val = val >> shift;
			  
			  switch ( val) 
			  {
			  case 0: {pin_val = "0"; break;}
			  case 1: {pin_val = "1"; break;}
			  case 2: {pin_val = "L"; break;}
			  case 3: {pin_val = "H"; break;}
			  case 4: {pin_val = "T"; break;}
			  case 5: {pin_val = "M"; break;}
			  case 6: {pin_val = "V"; break;}
				  //fails:
			  case 8: {pin_val = "<font color=brown>F0</font>"; break;}
			  case 9: {pin_val = "<font color=brown>F1</font>"; break;}
			  case 10: {pin_val = "<font color=brown>FL</font>"; break;}
			  case 11: {pin_val = "<font color=brown>FH</font>"; break;}
			  case 12: {pin_val = "<font color=brown>FT</font>"; break;}
			  case 13: {pin_val = "<font color=brown>FM</font>"; break;}
			  case 14: {pin_val = "<font color=brown>FV</font>"; break;}
			  default: {pin_val = "<font color=red>FF</font>";}
			  }
			  line += sprintf(&in[line], "<td>%s</td>\n", pin_val);
		  }
		  while (++printList);
		  
		  line += sprintf(&in[line], "</tr>\n");
	  }
	  
	  line += sprintf(&in[line], "</table>\n");
	  line += sprintf(&in[line], "<pre>\n");
	  
	  *out = &in[line];
	  
	  free(seq_data);
	  free(pin_data);
	  
	  return STISTATUS_OK;
	}
}






////////////////////////////////////////////////////////////////////////////
// HRAM interface API
////////////////////////////////////////////////////////////////////////////

//**************************************************************************
//
// FUNCTION:    DdpGetHRAMSetup
//
// PARAMETERS:	
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:	pass HRAM status into external tools
//              
//**************************************************************************
STISTATUS DdpGetHRAMSetup (
               DDP_HRAM_STORAGE_MODE *storageMode,
               DDP_HRAM_DATA_MODE    *dataMode,
               DDP_HRAM_STORE_TYPE   *storeType,
			   BOOL					 *rollover,
			   int					 *count,
			   int					 *fcount)
{
	if (DdpIsDsq() == FALSE) return STISTATUS_ERROR;
	DsqList dsqList;
	dsqInstance = dsqList.Dsq();

	GetShadowHRamSetup(dsqInstance->BaseBoard()->GetSlotNum(), storageMode, dataMode, storeType);
	
	unsigned short status;
	DdpBurstInProgress(&status);
	*count = DdpHRAMCounter();
	unsigned short HRAM_NE = dsqInstance->Control()->Control1() & DSQ_CONTROL_1_HRAM_NE;
	*rollover = false;
	
	if (dsqInstance->Control()->GetStorageMode() == DDP_HRAM_FIRST){
		if (HRAM_NE) { //HRAM_NE = 1
			if (*count == 0)  //COUNT = 0
				*rollover = true;
		}
	} else { //LAST 32k Mode
		if (status & DSQ_STATUS_HCNTRO) { //HCNTRO = 1
			*rollover = true;
		} else { //HCNTRO = 0
			if (HRAM_NE) { //HRAM_NE = 1
				if (*count == 0) //COUNT = 0
					*rollover = true;
			}
		}
	}
	*fcount =  DdpHRAMNumberFailures();
	return STISTATUS_OK;
}

//**************************************************************************
//
// FUNCTION:    Ddp
//
// PARAMETERS:	
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:		
//              
//
//**************************************************************************
unsigned int DdpHRAMNumberFailures (void)
{
	if (DdpIsDsq() == FALSE) 
		return 0;
	DsqList dsqList;
	return (dsqList.Dsq()->Control()->GetFailCount());
}
//**************************************************************************
//
// FUNCTION:    Ddp
//
// PARAMETERS:	
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:		
//              
//
//**************************************************************************
const int DdpHRAMCounter (void)
{
	if (DdpIsDsq() == FALSE) return 0;
	DsqList dsqList;
	return (dsqList.Dsq()->HRAM()->GetCounter());
}

//**************************************************************************
//
// FUNCTION:    Ddp
//
// PARAMETERS:	
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:		
//              
//
//**************************************************************************
const int DdpHRAMReadSeqData (
                              DDP_HRAM_RECORD *hramRecord,
                              const int offset,
                              const int count)
{
    if (DdpIsDsq() == FALSE) return 0;

    DsqList dsqList;
    dsqInstance = dsqList.Dsq();

    DDP_HRAM_RECORD_RAW dataRaw;
    int vecNumber, vecOffset;
    int hramCounter = DdpHRAMCounter();
    int addr = dsqInstance->Control()->GetHRAMLocation (hramCounter, offset);
	char label[32];

    for (int j=0; j < count; j++) {


        dsqInstance->HRAM()->ReadData (&dataRaw, (addr+j), 1);

        hramRecord->cycleCount  = dataRaw.cycleCount;
        hramRecord->repeatCount = dataRaw.repeatCount;
        hramRecord->loopCount   = dataRaw.loopCount;
        hramRecord->seqFlags    = dataRaw.seqFlags;
        hramRecord->cycleCount  = dataRaw.cycleCount;
        
        vecNumber = DdpGetPatternLocation (dataRaw.SVMAddress, dataRaw.LVMAddress,
            label, &vecOffset);

		sprintf(hramRecord->vecLabel, "%s", label);

        hramRecord->vecNumber = vecNumber;
        hramRecord->offset    = vecOffset;

		hramRecord++;
    }                         

    return count;
}
//**************************************************************************
//
// FUNCTION:    DdpHRAMReadPinData
//
// PARAMETERS:	
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:		
//              need currentSite settings to read the data
//
//**************************************************************************
const int DdpHRAMReadPinData (const char *chanMap, 
                                   unsigned short data[],
                                   const int offset,
                                   const int count)

{
	if (DdpIsDsq() == FALSE) return 0;

  VPinList chanList = VPinList ( chanMap );
  chanList.Reset();
  if (!chanList)
    return 0;
  
  int hramCounter = DdpHRAMCounter();
  int addr = chanList.Dsq()->Control()->GetHRAMLocation (hramCounter, offset);

// calculate space per one HRAm location (round till next 16-bit word)
	int addrInc = (chanList() +3 ) >>2;


  for (int j=0; j <count; j++) 
  {
    chanList.Reset();
	chanList.EndList();

    do
    {
      DDP_PIN_DATA chanData = chanList.Dpc()->HRAM()->GetPinData(chanList.chan-1, (addr+j));
      // get index and bit position of the pin data (4 channel per word)
      int indWord = (chanList()-chanList.GetPos()-1) >> 2;
      int shift = ((chanList()-chanList.GetPos()-1) & 0x3) << 2;			// 4 bits per channel
      unsigned short mask = 0xf << shift;

      data[addrInc*j+indWord + ((chanList.site-1)*addrInc*count)] = (data[addrInc*j+indWord + ((chanList.site-1)*addrInc*count)] & ~mask) | (chanData << shift);
	  }
    while (--chanList);
  }

  return count;
}


//**************************************************************************
//
// FUNCTION:    DdpGetPatternLocation
//
// PARAMETERS:	
// Inputs:
//      SVMAddress      SVM address of the hram record
//      LVMAddress      LVM address of the hram record
//
// Outputs:
//      vecLabel        nearest label in the pattern file
//      vecOffset       offsset from the vecLabel
//              
//
// RETURN VALUE:
//      vector number in the loaded pattern 
//		-1			is the matching vector not found
//                        
//
// PURPOSE:		
//              
// This routine finds the location of the histroy ram record
//
//
//  This function finds the vector number, nearest vector label and a positive offset
//  from that label using SVM and LVM address of the referenced vector.
//
//**************************************************************************
const int DdpGetPatternLocation (const int SVMAddress, const int LVMAddress,
            char *vecLabel, int *vecOffset)
{
	if (DdpIsDsq() == FALSE) return 0;
	int			vecNumber;
	int			numVecs;
	int			physAddr;
	int			minDiff,diff;

    McodeWord	mcodeWord;
    FlagWord	flagWord;
	const		VectorBlock *vBlock;
	VectorLabel *curLabel;
	VectorLabel *retLabel;

    // find vector block
    // get current Pattern File
	DsqList dsqList;
	dsqInstance = dsqList.Dsq();

	PatternFile *curPatternFile = (PatternFile*)dsqList.Dsq()->pList.CurPatternFile();
	if(!curPatternFile) {
		errorCode = DDP_ERROR_PATTERN_NOT_LOADED;
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "GetPatternLocation", vecLabel );
		return 0;
	}

    Pattern *pattern = curPatternFile->GetPattern();

    vBlock = pattern->GetFirstVectorBlock();
    vecNumber = -1;
    while (vBlock != 0) {
        if (vBlock->Type() != VBT_LVM) {
            numVecs = vBlock->NumVectors();
            physAddr = vBlock->PhysicalAddress();
            if ((SVMAddress >= physAddr) && (SVMAddress <= (physAddr+numVecs))) {
                // We are (SVMAddress) inside of found SVM block
                vecNumber = vBlock->BaseOffset() + (SVMAddress - physAddr);
                // check SVM instruction
            	dsqList.Dsq()->SVM()->GetWord ( SVMAddress, &mcodeWord, &flagWord);
                if ((mcodeWord.DataH.Value & 0x00FF) == MRAM_SRCL) {	// Source LVM data?
                    // Yes - it is LVM instruction, skip, go for next block
                    vBlock = (const VectorBlock*)vBlock->Next();
                    physAddr = vBlock->PhysicalAddress();
                    vecNumber = vBlock->BaseOffset() + (LVMAddress - physAddr);
                    break;
                }
                break;
            }
            vecNumber += numVecs;	// If we are NOT in this block
        }
     vBlock = (const VectorBlock*)vBlock->Next();	// Check next block
    }
	// We found the SVM block we are in, now look for the nearest label, starting with the first one
    curLabel = (VectorLabel *)pattern->FirstVectorLabel();
    retLabel = curLabel;       // nearest label
    minDiff = 0x7ffffff;	// big number to force the compare 

    // scan all vector labels
    while (curLabel != 0) {
		if ( !curLabel->IsDefined() ) {
			curLabel = (VectorLabel*) curLabel->Next();
			continue;
		}
		if (!curLabel->IsWave()) {			// Is it Wave Label?
			diff = vecNumber - curLabel->Offset();		// No, Check it
			if (diff == 0) {							// exact match
				minDiff = 0;
				retLabel = curLabel;
				break;
			} else if (diff > 0) {
                if (diff <minDiff) {
                    retLabel = curLabel;
                    minDiff = diff;
                }
            }
		}
        curLabel = (VectorLabel*) curLabel->Next();
    }
    sprintf(vecLabel,"%s", (char*)retLabel->Name());
    *vecOffset = minDiff;

    return vecNumber;
}



