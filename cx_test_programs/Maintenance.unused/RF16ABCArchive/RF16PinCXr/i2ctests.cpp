// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Rf16PinCXr.h"
#include "Rf16/Rf16IDriver.h"


#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void I2CTests() 
{   //Test Program Start 
    // Start writing your test program here.

	double			temp;
	char			tStr[200];
	int				tnum1;

	const char*		serialNumber;
	const char*		version;
	const char*		revision;
	char			pn[20],comp[20],time[20],idealPN[20];
	char			sn[20], rev[20];
	STISTATUS		sts;
	StiFlashHeader	eeProm,readProm;

	StiRf16Board* board = rf16->GetBoard (MSB_TEST_SLOT);
//	StiRf16Shadow *shadow = board->GetShadowPtr ();

	PowerUp();
	if (abortTest)													// Power up failure
		return;
	tester->WaitmSec(10);

	tnum1 = 100;

	// write/read I2C EEPROM Header

    serialNumber = tester->GetGParmString("Serial Number");			// get I2C Test Parameter from TestScape
	version = tester->GetGParmString("Version");						// get I2C Test Parameter from TestScape
	revision = tester->GetGParmString("Revision");					// get I2C Test Parameter from TestScape

	eeProm.Init();

	//eeProm.SetCompany("STEPTECH");
	eeProm.SetCompany("LTX");			// rer 11/03/06
	eeProm.SetPartNumber("974-0233");
	eeProm.SetBoardVersion(version);
	eeProm.SetSerialNumber(serialNumber);
	eeProm.SetBoardRevision(revision);

	sprintf(idealPN,"974-0233-%s", version);
	
	if (!strcmp(version,"01")|| !strcmp(version,"02") || !strcmp(version,"12") ) //added -12 version rer 7/9/07
	{
		Rf16SetBrickVersion(MSB_TEST_SLOT, 1);
		//shadow->SetBrickVersion  (MSB_TEST_SLOT, 1);
	}
	else
	{
		Rf16SetBrickVersion(MSB_TEST_SLOT, 0);
//		shadow->SetBrickVersion  (MSB_TEST_SLOT, 0);
	}

	CTime now = CTime::GetCurrentTime();
    CString timeString = now.Format("%m-%d-%Y %H:%M:%S");

    eeProm.SetTimeStamp(timeString);

    sts = sba->WriteEEPromHeader  (MSB_TEST_SLOT, eeProm, pinTestAdr[pinPortB]);

	eeProm.Init();
	

	sts = sba->ReadEEPromHeader  (MSB_TEST_SLOT, readProm, pinTestAdr[pinPortB]);			

	if (sts == STISTATUS_OK)
	{
		sprintf(comp,"%s", readProm.GetCompany());
		//if(strcmp(comp,"STEPTECH"))
		if(strcmp(comp,"LTX"))			// rer 11/03/06
			tester->SetFailed();
		tester->DLog (tnum1++,"Company",comp);

		sprintf(time,"%s", readProm.GetTimeStamp());
		if(strcmp(time,timeString))
			tester->SetFailed();
		tester->DLog (tnum1++,"Time Stamp",time);
		
		sprintf(pn,"%s-%s", readProm.GetPartNumber(),readProm.GetBoardVersion());
		if(strcmp(pn,idealPN))
			tester->SetFailed();
		tester->DLog (tnum1++,"Pin Part Number",pn);

		sprintf(sn,"%s", readProm.GetSerialNumber());
		if(strcmp(sn,serialNumber))
			tester->SetFailed();
		tester->DLog (tnum1++,"Pin Serial Number",sn);

		sprintf(rev,"%s", readProm.GetBoardRevision());
		if(strcmp(rev,revision))
			tester->SetFailed();
		tester->DLog (tnum1++,"Pin Revision",rev);
	}
	else
	{
		sprintf(pn," ");
		tester->SetFailed();
		tester->DLog (tnum1++,"Company",comp);

		sprintf(pn,"xxx");
		tester->SetFailed();
		tester->DLog (tnum1++,"Time Stamp",time);

		sprintf(pn,"xxx-xxxx-xx");
		tester->SetFailed();
		tester->DLog (tnum1++,"Pin Part Number",pn);

		sprintf(sn,"xxxxxxx");
		tester->SetFailed();
		tester->DLog (tnum1++,"Pin Serial Number",sn);

		sprintf(rev,"xxxxxxx");
		tester->SetFailed();
		tester->DLog (tnum1++,"Pin Revision",rev);
	}

	// read I2C Temp

    Rf16DS1621Config(MSB_TEST_SLOT,pinTestAdr[pinPortB],50.0,10.0,1);						
	tester->WaitmSec(800);

	Rf16DS1621ReadTemp(MSB_TEST_SLOT,pinTestAdr[pinPortB], &temp, 1);						

	sprintf(tStr,"Pin Module Temperature");
	tester->DLog(tnum1++, tStr, temp, 20, 30, U_deg_C);

}

