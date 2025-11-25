// File:        SERIALP849.CPP  RS232 serial routines using P849 protocol
//
#pragma hdrstop

////////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <ctype.h>
#include <memory.h>
#include <io.h>
#include <time.h>
#include <serial.h>
#include <serialp849.h>
// DEBUGGING SERIAL COMMUNICATIONS:
// To turn on a debugging circular buffer where all gets and puts are
// placed, just uncomment the next line.


// special character definitions
#define ENQ_CHAR	5
#define ACK_CHAR	6
#define NACK_CHAR	15
#define STX_CHAR	2
#define ETX_CHAR	3

#define SERIAL_LOG_FILENAME "\\Asl_nt\\system\\config\\serialcomm.log"
#define READ_TIMEOUT  2		// 1 seconds max for reading
#define SOT_TIMEOUT  10		// 10 seconds max for waiting for start of test
#define MAX_RSP_CHARS 200

#define TIMEOUT 2

// SerialP849 routines based on Serial_commms class
//

SerialP849::SerialP849()
{
	ACK_ENQ_WAIT = 100;	// 100 times in the loop
	ENQ_ACK_WAIT = 500;	// 500 times in the loop
	ENQ_ACK_DELAY = 5;	// 5ms from receiving ENQ to sending ACK
	ACK_STR_DELAY = 1;	// 1ms from sending ACK to reading the string
	STX_STR_DELAY = 1;	// 1ms from receiving STX to reading the rest of the string
	STR_ENQ_DELAY = 75;	// 75ms from sending the string to looking for ENQ from handler
	m_logging = true;

	// set up log file
	if((log = fopen(SERIAL_LOG_FILENAME,"w+t")) == NULL)
	{
		DisplayError("Error Opening Serial Communications Log File.");
	}
}

SerialP849::~SerialP849()
{
	if(log)
		fclose(log);
	log = NULL;
}

void SerialP849::log_entry(char *str,char *preamble)
{
	char hold[500];

	if (!log)
		return;

	if (!m_logging)
		return;

	if (_filelength (fileno (log)) > 100000) // trim the file if necessary
	{
		fclose(log);
		// make sure the file doesn't get too big
		if((log = fopen(SERIAL_LOG_FILENAME,"w+t")) == NULL)
		{
			DisplayError("Error Opening Serial Communications Log File.");
		}
		if (!log)
			return;
	}
//	time(&secs);
//	now = localtime(&secs);
//	strftime(hold,9,"%H:%M:%S",now);
	SYSTEMTIME systm;
	GetSystemTime(&systm);
	sprintf(hold,"%d:%d:%d.%d",systm.wHour,systm.wMinute,systm.wSecond,systm.wMilliseconds);
	strcat(hold," ");

	if(preamble)
		strcat(hold,preamble);

	strcat(hold,str);


	fprintf(log,"%s\r\n",hold);
	fflush(log);
}

bool SerialP849::command_handler(char *output_str,char *response_str)
{
	char wait_prompt[500];
	char instr[500];
//	char outstr[500];
	int rtn;
	char ctrlch=NULL;
	int i;

	if (!output_str || !response_str)
		return(false);

	// send an ENQ and get an ACK back to let handler know we're ogin to send a cmd
	if (!SendENQGetACK())
		return(false);
	if (!send_string(output_str))
		return(false);
	// get ENQ and send ACK back	
	GetENQSendACK();
	
	// now get their response string
	
	// make sure something is returned
	for(i=0; i < ENQ_ACK_WAIT; i++)
	{ 
		ctrlch = NULL;
		if (rtn = get_serial_char(ctrlch,TIMEOUT))
			break;
	}
	// if nothing returned go out
	if ((i == ENQ_ACK_WAIT) && !rtn)
	{
		log_entry("No String Received!!!\n");
		return(false);
	}
	// now look for STX
	for(i=0; i < ENQ_ACK_WAIT; i++)
	{
		if(ctrlch == STX_CHAR)
		{
			log_entry("Received STX\n");
			Sleep(STX_STR_DELAY);
			break;
		}
		ctrlch = NULL;
		get_serial_char(ctrlch,TIMEOUT);
	}
	i = 0;
	instr[i] = ctrlch;
	int savei = i;
	int loop_cnt = 0;
	i++;
	//	get the rest of the charactrs - 80 chars max
	for(;i < MAX_RSP_CHARS;)
	{
		instr[i] = ' ';
		ctrlch = NULL;
		rtn = get_serial_char(ctrlch,TIMEOUT);
		if ((ctrlch == ETX_CHAR) || (loop_cnt > 10*MAX_RSP_CHARS))
			break;
		else if(rtn)
		{
			instr[i] = ctrlch;
			i++;
		}
		loop_cnt++;
	}
	int j;
	int end = i;
	if (instr[savei] == STX_CHAR)
		i = savei + 1;
	else
		i = savei;
	for(j=0; i < end; i++)
	{
		response_str[j++] = instr[i];
	}
	response_str[j] = '\0';		

	sprintf(wait_prompt,"Sent: %s. Received: %s",output_str,response_str);

	log_entry(wait_prompt);
	// clear the buffers now
	reset_buffers();
	
	return(true);
}

