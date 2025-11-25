#include <iterator>
#include <cmath>

#include <string>
#include "CSCDpsDiagCurrentMeasure.h"
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
#include <vector>


using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;
using LTXC::Cosmos::MicroSecDelay;

string CSCDpsDiagCurrentMeasure::m_currentRangeStr[ dps16::numOfCurrentRanges ]  = {
    "2A", "200mA", "2mA", "200uA"
};

const int rangeTestID[] = { 0, 1000000, 2000000, 3000000 };

double CSCDpsDiagCurrentMeasure::m_rngError[dps16::numOfCurrentRanges] = {
    dps16::DPS16_I_LIMIT_ACC_Rng1,
    dps16::DPS16_I_LIMIT_ACC_Rng2,
    dps16::DPS16_I_LIMIT_ACC_Rng3,
    dps16::DPS16_I_LIMIT_ACC_Rng4
};

double CSCDpsDiagCurrentMeasure::m_offsetAdj[dps16::numOfCurrentRanges]  = {
    dps16::DPS16_I_LIMIT_OFFSET_Rng1,
    dps16::DPS16_I_LIMIT_OFFSET_Rng2,
    dps16::DPS16_I_LIMIT_OFFSET_Rng3,
    dps16::DPS16_I_LIMIT_OFFSET_Rng4
};

//##ModelId=401705AA0243
CSCDpsDiagCurrentMeasure::CSCDpsDiagCurrentMeasure( const string &configuration,
						    int           slot,
						    CTaskBase*    dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
  init(slot, configuration);
}


//##ModelId=40BCE5D602A0
CSCDpsDiagCurrentMeasure::~CSCDpsDiagCurrentMeasure()
{


}

/**************************************************************
 *
 *
 */
double CSCDpsDiagCurrentMeasure::measureCurrent ( int dpsNum,
						  DpsMeasureParameter& msrParam,
						  double currentRange,
						  double vForce,
						  double resistor )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    std::vector<double> iMeasured;

    m_DPS16Type->setMeasSource( signalID_AllElements, msrParam.m_measSource );
    m_DPS16Type->setIRange( signalID_AllElements, currentRange );

    bool calibrated = true;
    getPulsedMeasurement ( dpsNum, vForce, resistor,
			   iMeasured, msrParam, calibrated );

    if ( m_testParams->isParamSet ( CSC::Diag::Dps16::strVerbose ) ) {
	m_strStrm << "\t measured " << iMeasured[ dpsNum ] << "A";

	if ( m_maxMeasuredValue.size ( ) > 0 ) {
	    m_strStrm << " Max current " << m_maxMeasuredValue[ dpsNum ]
		 << "  Min current " << m_minMeasuredValue[ dpsNum ]
		 << " spread " << m_maxMeasuredValue[ dpsNum ] - m_minMeasuredValue[ dpsNum ];
	}

	m_strStrm  << endl ;
	m_diagDisplayUtil->logOutPut ( m_strStrm );
    }

    return ( iMeasured[ dpsNum ] );
}


/**************************************************************
 *
 *
 */
double CSCDpsDiagCurrentMeasure::measureVoltage ( int dpsNum, DpsMeasureParameter& msrParam,
						  double vForce, double resistor )
{
    //    csc::UINT32 signalID = signalIdFor ( dpsNum );
    csc::UINT32 signalID = signalIdFor ( CSC::Diag::SigAllChannel );

    std::vector<double> vMeasured;

    msrParam.m_measSource = dps16::V_MEAS_RCAL_4V;
    if ( vForce >= 4.0) msrParam.m_measSource = dps16::V_MEAS_RCAL_8V;

    m_DPS16Type->setMeasSource( signalID, msrParam.m_measSource);

    bool calibrated = true;
    getPulsedMeasurement ( dpsNum, vForce, resistor,
			   vMeasured, msrParam, calibrated );

    double voltMeasured = vMeasured [ dpsNum ];

    if ( m_testParams->isParamSet ( CSC::Diag::Dps16::strVerbose ) ) {
	m_strStrm << "\t Forced " << vForce  << "V. Measured " << voltMeasured << "V";

	if ( m_maxMeasuredValue.size ( ) > 0 ) {
		m_strStrm << " Max voltage " << m_maxMeasuredValue[ dpsNum ]
		     << "  Min voltage " << m_minMeasuredValue[ dpsNum ]
		     << " spread " << m_maxMeasuredValue[ dpsNum ] - m_minMeasuredValue[ dpsNum ];

	}
	m_strStrm << endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );

	pause ( );
    }

