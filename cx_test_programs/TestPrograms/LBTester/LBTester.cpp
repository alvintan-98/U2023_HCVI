/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// Date:	8/3/01
// Name:	LBTester
// By:		Pat Mallon
// Purpose:	To test FusionCX Load Boards and load cal data into the Flash
// ========================================================================= 

/* Notes: By: S.Marple

   WriteDutBusRegister() for DUT-site flash uses the following arguments
   in the following manner:

      WriteDutBusRegister(ADDRESS_CODE, DATA) / ReadDutBusRegister(ADDRESS_CODE, *DATA)
	  where ADDRESS_CODE takes on the following values
	    0==aReg0, 1==aReg1, 2==aReg2, 8==R/W + autoincrement
	  and DATA is an unsigned char data type (BYTE)

   ReadDutBusRegister() requires the double read argument set FALSE.
   The DUT bus does not require double reads for the pipeline.
   i.e.
      sba->ReadDutBusRegister(8,&first, FALSE);   

   When reading from DUT bus, a primer read must be performed to flush
   out the last value read.  Subsequent reads will advance the address
   counter and "read properly".  Any time the address changes for the
   read function, the first value must be thrown away.

   write(address)
   read(8,&data) <-- throw away
   read(8,&data) <-- good
   ...			 <-- good
   read(8,&data) <-- good
   write(address)<-- address changed
   read(8,&data) <-- throw away
   read(8,&data) <-- good

   To read back INT_RD_DATA register contents:
      sba->ReadDutBusRegister(3,&data); 
	  sba->ReadDutBusRegister(3,&data); // don't forget 2nd read!

      INT_RD_DATA format:

      [7]   == !switch
	  [6:5] == flash size {00==128k, 01==256k, 10==512k}
	  [4:0] == address ?
*/

#include "stdafx.h"
#include "TestExecApi.h"
#include "LBTester.h"
#include "VectorZFlash.h"
#include "VectorZFile.h"
#include "RfFlash.h"




#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

