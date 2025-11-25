/**************************************************************************
Version 1.00
Copyright (C) 2009  LTX-Credence
**************************************************************************/

#include "dcvTask.hxx"
#include "bertUtility.hxx"
#include <tm_globals.h>                 // for EVt_CONNECTED_TO_TESTER


#include <sys/select.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <resolv.h>
#include <sys/types.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
using namespace std;

//StiGpib* gpib = new StiGpib;
STISTATUS readStatus = STISTATUS_OK;
boolean IsTesterSimulated = !EVt_CONNECTED_TO_TESTER;

char outbuf1[MAX_BUF];
char read_result_string[512];
int gpib_error = 0;

// Integer to String
char *itoa(int n, char*s)
{
	sprintf(s, "%d", n);

	return s;
}

char *dtoa(double n, char*s)
{
	sprintf(s, "%f", n);

	return s;
}

int prog_Agilent_Bert_PG(StiGpib *gpib, const char *data)
{
        int tmpStatus = 0;
	strcpy(outbuf1, data);
	STISTATUS readStatus = gpib->Talk(AGILENT_BERT_GPIB_ADDRESS,outbuf1);
	//strcpy(outbuf1, "*ESR?");
	//readStatus = gpib->Talk(AGILENT_BERT_GPIB_ADDRESS,outbuf1);
	readStatus = gpib->Listen(AGILENT_BERT_GPIB_ADDRESS,read_result_string,500);

        if ( readStatus == STISTATUS_OK ) {
		//printf(" prog_Agilent_Bert_PG Talk = %s, Listen = %s, readStatus = %d. \n", data, read_result_string, readStatus);
        }
        else tmpStatus = 1;

	// error checking code
	return tmpStatus;
}

int prog_GPIB(StiGpib *gpib, int address, const char *data)
{
        int tmpStatus = 0;
	strcpy(outbuf1, data);
	STISTATUS readStatus = gpib->Talk(address,outbuf1);
	//strcpy(outbuf1, "*ESR?");
	//readStatus = gpib->Talk(address,outbuf1);
	readStatus = gpib->Listen(address,read_result_string,500);

        if ( readStatus == STISTATUS_OK ) {
		//printf(" prog_GPIB Talk = %s, Listen = %s, readStatus = %d. \n", data, read_result_string, readStatus);
        }
        else tmpStatus = 1;

	// error checking code
	return tmpStatus;
}


int prog_Agilent_Bert_PG_UPAT(StiGpib *gpib, const char* data)
{
	char strLengthOfData[100], strLenLengthOfData [100];
	char dataHeader[500] = ":SOUR1:PATT:UPAT1:DATA #";
	int lengthOfData = strlen(data);

	itoa(strlen(data), strLengthOfData);
	itoa(strlen(strLengthOfData), strLenLengthOfData);
// Pattern setup
	//sprintf(strLengthOfData,"%d",lengthOfData);
	//sprintf(strLenLengthOfData,"%d",strlen(strLengthOfData));
prog_Agilent_Bert_PG(gpib, ":SOUR1:PATT:UPAT1:USE STR");
	strcpy(outbuf1,":SOUR1:PATT:UPAT1:LEN "); // K28.5
	strcat(outbuf1,strLengthOfData);
        STISTATUS readStatus = gpib->Talk(AGILENT_BERT_GPIB_ADDRESS, outbuf1);   // ibwrt(device, cmd)
        if ( readStatus == STISTATUS_OK )
		printf(" readStatus :SOUR1:PATT:UPAT1:LEN programmed. : %s.\n", outbuf1 );
prog_Agilent_Bert_PG(gpib, ":SOUR1:PATT:FORM:DATA PACK, 1");
        // Load Pattern
	strcat(dataHeader, strLenLengthOfData );  // how to convert integer to String or Char*
	strcat(dataHeader, strLengthOfData);  // how to convert integer to String or Char*
	strcat(dataHeader, data);
	strcpy(outbuf1,dataHeader);
	printf(" strLenLengthOfData : %s, strLengthOfData : %s, Data : %s. \n", strLenLengthOfData, strLengthOfData, data );
prog_Agilent_Bert_PG(gpib, dataHeader);
prog_Agilent_Bert_PG(gpib, ":SOUR1:PATT:SEL UPAT1" );

	return 0;
}

int init_gpib(StiGpib *gpib, int address, const char* cmd, const char* ident)
{
    int gpib_status = 0;
    // if emulating, indicate false presence and return OK
    if (IsHWEmulating()) {
    	printf(" Simulation mode ...............\n");
        gpib_status = 1;
    }
    
    // init_gpib("*IDN?", GPIB_BERT_ID, AGILENT_BERT_GPIB_ADDRESS);
    // Init_gpib
    STISTATUS readStatus = gpib->Init();  // Init Gpib
    if ( readStatus == STISTATUS_OK ) {
       //printf(" readStatus Init = %d.\n", readStatus);
       gpib_status = 0;
    }
    readStatus = gpib->SendTrigger(address);
    if ( readStatus == STISTATUS_OK ) {
       //printf(" readStatus SenfTrigger = %d.\n", readStatus);
    }
    readStatus = gpib->SendDeviceClear(FALSE, address); // clear ibclr
    if ( readStatus == STISTATUS_OK ) {
       //printf(" readStatus SendDeviceClear = %d.\n", readStatus);
    }
    
    gpib_status = prog_GPIB(gpib, address, "*IDN?" );

/*
    if ( IsTesterSimulated == FALSE ) {
        strcpy(outbuf1,"*ESR?");
        readStatus = gpib->Talk(address, outbuf1);   // ibwrt(device, cmd)
        readStatus = gpib->Listen(address, read_result_string, 100);   // ibwrt(device, cmd)
        if ( readStatus == STISTATUS_OK )
       		printf(" readStatus ESR = %d. Status = %s \n", readStatus, read_result_string);
     }
*/
     return gpib_status;
}

int setup_Agilent_Bert_PG(StiGpib *gpib, bool coupleflag)
{	
	//Setup Agilent BERT Pattern Generator
prog_Agilent_Bert_PG(gpib, "*ESE 255" );
prog_Agilent_Bert_PG(gpib, ":SOUR1:PATT:SEL?");
prog_Agilent_Bert_PG(gpib, ":SOUR1:PATT:UFIL:NAME?");
prog_Agilent_Bert_PG(gpib, ":SOUR1:VOLT:LEV:LLEV CUST");
prog_Agilent_Bert_PG(gpib, ":SOUR9:FREQ 5.2e9");
	strcpy(outbuf1,":SOUR9:FREQ 5.2e9");
        STISTATUS readStatus = gpib->Talk(AGILENT_BERT_GPIB_ADDRESS, outbuf1);   // ibwrt(device, cmd)
        if ( readStatus == STISTATUS_OK )
       		printf(" readStatus 5.2e9 = %d.\n", readStatus);
prog_Agilent_Bert_PG(gpib, ":SOUR9:OUTP:STAT ON");
prog_Agilent_Bert_PG(gpib, ":SOUR1:OUTP INT");
prog_Agilent_Bert_PG(gpib, ":SOUR1:PM:STATE 0");
prog_Agilent_Bert_PG(gpib, ":SOUR1:PM:STATE?");
prog_Agilent_Bert_PG(gpib, ":OUTP1:POL NORM");
prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT DISC");
prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT?");
prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT CONN");
prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT CONN");

	return 0;
}