#   if (0) // It is not used for Unison
    if ( abs ( voltMeasured - vForce ) > 100e-3 ) {
	if ( m_testParams->isParamSet ( CSC::Diag::Dps16::strDebug ) ) {
	    m_strStrm << "Can not force " << vForce  << " on dps " << dpsNum << endl;
	    m_strStrm << "The measured voltage is " << voltMeasured << endl ;
	    m_diagDisplayUtil->logOutPut ( m_strStrm );
	}
	voltMeasured = vForce;

	pause ( );
    }
#   endif

    return ( voltMeasured );
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagCurrentMeasure::getMeasurements ( csc::UINT32 signalID, int dpsNum,
						 DpsMeasureParameter& dpsVoltMsrParam,
						 DpsMeasureParameter& dpsCurrentMsrParam,
						 double vForce,
						 double& voltMeasured,
						 double& currentMeasured,
						 double& currentExpected,
						 double resistor )
{


    voltMeasured = measureVoltage ( dpsNum, dpsVoltMsrParam, vForce, resistor );

    currentMeasured = measureCurrent (dpsNum, dpsCurrentMsrParam, Current.m_iRange,
				      vForce, resistor );

	// Debugging usage - CWLEE
	// printf("vforce=%f vmeas=%f imeas=%f resistor=%f\n", vForce, voltMeasured, currentMeasured, resistor);

    currentExpected = ( voltMeasured / resistor );
}


