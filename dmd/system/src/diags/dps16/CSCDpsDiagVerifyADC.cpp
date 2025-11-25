#include "CSCDpsDiagVerifyADC.h"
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

//##ModelId=4017031D0348
CSCDpsDiagVerifyADC::CSCDpsDiagVerifyADC( const string &configuration,
					  int           slot,
					  CTaskBase*    dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
    init(slot, configuration);
}



//##ModelId=40490E700374
CSCDpsDiagVerifyADC::~CSCDpsDiagVerifyADC()
{

}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagVerifyADC::displayResult ( std::vector<double>& data,
				     double v_expect,
				     DisplayStruct& displayStruct )
{
   return displayMeasurementResultOSI ( data, v_expect, U_V, displayStruct );
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagVerifyADC::initDisplayParam (  )
{
    CSCDiagControl control;
    CSCDpsDiagBaseClass::initDisplayParam ( Display, control, 
					     dps16::DPS16_VREF_LIMIT_ACC,
					     dps16::DPS16_VREF_LIMIT_OFFSET );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagVerifyADC::setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam )
{
    initMeasureParameter ( dpsMsrParam );

    m_filterTime = dps16::SlowFilterTime;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagVerifyADC::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements,m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagVerifyADC::initForAtestRun ( DpsMeasureParameter& dpsMsrParam )
{

    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagVerifyADC::runTestForOneAdcRange ( dps16::MeasSource msrSource,
					     DpsMeasureParameter dpsMsrParam)
{
    CSC::Diag::teDiagResult testStatus = CSC::Diag::keCalDiagPass;

    m_hdrDisplayedFlag = 0;

    m_displayHeader = true;
    
    // selecct the adc range we are testing
    dpsMsrParam.m_measSource = msrSource;

    doPreMeasurementSetup ( dpsMsrParam );

    for (int i = 0; i < 2;  ++i ) {

	std::vector<double> data;
	
	double v_expect = i == 0 ? m_ref3V : m_refGnd;

	m_DPS16Type->setCalCtrl(m_currentSlot, i == 0 ? dps16::Cal_Ref : 
				 dps16::Cal_Gnd );

        PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,10000);

	getMeasurementFromAdc ( CSC::Diag::Dps16::AllDps, data, dpsMsrParam );
	 
	if ( CSC::Diag::keCalDiagFail == displayResult ( data, v_expect, Display ) ) {
	    testStatus = CSC::Diag::keCalDiagFail;
        }


	pause ( );

        if ( CSCDpsDiagBaseClass::checkLoop( ) ) {
            i = i - 1;
        }
		else
		{
    		m_curTestID.incr();
		}
        
    } // end of outsite loop

    return testStatus;
}

/**************************************************************
 *
 *
 */
//##ModelId=40170318015F
CSC::Diag::teDiagResult
CSCDpsDiagVerifyADC::runTest( )
{
#if 0
    m_strStrm << endl << endl <<"DPS ADC VERIFY DIAG"<< endl;
    m_strStrm << "\t " << setw(40) << setfill('-') << endl << setfill(' ');

    m_strStrm << "\t CSCDpsVerifyADC::runTest " << endl;
    m_strStrm << "\t Slot " << m_currentSlot << endl;
    m_strStrm << "\t Each dps ADC is connected to the internal 3V reference and ground." << endl;
    m_strStrm << "\t " << setw(40) << setfill('-') << endl << setfill(' ');
#endif
    CSC::Diag::teDiagResult testStatus = CSC::Diag::keCalDiagPass;

    try {
	//m_diagDisplayUtil->logOutPut ( m_strStrm );

	DpsMeasureParameter dpsMsrParam;

	setupMeasurementParmameters ( dpsMsrParam  ) ;

	initForAtestRun ( dpsMsrParam );


	initDisplayParam (  );
    m_curTestID.set( 0 );

    setDlogComment( "4V range" );

	testStatus = runTestForOneAdcRange ( dps16::V_REF_4V, dpsMsrParam );

    setDlogComment( "8V range" );

	if ( keCalDiagFail == runTestForOneAdcRange ( dps16::V_REF_8V, dpsMsrParam ) ) {
	    testStatus = CSC::Diag::keCalDiagFail;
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

