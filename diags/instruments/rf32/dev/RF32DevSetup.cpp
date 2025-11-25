// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32DevSetup.cpp
// Description: RF32 DCV source file
// 


#include "RF32DevSetup.h"

using namespace std;


void RF32DevSetup::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
 }

void RF32DevSetup::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    RF32Base::TaskGroupSetup(RF32_DIAG_TYPE_DEV);

}

void RF32DevSetup::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    IntS argInt = 1;
    PrintArg( argInt );

    ++RF32Base::S_RF32BaseVal;
    PrintArg( RF32Base::S_RF32BaseVal );

    if( DCVTrace ) 
    {
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Don't actually do anything here .. TaskGroupSetup is done in TaskSetup

	// Demonstrate Getting User Input from Dataviewer via stdin
/*	char prompt_buff[2048];
	snprintf(prompt_buff, sizeof(prompt_buff),
		"Please Turn Dut Site Power On\n"
		"Use (OK) to continue or (Cancel) to abort the diagnostic");
	int result = pDatalogger->PromptBox(prompt_buff, PB_OKCANCEL); */


	StringS MyString = "";
	UnsignedS MyUnsigned = 0;
	IntS MyInt = 0;
	FloatS MyFloat = 0.0;

	StringS MyString2 = "";
	UnsignedS MyUnsigned2 = 0;
	IntS MyInt2 = 0;
	FloatS MyFloat2 = 0.0;

	// Read single argument values - Note this appears to work
	cout << "Enter StringS >>";
	IntS count = IO.Scan (IO.Stdin, "%s\n",  MyString);
	cout << "\tcount= " << count << ", String=" << MyString << endl;

	cout << "Enter UnsignedS >>";
	count = IO.Scan (IO.Stdin, "%d\n",  MyUnsigned);
	cout << "\tcount= " << count << ", Unsigned=" << MyUnsigned << endl;

	cout << "Enter UnsignedS(hex format) >>";
	count = IO.Scan (IO.Stdin, "%x\n",  MyUnsigned);
	cout << "\tcount= " << count << ", Unsigned=" << MyUnsigned << endl;

	cout << "Enter IntS >>";
	count = IO.Scan (IO.Stdin, "%d\n",  MyInt);
	cout << "\tcount= " << count << ", Int=" << MyInt <<endl;

	cout << "Enter FloatS >>";
	count = IO.Scan (IO.Stdin, "%f\n",  MyFloat);
	cout << "\tcount= " << count <<  ", Float=" << MyFloat << endl;



	// Read multiple argument values - NOTE: Does not appear to work...Only first value is read.

	cout << "Enter StringS StringS>>";
	count = IO.Scan (IO.Stdin, "%s %s\n",  MyString, MyString2);
	cout << "\tcount= " << count << ", String=" << MyString << ", String2=" << MyString2 <<endl;

	cout << "Enter UnsignedS UnsignedS >>";
	count = IO.Scan (IO.Stdin, "%d %d\n",  MyUnsigned, MyUnsigned2);
	cout << "\tcount= " << count << ", Unsigned=" << MyUnsigned <<  ", Unsigned2=" << MyUnsigned2 << endl;

	cout << "Enter UnsignedS(hex format) UnsignedS(hex format) >>";
	count = IO.Scan (IO.Stdin, "%x %x\n",  MyUnsigned, MyUnsigned2);
	cout << "\tcount= " << count << ", Unsigned=" << MyUnsigned << ", Unsigned2=" << MyUnsigned2 << endl;
/*
	cout << "Enter IntS IntS>>";
	count = IO.Scan (IO.Stdin, "%d %d\n",  MyInt, MyInt2);
	cout << "\tcount= " << count << ", Int=" << MyInt << ", Int2=" << MyInt2 << endl;
*/
	cout << "Enter FloatS FloatS >>";
	count = IO.Scan (IO.Stdin, "%f %f\n",  MyFloat, MyFloat2);
	cout << "\tcount= " << count <<  ", Float=" << MyFloat << ", Float2=" << MyFloat2 << endl;


	MyString = "";
	MyUnsigned = 0;
	MyInt = 0;
	MyFloat = 0.0;
	cout << "Enter StringS UnsignedS IntS FloatS >>";
	count = IO.Scan (IO.Stdin, "%s %d %d %f\n", MyString, MyUnsigned, MyInt, MyFloat);
	cout <<  "String=" << MyString << endl;
	cout <<  "Unsigned=" << MyUnsigned << endl;
	cout <<  "Int=" << MyInt <<endl;
	cout <<  "Float=" << MyFloat << endl;


}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32DevSetup::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void RF32DevSetup::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
     if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RF32DevSetup)