//Local Functions
void SetAddress(unsigned int address);
void WriteSubsequentByte(unsigned char byte);
void WriteByteToAddress(unsigned int address, unsigned char byte);
void AcCal();
void LedSwitch();
int  IDMem();
void LoadFlash(char SNString[20],char BrdType[40],int DeviceNumber, int startingPage);
void ReadFlash(char SNString[20],char BrdType[40],int DeviceNumber, int startingPage, int HeaderStartingPage);
void LbDlog(char SNString[20],char BrdType[40],char brdnote[50]);
void WriteFileHeader(char SNString[20],char BrdType[40],int DeviceNumber, int startingPage);

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}
/*
extern "C" TESTAPP_API void ReadHeader()
{
	STISTATUS status = sba->ReadEEPromHeader ( 0, currentDutHeader, INV_EEPROM_DUT_MAIN );
	if ( status != STISTATUS_OK )
	{
		sprintf( compositeStr, "EEPROM Data Not Valid!\n\nEEPROM May Not Be Programmed." );
		tester->PromptBox( compositeStr, PB_OK );
		TraceMessage( "!!!!!!!!!! EEPROM Data Not Valid !!!!!!!!!!" );
		TraceMessage( "Test Aborted!" );
		WriteByteToAddress( 0x000fffff, 0x00 );
		return;
	}
	
	//Read it if it was
	sprintf( companyStr, "%s", currentDutHeader.GetCompany() );
	sprintf( serialStr, "%s", currentDutHeader.GetSerialNumber() );
	sprintf( pnStr, "%s", currentDutHeader.GetPartNumber() );
	sprintf( bvStr, "%s", currentDutHeader.GetBoardVersion() );
	sprintf( brStr, "%s", currentDutHeader.GetBoardRevision() );
	sprintf( timest, "%s", currentDutHeader.GetTimeStamp() );


	//Display EEPROM data for the operator to verify
	sprintf( compositeStr,
		"EEPROM Data:\n\nLast Written: %s\n\nCompany:\t%s\n\nPart Number:\t%s\n\nSerial Number: %s\n\nVersion: %s    Revision: %s \n\n Is The EEPROM Data Correct?",timest,companyStr,pnStr,serialStr,bvStr,brStr);

	res = tester->PromptBox(compositeStr,PB_YESNO);
	
	if (res == PBR_NO)
		{
		TraceMessage("!!!!!!!!!! EEProm Data Incorrect !!!!!!!!!!");
		TraceMessage("Test Aborted!");
		WriteByteToAddress(0x000fffff,0x00);
		return;
		}
	else
		sprintf(compositeStr,"-> -> -> -> %s SN:%s EEProm Data Correct <- <- <- <-",pnStr,serialStr);
		TraceMessage(compositeStr);
}
*/
extern "C" TESTAPP_API void FlashTest()
{
	STISTATUS WriteDutFlashPage( UINT chip, UINT page, unsigned char* pageData );
	STISTATUS ReadDutFlashPage( UINT chip, UINT page, unsigned char* pageData );

	unsigned char	pageData[128],
					TestByte[] = {0, 0xAA, 0x55, 0xFF};

	for ( unsigned int b = 0;  b < sizeof(TestByte)/sizeof(TestByte[0]);  b++ )
	{
		memset( pageData, TestByte[b], sizeof(pageData) );

		for ( unsigned int chip = 0;  chip < 4;  chip++ )
		{
			for ( unsigned int page = 0;  page < 1024;  page++ )
			{
				STISTATUS sts = WriteDutFlashPage( chip, page, pageData );
				if ( sts != STISTATUS_OK )
				{
					int bp = 1;
				}
			}
		}
	}

	int bp = 1;
}
/*
extern "C" TESTAPP_API void File2Flash()
{
	const char *fname = tester->GetParmString("Filename");
    char compositeStr[512];

    sprintf(compositeStr,"s:\\VectorCalibrationfiles\\Mfgdata\\FusionCx\\Zfiles Serial Number %s\\%s",SNString,BrdType);

    VectorZData calData[801];

    ReadVectorZFile(compositeStr, 801, calData);
		
    WriteVectorZFlash(DeviceNumber, startingPage, 801, calData);
	
	sprintf(compositeStr,"%s RFCAL Data Loaded",BrdType);
	TraceMessage(compositeStr);
}
*/
extern "C" TESTAPP_API void RunTest() 
// Main Test Program Start
{    
	bool			doubleread = false;
	bool			doubleflag;
	bool			dutPresent = false;
	doubleflag = false;
	char			compositeStr[512];
	char			installStr[512] = "Install RF Diag Base Board:  ";
	char			serialStr[512];
	char			pnStr[512];
	char			bvStr[2];
	char			brStr[2];
	char			timest[20];
	char			companyStr[9];
	StiFlashHeader	currentDutHeader;
	StiFlashHeader	dutHeader;
	int				res;
	CTime			timeStamp;
	doubleflag = false;
	BOOL makeFile;
	makeFile = tester->GetGParmBool("makeFile");
	double measured = 0.0, Vmin= 13.75, Vmax = 14.25, iResult = 0.0, Vforce = 14.0, Vmeas = 28.0;


//Strings used to find what load board is installed
	char			boardStr1[512]   = "974-0209  RFCAL";
	char			boardStr2[512]   = "974-1035  RFCAL";
	char			boardStr3[512]   = "974-0211  RFCAL";
	char			boardStr4[512]   = "974-0212  RFCAL";
	char			boardStr5[512]   = "974-0213  RFCAL";
	char			boardStr6[512]   = "974-0214  RFCAL";
	char			boardStr7[512]   = "974-0215  RFCAL";
	char			boardStr8[512]   = "974-0216  RFCAL";
	char			boardStr9[512]   = "974-0219  ACCAL";
	char			boardStr10[512]  = "974-0223  IntCon";

//Check if the EEPROM was programmed
	STISTATUS status = sba->ReadEEPromHeader  (0,currentDutHeader,INV_EEPROM_DUT_MAIN);
	if (status != STISTATUS_OK)
	{
		sprintf(compositeStr,"EEPROM Data Not Valid!\n\nEEPROM May Not Be Programmed.");
		tester->PromptBox(compositeStr,PB_OK);
		TraceMessage("!!!!!!!!!! EEPROM Data Not Valid !!!!!!!!!!");
		TraceMessage("Test Aborted!");
		WriteByteToAddress(0x000fffff,0x00);
		return;
	}
//Read it if it was
	sprintf(companyStr,"%s",currentDutHeader.GetCompany());
	sprintf(serialStr,"%s",currentDutHeader.GetSerialNumber());
	sprintf(pnStr,"%s",currentDutHeader.GetPartNumber());
	sprintf(bvStr,"%s",currentDutHeader.GetBoardVersion());
	sprintf(brStr,"%s",currentDutHeader.GetBoardRevision());
	sprintf(timest,"%s",currentDutHeader.GetTimeStamp());


//Display EEPROM data for the operator to verify
	sprintf(compositeStr,"EEPROM Data:\n\nLast Written: %s                                       \n\nCompany: %s\n\nPart Number:   %s\n\nSerial Number: %s\n\nVersion: %s    Revision: %s \n\n Is The EEPROM Data Correct?",timest,companyStr,pnStr,serialStr,bvStr,brStr);

	res = tester->PromptBox(compositeStr,PB_YESNO);
	
	if (res == PBR_NO)
		{
		TraceMessage("!!!!!!!!!! EEProm Data Incorrect !!!!!!!!!!");
		TraceMessage("Test Aborted!");
		WriteByteToAddress(0x000fffff,0x00);
		return;
		}
	else
		sprintf(compositeStr,"-> -> -> -> %s SN:%s EEProm Data Correct <- <- <- <-",pnStr,serialStr);
		TraceMessage(compositeStr);


//Find what load board is installed
	while (!dutPresent)
	{
		sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN);			 
//0209
		if (NULL!=strstr(boardStr1,dutHeader.GetPartNumber()))
		{

			if(!strcmp(bvStr,"01"))//Inserting code to check for version 1 noise circuit board
			{
			tester->DLog(0,"Noise28VSupplyBrd"); //Dlog information
			tester->DLog(AUTONUM, "Company Name ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, companyStr);
			tester->DLog(AUTONUM, "Serial Number", 0.0, NOLIMIT, NOLIMIT, U_HEX16, serialStr);
			tester->DLog(AUTONUM, "Part Number  ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, pnStr);
			tester->DLog(AUTONUM, "Board Version", 0.0, NOLIMIT, NOLIMIT, U_HEX16, bvStr);
			tester->DLog(AUTONUM, "Board Revision", 0.0, NOLIMIT, NOLIMIT, U_HEX16, brStr);
			tester->DLog(AUTONUM, "Time Stamp   ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, timest);

				if (!ovi->IsOvi(2))		/* Check for masterVI in slot 2 */
					{
					tester->DLog(AUTONUM, "OVI slot 2", 0.0, 0x2A, 0x2A, U_HEX16, "NOT PRESENT");
					}
				else
					{
					tester->DLog(AUTONUM, "OVI slot 2", 0.0, NOLIMIT, NOLIMIT, U_HEX16, "PRESENT");
					}
					
			ovi->BoardInit(2);    //initialize 
			ovi->SetCBits(2, 1,VI_RELAY_OPEN);	// output to P25
			tester->WaitmSec(4);
			ovi->Connect(2, 1,VI_REMOTE);
			tester->WaitmSec(4);
			ovi->SetVoltage(2, 1, Vforce,200e-3,0); //OVI forcing V clamps setto 200mA
			ovi->GateOn(2,1);
			tester->WaitmSec(4);  //Initially check to see V at P25
			
			FILE *Vsearch;
			Vsearch = fopen ("c:\\ Vsearch.txt", "w+");

// difference search
//{
				ovi->Connect(2, 1,VI_REMOTE);	
				ovi->SetCBits(2, 1,VI_RELAY_CLOSE);	//enable K1 output to ovi CH2 to measure; through divider
				ovi->Connect(2, 2, VI_REMOTE);
				bool Vfound =false;	
			
				double maxStartVoltage = 16.0;
				double minStartVoltage = 13.0;
				int numWithinWindow = 0;
				double maxWin = 14.2;
				double minWin = 13.8;
				double targetValue = 14.0;
				double error;

				//ovi->SetCBits(2, 1,VI_RELAY_CLOSE);	//enable K1 output to ovi CH2 to measure; through divider
				Vforce = minStartVoltage;
			
				while (!Vfound && Vforce < maxStartVoltage )
				{
					ovi->SetVoltage(2, 1, Vforce,100e-3,0); //OVI forcing V clamps setto 100mA
					tester->WaitmSec(4);
					measured = ovi->MeasureVoltage(2,2);
					iResult = ovi->MeasureCurrent (2,1);

					// difference engine
					error = measured - targetValue;
					if (error > 0) Vforce -=0.05;
					else
					if (error < 0) Vforce +=0.05;

					
					if (measured < maxWin && measured > minWin) numWithinWindow++;
					if (numWithinWindow > 10) 
					{	Vfound = true;  // Break out when in window
						break;
					}
					fprintf (Vsearch, "Force Voltage:%e\tMeasure Voltage:%e\tMeasure Current:%e\tError:%e\n", Vforce,measured,iResult,error);
					fflush (Vsearch);
				} 
					
				fclose(Vsearch);
				if (Vfound == true)
				{ // good things
					tester->DLog(AUTONUM, "Relay Closed Test", measured, Vmin, Vmax, U_V, "V read by OVI CH2 Passed");
					tester->DLog(AUTONUM, "Measured input current  ",iResult, -10e-3, 100e-3, U_A, "none");
				}
				else
				{ // bad things
					tester->DLog(AUTONUM, "Relay Closed Test", measured, Vmin, Vmax, U_V, "V read by OVI CH2 Failed");
				}
//}
//////////////////////

				ovi->SetCBits(2, 1,VI_RELAY_OPEN);
				tester->WaitmSec(4);
				sprintf(compositeStr,"Measure P25 voltage with hand held meter\nConnected to cable with 1Kohm load\n Measure between 27.8V and 28.2V?"); 
				res = tester->PromptBox(compositeStr,PB_YESNO);
	
				if (res == PBR_NO) //user says NO
					{
						tester->DLog(AUTONUM, " P25 Voltage Test ",0, Vmin, Vmax,  U_V, "Failed");
						return;
					}
				
					else 
					{
					tester->DLog(AUTONUM, "P25Voltage Test",Vmeas , 27.8, 28.2,  U_V, "28V Check @P25"); //dlog pass P25
					}
					ovi->GateOff(2,1);	//turn off ovi but save it's setup
					tester->WaitmSec(4);
				

			}

/*
///////////////////////////////
//  ramp search		
				ovi->Connect(2, 1,VI_REMOTE);	
				ovi->SetCBits(2, 1,VI_RELAY_CLOSE);	//enable K1 output to ovi CH2 to measure; through divider
				ovi->Connect(2, 2, VI_REMOTE);
				bool HendrixisGreat =false;	
				for (double Vforce=13.0; Vforce<=16.0; Vforce+=0.05)
				{
					ovi->SetCBits(2, 1,VI_RELAY_CLOSE);	//enable K1 output to ovi CH2 to measure; through divider
					ovi->SetVoltage(2, 1, Vforce,100e-3,0); //OVI forcing V clamps setto 100mA
					tester->WaitmSec(4);
					measured = ovi->MeasureVoltage(2,2);
					iResult = ovi->MeasureCurrent (2,1);
					fprintf (jimmy, "Force Voltage:%e\tMeasure Voltage:%e\tMeasure Current:%e\n", Vforce,measured,iResult);
					fflush (jimmy);
					if (measured > 13.80) 
					{	ovi->SetCBits(2, 1,VI_RELAY_OPEN);	//enable K1 output to ovi CH2 to measure; through divider
						HendrixisGreat = true;
						break;
					}
				}
				fclose(jimmy);
*/
/////////////////////////////
			
			dutPresent = true;
			LedSwitch();
			TraceMessage("-> -> -> -> Flash ID And Memory Test <- <- <- <-");
			res = IDMem();
			if (res)
			{
				TraceMessage("!!!!!!!!!! Flash ID Or Memory Test Failed !!!!!!!!!!");
				TraceMessage("Further Tests Will Be Aborted");
				WriteByteToAddress(0x000fffff,0x00);
				return;
			}
			LbDlog(serialStr,"RFSRC","No Data Needed");
			TraceMessage("Test Complete");
			WriteByteToAddress(0x000fffff,0x00);
			return;
		}

		else
//0210
		if (NULL!=strstr(boardStr2,dutHeader.GetPartNumber()))
		{
			dutPresent = true;

			if (makeFile == TRUE)
			{
				sprintf(compositeStr,"RFMSP_12_Flash.txt");
				ReadFlash(serialStr,compositeStr,0,1,455);
				sprintf(compositeStr,"RFMSP_34_Flash.txt");
				ReadFlash(serialStr,compositeStr,1,1,455);
				sprintf(compositeStr,"RFMSP_56_Flash.txt");
				ReadFlash(serialStr,compositeStr,2,1,455);
				sprintf(compositeStr,"RFMSP_78_Flash.txt");
				ReadFlash(serialStr,compositeStr,3,1,455);
				sprintf(compositeStr,"RFMSP_910_Flash.txt");
				ReadFlash(serialStr,compositeStr,0,513,967);
				sprintf(compositeStr,"RFMSP_1112_Flash.txt");
				ReadFlash(serialStr,compositeStr,1,513,967);
				sprintf(compositeStr,"RFMSP_1314_Flash.txt");
				ReadFlash(serialStr,compositeStr,2,513,967);
				sprintf(compositeStr,"RFMSP_1516_Flash.txt");
				ReadFlash(serialStr,compositeStr,3,513,967);
				TraceMessage("Files Created From Flash.");
				return;
			}

			TraceMessage("-> -> -> -> Flash ID And Memory Test <- <- <- <-");
			FlashTest();
			res = IDMem();
			if (res)
			{
				TraceMessage("!!!!!!!!!! Flash ID Or Memory Test Failed !!!!!!!!!!");
				TraceMessage("Further Tests Will Be Aborted");
				WriteByteToAddress(0x000fffff,0x00);
				return;
			}
			TraceMessage("-> -> -> -> RFCAL Data Load <- <- <- <-");
			sprintf(compositeStr,"RFMSP_12.txt");
			WriteFileHeader(serialStr,compositeStr,0,455);
			LoadFlash(serialStr,compositeStr,0,1);
			sprintf(compositeStr,"RFMSP_34.txt");
			WriteFileHeader(serialStr,compositeStr,1,455);
			LoadFlash(serialStr,compositeStr,1,1);
			sprintf(compositeStr,"RFMSP_56.txt");
			WriteFileHeader(serialStr,compositeStr,2,455);
			LoadFlash(serialStr,compositeStr,2,1);
			sprintf(compositeStr,"RFMSP_78.txt");
			WriteFileHeader(serialStr,compositeStr,3,455);
			LoadFlash(serialStr,compositeStr,3,1);
			sprintf(compositeStr,"RFMSP_910.txt");
			WriteFileHeader(serialStr,compositeStr,0,967);
			LoadFlash(serialStr,compositeStr,0,513);
			sprintf(compositeStr,"RFMSP_1112.txt");
			WriteFileHeader(serialStr,compositeStr,1,967);
			LoadFlash(serialStr,compositeStr,1,513);
			sprintf(compositeStr,"RFMSP_1314.txt");
			WriteFileHeader(serialStr,compositeStr,2,967);
			LoadFlash(serialStr,compositeStr,2,513);
			sprintf(compositeStr,"RFMSP_1516.txt");
			WriteFileHeader(serialStr,compositeStr,3,967);
			LoadFlash(serialStr,compositeStr,3,513);
			LbDlog(serialStr,"RFMSP","Data Loaded");
			TraceMessage("Test Complete");
			WriteByteToAddress(0x000fffff,0x00);
			return;
		}

		else
//0211
		if (NULL!=strstr(boardStr3,dutHeader.GetPartNumber()))
		{
			dutPresent = true;
			TraceMessage("-> -> -> -> Flash ID And Memory Test <- <- <- <-");
			res = IDMem();
			if (res)
			{
				TraceMessage("!!!!!!!!!! Flash ID Or Memory Test Failed !!!!!!!!!!");
				TraceMessage("Further Tests Will Be Aborted");
				WriteByteToAddress(0x000fffff,0x00);
				return;
			}
			LbDlog(serialStr,"RFMSS","No Data Needed");
			TraceMessage("Test Complete");
			WriteByteToAddress(0x000fffff,0x00);
			return;
		}
//0212
		else

		if (NULL!=strstr(boardStr4,dutHeader.GetPartNumber()))
		{
			dutPresent = true;
			TraceMessage("-> -> -> -> Flash ID And Memory Test <- <- <- <-");
			res = IDMem();
			if (res)
			{
				TraceMessage("!!!!!!!!!! Flash ID Or Memory Test Failed !!!!!!!!!!");
				TraceMessage("Further Tests Will Be Aborted");
				WriteByteToAddress(0x000fffff,0x00);
				return;
			}
			LbDlog(serialStr,"RFMSC","No Data Needed");
			TraceMessage("Test Complete");
			WriteByteToAddress(0x000fffff,0x00);
			return;
		}
//0213
		else

		if (NULL!=strstr(boardStr5,dutHeader.GetPartNumber()))
		{
			dutPresent = true;

			if (makeFile == TRUE)
			{
				sprintf(compositeStr,"RFSTD_A_14_Flash.txt");
				ReadFlash(serialStr,compositeStr,0,1,455);
				sprintf(compositeStr,"RFSTD_A_58_Flash.txt");
				ReadFlash(serialStr,compositeStr,1,1,455);
				sprintf(compositeStr,"RFSTD_A_912_Flash.txt");
				ReadFlash(serialStr,compositeStr,2,1,455);
				sprintf(compositeStr,"RFSTD_A_1316_Flash.txt");
				ReadFlash(serialStr,compositeStr,3,1,455);
				TraceMessage("Files Created From Flash.");
				return;
			}

			TraceMessage("-> -> -> -> Flash ID And Memory Test <- <- <- <-");
			res = IDMem();
			if (res)
			{
				TraceMessage("!!!!!!!!!! Flash ID Or Memory Test Failed !!!!!!!!!!");
				TraceMessage("Further Tests Will Be Aborted");
				WriteByteToAddress(0x000fffff,0x00);
				return;
			}
			TraceMessage("-> -> -> -> RFCAL Data Load <- <- <- <-");
			sprintf(compositeStr,"RFSTD_A_14.txt");
			WriteFileHeader(serialStr,compositeStr,0,455);
			LoadFlash(serialStr,compositeStr,0,1);
			sprintf(compositeStr,"RFSTD_A_58.txt");
			WriteFileHeader(serialStr,compositeStr,1,455);
			LoadFlash(serialStr,compositeStr,1,1);
			sprintf(compositeStr,"RFSTD_A_912.txt");
			WriteFileHeader(serialStr,compositeStr,2,455);
			LoadFlash(serialStr,compositeStr,2,1);
			sprintf(compositeStr,"RFSTD_A_1316.txt");
			WriteFileHeader(serialStr,compositeStr,3,455);
			LoadFlash(serialStr,compositeStr,3,1);
			LbDlog(serialStr,"RFSTD_A","Data Loaded");
			TraceMessage("Test Complete");
			WriteByteToAddress(0x000fffff,0x00);
			return;
		}

		else
//0214
		if (NULL!=strstr(boardStr6,dutHeader.GetPartNumber()))
		{
			dutPresent = true;
			
			if (makeFile == TRUE)
			{
				sprintf(compositeStr,"RFSTD_B_14_Flash.txt");
				ReadFlash(serialStr,compositeStr,0,1,455);
				sprintf(compositeStr,"RFSTD_B_58_Flash.txt");
				ReadFlash(serialStr,compositeStr,1,1,455);
				sprintf(compositeStr,"RFSTD_B_912_Flash.txt");
				ReadFlash(serialStr,compositeStr,2,1,455);
				sprintf(compositeStr,"RFSTD_B_1316_Flash.txt");
				ReadFlash(serialStr,compositeStr,3,1,455);
				TraceMessage("Files Created From Flash.");
				return;
			}

			TraceMessage("-> -> -> -> Flash ID And Memory Test <- <- <- <-");
			res = IDMem();
			if (res)
			{
				TraceMessage("!!!!!!!!!! Flash ID Or Memory Test Failed !!!!!!!!!!");
				TraceMessage("Further Tests Will Be Aborted");
				WriteByteToAddress(0x000fffff,0x00);
				return;
			}
			TraceMessage("-> -> -> -> RFCAL Data Load <- <- <- <-");
			sprintf(compositeStr,"RFSTD_B_14.txt");
			WriteFileHeader(serialStr,compositeStr,0,455);
			LoadFlash(serialStr,compositeStr,0,1);
			sprintf(compositeStr,"RFSTD_B_58.txt");
			WriteFileHeader(serialStr,compositeStr,1,455);
			LoadFlash(serialStr,compositeStr,1,1);
			sprintf(compositeStr,"RFSTD_B_912.txt");
			WriteFileHeader(serialStr,compositeStr,2,455);
			LoadFlash(serialStr,compositeStr,2,1);
			sprintf(compositeStr,"RFSTD_B_1316.txt");
			WriteFileHeader(serialStr,compositeStr,3,455);
			LoadFlash(serialStr,compositeStr,3,1);
			LbDlog(serialStr,"RFSTD_B","Data Loaded");
			TraceMessage("Test Complete");
			WriteByteToAddress(0x000fffff,0x00);
			return;
		}

		else
//0215
		if (NULL!=strstr(boardStr7,dutHeader.GetPartNumber()))
		{
			dutPresent = true;

			if (makeFile == TRUE)
			{
				sprintf(compositeStr,"RFSTD_C_14_Flash.txt");
				ReadFlash(serialStr,compositeStr,0,1,455);
				sprintf(compositeStr,"RFSTD_C_58_Flash.txt");
				ReadFlash(serialStr,compositeStr,1,1,455);
				sprintf(compositeStr,"RFSTD_C_912_Flash.txt");
				ReadFlash(serialStr,compositeStr,2,1,455);
				sprintf(compositeStr,"RFSTD_C_1316_Flash.txt");
				ReadFlash(serialStr,compositeStr,3,1,455);
				TraceMessage("Files Created From Flash.");
				return;
			}

			TraceMessage("-> -> -> -> Flash ID And Memory Test <- <- <- <-");
			res = IDMem();
			if (res)
			{
				TraceMessage("!!!!!!!!!! Flash ID Or Memory Test Failed !!!!!!!!!!");
				TraceMessage("Further Tests Will Be Aborted");
				WriteByteToAddress(0x000fffff,0x00);
				return;
			}
			TraceMessage("-> -> -> -> RFCAL Data Load <- <- <- <-");
			sprintf(compositeStr,"RFSTD_C_14.txt");
			WriteFileHeader(serialStr,compositeStr,0,455);
			LoadFlash(serialStr,compositeStr,0,1);
			sprintf(compositeStr,"RFSTD_C_58.txt");
			WriteFileHeader(serialStr,compositeStr,1,455);
			LoadFlash(serialStr,compositeStr,1,1);
			sprintf(compositeStr,"RFSTD_C_912.txt");
			WriteFileHeader(serialStr,compositeStr,2,455);
			LoadFlash(serialStr,compositeStr,2,1);
			sprintf(compositeStr,"RFSTD_C_1316.txt");
			WriteFileHeader(serialStr,compositeStr,3,455);
			LoadFlash(serialStr,compositeStr,3,1);
			LbDlog(serialStr,"RFSTD_C","Data Loaded");
			TraceMessage("Test Complete");
			WriteByteToAddress(0x000fffff,0x00);
			return;
		}

		else
//0216
		if (NULL!=strstr(boardStr8,dutHeader.GetPartNumber()))
		{
			dutPresent = true;

			if (makeFile == TRUE)
			{
				sprintf(compositeStr,"RFSTD_D_14_Flash.txt");
				ReadFlash(serialStr,compositeStr,0,1,455);
				sprintf(compositeStr,"RFSTD_D_58_Flash.txt");
				ReadFlash(serialStr,compositeStr,1,1,455);
				sprintf(compositeStr,"RFSTD_D_912_Flash.txt");
				ReadFlash(serialStr,compositeStr,2,1,455);
				sprintf(compositeStr,"RFSTD_D_1316_Flash.txt");
				ReadFlash(serialStr,compositeStr,3,1,455);
				TraceMessage("Files Created From Flash.");
				return;
			}

			TraceMessage("-> -> -> -> Flash ID And Memory Test <- <- <- <-");
			res = IDMem();
			if (res)
			{
				TraceMessage("!!!!!!!!!! Flash ID Or Memory Test Failed !!!!!!!!!!");
				TraceMessage("Further Tests Will Be Aborted");
				WriteByteToAddress(0x000fffff,0x00);
				return;
			}
			TraceMessage("-> -> -> -> RFCAL Data Load <- <- <- <-");
			sprintf(compositeStr,"RFSTD_D_14.txt");
			WriteFileHeader(serialStr,compositeStr,0,455);
			LoadFlash(serialStr,compositeStr,0,1);
			sprintf(compositeStr,"RFSTD_D_58.txt");
			WriteFileHeader(serialStr,compositeStr,1,455);
			LoadFlash(serialStr,compositeStr,1,1);
			sprintf(compositeStr,"RFSTD_D_912.txt");
			WriteFileHeader(serialStr,compositeStr,2,455);
			LoadFlash(serialStr,compositeStr,2,1);
			sprintf(compositeStr,"RFSTD_D_1316.txt");
			WriteFileHeader(serialStr,compositeStr,3,455);
			LoadFlash(serialStr,compositeStr,3,1);
			LbDlog(serialStr,"RFSTD_D","Data Loaded");
			TraceMessage("Test Complete");
			WriteByteToAddress(0x000fffff,0x00);
			
			return;
		}

		else
//0219
		if (NULL!=strstr(boardStr9,dutHeader.GetPartNumber()))
		{
			dutPresent = true;
			AcCal();
			LbDlog(serialStr,"AcCal","No Data Needed");
			TraceMessage("Test Complete");
			WriteByteToAddress(0x000fffff,0x00);
			return;
		}

		else
//0223
		if (NULL!=strstr(boardStr10,dutHeader.GetPartNumber()))
		{
			dutPresent = true;
			STISTATUS status = sba->ReadEEPromHeader  (0,currentDutHeader,INV_EEPROM_DUT_AUX);
			if (status != STISTATUS_OK)
			{
				sprintf(compositeStr,"EEPROM Data Not Valid!\n\nAUX EEPROM May Not Be Programmed.");
				tester->PromptBox(compositeStr,PB_OK);
				TraceMessage("!!!!!!!!!! AUX EEPROM Data Not Valid !!!!!!!!!!");
				TraceMessage("Test Aborted!");
				WriteByteToAddress(0x000fffff,0x00);
				return;
			}
		//Read it if it was
			sprintf(companyStr,"%s",currentDutHeader.GetCompany());
			sprintf(serialStr,"%s",currentDutHeader.GetSerialNumber());
			sprintf(pnStr,"%s",currentDutHeader.GetPartNumber());
			sprintf(bvStr,"%s",currentDutHeader.GetBoardVersion());
			sprintf(brStr,"%s",currentDutHeader.GetBoardRevision());
			sprintf(timest,"%s",currentDutHeader.GetTimeStamp());


		//Display EEPROM data for the operator to verify
			sprintf(compositeStr,"AUX EEPROM Data:\n\nLast Written: %s                                       \n\nCompany: %s\n\nPart Number:   %s\n\nSerial Number: %s\n\nVersion: %s    Revision: %s \n\n Is The AUX EEPROM Data Correct?",timest,companyStr,pnStr,serialStr,bvStr,brStr);

			res = tester->PromptBox(compositeStr,PB_YESNO);
			
			if (res == PBR_NO)
				{
				TraceMessage("!!!!!!!!!! AUX EEProm Data Incorrect !!!!!!!!!!");
				TraceMessage("Test Aborted!");
				WriteByteToAddress(0x000fffff,0x00);
				return;
				}
			else
			{
				sprintf(compositeStr,"-> -> -> -> %s SN:%s AUX EEProm Data Correct <- <- <- <-",pnStr,serialStr);
				TraceMessage(compositeStr);
			}
			sprintf(compositeStr,"Interconnect LoadBoard 974-0223\nIs to be tested using DutSiteChecker\nunder Maintenance Programs");
			tester->PromptBox(compositeStr,PB_OK);

			TraceMessage("Test Complete");
			return;
		}

		else
//Unknown Board
			sprintf(compositeStr,"%s Is An Unknown Load Board.\n\nPlease Check The Part Number In The EEPROM.",pnStr);
			TraceMessage(compositeStr);
			tester->PromptBox(compositeStr,PB_OK);
			WriteByteToAddress(0x000fffff,0x00);
			return;
	}
}
			

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}


void SetAddress(unsigned int address)
{
	unsigned short aReg0, aReg1, aReg2;

	// lsword [7:0] 
	aReg0 =  address & 0x00ff;
	// middle word [15:8]
	aReg1 = (address>>8) & 0x00ff;
	// ms word [19:16]
	aReg2 = (address>>16) & 0x000f;

	// Set a value on the address bus
	// Lower 8 Address Bits Loaded into DUT Reg 0
	sba->WriteDutBusRegister(0, aReg0);

	// Middle 8 Address Bits Loaded into DUT Reg 1
	sba->WriteDutBusRegister(1, aReg1);

	// Upper 4 Address Bits Loaded into DUT Reg 2
	sba->WriteDutBusRegister(2, aReg2);
	
	// latch the address to the device(s?)
	sba->WriteDutBusRegister(3, 0x00);

}


void WriteByteToAddress(unsigned int address, unsigned char byte)
{

	// set the address for this write 
	SetAddress(address);

	// first bus write cycle
	sba->WriteDutBusRegister(8,(unsigned short) byte);

}


void WriteSubsequentByte(unsigned char byte)
{
	sba->WriteDutBusRegister(8,(STEPREG) byte);
}


//Test Relays on the -0219- board
void AcCal()
{
	int res;

	sba->WriteDutBusRegister(1, 0x00);
		
	res = tester->PromptBox("Measure\nSW2-1 To J1-C17\nSW2-1 To GND\nSW2-1 To J7-1\nGND To J1-A17\n\nAre All Relays Open?",PB_YESNO);
			
	if (res == PBR_NO)
	{
		TraceMessage("!!!!!!!!!! All Relays Open Test Failed !!!!!!!!!!");
		tester->SetFailed();
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			tester->DLog(AUTONUM,"All Relays Open Test");
			TraceMessage("Test Aborted!");
			return;
		}
	}
	else
	{
		TraceMessage("All Relays Open Test Passed");
		tester->DLog(AUTONUM,"All Relays Open Test"); 
	}

	sba->WriteDutBusRegister(1, 0x01);
		
	res = tester->PromptBox("Measure\nSW2-1 To J1-C17\nRelay K1\n\nDoes K1 Measure <1.5 Ohm?",PB_YESNO);
	if (res == PBR_NO)
	{
		TraceMessage("!!!!!!!!!! K1 Relay Closed Test Failed !!!!!!!!!!");
		tester->SetFailed();
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			TraceMessage("Test Aborted!");
			return;
		}
	}
	else
	{
		TraceMessage("K1 Relay Closed Test Passed");
		tester->DLog(AUTONUM,"K1 Relay Closed Test");
	}
	
	sba->WriteDutBusRegister(1, 0x02);
		
	res = tester->PromptBox("Measure\nSW2-1 To GND\nRelay K2\n\nDoes K2 Measure <1.5 Ohm?",PB_YESNO);
			
	if (res == PBR_NO)
	{
		TraceMessage("!!!!!!!!!! K2 Relay Closed Test Failed !!!!!!!!!!");
		tester->SetFailed();
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			TraceMessage("Test Aborted!");
			return;
		}
	}
	else
	{
		TraceMessage("K2 Relay Closed Test Passed");
	    tester->DLog(AUTONUM,"K2 Relay Closed Test");
	}

	sba->WriteDutBusRegister(1, 0x08);
		
	res = tester->PromptBox("Measure\nSW2-1 To J7-1\nRelay K4\n\nDoes K4 Measure 453 Ohm?",PB_YESNO);
		
	if (res == PBR_NO)
	{
		TraceMessage("!!!!!!!!!! K4 Relay Closed Test Failed !!!!!!!!!!");
		tester->SetFailed();
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			TraceMessage("Test Aborted!");
			return;
		}
	}
	else
	{
		TraceMessage("K4 Relay Closed Test Passed");
	    tester->DLog(AUTONUM,"K4 Relay Closed Test");
	}
	    
 	 sba->WriteDutBusRegister(1, 0x04);
		
	res = tester->PromptBox("Measure\nGND To J1-A17\nRelay K3\n\nDoes K3 Measure <1.5 Ohm?",PB_YESNO);
			
	if (res == PBR_NO)
	{
		TraceMessage("!!!!!!!!!! K3 Relay Closed Test Failed !!!!!!!!!!");
		tester->SetFailed();
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			TraceMessage("Test Aborted!");
			return;
		}
	}
	else
	{
		TraceMessage("K3 Relay Closed Test Passed");
	    tester->DLog(AUTONUM,"K3 Relay Closed Test");
	}

 	sba->WriteDutBusRegister(1, 0x00);
	return;

}


