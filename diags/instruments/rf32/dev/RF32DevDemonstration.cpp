// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32DevDemonstration.cpp
// Description: RF32 DCV source file
// 

#include "RF32DevDemonstration.h"

#include <UTL_UDSTaskDescription.h>

#include "GnuPlot.h"                     // for class GnuPlot
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include "GNUplotSV.h"                   // for class GNUPlotSV

#include "RF32DevTestIDRegistry.h"      // for localRegistry[]


using namespace DCV;
using namespace std;

// reset exception handling
/*
class DcvResetException: public exception
{
	virtual const char* what() const throw()
	{
		return "DCV Reset happened and Exception Through!";
	}
}DcvEx;
*/




//using namespace DCV;

void RF32DevDemonstration::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter( "Sequential", "TRUE=Override default Parallel measurements and perform Sequential measurements instead.", BoolS(true));

 }

void RF32DevDemonstration::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    // Demonstrate accessing the GlobalTaskList information in Setup.
    // This could be done in TaskGroupSetup to determine if the task is the first or last task in the group
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
     if( DCVTrace )
     {
        UDS::UDIAGS_ControlLayer *controlLayer = UDS::UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
        StringS taskName = GetInternalName();
        int taskIndex = controlLayer->GetTaskIdFromName(taskName);
        UDS::UDSTask* pTask = controlLayer->GetTask(taskIndex);
    
        UDS::UTL_UDSGlobalTaskList* pTaskGlobalTaskList = controlLayer->GetGlobalTaskList();
        UDS::UTL_UDSTaskDesc* pTaskDesc = pTaskGlobalTaskList->GetTaskDesc(taskIndex);
        bool myTaskIsEnabled = pTaskDesc->IsTaskEnable();
        cout << "\t" << pTaskDesc->GetInternalName() << " is Enabled: " << myTaskIsEnabled << endl;
    
        pTaskDesc = pTaskGlobalTaskList->GetTaskDesc(taskIndex+1);
        cout << "\t" << pTaskDesc->GetInternalName() << " is Enabled: " << pTaskDesc->IsTaskEnable() << endl;
        
        static FILE *out_file = stdout;
        for (int i = 0; i < pTaskGlobalTaskList->GetNumberOfTaskDescs(); i++) 
        {
            pTaskDesc = pTaskGlobalTaskList->GetTaskDesc(i);
            if (pTaskDesc != NULL) 
                pTaskDesc->DumpAll(out_file);
        }
     }

}

void RF32DevDemonstration::DCVTaskExecute()        // Used to execute a Task
{

    // Internal Task Name
    if( DCVTrace ) 
    {
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl; 
    }
	DemonstrateTaskExecute(); 
}


void RF32DevDemonstration::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace )
    {
         cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
         cout << endl << "\tis_reset = " << is_reset << endl;
    }
}

void RF32DevDemonstration::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

