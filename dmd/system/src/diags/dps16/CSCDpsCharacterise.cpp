#include <stdlib.h>
#include <iostream>


#include "CSCDpsCharacterise.h"
#include<iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>                          //    cout, cin, cerr
#include "PhxUtils.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;


CSCDpsCharacterise::CSCDpsCharacterise( const string &configuration,
					int           slot,
					CTaskBase    *dcInterface )
    : CSCDpsDiagBaseClass( dcInterface )
{
    init(slot, configuration);

    m_testParams->getTestParam ( "NUMPT", m_samplesPerMeasurement, 32 );

    m_testParams->getTestParam ( "VOLT_INC", m_voltageInc, 0.5 );

}// end of CSCDpsManufactureSuppt::CSCDpsManufactureSuppt


CSCDpsCharacterise::~CSCDpsCharacterise()
{

}

CSC::Diag::teDiagResult  CSCDpsCharacterise::runTest()
{
    initForAtestRun ( );
    measure3VRef ( );
    //checkAdc ( );
    return keCalDiagPass;
}

/**************************************************************
 *
 *
 */
void CSCDpsCharacterise::measure3VRef ( )
{
    DpsMeasureParameter dpsMsrParam;

    initMeasureParameter( dpsMsrParam );

    dpsMsrParam.m_adcCtrl &= ~0x400;

    doPreMeasurementSetup ( dpsMsrParam );

    m_strStrm << "********************** The number of points is " << dpsMsrParam.m_numSample << endl;
    m_strStrm << "<<<<<<<<<<<<<<<<<<<<<< sampleInterval " << dpsMsrParam.m_sampleInterval << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );

    // connect the 3V referance
    m_DPS16Type->setCalCtrl( m_currentSlot,  dps16::Cal_Ref );

    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,20 * 000);

    std::vector<double> measuredV;
    const bool calibrated = false;
    getMeasurementFromAdc ( CSC::Diag::Dps16::AllDps, measuredV, dpsMsrParam, calibrated );

    m_DPS16Type->setCalCtrl( m_currentSlot, dps16::Normal_DPS );


    vector<bool> dpssToTest;
    getDpssToTest ( dpssToTest );

    for ( size_t i = 0 ; i < measuredV.size ( ); ++i ) {
	int dpsNum = i % 16;
	if ( dpsNum == 0 ) m_strStrm << endl;
	if ( false == dpssToTest[ dpsNum ]  ) continue;
	m_strStrm <<  " " << fixed << setprecision ( 6 ) << measuredV [ i ] ;
	m_diagDisplayUtil->logOutPut ( m_strStrm );
    }

    m_strStrm << endl << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );
}

void CSCDpsCharacterise::initForAtestRun ( )
{
    m_filterTime = dps16::SlowFilterTime;
    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );
}
void CSCDpsCharacterise::getDpssToTest ( std::vector<bool>& testDpsFlag )
{

    CSC::Diag::initVec ( testDpsFlag, dps16::numPhysicalDPS, false );

    for ( int i = 0 ; i < numOfDpsToTest ( ); i++ ) {
	int dpsNum = dpsToTest ( i );
	testDpsFlag[ dpsNum ] = true;
    }

}

