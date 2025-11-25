#include "CSCDpsDiagForceVoltage.h"
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
#include <vector>
#include "PhxUtils.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;


//##ModelId=4123BA240261
CSCDpsDiagForceVoltage::CSCDpsDiagForceVoltage( const string &configuration,
						int           slot,
						CTaskBase*    dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )

{
    init(slot, configuration);
}// end of CSCDpsDiagForceVoltage::CSCDpsDiagForceVoltage



//##ModelId=4123BA24026C
CSCDpsDiagForceVoltage::~CSCDpsDiagForceVoltage()
{

}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagForceVoltage::displayResult ( std::vector<double>& data,
					     double vExpect,
					     DisplayStruct& displayStruct)
{
    return displayMeasurementResultOSI ( data, vExpect, U_V, displayStruct );

}

/**************************************************************
 *
 *
 */
void CSCDpsDiagForceVoltage::setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam )
{
    initMeasureParameter ( dpsMsrParam, dps16::V_REF_4V );

    m_filterTime = dps16::SlowFilterTime;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagForceVoltage::initDisplayParam ( DisplayStruct& display,
						CSCDiagControl& control )
{

    CSCDpsDiagBaseClass::initDisplayParam ( display, control, dps16::DPS16_V_LIMIT_ACC,
					    dps16::DPS16_V_LIMIT_OFFSET );

    // for now, hardCode the testDetail
    display.m_TestDetail = STANDARD;
    switch ( display.m_TestDetail ) {
    case EXHAUSTIVE : m_incrementSize = 0.1; m_curTestID.setIncr( 10 ); break;
    case STANDARD   : m_incrementSize = 1.0; m_curTestID.setIncr( 100 ); break;
    case QUICK      : m_incrementSize = 3.0; m_curTestID.setIncr( 300 ); break;
    }
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagForceVoltage::initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
					       DisplayStruct& display,
					       CSCDiagControl& control )
{

    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );

    initDisplayParam ( display, control );
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagForceVoltage::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
//##ModelId=4123BA240275
CSC::Diag::teDiagResult  CSCDpsDiagForceVoltage::runTest( )
{
#if 0
    m_strStrm << endl << endl <<" DPS FORCE VOLTAGE DIAG"<< endl;
    m_strStrm << "\t ----------------------------------------------"
	      << "-------------------------------------------------"
	      << "------------------" << endl;
    m_strStrm << "\t CSCDpsForceVoltage::runTest " << endl;
    m_strStrm << "\t Slot " << m_currentSlot << endl;
    m_strStrm << "\t DPS forces 0 to 6 volts into open load. " << endl;
    m_strStrm << "\t ----------------------------------------------"
	      << "-------------------------------------------------"
	      << "------------------" << endl;
#endif
    teDiagResult testStatus = keCalDiagPass;

    try {
	//m_diagDisplayUtil->logOutPut ( m_strStrm );


	bool characterize  = m_testParams->isParamSet ( "CharacterizeVolt" );

	DpsMeasureParameter dpsMsrParam;

	DisplayStruct displayStruct;

	CSCDiagControl control;

	setupMeasurementParmameters ( dpsMsrParam ) ;

	initForAtestRun ( dpsMsrParam, displayStruct, control );

	Voltage.m_slewRate = 0.01;                // 10mV/us

	std::vector<double>  data;

	csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );


	// do the verifaction twice. once at 2Amp range and once at 200uA range
	const char* cRangeMsg[ ] = { "2A", "200uA" };
	double cRangeCmd [ ] = { 2, 200e-6 };
    const int rangeTestID[] = { 0, 1000000 };
    const int rangeTestID1VF[] = { 10000, 1010000 };

	char* vcr;
	for ( int cRange = 0 ; cRange < 2; cRange++ ) {

        m_curTestID.set( rangeTestID[cRange] );

	    m_hdrDisplayedFlag = 0;
	    m_displayHeader = true;

	    double incrementSize = (characterize) ? 0.001: 0.2;
        m_curTestID.setIncr( (characterize) ? 10: 2000 );

	    static std::string strVoltInc ("VOLT_INC");
	    m_testParams->getTestParam ( strVoltInc, incrementSize, incrementSize);

	    if ( ( vcr = getenv ("FV_CR") ) != 0 ) cRange = atoi ( vcr );

		if(cRange > sizeof(cRangeCmd)/sizeof(*cRangeCmd)) break;
	    Current.m_iRange = cRangeCmd[ cRange ];

        std::ostringstream ostrStream;
        ostrStream << cRangeMsg[ cRange ] << " range ";
        setDlogComment( ostrStream.str ( ) );


	    m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );

	    bool incChanged = false;

	    for (double vForce = 0.0; vForce <= 6.0; vForce += incrementSize ) {

		if ( false == incChanged && (vForce >= 1.0 ) )   {
		    incrementSize = 1.0;
		    vForce = 1.0;
                m_curTestID.set( rangeTestID1VF[cRange] );
		    incChanged = true;
		}

		m_DPS16Type->setVForce(signalID_AllElements, 6.0, vForce == 0.0 ? 0.02 : vForce);

		dpsMsrParam.m_measSource = (vForce < 4) ? V_MEAS_4V : V_MEAS_8V;

		doPreMeasurementSetup ( dpsMsrParam );

		PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,100000);

		getMeasurementFromAdc ( CSC::Diag::Dps16::AllDps, data, dpsMsrParam );

		if ( keCalDiagFail == displayResult ( data, vForce == 0.0 ? 0.02 : vForce,
						    displayStruct) ) {
		    testStatus = keCalDiagFail;
		}


		pause ( );

		if ( CSCDpsDiagBaseClass::checkLoop() )
		{
			vForce = vForce - incrementSize;
		}
		else
		{
        	m_curTestID.incr();
		}

	    } // end of force voltage loop

	    if ( 0 != vcr ) break;
	}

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

