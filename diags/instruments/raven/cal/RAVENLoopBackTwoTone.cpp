#include <Unison.h>

#include <iostream>
#include <iomanip>
#include <string>
#include <map>
#include <cmath>
#include <stdio.h>

#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "cosmlib/exception/Exceptions.h"
#include "dev/DcvApiDiagSupport.h"
#include "RAVENBase.h"
#include "RAVENCalTestIDRegistry.h"
//#include "TTIQModulatorCalV3.h"
#include "rfAppsSupport.h"
#include "genericDlog.h"
#include "Source/IDrivers/Multipliers.h"   // should be last

#define FW               10   // field width for cout
#define HW               30   // header field width for cout
// ThisOneHere

using namespace std;
using namespace LTXC;
 
//IQModulatorCalxy IQCX;

// create enum to control spectrum plot 
enum            acSpectrumPlotEnum { NO_PLOT, STAGGERED, OVERLAY};
typedef EnumS  <acSpectrumPlotEnum> acSpectrumPlot; 
static bool AutoCalLoadboardOpened = false;
void PowerUpUserSupply();
void PowerDownUserSupply();
void DisconnectAutocal();
TMResultM CheckRFWorking( const PinM & SRC, const PinM & MSR, FloatS RF_Freq, FloatS RF_Level, const BoolS & useSplitMode );
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////

class RAVENTTCal : public RAVENBase
{
public:
    RAVENTTCal() {};
    virtual ~RAVENTTCal() {};

private:
    void InitParams();
    void TaskSetup() {};                // Hardware setup
    void DCVTaskExecute();
    void TaskCleanup(bool is_reset) {}; // Cleanup hardware setup
    void UpdateCharParams();
};

void RAVENTTCal::InitParams()
{
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter( "EnableTwoToneCal", "step size between tonesEnable the test.", BoolS(false));
    AddCharParameter( "CalAll",   "TRUE = If not newer that program start time, calibrate.", BoolS(true));
    AddCharParameter( "CalStale", "TRUE = If not newer than last SWG or RF cal, calibrate ( normal case ).", BoolS(true));
    // The following come from TwoCanCalibrationDbg.una
    AddCharParameter( "BrickCount", "# of bricks to cal.", IntS(1));
    AddCharParameter( "StartPortNum", "First port to cal.", IntS(1));
    AddCharParameter( "StopPortNum", "Last port to cal.", IntS(1));
    AddCharParameter( "rfFreq", "Starting RF frequency.", FloatS(5.8e+9));
    AddCharParameter( "toneSpacing", "step size between tones.", FloatS(40));
};


void RAVENTTCal::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

void RAVENTTCal::DCVTaskExecute()
{
    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails its
    // Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional
    // cals/tests
    if( TaskSetupPassed==false )
    return;

    bool isTestEnabled (false);
    if( !DCVAPI::DiagSupportAPI::GetCharParameter("EnableTwoToneCal", isTestEnabled))
      cout<<"Internal Error: Characaterization Parameter EnableTwoToneCal not found, defaulting to " << isTestEnabled << endl;

    pDatalogger->useRegistry(twoToneRegistry);
    pDatalogger->DLogTestTitle("RAVENCalTwoTone");

    if (!isTestEnabled) // by default this test won't run. Need to set the char param to run it.
      return;

		// TODO:  This warning is for development.  Remove before delivery.
		if (GetForceFullCal()) {
			cout << "\n\n *** Warning:  Incremental cal is not selected.  *** \n\n" << endl;   // bjwhite
		}

    // This is here to prevent the error message
		// "Invalid scalar source primary reference path gain calfactor"
		// TODO:  Is it in fact okay to run two-tone cal with RF cal factors set
		// to nominal?
    //RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
     int BrickCount = 0;
    int StartPortNum = 0;
    int StopPortNum = 0;
    double rfFreq = 0.0;
    double toneSpacing = 0.0;

    if( !DCVAPI::DiagSupportAPI::GetCharParameter("BrickCount", BrickCount))
      cout<<"Internal Error: Characaterization Parameter BrickCount not found, defaulting to " << BrickCount << endl;
    if( !DCVAPI::DiagSupportAPI::GetCharParameter("StartPortNum", StartPortNum))
      cout<<"Internal Error: Characaterization Parameter StartPortNum not found defaulting to " << StartPortNum << endl;
    if( !DCVAPI::DiagSupportAPI::GetCharParameter("StopPortNum", StopPortNum))
      cout<<"Internal Error: Characaterization Parameter StopPortNum not found, defaulting to " << StopPortNum << endl;
    if( !DCVAPI::DiagSupportAPI::GetCharParameter("rfFreq", rfFreq))
      cout<<"Internal Error: Characaterization Parameter rfFreq not found, defaulting to " << rfFreq << endl;
    if( !DCVAPI::DiagSupportAPI::GetCharParameter("toneSpacing", toneSpacing))
      cout<<"Internal Error: Characaterization Parameter toneSpacing not found, defaulting to " << toneSpacing << endl;

#if 0
		cout << "StartPortNum = " << StartPortNum << endl;
		cout << "StopPortNum  = " << StopPortNum  << endl;
		cout << "BrickCount   = " << BrickCount  << endl;
#endif
    TTCAL.Loopback_TwoTone_(BrickCount, StartPortNum, StopPortNum, rfFreq,
      toneSpacing, true /*DlogOn*/);

    // The following will prevent the diag from putting untested.
    int numBricks = RFDIAG.GetNumBricks();
    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        int dlogTestID = 100;
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)ravenBrick);
	pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "TwoTone Cal is Complete", "");
    }

}

UDSTASK_CLASS(RAVENTTCal)