//Test the Leds and switch on the -209- board
void LedSwitch()
{
int res;
bool Go;
unsigned short data;

	//Check that all LEDs work properly
	SetAddress(0x0000);		

	// To turn ON all LED's the following 2 statements could be used
	// 1. SetAddress - Sets the 20 bit address, 
	// SetAddress(0x000fffff); // All Address LED's go ON
	// 2. WriteDutBusRegister 3 only pokes out the data at the above address
	// sba->WriteDutBusRegister(3, 0xff); //All Data LED's go ON 
	// Or the following single statement could be used. The WriteByteToAddress
	// value (0x000ffffe) is one less than the maximum address because when the
	// data (0xff) is written the address counter automatically incriments.

//Turn on all leds
	WriteByteToAddress(0x000ffffe,0xff);		
	Wait(1); // Wait for next switch depression

	res = tester->PromptBox("Are All Leds On?",PB_YESNO);
	if (res == PBR_NO)
	{
		TraceMessage("!!!!!!!!!! All Leds On Test Failed !!!!!!!!!!");
		WriteByteToAddress(0x000fffff,0x00);
		tester->DLog(AUTONUM, "LED On Test", 0.0, 0x2A, 0x2A, U_HEX16, "Failed");

	}
	else{
		TraceMessage("All Leds On Test Passed");
		tester->DLog(AUTONUM, "LED On Test", 0.0, NOLIMIT, NOLIMIT, U_HEX16, "Passed");
	}
//Turn off all leds
	WriteByteToAddress(0x000fffff,0x00);		
	Wait(1); // Wait for next switch depression

	res = tester->PromptBox("Are All Leds Off?",PB_YESNO);
	if (res == PBR_NO)
	{
		TraceMessage("!!!!!!!!!! All Leds Off Test Failed !!!!!!!!!!");
		WriteByteToAddress(0x000fffff,0x00);
		tester->DLog(AUTONUM, "LED Off Test", 0.0, 0x2A, 0x2A, U_HEX16, "Failed");
		
	}
	else{
		TraceMessage("All Leds Off Test Passed");
		tester->DLog(AUTONUM, "LED Off Test", 0.0, NOLIMIT, NOLIMIT, U_HEX16, "Passed");
	}

//Switch test
	tester->PromptBox("The Switch Option Will Now Be Checked.\n\nClick Ok And Press Switch SW1.\n\n If The Switch Is Not Installed Short The Bottom Two Pads Of SW1.  ",PB_OK);
	data = 0;
	Go = true;

	while (Go) 
	{
		for (int i = 0; i < 1000; i++) 		
		{		
			sba->ReadDutBusRegister(3,&data,TRUE);
			data = data & 0x0080;
			if (data != 0x80)
			Wait(.007);
			else
			{
				Go = false;
				TraceMessage("Switch Option Test Passed");
				break;
			}
		}
		if (Go) 
		res = tester->PromptBox("Switch Was Not Seen.\n\n Do You Want To Run Test Again?",PB_YESNO);
		if (res == PBR_NO)
			{
			Go = false;
			TraceMessage("!!!!!!!!!! Switch Option Test Failed !!!!!!!!!!");
			WriteByteToAddress(0x000fffff,0x00);
				break;
			}
	}
	return;
}


