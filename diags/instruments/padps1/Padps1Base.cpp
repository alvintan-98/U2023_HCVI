// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Author: Dennis Lia
// Date: July, 18 2014
// Description: RF32 DCV source file
//

#include "Padps1Base.h"

#include "UnisonDriver.h"       // for idrivers



#include "testerbus/manager/TesterBusIf.h"

//#include "InitTester.h"

using namespace UTL;
using namespace DCV;
using namespace std;
using namespace LTXC;
using namespace DCVAPI;

// Initialize Static Parameters
BoolS Padps1Base::TaskSetupPass = true;          // assigned by Padps1SetupTask TRUE by default - TRUE = Task Setup passed.
BoolS Padps1Base::TaskPassed = true;   
bool  Padps1Base::DCVTrace  = false;     // default disables cout traces in task methods for debug purposes.  set to true by setting environment variable LTXC_DIAG_TRACE_DCV
int gDCVTraceIndent = 0; // gets incremented by the DCV_TRACE_BEGIN macro and gets deincremented by DCV_TRACE_END macro

BoolS Padps1Base::FactoryMode = false;
BoolS Padps1Base::ExpandedDatalog = false;
BoolS Padps1Base::PADPS1Trace = false;
BoolS Padps1Base::DoSerialMeasure = false;
BoolS Padps1Base::AlwaysSaveCalFile = false;
BoolS Padps1Base::UseOpToolOpVars = false;
BoolS Padps1Base::ContinueOnSetupFail = false;   // TRUE = Continue Checker Tests on Padps1CheckSetup fail.

StringS Padps1Base::TesterNameStr = "";
StringS Padps1Base::SysIdStr = "";
StringS Padps1Base::SysIdStr_NS = "";
StringS Padps1Base::StartTimeStr = "";
StringS Padps1Base::SysIdStr_StartTimeStr = "";
StringS Padps1Base::SysIdStr_StartTimeStr_NS = "";
                      

FloatS Padps1Base::InitializeDelay = 2.0;      // After RF.Initialize()
FloatS Padps1Base::LBConnectDelay = 0.100;    // After making ALB port connections
FloatS Padps1Base::AdjPortDelay = 0.020;      // After making Adjacent Port change
FloatS Padps1Base::SourceDelay = 0.002;       // Measure After SetSource
FloatS Padps1Base::ReflectDelay = 0.0002;     // Measure After switching vector port reflection path
FloatS Padps1Base::DigitizerDelay = 0.030;    // Measure After Digitizer change
FloatS Padps1Base::FilterDelay = 0.010;       // Measure After IF Filter Path change
FloatS Padps1Base::NoiseDelay = 0.025;        // Measure After IF Filter Path change
FloatS Padps1Base::DetectorDelay = 0.050;     // Measure After Detector change
FloatS Padps1Base::FrequencyDelay = 0.001;    // Measure After Source frequency change
FloatS Padps1Base::DSADelay = 0.001;          // Measure After RF or IF DSA code change
FloatS Padps1Base::DigiPotDelay = 0.002;      //0.001  Changed by mcollins 20120503 due to failures on mx4  // Measure After RF PA DigiPot code change
FloatS Padps1Base::ExtSourceDelay = 0.030;    //0.030;    // Measure After External source level change
FloatS Padps1Base::ExtFrequencyDelay = 0.010; // Measure After External source frequency change
FloatS Padps1Base::ExtMeterDelay = 0.005;     // Measure After RF source level change to PowerMeter
FloatS Padps1Base::AwgDelay = 0.010;          // After Awg change

BoolS Padps1Base::EnableWritePlotFiles = true;


// Constructor
//--------------------------------------------------------------------------------------------------------
Padps1Base::Padps1Base()
{
    isSim = LTXC::Core::TesterBusIf().isSimMode();

    /*
    Padps1DiagName = "";
    OpVarName = "";
    */
}


//--------------------------------------------------------------------------------------------------------
// Destructor
Padps1Base::~Padps1Base()
{

}

//--------------------------------------------------------------------------------------------------------
