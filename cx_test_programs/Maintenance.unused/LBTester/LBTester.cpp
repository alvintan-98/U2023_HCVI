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

#include "StdAfx.h"
#include "TestExecApi.h"
#include "VectorZFlash.h"
#include "TesterRf16Lib.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}


extern "C" TESTAPP_API void InitializeTest() 
{	// Executed before RunTest.
	// WatchDog Thread.
}


extern "C" TESTAPP_API CCV_STATE FlashTest()
{
	unsigned char	pageData[128],
					TestByte[] = {0, 0xAA, 0x55, 0xFF};
	char buf[128];

	for ( unsigned int b = 0;  b < sizeof(TestByte)/sizeof(TestByte[0]);  b++ )
	{
		memset( pageData, TestByte[b], sizeof(pageData) );

		for ( unsigned int chip = 0;  chip < 4;  chip++ )
		{
			tester->DLogTestMessage(1, "Writing chip %d with 0x%02Xs...", chip, TestByte[b] );

			for ( unsigned int page = 0;  page < 1024;  page++ )
			{
				if ( !WriteDutFlashPage(chip, page, pageData) )
				{
					sprintf( buf, "Writing chip %d, page %d with 0x%02Xs", chip, page, TestByte[b] );
					tester->DLogFailMessage(0,0, AUTONUM, buf, "Skipping the rest of the test");
					return CCV_FAILED;
				}
			}
		}
	}
	return CCV_PASSED;
}


string ConstructFilename( const string &SN, const string &BrdType )
{
	string Fname = tester->GetGParmString("PathPrefix");
	Fname.append( SN );
	Fname.append( "/" );
	Fname.append( BrdType );
	return Fname;
}


const unsigned int NumFreqs = 801;

void Flash2File( const string &Fname, int DeviceNumber, int startingPage, int HeaderStartingPage )
{
	VectorZData calData[NumFreqs];
	FILE *pF = fopen( Fname.c_str(), "w" );

	if ( !pF )
		return;

	bool sts = ReadVectorZFlash( DeviceNumber, startingPage, NumFreqs, calData );

	if ( sts )
	{
		RFDutFlashHeader header;
		unsigned int i;
		char buf[512];

		TraceMessage( "" );
		TraceMessage( "Flash Header:" );
		ReadDutFlashPage( DeviceNumber, 0, header.DataRaw );
		sprintf( buf, "Software Version %d", header.DataStruct.version );
		TraceMessage( buf );
		sprintf( buf, "Number Of Frequencies %d", header.DataStruct.frequencies );
		TraceMessage( buf );
		sprintf( buf, "Data Collection Software Version %d", header.DataStruct.collversion );
		TraceMessage( buf );
		sprintf( buf, "Calibration Location %s", header.DataStruct.calloc );
		TraceMessage( buf );
		TraceMessage( "" );
		TraceMessage( "Flash File Header:" );

		for ( i = 0;  i <= 4;  i++ )
		{
			ReadDutFlashPage( DeviceNumber, HeaderStartingPage + i, (unsigned char*)buf );
			fputs( buf, pF );
			TraceMessage( buf );
		}
		
		for( i = 0;  i <= 800; i++ )
		{
			sprintf( buf, "%10.0lf\t%13.5E %13.5E\t%13.5E %13.5E\t%13.5E %13.5E\t%13.5E %13.5E\n",
				calData[i].frequency,
				calData[i].data[0],
				calData[i].data[1],
				calData[i].data[2],
				calData[i].data[3],
				calData[i].data[4],
				calData[i].data[5],
				calData[i].data[6],
				calData[i].data[7]);

			fputs( buf, pF );
		}
	}
	else
		TraceMessage( "Flash read error. Test aborted." );

	fclose( pF );
}


void File2Flash( const string &Fname, int DeviceNumber, int startingPage )
{
	string msg( "Loading file \"" );
	msg.append( Fname );
	msg.append( "\" into loadboard flash..." );
	TraceMessage( msg.c_str() );

	VectorZData calData[NumFreqs];
	unsigned int ReadVectorZFile( const char *filename, unsigned int numFreqs, VectorZData *VectorZCal );
	unsigned int NumFreqActual = ReadVectorZFile( Fname.c_str(), NumFreqs, calData );

	if ( NumFreqActual == NumFreqs )
	{
		WriteVectorZFlash( DeviceNumber, startingPage, NumFreqs, calData );
		TraceMessage( "Done." );
	} else
		TraceMessage( "Unrecognized file format." );
}