//Test Flash ID and Memory all boards except -0219-
int IDMem()
{

int	TstData, res;
unsigned int index;
unsigned int flash;
char outStr[80];
char tstStr[80];
bool doubleread = false;
char compositeStr[512];
unsigned short data, first, second;
int Status = 0;
//Flash ID and memory test
	//tester->PromptBox("The Flash ID Will Now Be Checked\nAnd The Flash Memory Will Be Tested.\n\nThe RFCAL DATA Will Also Be Loaded Into Flash Memory.",PB_OK);

	//FLASH ID and Page Write/Read for all four chips
	first = 0;
	second = 0;
	
	for (flash=0;flash<4;flash++)
		{
		for (int i = 0; i < 4; i++)
			{
			if (i == 0)
				TstData = 0x00;
			if (i == 1)
				TstData = 0x55;
			if (i == 2)
				TstData = 0xaa;
			if (i == 3)
				TstData = 0xff;

			// Software ID entry code.
			WriteByteToAddress((flash<<17)|0x5555,0xAA);
			WriteByteToAddress((flash<<17)|0x2AAA,0x55);
			WriteByteToAddress((flash<<17)|0x5555,0x90);

			// Set a value on the address bus
			// Lower 8 Address Bits Loaded into DUT Reg 0
			SetAddress((flash<<17)|0x0000);

			// For some reason, we need this PRIMER read...???
			// Primer is needed to flush out first value in the pipeline.
			// sba->ReadDutBusRegister(8,&first, doubleread);
			// sprintf(outStr,"Rubbish?  %x",first);
			// TraceMessage(outStr);

			// now read out the two ID bytes
			sba->ReadDutBusRegister(8,&first, TRUE);
			sba->ReadDutBusRegister(8,&second, doubleread);
		
			int id = (first <<4 )+ second;

			// set FLASH mode normal
			WriteByteToAddress((flash<<17)|0x5555,0xAA);
			WriteByteToAddress((flash<<17)|0x2AAA,0x55);
			WriteByteToAddress((flash<<17)|0x5555,0xF0);

			sprintf(outStr,"FLASH Device %d ID = %x%x",flash+1,first,second);
		
			sprintf(tstStr,"ID = bf7");

			if (id != 0xbf7)
				{
				sprintf(compositeStr,"!!!!!!!!!! Flash ID Test Failed !!!!!!!!!! %s Should Be %s   ",outStr,tstStr);
				TraceMessage(compositeStr);
				tester->PromptBox(compositeStr,PB_OK);
				res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
				if (res == PBR_YES)
					{
					TraceMessage("Flash ID And Memory Test Aborted!");
					WriteByteToAddress(0x000fffff,0x00);
					Status = 1;
					return(Status);
					}
				}
				else
					sprintf(compositeStr,"FLASH Device %d ID = bf7  Passed",flash+1);
				if (i == 0)
					TraceMessage(compositeStr);

			sprintf(compositeStr,"Reading Data 0x%0x",TstData);
			TraceMessage(compositeStr);

			// Write a page to THIS flash Device
			// software data protect enable, write page
			WriteByteToAddress((flash<<17)|0x5555,0xAA);
			WriteByteToAddress((flash<<17)|0x2AAA,0x55);
			WriteByteToAddress((flash<<17)|0x5555,0xA0);
		
			// write to first address in this flash device
			SetAddress((flash<<17)|0x0000);		
			for (index=0;index<128;index++)
				WriteSubsequentByte(TstData); //(index<<flash));

			// let the page write operation happen
			// THIS SHOULD REALLY BE A TEST FOR TOGGLE BIT!
			Sleep(1000);

			// reset address t
			// first byte in page of this flash device
			SetAddress((flash<<17)|0x0000);
			sba->ReadDutBusRegister(8,&data,FALSE); // pipeline prime read

			// read out the bytes written above for this flash
			for(index=0;index<128;index++)
				{
				Sleep(100);
				sba->ReadDutBusRegister(8,&data,FALSE);
				//if (index = 128)
				//TstData = 0x3;
				if (data != TstData)
					{
					sprintf(outStr,"Flash Device %d Memory Test Failed. Read 0x%x At Index %d Should Be 0x%x.",flash+1,data,index,TstData);
					TraceMessage(outStr);
					Status = 1;
					}
				}
			}
		sba->ReadDutBusRegister(3,&data,FALSE);
		sba->ReadDutBusRegister(3,&data,FALSE);
		WriteByteToAddress(0x000fffff,0x00);
		}

	return Status;
}


