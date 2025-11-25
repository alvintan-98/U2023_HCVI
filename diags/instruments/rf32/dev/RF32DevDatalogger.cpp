// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32DevDatalogger.cpp
// Description: RF32 DCV source file
// 

#include "RF32DevDatalogger.h"

using namespace DCV;
using namespace std;


void RF32DevDatalogger::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter( "Sequential", "TRUE=Override default Parallel measurements and perform Sequential measurements instead.", BoolS(true));

 }

void RF32DevDatalogger::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32DevDatalogger::DCVTaskExecute()        // Used to execute a Task
{

    // Internal Task Name
    if( DCVTrace ) 
    {
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    }

    ///////////////////////////
    // Demonstrate datalogging
    ///////////////////////////

	// Use generic datalogger
    UnisonDlog *pDatalogger = new UnisonDlog();
    pDatalogger->useRegistry(localRegistry);

//    pDatalogger->SetCurrentTask( this );  // NOT SUPPORTED IN DiagTesterApi how is this done?

    StringS rfTitle = "RF32DevDatalogger";
    pDatalogger->DLogTestTitle( rfTitle );
    pDatalogger->DLogSubtitle( "MEASURE RF SUB-TITLE" );
    pDatalogger->DLogTestMessage( 0, "MEASURE RF MESSAGE %i", 1 );
    pDatalogger->DLogInfo( "MEASURE RF INFO");

    int testID = 1000;             
    PinM pin = "RF32_1";     
//    PinM pin = "DIBUCBIT1";  // only one pin in list    
    FloatS value    = 10.1;          
    FloatS expected = 10.0;        
    FloatS loLimit  = 9.5;         
    FloatS hiLimit  = 10.5;         
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_MILLI; 
    DLOG_UNIT_ENUM baseUnit        = DLOG_UNIT_DB; 
    StringS comment                = "DLOGCOMMENT:";           
    IntS numDigits                 = 8; // digits to the right of decimal point display, -1=default				   
    STDF_RATIO_ENUM stdfRatio = STDF_RATIO_20LOG;
    TaskPass &= pDatalogger->DLog( testID,
                  pin,
                  value,          
                  expected,        
                  loLimit,         
                  hiLimit,         
                  displayScaling, 
                  baseUnit, 
                  "Digits=8,Ratio=20Log",//comment,           
                  numDigits, // digits to the right of decimal point display, -1=default				   
                  stdfRatio); // Sets STDF Ratio Calculation mode. applies to any baseUnit.

    TaskPass &= pDatalogger->DLog( testID += 1000,
                  pin,
                  value,          
                  expected,        
                  loLimit,         
                  hiLimit,         
                  displayScaling, 
                  baseUnit, 
                  "Digits=-1,Ratio=20Log", //comment,           
                  -1, //numDigits, // digits to the right of decimal point display, -1=default				   
                  stdfRatio); // Sets STDF Ratio Calculation mode. applies to any baseUnit.

    TaskPass &= pDatalogger->DLog( testID += 1000,
                  "RF32_16", //pin,
                  value,          
                  expected,        
                  loLimit,         
                  hiLimit,         
                  displayScaling, 
                  baseUnit, 
                  "Digits&Ratio=Defaults"); //comment ); // Sets numDigits and STDF Ratio Calculation mode to default values.

    TaskPass &= pDatalogger->DLog( testID += 1000,
                  "RF32_32", //pin,
                  value,          
                  expected,        
                  loLimit,         
                  hiLimit,         
                  displayScaling, 
                  baseUnit, 
                  "Digits=4,Ratio=Default", //comment,
                  4  // Sets numDigits 
                  ); // Sets STDF Ratio Calculation mode to default values.

	// Demonstrate using infinity as a limit
	double x = HUGE_VAL;
	cout << "cout x=HUGE_VAL=" << x << endl;
	printf( "printf x=HUGE_VAL=%f\n", x);

	if( x>6160.0 ) cout << "x=HUGE_VAL Greater than 6000.0" << endl;
	if( -x<-6160.0 ) cout << "x=-HUGE_VAL Less than -6000.0" << endl;

	cout<< "pow( 10.0, 6000.0/20.0 )=" << pow( 10.0, 6000.0/20.0 ) << endl;
	cout<< "pow( 10.0, 3000.0/10.0 )=" << pow( 10.0, 3000.0/10.0 ) << endl;

	double y = INFINITY;
	cout << "y=INFINITY=" << y << endl;
	cout << "y=-INFINITY=" << -y << endl;

	TaskPass &= pDatalogger->DLog(  testID += 1000, 
						PinM("RF32_1"), 
						140.0, 
						120.0, 
						100.0, 
						6000.0, 
						DLOG_SCALE_NONE, 
						DLOG_UNIT_DBM, 
						"6000.0", 
						1, // numDigits
						STDF_RATIO_20LOG);

	TaskPass &= pDatalogger->DLog(  testID += 1000, 
						PinM("RF32_1"), 
						140.0, 
						120.0, 
						100.0, 
						INFINITY, 
						DLOG_SCALE_NONE, 
						DLOG_UNIT_DBM, 
						"INFINITY", 
						1, // numDigits
						STDF_RATIO_20LOG);
	char* pEnd;
	TaskPass &= pDatalogger->DLog(  testID += 1000, 
						PinM("RF32_1"), 
						140.0, 
						120.0, 
						100.0, 
						strtod("infinity",&pEnd), 
						DLOG_SCALE_NONE, 
						DLOG_UNIT_DBM, 
						"strtod(\"infinity\",&pEnd)", 
						1, // numDigits
						STDF_RATIO_20LOG);

	TaskPass &= pDatalogger->DLog(  testID += 1000, 
						PinM("RF32_1"), 
						-140.0, 
						-120.0, 
						-INFINITY, 
						-100.0, 
						DLOG_SCALE_NONE, 
						DLOG_UNIT_DBM, 
						"-INFINITY", 
						1, // numDigits
						STDF_RATIO_20LOG);

    /////////////////////////////////////////////////////
    // Demonstrate Handling return status to the SMC+ GUI
    /////////////////////////////////////////////////////

    // see TaskPass above

}


void RF32DevDatalogger::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace )
    {
         cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
         cout << endl << "\tis_reset = " << is_reset << endl;
    }
}

void RF32DevDatalogger::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RF32DevDatalogger)


