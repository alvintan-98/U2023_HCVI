// FXSelfTest.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <Envision\WinInclude\IntegrationCommon.h>
#include <register_names.h>
#include <EVm_WriteReg.h>
//#include <hwp.h>
//#include <IPinGroup.h>
//#include <ITesterChannel.h>
#include <EvPinResource.h>
#include <Pgid.hxx>

int main(int argc, char* argv[])
{
	// The following code should actually end up in FX1::Init() in some form

	EvResource * EvMap = new EvResource;

	int Pins[3][IMaxSite] =
	{	{  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16 },
		{ 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 },
		{ 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48 } };

//	EvMap->PinUpdate ( 1, Pins[0] );
//	EvMap->PinUpdate ( 2, Pins[1] );
//	EvMap->PinUpdate ( 3, Pins[2] );

	IMasterList::SetPinMapping (EV_INSTRUMENT, (IPinResource *) EvMap);

// Step 1: write register.
	printf ("Writing to EV_Pgid object of Tester Channel type (channel 1):\n");

	msd_write_int(RESET, EV_Pgid(TCH_TO_PGID(1)), 1234);

	printf ("Writing to EV_Pgid object of Tester Channel type (channel 1)\n");
	printf ("     ... to the mapped register:\n");

	msd_write_int(DPREC, EV_Pgid(TCH_TO_PGID(1)), 1234);

	printf ("\nWriting to Tester Channels 1..4 directly:\n");

	msd_write_int(RESET, TCH_TO_PGID(1), 1234);
	msd_write_int(RESET, TCH_TO_PGID(2), 1234);
	msd_write_int(RESET, TCH_TO_PGID(3), 1234);
	msd_write_int(RESET, TCH_TO_PGID(4), 1234);

	printf ("\nWriting to Tester Channel Array (channels 1..4):\n");

	EV_Pgid tch1(TCH_TO_PGID(1)), tch2(TCH_TO_PGID(2)), 
			tch3(TCH_TO_PGID(3)), tch4(TCH_TO_PGID(4));
	EV_Pgid tcharr;
	tcharr  = tch1 + tch2;
	tcharr += tch3 + tch4;

	msd_write_int(RESET, tcharr, 1234);

// Step 2: Writing into the pin

	printf ("\nWriting to Pin 1 directly:\n");

	msd_write_int(DPREC, 1, 1234);

	printf ("Writing to EV_Pgid object of Pin type (pin 1):\n");

	msd_write_int(DPREC, EV_Pgid(1), 1234);

// Step 3: Writing into the pin-group
	EV_Pgid pin1(1), pin2(2), pin3(3);
	EV_Pgid pgroup;
	pgroup  = pin1 + pin2;
	pgroup += pin3;

	printf ("\nWriting to Pin-group {1,2,3}:\n");

	msd_write_int(DPREC, pgroup, 1234);

// Step 3: Writing to no instance

	printf ("\nWriting to no instance:\n");
	msd_write_int(RESET, 1234);

	return 0;
}