//Load Flash With Cal Data
void LoadFlash(char SNString[20],char BrdType[40],int DeviceNumber, int startingPage)
{
    char compositeStr[512];

	sprintf(compositeStr,"C:/Temp/CalLB/1/%s",BrdType);
//    sprintf(compositeStr,"s:\\VectorCalibrationfiles\\Mfgdata\\FusionCx\\Zfiles Serial Number %s\\%s",SNString,BrdType);

    VectorZData calData[801];

    ReadVectorZFile(compositeStr, 801, calData);
		
    WriteVectorZFlash(DeviceNumber, startingPage, 801, calData);
	
	sprintf(compositeStr,"%s RFCAL Data Loaded",BrdType);
	TraceMessage(compositeStr);
}


void ReadFlash(char SNString[20],char BrdType[40],int DeviceNumber, int startingPage, int HeaderStartingPage)
{
	VectorZData calData[801];
	FILE *OutFile;
	char FullPath[80];
	char compositeStr[2000];
	char flashFileHeader[512]; 
	int i,j;

	RFDutFlashHeader header;

	sprintf(FullPath,"s:\\VectorCalibrationfiles\\Mfgdata\\FusionCx\\Zfiles Serial Number %s\\%s",SNString,BrdType);
	OutFile = fopen(FullPath,"w");

	STISTATUS status = ReadVectorZFlash (DeviceNumber, startingPage, 801, calData);
	if (status != STISTATUS_OK)
	{
		sprintf(compositeStr,"Reed Flash Error");
		tester->PromptBox(compositeStr,PB_OK);
		fclose(OutFile);
		TraceMessage("Test Aborted!");
	}
	else
	{
		TraceMessage("");
		TraceMessage("Flash Header.");
		ReadDutFlashPage(DeviceNumber, 0, (unsigned char*) &header);
		sprintf(compositeStr,"Software Version %d",header.version);
		TraceMessage(compositeStr);
		sprintf(compositeStr,"Number Of Frequencies %d",header.frequencies);
		TraceMessage(compositeStr);
		sprintf(compositeStr,"Data Collection Software Version %d",header.collversion);
		TraceMessage(compositeStr);
		sprintf(compositeStr, "Calibration Location %s",header.calloc);
		TraceMessage(compositeStr);
		TraceMessage("");
		TraceMessage("Flash File Header.");
		for (j = 0; j <= 4; j++)
		{
			ReadFileFlashHeader(DeviceNumber, HeaderStartingPage + j, flashFileHeader);
			fputs(flashFileHeader,OutFile);
			TraceMessage(flashFileHeader);
		}
		

		for(i = 0; i <= 800; i++)
		{
			sprintf(compositeStr,"");
			sprintf(compositeStr,"%10.0lf  %13.5E %13.5E  %13.5E %13.5E  %13.5E %13.5E  %13.5E %13.5E",
				calData[i].frequency,
				calData[i].data[0],
				calData[i].data[1],
				calData[i].data[2],
				calData[i].data[3],
				calData[i].data[4],
				calData[i].data[5],
				calData[i].data[6],
				calData[i].data[7]);

			fputs(compositeStr,OutFile);	
			sprintf(compositeStr,"\n");
			fputs(compositeStr,OutFile);
		}

		fclose(OutFile);
	}
}


