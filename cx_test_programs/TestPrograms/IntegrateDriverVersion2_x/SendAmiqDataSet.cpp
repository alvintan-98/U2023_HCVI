// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include <math.h>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void SendAmiqDataSet() 
{   //Test Program Start 
    // Start writing your test program here.

	unsigned int		i,
						j,
						cmdStrSize,
						amiqAddr,
						blobSize,
						numWords;
	short				isThere,
						extraBlob;
	unsigned short		*outData;
	FILE				*ip;
	char				thisByte,
						*blob,
						formatStr[10],
						retStr[256],
						cmdStr[128],
						*cp;
						

	// allow me to work at my desk
	gpib->SetEmulating(FALSE);
	// sme->SetEmulating(FALSE);

	// initialize the GPIB card in PC
	gpib->BoxInit(0);
	gpib->SendDeviceClear(TRUE,0);
	gpib->RemoteEnable(TRUE);
	

	// find the AMIQ on the bus
	for (i=1;i<32;i++)
	{
		gpib->DeviceListening(i,&isThere);
		if (isThere)
		{
			amiqAddr = i;
			break;
		}
	}
	// set timeout to 100 seconds for binary transfer
	gpib->SetTimeOut(amiqAddr,100.0);
	// reset AMIQ
	gpib->Talk(amiqAddr,"*RST");

	// look at system errors (best in debugger)
	gpib->Talk(amiqAddr,":system:error?");
	gpib->Listen(amiqAddr,retStr,255);
	
	// quiet the AMIQ
	gpib->Talk(amiqAddr,":system:beeper:state off");

	// open my wave file, get file size in bytes
	ip = fopen("big.wv","r+b");
	i=0;
	if (ip)
	{
		while (!feof(ip))
			fread(&thisByte,1,1,ip),i++;
	}
	blobSize = i-1;

	// test file size for even/odd set number of 16 bit words
	// according to blob size + 1 if size is odd
	if (blobSize%2)
		numWords = (blobSize+1)/2;
	else 
		numWords = blobSize/2;
	j=0;
	// get the number of digits that represent the blob size
	// in the format string #nd..d  where d represend n number
	// of digits
	while (blobSize/(unsigned int)pow(10,j))
		j++;
	
	// create the command string
	sprintf(cmdStr,":MMEM:DATA 'ref10MHz.wv',#%d%d",j,blobSize);
	cmdStrSize = strlen(cmdStr);
	// if the command string has an odd number of bytes
	if (cmdStrSize%2)
	{
		// make the command string an even number of bytes for
		// word alignment purposes in the outData array
		sprintf(cmdStr,":MMEMory:DATA 'ref10MHz.wv',#%d%d",j,blobSize);
		// recalculate the command string size
		cmdStrSize = strlen(cmdStr);
	}
	// rewind the file
	rewind(ip);
	// allocate the necessary number of 16 bit words
	outData = new unsigned short[numWords + (cmdStrSize/2)];
	// generate the format string for #nd..d
	sprintf(formatStr,"%%%ds",j);

	// place command string at beginning of word buffer
	// (char *) cast is important
	sprintf((char *)outData,formatStr,cmdStr);
	// read file into array at word boundary
	fread(&outData[cmdStrSize/2],2,numWords,ip);
	// close the wave file
	fclose(ip);

	// send out the commmand string and wave file image
	gpib->Talk(amiqAddr,(char *)outData,blobSize+cmdStrSize);

	// check for errors
	gpib->Talk(amiqAddr,":system:error?");
	gpib->Listen(amiqAddr,retStr,255);

	// load the new file on the AMIQ disk into memory
	gpib->Talk(amiqAddr,":MMEM:LOAD RAM, 'ref10MHz.wv';*WAI");

	// check for errors again
	gpib->Talk(amiqAddr,":system:error?");
	gpib->Listen(amiqAddr,retStr,255);


	// play the tune!
	gpib->Talk(amiqAddr,":output:I VAR");
	gpib->Talk(amiqAddr,":output:Q VAR");
	gpib->Talk(amiqAddr,":trig:imm");


	delete[] outData;
}

