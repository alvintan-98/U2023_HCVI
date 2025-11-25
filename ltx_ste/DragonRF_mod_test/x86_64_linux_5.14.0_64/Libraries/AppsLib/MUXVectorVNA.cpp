#include <UnisonDiag.h>
#include <Unison.h>
#include <UnisonBIFs.h>
#include "Rf16IDriver.h"
#include "IDriver.h"
#include "GpibIDriver.h"
#include "RF32.h"
#include <iostream>
#include <iomanip>
#include "TesterApi.h"
#include "StiUnits.h"

//#include "Common_Utils.h"
#include "DiagCommonSupport.h"
#include "NetworkAnalyzer_8719.h"



TMResultS MUXVectorVNA(StringS DataComment)
{   
	TMResultS       TestResult        = TM_PASS;
	BoolM           Test_Failed     = false;
	StringS 		bin = "Fail";

	cout << "Starting MUXVectorVNA Tests" << endl <<endl;

	//char		tStr[200];
	
	UnsignedS BRICK = Globals::GetBrick(); 
	UnsignedS MUX = Globals::GetModule();
        
        RFDIAG.ResetMux (BRICK, MUX);

	RFMuxModeS	MuxInputModes[4] =  {RF_MUX_OTHER_BRICK, RF_MUX_LO_MUX, RF_MUX_OTHER_MUX, RF_MUX_2TONE };

	//RFDIAG.SetMuxOutputTerminated(BRICK, MUX, BoolS1D(4, true));
    RFDIAG.SetMuxInput (
        BRICK,
        MUX,
        RF_MUX_2TONE,   //RFMuxModeS
        0.0);    // Input DSA
        
    RFDIAG.SetMuxOutput(
        BRICK,
        MUX,
        BoolS1D(4, true),      // Port  or Bool portlist
        0.0,   // Output DSA
        true);  // Output Gain
        
	// SET VNA
	IntS VNA_Address = 20;
	IntS GPIB_TimeOut = 15;
    
	Gpib0Init();
	GpibSetTimeOut(VNA_Address, GPIB_TimeOut);

	s_param_data mux_vna_data(2);

	// Terminated 
	StringS path = "\\\\hsb3\\mnt\\RF_DATA\\RF32\\mux_vna_gain_compare\\";
	path = "/tmp/";

	string fnamet;
	fnamet = "MUXVectorVNA_" + DataComment + Globals::GetSerialNum() +".s2p";
	TIME.Wait(100msec);
	mux_vna_data.get_from_vna((int)VNA_Address);
   string FullFileName;
   FullFileName = (string)path + fnamet;
   mux_vna_data.write_file(FullFileName);
	//cout << "path = " << "\n" << path << "\n" << "fnamet = " << "\n" << fnamet << endl ;
   //cout << "FullFileName = [" << FullFileName << "]" << endl;
   /*
	// Gain
	RFDIAG.SetMuxOutput(BRICK, MUX, 4, 31.75, true);
	string fnameg;
	fnameg = "MUXVectorVNA" + Globals::GetSerialNum() + "_Gain"  + ".s4p";
	TIME.Wait(100msec);
	mux_vna_data.get_from_vna(20, true, path, fnameg);
	cout << "path = " << "\n" << path << "\n" << "fnameg = " << "\n" << fnameg << endl ;

	// Bypass
	RFDIAG.SetMuxOutput(BRICK, MUX, 4, 31.75, false);
	string fnameb;
	fnameb = "MUXVectorVNA" + Globals::GetSerialNum()  + "_Bypass" + ".s4p";	
	TIME.Wait(100msec);	
	mux_vna_data.get_from_vna(20, true, path, fnameb);
	cout << "path = " << "\n" << path << "\n" << "fnameb  = " << "\n" << fnameb << endl ;    
*/


	//sprintf(tStr," End of Vector Tests -- OVI Gated Off!\n ");
	cout << "Finished MUXVectorVNA Tests" << endl <<endl;
	return UTL_VOID;
		
}