void WriteFileHeader( const string &Fname, unsigned int ChipNumber, unsigned int StartPage )
{
	FILE *pF = fopen( Fname.c_str(), "rt" );

	if ( pF )
	{
		const unsigned int buf_sz = 2048;
		char buf[buf_sz];

		for ( unsigned int i = 0;  i <= 4;  i++ )
		{
			fgets( buf, buf_sz-1, pF );
			WriteDutFlashPage( ChipNumber, StartPage + i, (unsigned char*)buf );
		}

		fclose( pF );
	}
}


void ProcessLB( const string &prefix, const string &SN, unsigned int PortsPerChip )
{
	const unsigned int buf_sz = 512;
	char buf[buf_sz];

	if ( tester->GetGParmBool("makeFile") )
	{
		for ( unsigned int port = 0;  port < RF16_ALL_PORTS;  port += PortsPerChip )
		{
			unsigned int	chip = (port/PortsPerChip)%4,
							page = 1 + 512*(port > 7)*(PortsPerChip == 2);

			sprintf( buf, "%s_%d%d_flash.txt", prefix.c_str(), port+1, port+PortsPerChip );
			string Fname = ConstructFilename( SN, buf );
			Flash2File( Fname, chip, page, page + 454 );
		}
		TraceMessage("Files Created From Flash.");
	} else
	{
		for ( unsigned int port = 0;  port < RF16_ALL_PORTS;  port += PortsPerChip )
		{
			unsigned int	chip = (port/PortsPerChip)%4,
							page = 1 + 512*(port > 7)*(PortsPerChip == 2);

			sprintf( buf, "%s_%d%d.txt", prefix.c_str(), port+1, port+PortsPerChip );
			string Fname = ConstructFilename( SN, buf );
			WriteFileHeader( Fname, chip, page + 454 );
			File2Flash( Fname, chip, page );
		}
	}
}


//Test the LEDs and switch on the RFSRC board
CCV_STATE LEDnSwitchTest()
{
	CTesterRf16Lib tst;
	//Check that all LEDs work properly
	tst.ForcePortLEDs( 0xff, 0xff );
	tst.ForceStateLED( CTesterRf16Lib::bitFail | CTesterRf16Lib::bitPass | CTesterRf16Lib::bitInProgress );

	bool test_pass = (tester->PromptBox("Are all ports and test state LEDs on?", PB_YESNO) != PBR_NO);
	bool testPassed = tester->DLog(AUTONUM, "LED On Test", test_pass, true, true, U_BOOL, "",0,0 );

	//Turn off all leds
	tst.ForcePortLEDs( 0, 0 );
	tst.ForceStateLED( CTesterRf16Lib::AllLEDsOff );

	test_pass = (tester->PromptBox("Are all ports and test state LEDs off?", PB_YESNO) != PBR_NO);
	testPassed &= tester->DLog(AUTONUM, "LED Off Test", test_pass, true, true, U_BOOL, "",0,0 );

	//Switch test
	if ( tester->PromptBox("The loadboard switch will now be tested.\nAnswer \"Yes\" and press switch SW1.\nIf the switch is not installed short its pads on PCB.\nAnswer \"No\" to skip the test.", PB_YESNO) == PBR_YES )
	{
		while ( !(test_pass = tst.WaitForSwitch()) )
		{
			if ( tester->PromptBox("Switch Was Not Seen.\n\n Do You Want To Run Test Again?", PB_YESNO) == PBR_NO )
			{
				break;
			}
		}

		testPassed &= tester->DLog(AUTONUM, "Loadboard SW1 switch Test", test_pass, true, true, U_BOOL, "",0,0 );
	}
	return testPassed ? CCV_PASSED : CCV_FAILED;
}