/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagCurrentMeasure::testAcurrentRange ( CSC::Diag::Dps16::CurrentRange currentRange,
						   double                   vForceHi,
						   double                   vForceLow,
						   double                   incrementSize,
						   DpsMeasureParameter&     dpsVoltMsrParam,
						   DpsMeasureParameter&     dpsMsrParam,
						   DisplayStruct&           display)
{

    int			idx;
	double		delta_lim[11];
    double  	hi_lim;
	double		inc;
    char    	comm_str[256];
	STI_UNITS 	unit_use;

    teDiagResult testStatus = keCalDiagPass;
    bool continueTest = true;

    DCV::GenericDlog     *m_dlog = new DCV::GenericDlog();

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    switch (currentRange)
    {
	    case CurRange2A:
		    delta_lim[0]  = 2.00e-3;
		    delta_lim[1]  = 2.40e-3;
		    delta_lim[2]  = 2.80e-3;
		    delta_lim[3]  = 3.20e-3;
		    delta_lim[4]  = 3.60e-3;
		    delta_lim[5]  = 4.00e-3;
		    delta_lim[6]  = 4.50e-3;
		    delta_lim[7]  = 5.00e-3;
		    delta_lim[8]  = 5.00e-3;
		    delta_lim[9]  = 5.50e-3;
		    delta_lim[10] = 6.00e-3;
            hi_lim = 12.0e-3;
			inc = 200.0e-3;
			unit_use = U_mA;
            sprintf(comm_str, "2A range");
            break;
	    case CurRange200mA:
		    delta_lim[0]  = 200.0e-6;
		    delta_lim[1]  = 200.0e-6;
		    delta_lim[2]  = 300.0e-6;
		    delta_lim[3]  = 300.0e-6;
		    delta_lim[4]  = 350.0e-6;
		    delta_lim[5]  = 400.0e-6;
		    delta_lim[6]  = 400.0e-6;
		    delta_lim[7]  = 500.0e-6;
		    delta_lim[8]  = 500.0e-6;
		    delta_lim[9]  = 600.0e-6;
		    delta_lim[10] = 600.0e-6;
            hi_lim = 1.20e-3;
			inc = 20.0e-3;
			unit_use = U_uA;
            sprintf(comm_str, "200mA range");
            break;
		case CurRange2mA:
		    delta_lim[0]  = 2.00e-6;
		    delta_lim[1]  = 2.40e-6;
		    delta_lim[2]  = 2.80e-6;
		    delta_lim[3]  = 3.20e-6;
		    delta_lim[4]  = 3.60e-6;
		    delta_lim[5]  = 4.00e-6;
		    delta_lim[6]  = 4.50e-6;
		    delta_lim[7]  = 5.00e-6;
		    delta_lim[8]  = 5.00e-6;
		    delta_lim[9]  = 5.50e-6;
		    delta_lim[10] = 6.00e-6;
            hi_lim = 12.0e-6;
			inc = 200.0e-6;
			unit_use = U_uA;
            sprintf(comm_str, "2mA range");
            break;
        default:
		case CurRange200uA:
		    delta_lim[0]  = 200.0e-9;
		    delta_lim[1]  = 250.0e-9;
		    delta_lim[2]  = 300.0e-9;
		    delta_lim[3]  = 300.0e-9;
		    delta_lim[4]  = 400.0e-9;
		    delta_lim[5]  = 400.0e-9;
		    delta_lim[6]  = 450.0e-9;
		    delta_lim[7]  = 500.0e-9;
		    delta_lim[8]  = 500.0e-9;
		    delta_lim[9]  = 550.0e-9;
		    delta_lim[10] = 600.0e-9;
            hi_lim = 1.20e-6;
			inc = 20.0e-6;
			unit_use = U_nA;
            sprintf(comm_str, "200uA range");
            break;
    }


    for ( int i = 0; continueTest && i < numOfDpsToTest ( ) ; ++i ){

        m_curTestID.set( rangeTestID[currentRange] );// Reset to range start for each channel

	int dpsNum = dpsToTest ( i );

	csc::UINT32 signalID = signalIdFor ( dpsNum );

	initializeDiag( signalID, m_currentSlot);

	if ( m_testParams->isParamSet ( "NO_CAL_RESISTOR" ) == false ) {
	    m_DPS16Type->setCalCtrl( m_currentSlot,
				     m_resistorCalCtrlForCurRange[ currentRange ] );

	    connectDpsToCalBus ( dpsNum, m_maxCurrentRangeValue [ currentRange ] );
	}

	dpsMsrParam.m_measSource = dps16::I_MEAS;

    idx = 0;
	double	expect = 0.0;

	for (double vForce = vForceLow; vForce <= vForceHi; vForce += incrementSize) {

	    //**********************************************************************************
	    // To improve the accuracy of Iexpect, we let it equal to Vmeasured/R.
	    // Vmeasure is the voltage at the load resistor

	    double voltMeasured;
	    double currentExpected, currentMeasured;
	    double resistor = m_refResistorForCurRange[ currentRange ];
        char   meas_str[256];

	    getMeasurements ( signalID, dpsNum,
			      dpsVoltMsrParam, dpsMsrParam,
			      vForce, voltMeasured,
			      currentMeasured, currentExpected,
			      resistor );


        snprintf(meas_str, sizeof(meas_str), "%s measurement (force %f)", comm_str, vForce);
        m_dlog->DLog( m_curTestID.get() + 10, meas_str, currentMeasured, expect - hi_lim,
						expect + hi_lim, U_A, "", DiagSupportLib::GetSlotNumber(), dpsNum);

        snprintf(meas_str, sizeof(meas_str), "%s delta (force %f)", comm_str, vForce);
        if (false ==  m_dlog->DLog( m_curTestID.get(), meas_str, currentMeasured - currentExpected, -delta_lim[idx],
						delta_lim[idx], unit_use, "", DiagSupportLib::GetSlotNumber(), dpsNum)) {
		testStatus = keCalDiagFail;
	    }


	    pause ( );

	    if ( currentExpected > 2.0 ) break;

	    if ( !CSCDpsDiagBaseClass::checkLoop() )
		{
        	m_curTestID.incr();
			idx++;
			expect += inc;
		}
		else
		{
			vForce -= incrementSize;
		}

	} // end of for vForce do loop

	m_DPS16Type->setVForce( signalID_AllElements, 6.0, 0);

	clearCalRelays ( );

    } // end of element loop

    return testStatus;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagCurrentMeasure::setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam )
{
    initMeasureParameter ( dpsMsrParam, dps16::I_MEAS );

    m_filterTime = dps16::SlowFilterTime;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagCurrentMeasure::initDisplayParam ( DisplayStruct& display,
						  CSCDiagControl& control )
{
    CSCDpsDiagBaseClass::initDisplayParam ( display, control, 0.001, 3.0e-3 );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagCurrentMeasure::initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
						 DisplayStruct& display)
{

    CSCDiagControl control;
    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );

    initDisplayParam ( display, control );

}


