#include "CSCDpsDiagCurrentLimit.h"
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
#include <vector>
#include <string>
#include "PhxUtils.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;


//##ModelId=4017063D016F
CSCDpsDiagCurrentLimit::CSCDpsDiagCurrentLimit( const string &configuration,
						int           slot,
						CTaskBase*    dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
  init(slot, configuration);
}


//##ModelId=40BCE5D50349
CSCDpsDiagCurrentLimit::~CSCDpsDiagCurrentLimit()
{


}

/**************************************************************
 *
 *
 */
void CSCDpsDiagCurrentLimit::initDisplayParam ( DisplayStruct&  display,
						CSCDiagControl& control )
{
    CSCDpsDiagBaseClass::initDisplayParam ( display, control, 
					    dps16::DPS16_I_CLAMP_ACC,
					    dps16::DPS16_I_CLMAP_OFFSET );

    // for now, hardCode the testDetail
    switch ( getTestDetailLevel ( ) ) {
    case eDetailed : m_incrementSize = 0.05; m_curTestID.setIncr( 10 ); break;
    case eQuick    : m_incrementSize = 0.5;  m_curTestID.setIncr( 100 ); break; 
    case eStandard : 
    default        :m_incrementSize = 0.1;   m_curTestID.setIncr( 20 ); break;
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagCurrentLimit::initForAtestRun ( DpsMeasureParameter& msrParam,
					       DisplayStruct&       display,
					       CSCDiagControl&      control )
{
    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );

    initMeasureParameter( msrParam, dps16::I_MEAS );

    initDisplayParam ( display, control );
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagCurrentLimit::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
//##ModelId=4017063302AF
CSC::Diag::teDiagResult  CSCDpsDiagCurrentLimit::runTest( )
{
#if 0
    m_strStrm << endl << endl <<"DPS CURRENT LIMIT DIAG"<< endl
	      << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl
	      << "\t CSCDpsDiagCurrentLimit::runTest " << endl
	      << "\t Slot " << m_currentSlot << endl
	      << "\t Test verifies if the DPS  clamps at various currents. " << endl
	      <<"\t The DPS is configured to output 2A, with the currentClamp " << endl
	      <<"\t gradually increasing in value. " << endl;
#endif
    bool testPassed    = true;

    try {

	//m_diagDisplayUtil->logOutPut ( m_strStrm );

	bool continue_flag = true; // flag to stop test

	CSCDiagControl Control;

	Control.m_DisplayLevel = DISPLAY_ALL;
	DisplayStruct       display;
	DpsMeasureParameter msrParam;
	CSCDiagControl      control;

	initForAtestRun ( msrParam, display, control );

	csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );  // all 16 pins
	initializeDiag( signalID_AllElements, m_currentSlot );

	doPreMeasurementSetup ( msrParam );

	m_DPS16Type->setIRange(signalID_AllElements,dps16::IRange_2A);

    std::ostringstream ostrStream;
    ostrStream << "2A range ";
    setDlogComment( ostrStream.str ( ) );

	double iClampLowA = 0.010;
	double iClampHighA = 2;
  
	display.m_offsetAdj = m_maxCurrentRangeValue[ CSC::Diag::Dps16::CurRange2A ] 
	    * dps16::DPS16_I_CLMAP_OFFSET;

	double resistor     =  m_refResistorForCurRange[ CSC::Diag::Dps16::CurRange2A ];
	double vForce       = 6.1; //2.0 * resistor; //basically force 2 A.

	m_hdrDisplayedFlag = 0;
	for (int j = 0; j < numOfDpsToTest ( ) ; ++j ){
	    int dpsNum = dpsToTest ( j );

        m_curTestID.set( 0 );// Reset to start for each channel

	    csc::UINT32 signalID = signalIdFor ( dpsNum );

	    connectCalResistorForCurrentRange ( CSC::Diag::Dps16::CurRange2A );

	    if ( m_testParams->isParamSet ( strNoCalResistor ) == false ) {
		connectDpsToCalBus ( dpsNum, m_maxCurrentRangeValue[ CSC::Diag::Dps16::CurRange2A ] );
	    }

	    m_DPS16CardImp->setVForce( signalID, vForce ); // range, value

	    double step = (iClampHighA - iClampLowA) * m_incrementSize;
	    
	    for (double iClamp = iClampLowA; iClamp <= (iClampHighA + 0.001); iClamp +=  step ) {

		if ( iClamp > iClampHighA ) iClamp = iClampHighA;
		m_DPS16Type->setIClamp( signalID, 2.0, iClamp);

		if ( iClamp > 1.99 ) step = 3e-3;
		else if ( iClamp > 1.9 ) step = 10e-3;
		else if ( iClamp > 1.8 )  step = 100e-3;

		PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.020 );

		std::vector<double> iMeasured;
		getPulsedMeasurement ( dpsNum, vForce, resistor,
				       iMeasured, msrParam, true, resistor * iClamp);

		double iClampMeasured = iMeasured[ dpsNum ];

		const static STI_UNITS unit = U_A;
		if ( CSC::Diag::keCalDiagFail == 
		     displayDpsOneMeasurmentResultOSI ( getDlogComment(), 
						  iClampMeasured, iClamp, dpsNum, 
						  unit, display, DISP_HILIMIT_FLAG | DISP_LOWLIMIT_FLAG) ) {

		    testPassed = false;
		}// end of result
           
		PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.010 ); // 10 milli seconds
		//	    usleep(100);


		if ( CSCDpsDiagBaseClass::checkLoop() )
		{
			iClamp = iClamp - step;
		}
		else
		{
			// These double increment test ID are used to make the test ID compatible with the
			// previous datalog records. The previous datalog test ID sets were generated due to
			// programming error.
        	m_curTestID.incr();
        	m_curTestID.incr();
		}

		pause ( );

		if ( ! continue_flag ) break;

	    } // end of one iClamp loop

	    if ( ! continue_flag ) break;

	    m_DPS16Type->setVForce(signalID_AllElements, 6.0, 0); // range, value
	    m_DPS16Type->setCalCtrl(m_currentSlot,  dps16::Normal_DPS );
	} // end of element loop


    } catch ( CSC::Diag::MaxFailAbortTestException e ) {
	;
    } catch ( CSC::Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } catch ( ... ) {
	cleanup ( );
	return keCalDiagAborted;
    }

    cleanup ( );

    return testPassed ? keCalDiagPass : keCalDiagFail;

} // end of run Test