void RF32DevDemonstration::DemonstrateTaskExecute()   // Demonstration code
{

    ////////////////////////////////////////////////////////////////////////////
    // Demonstrate inheriting Property and Method from base class ( RF32Base )
    ////////////////////////////////////////////////////////////////////////////
    IntS argInt = 2;
    PrintArg( argInt );
    ++RF32Base::S_RF32BaseVal;
    PrintArg( RF32Base::S_RF32BaseVal );


 

    ///////////////////////////////////////////
    // Demonstrate Plotting using GnuPlot class
    ///////////////////////////////////////////

    // Use GunPlot class - Single line with points
    double testarray[1000];
    for(int t=0; t<50; t++)
    {
        testarray[t] = ((double)t)/25.0 - 1.0;
    }
    GnuPlot plot;
    plot.SaveData( "/tmp/GnuPlotDataFileName", testarray, 50 );
    plot.PlotData( true, "/tmp/GnuPlotDataFileName", "DEMO TITLE", "X LABEL", 0.0, 50.0, false, "Y LABEL", -2.0, +2.0, false, "LINE 1", true, true );

    // Use GnuPlot class - multiple lines 
    double dataarray[33][100]; // [0][0..99] x-axis,  [1..32][0..99] y-axis
    for( int i=0; i<100; i++) dataarray[0][i] = i; // x-axis
    for( int y=1; y<=32; y++)
    {
        for( int i=0; i<100; i++) dataarray[y][i] = 20.0 -(((double)i)+2*y)*0.1; // y-axis
    }
    plot.SaveColumnData( "/tmp/dataarray.dat", &dataarray[0][0], 33, 100 );
    plot.PlotColumnData( true, "/tmp/dataarray.dat", 32, "32 Column Plot", 
                         "INPUT", 0.0, +100.0, false, 
                         "OUTPUT", 0.0, +20.0, false, 
                         "RF32_",
                         true, //  bool withlines=true, 
                         false, //  bool withpoints=false, 
                         0,    // int xticNum = 0,
                         0.0,  //double xticMin=0.0,
                         0.0   //double xticMax=0.0 );
                         );
 
	//////////////////////////////////////////////
	// Demonstrate Plotting using GNUPlotSV class
	//////////////////////////////////////////////

	FloatS2D SVTestDataArray(33, 100, 0.0);
    for( int i=0; i<100; i++) SVTestDataArray[0][i] = i; // x-axis
    for( int y=1; y<33; y++)
    {
        for( int i=0; i<100; i++) SVTestDataArray[y][i] = 20.0 -(((double)i)+2*y)*0.1; // y-axis
    }
	StringS plotFileNameSV =  "SVTestDataArray";
	GNUPlotSV  plotSV( plotFileNameSV );

	StringS plotTitleSV;
	IO.Print(  plotTitleSV, "SVTestDataArray Cal (%d Ports) (%d Freqs)", IntS(SVTestDataArray.GetSize(2)-1), IntS(SVTestDataArray.GetSize(1)) );
	plotSV.SetTitle( StringS(plotTitleSV) );

	plotSV.SetBinaryDataFileMode(false);
	plotSV.SetPersist(true);
	plotSV.SetXLabel("Input");
	plotSV.SetYLabel("Output");
	StringS1D seriesLabels(33);
	seriesLabels[0] = "Port";
	for(IntS i=1; i<33; ++i)
		seriesLabels[i] = StringS("RF32_") + i.GetText();
	plotSV.SetGrid( true);
	plotSV.SetLinesPointsStyle(0); // 0=line, 1=point, 2=linepoint
	plotSV.PlotXY( SVTestDataArray, seriesLabels);
	plotSV.Close();


    ///////////////////////////
    // Demonstrate OpVars
    ///////////////////////////

    // OPVAR - FLOAT
	StringS floatOpVarName = "TEST_OPVAR";
	FloatS testFloatValue = GetFloatOpVar( floatOpVarName);
	cout << "\tTEST_OPVAR(FLOAT) = " << testFloatValue << endl;
	double dv = testFloatValue;
	int iv = (int)dv;
	IntS intsv = iv;
	cout << "\tTEST_OPVAR(FLOAT)converted to IntS = " << iv << endl;
    /*
	OpVar testOpVar = OpVar::Find("TEST_OPVAR");
    Expression testExpr = testOpVar.GetContent();
    cout << "\tEXPR = " << testExpr << endl;
    VarTypeS testVarTye = testExpr.GetType();
    cout << "\tTYPE = " << testVarTye << endl;
    if( testVarTye == SV_INT )
    {
        IntM testIntValue = testExpr.GetIntValue();
        cout << "\tTEST_OPVAR(INT) = " << testIntValue << endl;
    }
    if( testVarTye == SV_FLOAT )
    {
        FloatM testFloatValue = testExpr.GetFloatValue();
        cout << "\tTEST_OPVAR(FLOAT) = " << testFloatValue << endl;
    }
	*/
	StringS intOpVarName = "TEST_OPVAR";
	IntS testIntValue = GetInt_OpVar( floatOpVarName );
	cout << "\tTEST_OPVAR(INT) = " << testIntValue << endl;

    // OPVAR - BOOL
	StringS boolOpVarName = "TEST_OPVAR_BOOL";
	BoolS testBoolValue = GetBoolOpVar(boolOpVarName );
	cout << "\tTEST_OPVAR_BOOL = " << testBoolValue << endl;
	/*
    testOpVar = OpVar::Find("TEST_OPVAR_BOOL");
    testExpr = testOpVar.GetContent();
    cout << "\tEXPR = " << testExpr << endl;
    testVarTye = testExpr.GetType();
    cout << "\tTYPE = " << testVarTye << endl;
    if( testVarTye == SV_BOOL )
    {
        BoolM testBoolValue = testExpr.GetBoolValue();
        cout << "\tTEST_OPVAR(BOOL) = " << testBoolValue << endl;
    }
	*/
    // OPVAR - STRING
	StringS stringOpVarName = "TEST_OPVAR_STR";
	StringS testStringValue = GetStringOpVar( stringOpVarName );
	cout << "\tTEST_OPVAR_STR = " << testStringValue << endl;
	/*
    testOpVar = OpVar::Find("TEST_OPVAR_STR");
    testExpr = testOpVar.GetContent();
    cout << "\tEXPR = " << testExpr << endl;
    testVarTye = testExpr.GetType();
    cout << "\tTYPE = " << testVarTye << endl;
    if( testVarTye == SV_STRING )
    {
        StringM testStringValue = testExpr.GetStringValue();
        cout << "\tTEST_OPVAR(STRING) = " << testStringValue << endl;
    }
	*/
    //////////////////////////////////////////////
    // Demonstrate OpVars declared in Base classes
    //////////////////////////////////////////////

    BoolS factoryMode = GetFactoryMode();
    cout << "\tFactoryMode = " << factoryMode << endl;
    
    BoolS resumeCal = GetResumeCal();
    cout << "\tResumeCal OpVar = " << resumeCal << endl;
    
    BoolS forceFullCal = GetForceFullCal();
    cout << "\tForceFullCal OpVar = " << forceFullCal << endl;

    BoolS expandedDatalog = GetExpandedDatalog();
    cout << "\tExpandedDatalog = " << expandedDatalog << endl;

    
    // Sequential Characterization Parameter
    BoolS seqentialBool = false;
    if( GetCharParameter ("Sequential", seqentialBool))
    {
        std::cout << "\tSequential CharParam = " << seqentialBool << endl;
    }
    else
    {
            TaskNoError = false;
    }


    /////////////////////////////////////////////////
    // Demonstrate  TaskParameters and Global Options
    /////////////////////////////////////////////////

    cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
    cout << "\tInternalName: " << GetInternalName() << endl;
    cout << "\tExternalName: " << GetExternalName() << endl;
    cout << "\tDescription: " << GetDescription() << endl;
    cout << "\tStdfName: " << GetSTDFName() << endl;

    // Global options
    std::cout << endl << "GLOBAL OPTIONS" << endl;
    cout << "GetUserRole() " << GetUserRole() << endl;
    cout << "GetDlogLevel() " << GetDlogLevel() << endl;
    cout << "GetBinaryDlog() " << GetBinaryDlog() << endl;
    cout << "GetHaltOnFail() " << GetHaltOnFail() << endl;
    cout << "GetBreakOnFail() " << GetBreakOnFail() << endl;
    cout << "GetBreakOnTestID() " << GetBreakOnTestID() << endl;
    cout << "GetBreakOnTask() " << GetBreakOnTask() << endl;
    cout << "GetLoopCount() " << GetLoopCount() << endl;

    /////////////////////////////////////////////////////////////////
    // Demonstrate converting PinM from PinML to get slot and channel
    /////////////////////////////////////////////////////////////////

     PinML myPinML = "RF32_1+RF32_7+RF32_11";
     IntS numPins = myPinML.GetNumPins();
     cout << "myPinML = " << myPinML << ", Number of Pins = " << numPins << endl;
     PinM myPin = myPinML[1];
     StringS myPinS = myPin.GetName();
     char myPinZ[101] = "";
     strncpy(myPinZ,myPin.GetName(), 100 );
     cout << "myPinML[1] name = " << myPinS << endl;
     const utl_IPinML &ipins =UTL_GetInternalPinML( myPin );
     utl_IPinMLIter ipinsIter = ipins.Begin();
     if( !ipinsIter.End() )
     {
         int slot = (*ipinsIter).GetBoardSlot();
         cout << "\tSlot(RF32_1) = " << slot << endl;
         int chan = (*ipinsIter).GetBoardChannel();
         cout << "\tChan(RF32_1) = " << chan << endl;
     }

     myPin = myPinML[2];;
     const utl_IPinML &ipins2 =UTL_GetInternalPinML( myPin );
     ipinsIter = ipins2.Begin();
     if( !ipinsIter.End() )
     {
         int slot = (*ipinsIter).GetBoardSlot();
         cout << "\tSlot(RF32_2) = " << slot << endl;
         int chan = (*ipinsIter).GetBoardChannel();
         cout << "\tChan(RF32_2) = " << chan << endl;
     }

   	 cout << "Convert to internal and back " << endl;
	 myPinML = "RF32_13+RF32_7+RF32_11";
	 const utl_IPinML &ipinsml = UTL_GetInternalPinML( myPinML );
	 string tempStr = " ";
	 bool isFirstPin = true;
	 for( utl_IPinMLIter ipinsmlIter = ipinsml.Begin(); !ipinsmlIter.End(); ipinsmlIter++)
	 {
		 if( isFirstPin==true)
		 {
			 isFirstPin=false;
		 }
		 else
		 {
			 tempStr += "+";
		 }
		 tempStr += EV_Pgid((*ipinsmlIter).GetPgid()).GetName(); 
	 }
	 PinML rtnMyPinML = tempStr.c_str();
	 cout << rtnMyPinML << endl;

	 // Use method in Base class to get PinML from internalPinML
	 PinML myNewPinML;
	 GetPinMLFromIPinML( ipinsml, myNewPinML);
	 cout << "GetPinMLFromIPinML( ipinsml, myNewPinML); myNewPinML =" << myNewPinML << endl;

     ///////////////////////////////////////////////////////////////
     // Demonstrate iterating through Pins
     ///////////////////////////////////////////////////////////////

    // PinLists
    std::cout << endl << "\tPIN LISTS" << endl;
    const utl_IPinML inventoryIPinML = GetInventoryPins(); // Get all pins in inventory

    std::cout << "\tInventory Pins: \t";
    for (utl_IPinMLIter inventoryPinsIter = inventoryIPinML.Begin(); !inventoryPinsIter.End(); inventoryPinsIter++)
    {
        std::cout << EV_Pgid((*inventoryPinsIter).GetPgid()).GetName() << ", ";
    }
        
    std::cout << endl;
    
    const utl_IPinML taskInventoryIPinML = GetTaskInventoryPins(); // Get all pins that match the Hardware Type Attribute in Task Description
    std::cout << "\tTask Inventory Pins: \t";
    for (utl_IPinMLIter taskInventoryPinsIter = taskInventoryIPinML.Begin(); !taskInventoryPinsIter.End(); taskInventoryPinsIter++)
        std::cout << EV_Pgid((*taskInventoryPinsIter).GetPgid()).GetName() << ", ";
    std::cout << endl;
    
    // Configuration Access
    const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();// Get all pins that match the Hardware Type Attribute in Task Description

    // THERE IS NO IPINML to PINML method
    // PinML pinml = convertIPinML_to_PinML( taskConfiguredIPinML ); not defined

    std::cout << "\tTask Configured Pins: \t";
    for (utl_IPinMLIter taskConfiguredPinsIter = taskConfiguredIPinML.Begin(); !taskConfiguredPinsIter.End(); taskConfiguredPinsIter++)
        std::cout << EV_Pgid((*taskConfiguredPinsIter).GetPgid()).GetName() << ", ";
    std::cout << endl;


    std::cout << "\titerator to PinM: \t";
    for (utl_IPinMLIter taskConfiguredPinsIter = taskConfiguredIPinML.Begin(); !taskConfiguredPinsIter.End(); taskConfiguredPinsIter++)
    {
        // THIS DOESN'T WORK
        //int pinRes =  (*taskConfiguredPinsIter).GetResource();
        //const PinML pinml0 = UTL_GetPinMLFromResources( &pinRes, 0 );
        //const PinML pinml1 = UTL_GetPinMLFromResources( &pinRes, 1 );
        //std::cout << "pin0=" << pinml0.GetName() << ", pin1=" << pinml1.GetName() << "// ";

        // THIS WORKS
        //PinML thisPinML= EV_Pgid((*taskConfiguredPinsIter).GetPgid()).GetName();
        //std::cout << thisPinML[0].GetName() << ", ";

        // THIS IS THE ABOVE IMPLEMENTED IN DCVBase class static method
        PinM pinm;
        GetPinMFromIPinMLIter( taskConfiguredPinsIter, pinm );
        std::cout << pinm.GetName() << ", ";
    }
    std::cout << endl;

	// Use generic datalogger
	UnisonDlog *pDatalogger = new UnisonDlog();
	pDatalogger->useRegistry(localRegistry);
	StringS rfTitle = "RF32DevDatalogger";
	pDatalogger->DLogTestTitle( rfTitle );

	std::cout << "\tindex through PinML: \t";
	unsigned int myNumPins = myPinML.GetNumPins();
	for( unsigned int pinIndex=0; pinIndex < myNumPins; pinIndex++ ) 
	{
		PinM dlogPort = myPinML[pinIndex];
		char dlogComment[256] = "MyDlogCommentText";
		double dlogVal = 9.5;
		double dlogNom = 10.0;
		double dlogTol = 1.0;
		unsigned int testID = 1234;
		TaskPass &= pDatalogger->DLog( 	testID, 
				dlogPort, 
				dlogVal, 
				dlogNom, 
				dlogNom - dlogTol, 
				dlogNom + dlogTol, 
				DLOG_SCALE_NONE, 
				DLOG_UNIT_DB, 
				dlogComment, 
				1, 
				STDF_RATIO_20LOG);
	}
	std::cout << endl;

	/////////////////////////////////////////////////////
	// Demonstrate Array of FloatM1D
	/////////////////////////////////////////////////////

	FloatM1D myFM1D(3);
	myFM1D.SetValue(0, 0.0);
	myFM1D.SetValue(1, 1.0);
	myFM1D.SetValue(2, 2.0);
	for(int i=0; i<myFM1D.GetSize(); i++)
	{
		cout << "myFM1D[" << i << "]" << myFM1D[i] << endl;
		cout << "myFM1D[SITE_1][" << i << "]" << myFM1D[SITE_1][i] << endl;
	}

	FloatM1D myFM1D1(3);myFM1D1.SetValue(0,10.0);myFM1D1.SetValue(1,11.0);myFM1D1.SetValue(2,12.0);
	FloatM1D myFM1D2(3);myFM1D2.SetValue(0,20.0);myFM1D2.SetValue(1,21.0);myFM1D2.SetValue(2,22.0);
	FloatM1D myFM1D3(3);myFM1D3.SetValue(0,30.0);myFM1D3.SetValue(1,31.0);myFM1D3.SetValue(2,32.0);
	FloatM1D myFM1D4(3);myFM1D4.SetValue(0,40.0);myFM1D4.SetValue(1,41.0);myFM1D4.SetValue(2,42.0);
	FloatM1D myFM1D5(3);myFM1D5.SetValue(0,50.0);myFM1D5.SetValue(1,51.0);myFM1D5.SetValue(2,52.0);
	ArrayOfFloatM1D myAFM1D( 4 );
	myAFM1D[0]=myFM1D1;
	myAFM1D[1]=myFM1D2;
	myAFM1D[2]=myFM1D3;
	myAFM1D[3]=myFM1D4;
	cout << "myAFM1D=" << myAFM1D << endl;
	for(int i=0; i<myAFM1D.GetSize(); i++)
	{
		cout << "myAFM1D[" << i << "]=" << myAFM1D[i] << endl;
	}

	/////////////////////////////////////////////////////
	// Demonstrate PWL Limits
	/////////////////////////////////////////////////////

	FloatS MyExp, MyHiLim, MyLoLim;
	FloatS MyXVal = 5.0;
	bool foundLimit = false;
	StringS baseLimitName = "GainPoints";
	StringS internalTaskName = GetInternalName();
	for( int i=0; i<10; i++ )
	{
		foundLimit = GetPWLTaskLimits( baseLimitName, MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
		if( foundLimit==true)
			cout << "GetPWLTaskLimits: MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;
		else
			cout << "Limit not Found: BaseName = " << baseLimitName << endl;
		MyXVal = (i+1) * 75.0;
	}
	MyXVal=5.0;
	foundLimit = Get2ConditionTaskLimits( "GainPoints_LIM1", "GainPoints_LIM2", 
									  MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	cout << "2Condition: MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;
	MyXVal=20.0;
	foundLimit = Get2ConditionTaskLimits( "GainPoints_LIM1", "GainPoints_LIM2", 
									  MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	cout << "2Condition: MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;
	MyXVal=75.0;
	foundLimit = Get2ConditionTaskLimits( "GainPoints_LIM1", "GainPoints_LIM2", 
									  MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	cout << "2Condition: MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;
	MyXVal=150.0;
	foundLimit = Get2ConditionTaskLimits( "GainPoints_LIM1", "GainPoints_LIM2",
									  MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	cout << "2Condition: MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;

	MyXVal=600.0;
	foundLimit = GetLineTaskLimits( "Line_TOL", "Line_M",
									  MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	cout << "LineLimits(M): MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;

	foundLimit = GetPolynomialTaskLimits( "PolyLine_TOL", "PolyLine_M1", "PolyLine_M2", 
									  MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	cout << "GetPolynomialTaskLimits(2): MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;

	foundLimit = GetPolynomialTaskLimits( "PolyLine_TOL", "PolyLine_M1", "PolyLine_M2", "PolyLine_M3",
									  MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	cout << "GetPolynomialTaskLimits(3): MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;

    /////////////////////////////////////////////////////
    // Demonstrate Handling return status to the SMC+ GUI
    /////////////////////////////////////////////////////

    // see TaskPass above

	// Check for reset until generic datalogger does
	cout << "testing reset_flag" << endl;
	if( tr_sp->reset_flag != EVs_RUN_MODE ) 
	{
		cout << "----------------------------------------------" << endl;
		cout << "----------------------------------------------" << endl;
		cout << "reset was detected and std::exception() thrown" << endl;
		cout << "----------------------------------------------" << endl;
		cout << "----------------------------------------------" << endl;
		throw std::exception();
	}
	else
	{
		cout << "------------------" << endl;
		cout << "reset not detected" << endl;
		cout << "------------------" << endl;
	}

    /////////////////////////////////////////////////////
    // Demonstrate Reading DCV Diagnostic Frequency File
    /////////////////////////////////////////////////////
    char diagFreqFileName[1000] = "RF32Calibration_RFCALCFG.csv";
    char rfSetupModeString[100] = "RF_SETUP_MEASURE";
    doubleSet freqMeasList = GetDiagnoticFrequencyList( diagFreqFileName, rfSetupModeString, false);
    doubleSet::iterator freqIter;
    for( freqIter=freqMeasList.begin(); freqIter!=freqMeasList.end(); freqIter++)
    {
        cout << "*freqIter=" << *freqIter << endl;
    }

    bool isInList = IsDiagnosticFrequency( 10.0e6 , freqMeasList );
    cout << "10.0e6 isInList (should be true) =" << isInList << endl;

    isInList = IsDiagnosticFrequency( 20.0e6 , freqMeasList );
    cout << "20.0e6 isInList (should be false) =" << isInList << endl;



}

UDSTASK_CLASS(RF32DevDemonstration)