void WriteFileHeader(char SNString[20],char BrdType[40],int DeviceNumber, int startingPage)
{
	FILE *OutFile;
	char FullPath[200];
	char compositeStr[128] = "";
	int i;

	sprintf(FullPath,"C:/Temp/CalLB/1/%s",BrdType);
	//sprintf(FullPath,"s:\\VectorCalibrationfiles\\Mfgdata\\FusionCx\\Zfiles Serial Number %s\\%s",SNString,BrdType);
	OutFile = fopen(FullPath,"r");
	
	for (i = 0; i <= 4; i++)
	{
		fgets(compositeStr, 128, OutFile);
		WriteFileFlashHeader(DeviceNumber, startingPage + i, compositeStr);
	}
	
	fclose(OutFile);
}


void LbDlog(char SNString[20],char BrdType[40],char brdnote[50])
{
	FILE *OutFile;
	char FullPath[80];
	char compositeStr[512];

	time_t ltime;
	time( &ltime );

	sprintf(FullPath,"s:\\VectorCalibrationfiles\\Mfgdata\\FusionCx\\LoadBoardDlog.txt");
	OutFile = fopen(FullPath,"a+");
        char tb[32];
	sprintf(compositeStr," %-14s  %-12s  %-16s  %-25s",SNString,BrdType,brdnote,ctime_r( &ltime, tb ));
	fputs(compositeStr,OutFile);

	fclose(OutFile);
}



//Test code can be used to use DLOG instead of TRACELOG
	
	//tester->SetFailed();
	//tester->DLog(AUTONUM,"Switch Option Test");

	//tester->DLog(AUTONUM,"test",data,U_HEX16);

//This test was removed
/*Binary count test
	tester->PromptBox("D0-D7 Will Do A Binary Count Up",PB_OK);
	
	for (index=0;index<256;index++)
	{
		sba->WriteDutBusRegister(8, index);
		Wait(0.05);
	}
		
	Wait(1); // Wait for next switch depression

	res = tester->PromptBox("Did D0-D7 Do A Binary Count Up?",PB_YESNO);
	if (res == PBR_NO)
	{
		TraceMessage("!!!!!!!!!! Binary Count Test Failed !!!!!!!!!!");
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			TraceMessage("Test Aborted!");
			WriteByteToAddress(0x000fffff,0x00);
			return;
		}
	}
	else
		{
		TraceMessage("Binary Count Test Passed");
		// Turn off all LEDs after counter has counted up to 256
		WriteByteToAddress(0x000fffff,0x00);
		}
*/