/**************************************************************
 *
 *
 */
void CSCDpsDiagCurrentMeasure::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
//##ModelId=4017059C00DC
CSC::Diag::teDiagResult
CSCDpsDiagCurrentMeasure::runTest( )
{
#if 0
    m_strStrm << endl << endl <<"DPS CURRENT MEASURE DIAG"<< endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );

    m_strStrm << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl
	      << "\t CSCDpsDiagCurrentMeasure::runTest " << endl
	      << "\t Slot " << m_currentSlot << endl
	      << "\t DPS forces various voltages at various current ranges " << endl
	      <<"\t with different internal loads." << endl
	      <<"\t Test return the current read back from the various sense resistors.  " << endl
	      << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl;
#endif
    teDiagResult testStatus = keCalDiagPass;

    try {

	//m_diagDisplayUtil->logOutPut ( m_strStrm );

	DpsMeasureParameter dpsMsrParam;

	DpsMeasureParameter dpsVoltMsrParam;

	DisplayStruct display;

	setupMeasurementParmameters ( dpsMsrParam ) ;

	initForAtestRun ( dpsMsrParam, display );

	dpsVoltMsrParam = dpsMsrParam;

	dpsVoltMsrParam.m_adcCtrl = 0x410 | dpsMsrParam.m_templateLoc;
	dpsVoltMsrParam.m_measSource = dps16::V_MEAS_4V;

	csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

	Voltage.m_slewRate = 0.01;
	// 10mV/us
	m_filterTime = dps16::SlowFilterTime; //15.0e-6;

	Current.m_iClamp = 2.0;

	doPreMeasurementSetup ( dpsMsrParam );

	for ( int i = 0; i < numOfCurrentRangeToTest ( ); ++i ) {

	    CSC::Diag::Dps16::CurrentRange curRange = currentRangeToTest ( i );

        m_curTestID.set( rangeTestID[curRange] );

	    double vForceLow   = 0;

		// Since m-refResistorForCurRange contents depend on the resistor cal results, that may cause vForceHi be variable.
		// We intend to make the tests settings consistent for all the time, that will be nice to do data analysis.
		//
	    double vForceHi    = m_maxCurrentRangeValue[ curRange ] * m_refResistorForCurRange[ curRange ];

	    if ( vForceHi > 6.1 )  vForceHi  = 6.1;

	    display.m_offsetAdj = m_offsetAdj[ curRange ];
	    display.m_rngError  = m_rngError[ curRange ];
	    display.m_fail_cntr = 0;

        std::ostringstream ostrStream;
        ostrStream << m_currentRangeStr[ curRange ] << " range delta";
        setDlogComment( ostrStream.str ( ) );

	    signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );
	    Current.m_iRange     = m_currentRangeCtrl[ curRange ];
	    m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );

	    double incrementSize;

#		if (0)
	    switch ( getTestDetailLevel ( ) ) {
	    case eDetailed : incrementSize = vForceHi / 20; m_curTestID.setIncr( 10 ); break;
	    case eQuick    : incrementSize = vForceHi / 5;  m_curTestID.setIncr( 40 ); break;
	    default        :
	    case eStandard : incrementSize = vForceHi / 10; m_curTestID.setIncr( 20 ); break;
	    }
#		else
	    incrementSize = vForceHi / 10;
		{	// Round down the value to 6 digits after floating point
			signed int udata;

			udata = int(incrementSize * 1000000);
			incrementSize = double(udata) / 1000000.0;
		}
		m_curTestID.setIncr( 20 );
#		endif

	    static std::string strVoltInc ("VOLT_INC");
	    m_testParams->getTestParam ( strVoltInc, incrementSize, incrementSize);

	    m_hdrDisplayedFlag = 0;
	    if ( keCalDiagFail == testAcurrentRange ( curRange,
						    vForceHi, vForceLow,
						    incrementSize,
						    dpsVoltMsrParam, dpsMsrParam,
						    display ) ) {

		testStatus = keCalDiagFail;
	    }

	} // end of 1 current resistor selection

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

    return testStatus;
}