//Test Relays on the -0219- board
CCV_STATE AcCal()
{
	int res;

	////////////////////////////////////////////////////////

	sba->WriteDutBusRegister(1, 0x00);

	res = tester->PromptBox("Measure\nSW2-1 To J1-C17\nSW2-1 To GND\nSW2-1 To J7-1\nGND To J1-A17\n\nAre All Relays Open?",PB_YESNO);
	bool test_pass = (res != PBR_NO);
	bool passFlag = tester->DLog(AUTONUM, "All Relays Open Test", test_pass, true, true, U_BOOL, "",0,0 );

	if ( !test_pass)
	{
		TraceMessage("!!!!!!!!!! All Relays Open Test Failed !!!!!!!!!!");
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			TraceMessage("Test Aborted!");
			return CCV_ABORTED;
		}
	}

	////////////////////////////////////////////////////////

	sba->WriteDutBusRegister(1, 0x01);

	res = tester->PromptBox("Measure\nSW2-1 To J1-C17\nRelay K1\n\nDoes K1 Measure <1.5 Ohm?",PB_YESNO);
	test_pass = (res != PBR_NO);
	passFlag &= tester->DLog(AUTONUM, "K1 Relay Closed Test", test_pass, true, true, U_BOOL, "",0,0 );

	if ( !test_pass)
	{
		TraceMessage("!!!!!!!!!! K1 Relay Closed Test Failed !!!!!!!!!!");
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			TraceMessage("Test Aborted!");
			return CCV_ABORTED;
		}
	}

	////////////////////////////////////////////////////////

	sba->WriteDutBusRegister(1, 0x02);

	res = tester->PromptBox("Measure\nSW2-1 To GND\nRelay K2\n\nDoes K2 Measure <1.5 Ohm?",PB_YESNO);
	test_pass = (res != PBR_NO);
	passFlag &= tester->DLog(AUTONUM, "K2 Relay Closed Test", test_pass, true, true, U_BOOL, "",0,0 );

	if ( !test_pass)
	{
		TraceMessage("!!!!!!!!!! K2 Relay Closed Test Failed !!!!!!!!!!");
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			TraceMessage("Test Aborted!");
			return CCV_ABORTED;
		}
	}

	////////////////////////////////////////////////////////

	sba->WriteDutBusRegister(1, 0x08);

	res = tester->PromptBox("Measure\nSW2-1 To J7-1\nRelay K4\n\nDoes K4 Measure 453 Ohm?",PB_YESNO);
	test_pass = (res != PBR_NO);
	passFlag &= tester->DLog(AUTONUM, "K4 Relay Closed Test", test_pass, true, true, U_BOOL, "",0,0 );

	if (res == PBR_NO)
	{
		TraceMessage("!!!!!!!!!! K4 Relay Closed Test Failed !!!!!!!!!!");
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			TraceMessage("Test Aborted!");
			return CCV_ABORTED;
		}
	}

	////////////////////////////////////////////////////////

	sba->WriteDutBusRegister(1, 0x04);

	res = tester->PromptBox("Measure\nGND To J1-A17\nRelay K3\n\nDoes K3 Measure <1.5 Ohm?",PB_YESNO);
	test_pass = (res != PBR_NO);
	passFlag &= tester->DLog(AUTONUM, "K3 Relay Closed Test", test_pass, true, true, U_BOOL, "",0,0 );

	if (res == PBR_NO)
	{
		TraceMessage("!!!!!!!!!! K3 Relay Closed Test Failed !!!!!!!!!!");
		res = tester->PromptBox("Do You Want To Abort The Rest Of The Tests?",PB_YESNO);
		if (res == PBR_YES)
		{
			TraceMessage("Test Aborted!");
			return CCV_ABORTED;
		}
	}

	////////////////////////////////////////////////////////

	sba->WriteDutBusRegister(1, 0x00);
	return passFlag ? CCV_PASSED : CCV_FAILED;
}


