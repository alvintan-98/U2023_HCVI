//-----------------------------------------------------------------------------
//
//  Module : dctm_class_TRMD.cxx
//  Purpose: source file for TRMD class
//
//-----------------------------------------------------------------------------
// Class to facilitate TRMD Theremal Module Temperature Control
//

#include "dctm_class_TRMD.h"

using namespace DCV;
 
// Class implemetation
//------------------------------------------------------------------------------
// Method: 			TRMD
// Description:		Construct a TRMD class object                 
// Preconditions:	input arguments point to objects
// Inputs:          pdctmdriver is pointer to Dctm driver
//                  istestersimulated is true if tester is being simulated
// Return:          na
// Postconditions:  private properties save the input arguments
// Notes:           This class has the life span of the execute method       
//------------------------------------------------------------------------------
TRMD::TRMD( Dctm* pdctmdriver, bool istestersimulated ) 
{
    _pDctmDriver = pdctmdriver;              // Not changed from here on
    _IsTesterSimulated = istestersimulated;  // Not changed from here on
    _ServoCalSetPoint = 0.0;                 // Set in ApplyServoCalSetPoint()
}
TRMD::~TRMD()
{
}

double TRMD::DetermineServoCalSetPoint( int boardslotnum )
{
    double servoCalSetPoint = 0.0;
    double tau=100.0;
    double startTemp=0.0;
    double oneTauTemp=0.0;
    int samplesPerMeasure=100;
    double secondsBetweenSamples=0.050;


    // Force the heater control to 50% power level
    _pDctmDriver->SetTRMDMode( boardslotnum, DCTM_TRMD_MODE_DUTY_CYCLE_ON );

    // Measure the start temperature
    startTemp = MeasureTemperature(boardslotnum, samplesPerMeasure, secondsBetweenSamples );

    // Wait for the remainder of one tau interval
    _DlogF.printf( "TRMD Initial Temperature: %f\n", startTemp );
    _DlogF.printf( "TRMD Waiting %i seconds for thermal change...\n", (int)tau );
     
    double waitTotalSeconds = tau;
    int waitNumWholeSeconds = (int)( tau - (double)samplesPerMeasure * secondsBetweenSamples );
    double waitRemainder =  waitTotalSeconds - (double)waitNumWholeSeconds;
    for( int i=0; (i < waitTotalSeconds) && !(_IsTesterSimulated); i++ )
    {
        _pDctmDriver->Wait(1.0);
        _DlogF.printf( "." );
    }
    _pDctmDriver->Wait( waitRemainder );
    _DlogF.printf( "\n" );

    // Measure temperature after one tau time
    oneTauTemp = MeasureTemperature( boardslotnum, samplesPerMeasure, secondsBetweenSamples );

    // Compute where the temperature is heading ( ie.. servo cal set point )
    servoCalSetPoint = startTemp + ( oneTauTemp - startTemp) / ( 1.0 - pow(2.718281828,-(tau/tau)) ); 
    _DlogF.printf( "TRMD Temperature one Tau: %f\n", oneTauTemp );
    _DlogF.printf( "TRMD Computed TRMD Servo SetPoint Temperature: %f\n", servoCalSetPoint );

    return( servoCalSetPoint );

    

}





double TRMD::MeasureTemperature( int boardslotnum, int samplespermeasure, double secondsbetweensamples )
{
    double temperature = 0.0;
    double tempsum = 0.0;
    for( int sample=1; sample<=samplespermeasure; sample++ )
    {
        _pDctmDriver->GetMonitor( boardslotnum, DCTM_BRD_MONITOR_THMD_TEMP, &temperature);
        tempsum += temperature;
        _pDctmDriver->Wait( secondsbetweensamples );
     }
    temperature = tempsum/samplespermeasure;
    return( temperature );
}
bool TRMD::ApplyServoCalSetPoint( int boardslotnum, DctmBoard* pDctmBoard, DctmCalibration* pDctmCalibration, double setpoint )   
{
    bool rtnBool = true;

    // write the setpoint to FPGA
    pDctmCalibration->SetDCTemperatureSetPoint( setpoint );

    // set the calibration status to allow the servo to use the cal value
    pDctmBoard->SetCalibrated(CCV_PASSED);

    // Turn the Servo ON using the setpoint
    _pDctmDriver->SetTRMDMode( boardslotnum, DCTM_TRMD_MODE_SERVO_ON, setpoint );
    _ServoCalSetPoint = setpoint;

    // reset the calibation status so following test use the default values
    pDctmBoard->SetCalibrated(CCV_NOT_RUN);

    return( rtnBool );
}

double TRMD::GetAppliedServoCalSetPoint()
{
    return _ServoCalSetPoint;
}

