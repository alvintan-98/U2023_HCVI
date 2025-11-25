#include "UnisonDiag.h"
#include "Receiver.h"
#include "Source.h"
#include "FactoryCal.h"
#include "relayBoard.h"
#include <stdio.h>

using namespace std;
using namespace UTL;

USB_RELAY_BOARD *pRelayBoard = NULL;
int SgsSerialNum = 0;
int GeneratorPadValue = 0;

StringS NHSerialNumbersStr;

void PrintSystemInfo(PinML pins)
{
    UnsignedS numBricks;
    StringS CpinRev;
    StringS baseboardPartNumber, baseboardSerialNumber, baseboardRevision; 	  	
    StringS nhUnitPartNumber, nhUnitSerialNumber, nhUnitRevision;
    RFBrickS nhBrick = RF_BRICK_1;  //global variables for Nighthawk bricks

    StringS stringval;

    DLOG.Text( " ");
    DLOG.Text( "********************************************************************\n");
    DLOG.Text( "**************    NightHawk Calibration    *************************\n");
    DLOG.Text( "********************************************************************\n");

    UnsignedS nhBrickNum;
    StringS nhBrickString;
    UnsignedS nhckMonth, nhckDay, nhckYear, nhckHour, nhckMinute, nhckSecond;
    TIME.GetDate(nhckMonth, nhckDay, nhckYear);
    TIME.GetTime(nhckHour, nhckMinute, nhckSecond);
    DLOG.Text("Program Date Time       = " + nhckYear + nhckMonth + nhckDay + " " + nhckHour + ":" + nhckMinute + ":" + nhckSecond);

    StringS programFileName = SYS.GetProgramFileName();
    DLOG.Text("Program File Name       = " + programFileName);

    StringS programPath = SYS.GetProgramPath();
    DLOG.Text("Program Path            = " + programPath);

    StringS testerName = SYS.GetTesterName();
    DLOG.Text("Tester Name             = "+ testerName);

    StringS testerOs   = SYS.GetTesterOS();
    DLOG.Text("Tester Operating System = " + testerOs);

    StringS headType   = SYS.GetTestHeadType();
    DLOG.Text("Tester Type             = " + headType);

    DLOG.Text(" \n");
    BoolS IsNighthawkThere = RFDIAG.IsNighthawkCPIn();
    DLOG.Text("Nighthawk CPIn present " + StringS(IsNighthawkThere ? "TRUE" : "FALSE"));


    /* Check how many Nighthawks */
    IntM slot216= 216;
    IntM slot217= 217;
    BoolS RFNH_BRICK_1_PRESENT = false;
    for(int pdx = 0; pdx < pins.GetNumPins(); ++pdx )
    {
        if (slot216.AnyEqual( pins[pdx].GetSlotNumber()) )
        {
            RFNH_BRICK_1_PRESENT = true;
            break;  
        }
    }
    DLOG.Text("Nighthawk Brick 1 present " + StringS(RFNH_BRICK_1_PRESENT ? "TRUE" : "FALSE"));

    BoolS RFNH_BRICK_2_PRESENT = false;
    for(int pdx = 0; pdx < pins.GetNumPins(); ++pdx )
    {
        if (slot217.AnyEqual( pins[pdx].GetSlotNumber()) )
        {
            RFNH_BRICK_1_PRESENT = true;
            break;  
        }
    }
    DLOG.Text("Nighthawk Brick 2 present " + StringS(RFNH_BRICK_2_PRESENT ? "TRUE" : "FALSE"));

    if((RFNH_BRICK_1_PRESENT) && (RFNH_BRICK_2_PRESENT))
        numBricks = 2;
    else if((RFNH_BRICK_1_PRESENT) || (RFNH_BRICK_2_PRESENT))
        numBricks = 1;
    else
        numBricks = 0;

    DLOG.Text("Nighthawk Bricks present " + CONV.UnsignedToString(numBricks));

    /* start loop here for number of nighthawks found and change nhbrick to match brick tested */
    NHSerialNumbersStr = "";
    for(UnsignedS nhBrickNum = 0; nhBrickNum < numBricks; ++nhBrickNum)
    {
        if(nhBrickNum==0)
        {
             nhBrick = RF_BRICK_1;
         }
         else if(nhBrickNum==1)
         {
             nhBrick = RF_BRICK_2;
         }

        DLOG.Text( "********************************************************************\n");
        DLOG.Text( "Nighthawk Part Numbers, Serial Numbers and Revision Numbers " + nhBrick + "\n");
        DLOG.Text( "********************************************************************\n");
        CpinRev = RFDIAG.GetNighthawkCpinRev(nhBrick);
        DLOG.Text( "Nighthawk CPIn        Revision      " + CpinRev);
        DLOG.Text( " \n");

        RFDIAG.GetNighthawkUnitInfo(nhBrick, nhUnitPartNumber, nhUnitSerialNumber, nhUnitRevision);
        DLOG.Text( "Nighthawk Part Number " + nhUnitPartNumber);
        DLOG.Text( "Nighthawk Serial Number " + nhUnitSerialNumber);
        DLOG.Text( "Nighthawk Revision " + nhUnitRevision);
        DLOG.Text( " \n");

        RFDIAG.GetNighthawkBaseBoardInfo(nhBrick, baseboardPartNumber, baseboardSerialNumber, baseboardRevision);
        DLOG.Text( "Nighthawk Baseboard   Part   Number " + baseboardPartNumber);
        DLOG.Text( "Nighthawk Baseboard   Serial Number " + baseboardSerialNumber);
        DLOG.Text( "Nighthawk Baseboard   Revision      " + baseboardRevision);
        DLOG.Text( " \n");

        NHSerialNumbersStr += "_" + nhUnitSerialNumber;

    }
}