extern "C" TESTAPP_API CCV_STATE RunTest() 
// Main Test Program Start
{
	const unsigned int buf_sz = 512;
	char buf[buf_sz];
	StiFlashHeader dutHeader;

//Strings used to find what load board is installed
	const char	board0209[] = "974-0209",
				board0210[] = "974-0210",
				board0211[] = "974-0211",
				board0212[] = "974-0212",
				board0213[] = "974-0213",
				board0214[] = "974-0214",
				board0215[] = "974-0215",
				board0216[] = "974-0216",
				board1007[] = "974-1007",
				board1034[] = "974-1034",
				board1035[] = "974-1035",
				board1036[] = "974-1036",
				board1037[] = "974-1037",
				board1038[] = "974-1038",
				board1039[] = "974-1039",
				board0219[] = "974-0219",
				board0223[] = "974-0223";

	//Check if the EEPROM was programmed
	STISTATUS status = sba->ReadEEPromHeader( 0, dutHeader, INV_EEPROM_DUT_MAIN );
	if ( status != STISTATUS_OK )
	{
		sprintf( buf, "EEPROM data not valid.\nEEPROM may not be programmed." );
		tester->PromptBox( buf, PB_OK );
		return CCV_FAILED;
	}

	//Display EEPROM data for the operator to verify
	sprintf( buf, "EEPROM Data:\nLast written: %s\nCompany: %s\nPart Number: %s\nSerial Number: %s\nVersion: %s Revision: %s \nIs the EEPROM data correct?",
		dutHeader.GetTimeStamp(), dutHeader.GetCompany(),
		dutHeader.GetPartNumber(), dutHeader.GetSerialNumber(),
		dutHeader.GetBoardVersion(), dutHeader.GetBoardRevision() );

	if ( tester->PromptBox(buf, PB_YESNO) == PBR_NO )
		return CCV_FAILED;

	//Find what load board is installed
	while ( true )
	{
		sba->ReadEEPromHeader( 0, dutHeader, INV_EEPROM_DUT_MAIN );

		if (	strstr(board0209, dutHeader.GetPartNumber())  ||
				strstr(board1034, dutHeader.GetPartNumber()) )
		{	//0209
			bool test_pass = true;
			if( !strcmp(dutHeader.GetBoardRevision(), "01") )
			{
				tester->DLogTestMessage(1, "Noise28VSupplyBrd");
				tester->DLogTestMessage(1, "Company Name    : %s", dutHeader.GetCompany()       );
				tester->DLogTestMessage(1, "Serial Number   : %s", dutHeader.GetSerialNumber()  );
				tester->DLogTestMessage(1, "Part Number     : %s", dutHeader.GetPartNumber()    );
				tester->DLogTestMessage(1, "Board Version   : %s", dutHeader.GetBoardVersion()  );
				tester->DLogTestMessage(1, "Board Revision  : %s", dutHeader.GetBoardRevision() );
				tester->DLogTestMessage(1, "Time Stamp      : %s", dutHeader.GetTimeStamp()     );

				test_pass = ovi->IsOvi(2); 	/* Check for masterVI in slot 2 */
				tester->DLog(AUTONUM, "OVI slot 2", test_pass, true, true, U_BOOL, "Ovi present", 0,0);
					
				double measured = 0.0, Vmin= 13.75, Vmax = 14.25, iResult = 0.0, Vforce = 14.0, Vmeas = 28.0;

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
					test_pass &= tester->DLog(AUTONUM, "Relay Closed Test", measured, Vmin, Vmax, U_V, "V read by OVI CH2 Passed", 0,0);
					test_pass &= tester->DLog(AUTONUM, "Measured input current  ",iResult, -10e-3, 100e-3, U_A, "none", 0,0);
				}
				else {	// bad things
					test_pass &= tester->DLog(AUTONUM, "Relay Closed Test", measured, Vmin, Vmax, U_V, "V read by OVI CH2 Failed", 0,0);
				}

				ovi->SetCBits(2, 1,VI_RELAY_OPEN);
				tester->WaitmSec(4);
				sprintf(buf,"Measure P25 voltage with hand held meter\nConnected to cable with 1Kohm load\n Measure between 27.8V and 28.2V?"); 

				if ( tester->PromptBox(buf,PB_YESNO) == PBR_NO )
				{
					test_pass &= tester->DLog(AUTONUM, "P25 Voltage Test", 0.0,    27.8, 28.2,  U_V, "Failed", 0,0);
					return CCV_FAILED;
				}
				else {
					test_pass &= tester->DLog(AUTONUM, "P25 Voltage Test", Vmeas , 27.8, 28.2,  U_V, "28V Check @P25", 0,0); //dlog pass P25
				}

				ovi->GateOff(2,1);	//turn off ovi but save it's setup
				tester->WaitmSec(4);
			}

			test_pass &= LEDnSwitchTest();
			return test_pass ? CCV_PASSED : CCV_FAILED;
		}
		else if (	strstr(board0210, dutHeader.GetPartNumber())  ||
					strstr(board1035, dutHeader.GetPartNumber()) )
		{	//0210 and 1035
			ProcessLB( "RFMSP", dutHeader.GetSerialNumber(), 2 );
			return CCV_PASSED;
		}
		else if (	strstr(board1007, dutHeader.GetPartNumber())  ||
					strstr(board1039, dutHeader.GetPartNumber()) )
		{	//1007 and 1039
			ProcessLB( "RFMSA", dutHeader.GetSerialNumber(), 2 );
			return CCV_PASSED;
		}
		else if ( strstr(board0211, dutHeader.GetPartNumber()) )
		{	//0211
			return CCV_NOT_RUN;
		}
		else if ( strstr(board0212, dutHeader.GetPartNumber()) )
		{	//0212
			return CCV_NOT_RUN;
		}
		else if (	strstr(board0213, dutHeader.GetPartNumber())  ||
					strstr(board1036, dutHeader.GetPartNumber()) )
		{	//0213 and 1036
			ProcessLB( "RFSTD_A", dutHeader.GetSerialNumber(), 4 );
			return CCV_PASSED;
		}
		else if (	strstr(board0214, dutHeader.GetPartNumber())  ||
					strstr(board1037, dutHeader.GetPartNumber()) )
		{	//0214 and 1037
			ProcessLB( "RFSTD_B", dutHeader.GetSerialNumber(), 4 );
			return CCV_PASSED;
		}
		else if (	strstr(board0215, dutHeader.GetPartNumber())  ||
					strstr(board1038, dutHeader.GetPartNumber()) )
		{	//0215 and 1038
			ProcessLB( "RFSTD_C", dutHeader.GetSerialNumber(), 4 );
			return CCV_PASSED;
		}
		else if ( strstr(board0216, dutHeader.GetPartNumber()) )
		{	//0216
			ProcessLB( "RFSTD_D", dutHeader.GetSerialNumber(), 4 );
			return CCV_PASSED;
		}
		else if ( strstr(board0219, dutHeader.GetPartNumber()) )
		{	//0219
			return AcCal();
		}
		else if ( strstr(board0223, dutHeader.GetPartNumber()) )
		{	//0223
			STISTATUS status = sba->ReadEEPromHeader( 0, dutHeader, INV_EEPROM_DUT_AUX );
			if ( status != STISTATUS_OK )
			{
				sprintf( buf, "EEPROM data not valid.\nAUX EEPROM may not be programmed." );
				tester->PromptBox( buf, PB_OK );
				return CCV_FAILED;
			}

			//Display EEPROM data for the operator to verify
			sprintf( buf, "AUX EEPROM Data:\nLast written: %s\nCompany: %s\nPart Number: %s\nSerial Number: %s\nVersion: %s Revision: %s \nIs the AUX EEPROM data correct?",
				dutHeader.GetTimeStamp(), dutHeader.GetCompany(),
				dutHeader.GetPartNumber(), dutHeader.GetSerialNumber(),
				dutHeader.GetBoardVersion(), dutHeader.GetBoardRevision() );

			if ( tester->PromptBox(buf, PB_YESNO) == PBR_NO )
				return CCV_ABORTED;

			sprintf( buf, "Interconnect loadboard 974-0223\nis to be tested using Maintenance/DutSiteChecker" );
			tester->PromptBox( buf, PB_OK );
			return CCV_PASSED;
		}
		else
		{	//Unknown Board
			sprintf( buf, "%s is an unknown loadboard.\nPlease check the part number in the EEPROM.", dutHeader.GetPartNumber() );
			tester->PromptBox( buf, PB_OK );
			return CCV_FAILED;
		}
	}
	// Can't get here
	return CCV_FAILED;
}


extern "C" TESTAPP_API CCV_STATE EndTest() 
{	// Executed when RunTest ends
	return CCV_PASSED;
}

extern "C" TESTAPP_API void UnLoadTest() 
{	// Executed when this Program is unloaded.
	delete tester;
}