bool SerialP849::SendAutoReprobeCommand(int site_no)
{
	char estr[80];
	if (site_no != 0 && site_no != 1)
	{
		sprintf(estr,"Error trying to send Auto Reprobe command for site number %d",site_no);
		log_entry(estr);
		return(false);
	}
	// send the BB command to the handler
	sprintf(estr,"BB %d",site_no+1);
	if (!send_string(estr))
	{
		char errstr[80];
		sprintf(errstr, "Error writing command:%s",estr);
//		log_entry(errstr);
		return(false);
	}
	return(true);
}

bool SerialP849::send_string(char *sendstr)
{
	char outstr[100];
	char errstr[80];

	if (!sendstr)
		return(false);

	// send the actual text string with STX and ETX
	sprintf(outstr,"%c%s%c",STX_CHAR,sendstr,ETX_CHAR);
	if (!put_serial_string(outstr))
	{
		sprintf(errstr, "Error writing command:%s",outstr);
		log_entry(errstr);
		return(false);
	}
	log_entry("Sent ");
	log_entry(outstr);
	log_entry("\n");
	return(true);
}

bool SerialP849::SendENQGetACK(void)
{
	int i;

	// clear out old stuff first
	reset_buffers();

	// first thing to do is send an ENQ to handler and better get an ACK back
	if (!put_serial_char(ENQ_CHAR))
	{
		log_entry("Error writing ENQ command.");
		return(false);
	}
	log_entry("Sent ENQ\n");
	Sleep(ENQ_ACK_DELAY);
//	try clearing RX buffers
//	using PurgeComm (m_hCommPort, PURGE_RXCLEAR)
	// just get the ACK char back. It may not come in right away so loop for awhile
	char ctrlch= NULL;
	char nack_ct = 0;
	for(i=0; i < ACK_ENQ_WAIT; i++)
	{
		get_serial_char(ctrlch,TIMEOUT);
		if (ctrlch == ACK_CHAR)
		{
			log_entry("received ACK\n");
			break;
		}
		else if(ctrlch == NACK_CHAR) 
		{
			nack_ct++;
			if(nack_ct > 20)
				return(false);
			i = 0;
			if (!put_serial_char(ENQ_CHAR))
			{
				log_entry("Error writing ENQ command.");
				return(false);
			}
			Sleep(ENQ_ACK_DELAY);
//			PurgeComm (m_hCommPort, PURGE_RXCLEAR)
		}
	} 
	if(i==ACK_ENQ_WAIT)
	{
		return(false);
	}
	else
		return(true);
}

bool SerialP849::GetENQSendACK(void)
{
	// get an ENQ and send ACK to let handler know we're ready for response string
	char ctrlch=NULL;
	int i, rtn;
//	char outstr[100];

	// clear out old stuff first
//	reset_buffers();

	// try replacing with cleaning buffer
	Sleep(STR_ENQ_DELAY);

	for(i=0; i < ENQ_ACK_WAIT; i++)
	{
		ctrlch = NULL;
		rtn = get_serial_char(ctrlch,TIMEOUT);
		if (ctrlch == ENQ_CHAR)
		{
			log_entry("Recieved ENQ\n");
			break;
		}
		else if (rtn)
		{
			// send NACK to notify to resend
			if (!put_serial_char(NACK_CHAR))
			{
				log_entry("Error writing NACK command.");
				return(false);
			}
			Sleep(ENQ_ACK_DELAY);
		}
	}
	if(i==ENQ_ACK_WAIT)
		return(false);
	// immediately send out an ACK
	Sleep(ENQ_ACK_DELAY);
	if (!put_serial_char(ACK_CHAR))
	{
		log_entry("Error writing ACK command.");
		return(false);
	}
	log_entry("Sent ACK\n");
	Sleep(ACK_STR_DELAY);
	return(true);
}