FloatS ComputeDeltaTime(FloatS hStart, FloatS mStart, FloatS sStart, FloatS hEnd, FloatS mEnd, FloatS sEnd)
{
	FloatS result = 0.0;

	//find day roll over conditions
	if (hEnd < hStart || (hEnd == hStart && mEnd < mStart) || (hEnd == hStart && mEnd == mStart && sEnd < sStart))
	{
		result += 24*3600;	
	}

	result += (hEnd - hStart)*3600;

	result += (mEnd-mStart)*60;

	result += sEnd - sStart;

	return result;
}

TMResultM FullNightHawkCalibration()
{
    TMResultM testResult = TM_PASS;
    
    OpVar opvarz ;
    Expression expr ;
    
    opvarz = OpVar::Find("RunRxCal");
    expr = opvarz.GetContent();
    BoolM RxCal = expr.GetBoolValue();
    
    opvarz = OpVar::Find("RunAWGCal");
    expr = opvarz.GetContent();
    BoolM AwgCal = expr.GetBoolValue();
    
    opvarz = OpVar::Find("RunModCal");
    expr = opvarz.GetContent();
    BoolM ModCal = expr.GetBoolValue();
    
    opvarz = OpVar::Find("RunRMSCal");
    expr = opvarz.GetContent();
    BoolM RmsCal = expr.GetBoolValue();
    
    opvarz = OpVar::Find("RunSourceCal");
    expr = opvarz.GetContent();
    BoolM SourceCal = expr.GetBoolValue();
    
    opvarz = OpVar::Find("RunDsa3Cal");
    expr = opvarz.GetContent();
    BoolM Dsa3Cal = expr.GetBoolValue();
    
    opvarz = OpVar::Find("RunLjcCal");
    expr = opvarz.GetContent();
    BoolM LjcCal = expr.GetBoolValue();
    
    opvarz = OpVar::Find("RunDigCal");
    expr = opvarz.GetContent();
    BoolM DigitizerCal = expr.GetBoolValue();
     
    opvarz = OpVar::Find("ReducedFreqList");
    expr = opvarz.GetContent();
    BoolM ReducedFreq = expr.GetBoolValue();
    
   // opvarz = OpVar::Find("CellularFreqList");
   // expr = opvarz.GetContent();
    BoolM CellularFreq = false;   // = expr.GetBoolValue();

	FILE * snfile = fopen("/opt/ltx_nic/pwrup/nh_autocal_config", "r");
	if (snfile)
	{
		char SgsSerialNumStr[16];
		rewind(snfile);
		fgets(SgsSerialNumStr, 16, snfile);
		SgsSerialNum = atoi(SgsSerialNumStr);
		fclose(snfile);
	}
	else
	{
		opvarz = OpVar::Find("SgsGeneratorSerialNum");
		expr = opvarz.GetContent();
		StringS SgsSerialNumStr = expr.GetInputString();
		SgsSerialNum = atoi(SgsSerialNumStr);
	}

	opvarz = OpVar::Find("GenPadValue");
	expr = opvarz.GetContent();
	StringS GenPadValueStr = expr.GetInputString();
	GeneratorPadValue = atoi(GenPadValueStr);

	char dlogString[256];
	sprintf(dlogString, "\nOpvar for SGS Serial number parsed as %d", SgsSerialNum);
	DLOG.Text(dlogString);

    // NH Brick Info
    PinML allNHRFPins = "ALL_RFNH";
    PrintSystemInfo(allNHRFPins);

	#ifdef DMDX_TESTER
	//Turn on RF32 LoadBoard Power
	PinM DutPowerPin;
	DutPowerPin = "Slot0_P48V_1";
	if (DutPowerPin.Valid())  
	{
		DLOG.Text("Enabling SDUP48V");
		SYS.EnableDUTPower(DutPowerPin);
	}
	DutPowerPin = "Slot0_P15V_1";
	if (DutPowerPin.Valid()) 
	{
		DLOG.Text("Enabling SDUP15V");
		SYS.EnableDUTPower(DutPowerPin); 
	}
	DutPowerPin = "Slot0_P5V_1";
	if (DutPowerPin.Valid())
	{
		DLOG.Text("Enabling SDUP5V");
		SYS.EnableDUTPower(DutPowerPin);
		DLOG.Text("waiting 10 seconds for LoadBoard to power up ....");
		TIME.Wait(10.0);
	}

	// open autocal LB
	RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType(); 
	if (lbType == RF_AUTOCAL_NONE)
	{
		printf("--------------------------------------------------------------------\n");
		printf("-----                                                          -----\n");
		printf("----- REQUIRES RF32 AUTOCAL LOAD BOARD TO RUN NH CALIBRATION   -----\n");
		printf("-----                                                          -----\n");
		printf("--------------------------------------------------------------------\n");
        
		DLOG.Text("Test FAIL: RF32 Autocal Loadboard not found");
		return TM_FAIL;
	}
	else
	#endif
	{
		// open loadboard
		RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
		if(RF_AUTOCAL_OK != LBStatus)
		{
			DLOG.Text("Test FAIL: Could not open RF32 Autocal Loadboard");
			return TM_FAIL;
		}
	}
  
	 testResult |= LogStartTime();
	 testResult |= LogInfo(CellularFreq);

	 LogDmmId();

	pRelayBoard = new(USB_RELAY_BOARD);
	pRelayBoard->ConnectionMake(NO_CONNECT);

	 UnsignedS hourStart, minuteStart, secondStart;
	 UnsignedS hourEnd, minuteEnd, secondEnd;

	 FloatS rxCalTime=0.0;
	 FloatS awgCalTime=0.0;
	 FloatS modCalTime=0.0;
	 FloatS srcCalTime=0.0;
	 FloatS dsa3CalTime=0.0;
	 FloatS ljcCalTime=0.0;
	 FloatS digCalTime=0.0;

    if(RxCal == true)
    {
		TIME.GetTime(hourStart, minuteStart, secondStart);
		sprintf(dlogString, "Starting Rx Calibration at: %d:%d:%d ", hourStart.GetScalarValue(), minuteStart.GetScalarValue(), secondStart.GetScalarValue());
		DLOG.Text(dlogString);

        testResult |= LogStartTime();
        testResult |= LogInfo(CellularFreq);
             
        if(CellularFreq.AnyEqual(true))
        {
            DLOG.Text("Running Extended Freq List");
        }
        
        testResult |= CalibrateDigitizerIfDc();
        testResult |= CalibrateSourceGenNewBox(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));
        testResult |= CalibrateReceiverNewBox(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));

		TIME.GetTime(hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Finished Rx Calibration at: %d:%d:%d", hourEnd.GetScalarValue(), minuteEnd.GetScalarValue(), secondEnd.GetScalarValue());
		DLOG.Text(dlogString);

		rxCalTime = ComputeDeltaTime(hourStart, minuteStart, secondStart, hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Rx Calibration Elapsed Time in seconds: %6.0f", rxCalTime.GetScalarValue());
		DLOG.Text(dlogString);
	}
     
    if(AwgCal == true)
     {
		TIME.GetTime(hourStart, minuteStart, secondStart);
		sprintf(dlogString, "Starting AWG Calibration at: %d:%d:%d", hourStart.GetScalarValue(), minuteStart.GetScalarValue(), secondStart.GetScalarValue());
		DLOG.Text(dlogString);

		testResult|=VerifyAwgSupplies();
        testResult|=CalibrateAwgAdc();
        testResult|=CalibrateAwg();
        testResult|=CalibrateAwgCorrection();

		TIME.GetTime(hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Finished AWG Calibration at: %d:%d:%d", hourEnd.GetScalarValue(), minuteEnd.GetScalarValue(), secondEnd.GetScalarValue());
		DLOG.Text(dlogString);

		awgCalTime = ComputeDeltaTime(hourStart, minuteStart, secondStart, hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "AWG Calibration Elapsed Time in seconds: %6.0f", awgCalTime.GetScalarValue());
		DLOG.Text(dlogString);
    }
  
    if(ModCal == true)
    {
		TIME.GetTime(hourStart, minuteStart, secondStart);
		sprintf(dlogString, "Starting Modulation Calibration at: %d:%d:%d", hourStart.GetScalarValue(), minuteStart.GetScalarValue(), secondStart.GetScalarValue());
		DLOG.Text(dlogString);

        testResult|=CalibrateModulatorDcNull(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));
        testResult|=CalibrateModErrors(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));  

		TIME.GetTime(hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Finished Modulation Calibration at: %d:%d:%d", hourEnd.GetScalarValue(), minuteEnd.GetScalarValue(), secondEnd.GetScalarValue());
		DLOG.Text(dlogString);

		modCalTime = ComputeDeltaTime(hourStart, minuteStart, secondStart, hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Modulation Calibration Elapsed Time in seconds: %6.0f", modCalTime.GetScalarValue());
		DLOG.Text(dlogString);
    }
    
   // if(RmsCal == true)
    //    testResult|=CalibrateRMSDetector();
        
    if(SourceCal == true)
    {
		TIME.GetTime(hourStart, minuteStart, secondStart);
		sprintf(dlogString, "Starting Source Calibration at: %d:%d:%d", hourStart.GetScalarValue(), minuteStart.GetScalarValue(), secondStart.GetScalarValue());
		DLOG.Text(dlogString);

        testResult|=CalibrateSource(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));
        testResult|=CalibrateSourceFilterDelta();   

		TIME.GetTime(hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Finished Source Calibration at: %d:%d:%d", hourEnd.GetScalarValue(), minuteEnd.GetScalarValue(), secondEnd.GetScalarValue());
		DLOG.Text(dlogString);

		srcCalTime = ComputeDeltaTime(hourStart, minuteStart, secondStart, hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Source Calibration Elapsed Time in seconds: %6.0f", srcCalTime.GetScalarValue());
		DLOG.Text(dlogString);
	}
        
    if(Dsa3Cal == true)
	{
		TIME.GetTime(hourStart, minuteStart, secondStart);
		sprintf(dlogString, "Starting DSA3 Calibration at: %d:%d:%d", hourStart.GetScalarValue(), minuteStart.GetScalarValue(), secondStart.GetScalarValue());
		DLOG.Text(dlogString);

		testResult|=CalibrateDsa3(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));

		TIME.GetTime(hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Finished DSA3 Calibration at: %d:%d:%d", hourEnd.GetScalarValue(), minuteEnd.GetScalarValue(), secondEnd.GetScalarValue());
		DLOG.Text(dlogString);

		dsa3CalTime = ComputeDeltaTime(hourStart, minuteStart, secondStart, hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "DSA3 Calibration Elapsed Time in seconds: %6.0f", dsa3CalTime.GetScalarValue());
		DLOG.Text(dlogString);
	}
          
    if(LjcCal == true)
	{
		TIME.GetTime(hourStart, minuteStart, secondStart);
		sprintf(dlogString, "Starting LJC Calibration at: %d:%d:%d", hourStart.GetScalarValue(), minuteStart.GetScalarValue(), secondStart.GetScalarValue());
		DLOG.Text(dlogString);

		testResult |= CalibrateLjc();

		TIME.GetTime(hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Finished LJC Calibration at: %d:%d:%d", hourEnd.GetScalarValue(), minuteEnd.GetScalarValue(), secondEnd.GetScalarValue());
		DLOG.Text(dlogString);

		ljcCalTime = ComputeDeltaTime(hourStart, minuteStart, secondStart, hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "LJC Calibration Elapsed Time in seconds: %6.0f", ljcCalTime.GetScalarValue());
		DLOG.Text(dlogString);
	}
         
    if(DigitizerCal == true)
	{
		TIME.GetTime(hourStart, minuteStart, secondStart);
		sprintf(dlogString, "Starting Digitizer Calibration at: %d:%d:%d", hourStart.GetScalarValue(), minuteStart.GetScalarValue(), secondStart.GetScalarValue());
		DLOG.Text(dlogString);

        testResult |=CalibrateDigitizerBB();

		TIME.GetTime(hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Finished Digitizer Calibration at: %d:%d:%d", hourEnd.GetScalarValue(), minuteEnd.GetScalarValue(), secondEnd.GetScalarValue());
		DLOG.Text(dlogString);

		digCalTime = ComputeDeltaTime(hourStart, minuteStart, secondStart, hourEnd, minuteEnd, secondEnd);
		sprintf(dlogString, "Digitizer Calibration Elapsed Time in seconds: %6.0f", digCalTime.GetScalarValue());
		DLOG.Text(dlogString);
	}
        
	printf("\nRx Calibration Elapsed Time in seconds: %6.0f\n", rxCalTime.GetScalarValue());
	printf("Awg Calibration Elapsed Time in seconds: %6.0f\n", awgCalTime.GetScalarValue());
	printf("Mod Calibration Elapsed Time in seconds: %6.0f\n", modCalTime.GetScalarValue());
	printf("Src Calibration Elapsed Time in seconds: %6.0f\n", srcCalTime.GetScalarValue());
	printf("Dsa3 Calibration Elapsed Time in seconds: %6.0f\n", dsa3CalTime.GetScalarValue());
	printf("LJC Calibration Elapsed Time in seconds: %6.0f\n", ljcCalTime.GetScalarValue());
	printf("Dig Calibration Elapsed Time in seconds: %6.0f\n\n", digCalTime.GetScalarValue());

    
    LogStopTime();
    
    WriteCalToFile();

	delete pRelayBoard; // destructor will take care of resetting relay board which will disconnect all ports.
    return(testResult);
}

TMResultM NightHawkBBCalibration()
{
    TMResultM testResult = TM_PASS;
    
    OpVar opvarz ;
    Expression expr ;
    
    opvarz = OpVar::Find("RunAWGCal");
    expr = opvarz.GetContent();
    BoolM AwgCal = expr.GetBoolValue();
    
    opvarz = OpVar::Find("RunDigCal");
    expr = opvarz.GetContent();
    BoolM DigitizerCal = expr.GetBoolValue();
     
    opvarz = OpVar::Find("ReducedFreqList");
    expr = opvarz.GetContent();
    BoolM ReducedFreq = expr.GetBoolValue();
    
   // opvarz = OpVar::Find("CellularFreqList");
   // expr = opvarz.GetContent();
    BoolM CellularFreq = false;   // = expr.GetBoolValue();
     
	testResult |= LogStartTime();
	testResult |= LogInfo(CellularFreq);

	printf("\nCalling LogDmmId\n");
	LogDmmId();

	pRelayBoard = new(USB_RELAY_BOARD);
	pRelayBoard->ConnectionMake(NO_CONNECT);
     
	if(AwgCal == true)
    {
     
        testResult|=VerifyAwgSupplies();
        testResult|=CalibrateAwgAdc();
        testResult|=CalibrateAwg();
        testResult|=CalibrateAwgCorrection();
    
    }
              
    if(DigitizerCal == true)
        testResult |=CalibrateDigitizerBB();
                 
    LogStopTime();
    
    WriteCalToFile();

	delete pRelayBoard; // destructor will take care of resetting board which will disconnect all ports.

    return(testResult);
}


TMResultM NightHawkRFCalibration()
{
    TMResultM testResult = TM_PASS;
    
	OpVar opvarz ;
	Expression expr ;

	opvarz = OpVar::Find("RunRxCal");
	expr = opvarz.GetContent();
	BoolM RxCal = expr.GetBoolValue();

    opvarz = OpVar::Find("RunModCal");
    expr = opvarz.GetContent();
    BoolM ModCal = expr.GetBoolValue();
    
	opvarz = OpVar::Find("RunSourceCal");
	expr = opvarz.GetContent();
	BoolM SourceCal = expr.GetBoolValue();

	opvarz = OpVar::Find("RunDsa3Cal");
	expr = opvarz.GetContent();
	BoolM Dsa3Cal = expr.GetBoolValue();

    opvarz = OpVar::Find("RunLjcCal");
    expr = opvarz.GetContent();
    BoolM LjcCal = expr.GetBoolValue();
    
    opvarz = OpVar::Find("ReducedFreqList");
    expr = opvarz.GetContent();
    BoolM ReducedFreq = expr.GetBoolValue();
    
	// opvarz = OpVar::Find("CellularFreqList");
    // expr = opvarz.GetContent();
    BoolM CellularFreq = false;   // = expr.GetBoolValue();

	opvarz = OpVar::Find("SgsGeneratorSerialNum");
	expr = opvarz.GetContent();
	StringS SgsSerialNumStr = expr.GetInputString();
	SgsSerialNum = atoi(SgsSerialNumStr);

	printf("\nOpvar for SGS Serial number parsed as %d\n", SgsSerialNum);

    // NH Brick Info
    PinML allNHRFPins = "ALL_RFNH";
    PrintSystemInfo(allNHRFPins);

	//Turn on RF32 LoadBoard Power - This is only required while running on DMDx tester
	PinM DutPowerPin;
	DutPowerPin = "Slot0_P48V_1";
	if (DutPowerPin.Valid())  
	{
		printf("Enabling SDUP48V\n");
		SYS.EnableDUTPower(DutPowerPin);
	}
	DutPowerPin = "Slot0_P15V_1";
	if (DutPowerPin.Valid()) 
	{
		printf("Enabling SDUP15V\n");
		SYS.EnableDUTPower(DutPowerPin); 
	}
	DutPowerPin = "Slot0_P5V_1";
	if (DutPowerPin.Valid())
	{
		printf("Enabling SDUP5V\n");
		SYS.EnableDUTPower(DutPowerPin);
		cout << "waiting 10 seconds for LoadBoard to power up ...." << endl;
		TIME.Wait(10.0);
	}
    

	// open autocal LB
	RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
	if (lbType == RF_AUTOCAL_NONE)
	{
		printf("-----------------------------------------------------------------------\n");
		printf("-----                                                             -----\n");
		printf("----- REQUIRES RF32 AUTOCAL LOAD BOARD TO RUN NH RF CALIBRATION   -----\n");
		printf("-----                                                             -----\n");
		printf("-----------------------------------------------------------------------\n");

		return TM_FAIL;
	}
	else
	{
		// open loadboard
		RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
		if(RF_AUTOCAL_OK != LBStatus)
			return TM_FAIL;
	}

	testResult |= LogStartTime();
	testResult |= LogInfo(CellularFreq);

	//Load cal table from file
	LoadCalFromFile();

	LogDmmId();

	FloatS rxCalTime=0.0;
	FloatS modCalTime=0.0;
	FloatS srcCalTime=0.0;
	FloatS dsa3CalTime=0.0;
	FloatS ljcCalTime=0.0;
	UnsignedS hour, minute, second;

    if(RxCal == true)
    {
		TIME.GetTime(hour, minute, second);
		printf("Rx Calibration Start at: %d:%d:%d \n", hour.GetScalarValue(), minute.GetScalarValue(), second.GetScalarValue());
		TIME.StartTimer();

        if(CellularFreq.AnyEqual(true))
        {
            fprintf(stdout, "Running Extended Freq List\n");
        }
 
        testResult |= CalibrateDigitizerIfDc();    
        testResult |= CalibrateSourceGenNewBox(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));
        testResult |= CalibrateReceiverNewBox(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));

		rxCalTime = TIME.StopTimer();
		TIME.GetTime(hour, minute, second);
		printf("Rx Calibration Finish at: %d:%d:%d \n", hour.GetScalarValue(), minute.GetScalarValue(), second.GetScalarValue());
		printf("Rx Calibration Elapsed Time in seconds: "); rxCalTime.Print();
     } 
     
	 if(ModCal == true)
	 {
		TIME.GetTime(hour, minute, second);
		printf("Mod Calibration Start at: %d:%d:%d \n", hour.GetScalarValue(), minute.GetScalarValue(), second.GetScalarValue());
		TIME.StartTimer();

		testResult|=CalibrateModulatorDcNull(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));
		testResult|=CalibrateModErrors(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));
		  
		modCalTime = TIME.StopTimer();
		TIME.GetTime(hour, minute, second);
		printf("Mod Calibration Finish at: %d:%d:%d \n", hour.GetScalarValue(), minute.GetScalarValue(), second.GetScalarValue());
		printf("Mod Calibration Elapsed Time in seconds: "); modCalTime.Print();
	 }

	 if(SourceCal == true)
	 {
		 TIME.GetTime(hour, minute, second);
		 printf("Source Calibration Start at: %d:%d:%d \n", hour.GetScalarValue(), minute.GetScalarValue(), second.GetScalarValue());
		 TIME.StartTimer();

		 testResult|=CalibrateSource(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));
		 testResult|=CalibrateSourceFilterDelta();
		    
		 srcCalTime = TIME.StopTimer();
		 TIME.GetTime(hour, minute, second);
		 printf("Source Calibration Finish at: %d:%d:%d \n", hour.GetScalarValue(), minute.GetScalarValue(), second.GetScalarValue());
		 printf("Source Calibration Time in seconds: "); srcCalTime.Print();
	 }

    if(Dsa3Cal == true)
	{
		TIME.GetTime(hour, minute, second);
		printf("DSA3 Calibration Start at: %d:%d:%d \n", hour.GetScalarValue(), minute.GetScalarValue(), second.GetScalarValue());
		TIME.StartTimer();

		testResult|=CalibrateDsa3(ReducedFreq.AnyEqual(true), CellularFreq.AnyEqual(true));

		dsa3CalTime = TIME.StopTimer();
		TIME.GetTime(hour, minute, second);
		printf("Dsa3 Calibration Finish at: %d:%d:%d \n", hour.GetScalarValue(), minute.GetScalarValue(), second.GetScalarValue());
		printf("Dsa3 Calibration Time in seconds: "); dsa3CalTime.Print();
	}
          
	if(LjcCal == true)
	{
		TIME.GetTime(hour, minute, second);
		printf("LJC Calibration Start at: %d:%d:%d \n", hour.GetScalarValue(), minute.GetScalarValue(), second.GetScalarValue());
		TIME.StartTimer();

		testResult |= CalibrateLjc();

		ljcCalTime = TIME.StopTimer();
		TIME.GetTime(hour, minute, second);
		printf("LJC Calibration Finish at: %d:%d:%d \n", hour.GetScalarValue(), minute.GetScalarValue(), second.GetScalarValue());
		printf("LJC Calibration Time in seconds: ");  ljcCalTime.Print();
	}

	printf("Rx Calibration Elapsed Time: "); rxCalTime.Print();
	printf("Mod Calibration Elapsed Time: "); modCalTime.Print();
	printf("Src Calibration Elapsed Time: "); srcCalTime.Print();
	printf("Dsa3 Calibration Elapsed Time: "); dsa3CalTime.Print();
	printf("LJC Calibration Elapsed Time: "); ljcCalTime.Print();
    LogStopTime();
    
    WriteCalToFile();

    return(testResult);
}

#define RELAY_DELAY 0.5

TMResultM  RelayTest()
{
    USB_RELAY_BOARD relayBoard;
    unsigned version = relayBoard.RelayVersion();
    if(0==version)
        return TM_FAIL;
	unsigned boardID = relayBoard.RelayGetId();
    printf("\nRead Version %d from relay board %d \n", version, boardID);  

	printf("\n***Test RelayReset: ");
	relayBoard.RelayReset();
	TIME.Wait(RELAY_DELAY);

	unsigned char relayStates = relayBoard.RelayReadAll();
	printf("Relay State 0x%x : %s\n", relayStates, relayStates==0?"Pass":"Fail");
	if (0 != relayStates)
		return TM_FAIL;

	printf("\n***Test RelayOn()/RelayOff()***\n");
	for (int relayNumber = 0; relayNumber <8; relayNumber++)
	{
		bool relayOn = relayBoard.RelayOn(relayNumber);
		printf("Relay Number %d On : %s\n", relayNumber, relayOn?"Pass":"Fail");
		if (!relayOn)
			return TM_FAIL;
		TIME.Wait(RELAY_DELAY);

		bool relayOff = relayBoard.RelayOff(relayNumber);
		printf("Relay Number %d Off : %s\n", relayNumber, relayOff?"Pass":"Fail");
		TIME.Wait(RELAY_DELAY);
		if (!relayOff)
			return TM_FAIL;
	}

	printf("\n***Test RelayWriteAll()/RelayReadAll()***\n");
	std::vector<unsigned char> mask = {0x00,0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80,0x55,0xaa};
	for (std::vector<unsigned char>::iterator it = mask.begin(); it != mask.end(); it++)
	{
		printf("RelayWriteAll(0x%x): ", *it);
		relayBoard.RelayWriteAll(*it);
		TIME.Wait(RELAY_DELAY);

		relayStates = relayBoard.RelayReadAll();
		printf("Relay State 0x%x : %s\n", relayStates, relayStates==*it?"Pass":"Fail");
		if (*it != relayStates)
			return TM_FAIL;
	}


	printf("\n***Test ConnectionMake()***\n");
	std::vector<RF_DMM_SELECTOR> select = {NO_CONNECT, AWG1_DMM, AWG2_DMM, DIG1_DMM, DIG2_DMM, DIG3_DMM, DIG4_DMM};
	for (std::vector<RF_DMM_SELECTOR>::iterator it = select.begin(); it != select.end(); it++)
	{
		printf("ConnectionMake(%d): ", *it);
		bool status = relayBoard.ConnectionMake(*it);
		TIME.Wait(RELAY_DELAY);

		relayStates = relayBoard.RelayReadAll();
		unsigned char expectedState = *it == NO_CONNECT? 0 : (0x1 << (*it-1));

		printf("Command Status: %s, Relay State 0x%x : Confirmed result %s\n", status?"Pass":"Fail", relayStates, relayStates==expectedState?"Pass":"Fail");
		if (relayStates!=expectedState || !status)
			return TM_FAIL;
	}



	printf("\n***RelayReset: ");
	relayBoard.RelayReset();
	TIME.Wait(RELAY_DELAY);

	relayStates = relayBoard.RelayReadAll();
	printf("Relay State 0x%x : %s\n", relayStates, relayStates==0?"Pass":"Fail");
	if (0 != relayStates)
		return TM_FAIL;

	printf("\nTest Complete. All tests pass\n");
    return TM_PASS;
}

