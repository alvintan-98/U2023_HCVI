#include <algorithm>
#include <functional>
#include <cmath>

#include "CSCDpsDiagBaseClass.h"
#include "system/include/diags/common/CSCAbortTestException.h"
#include <fstream>                           //    file stream
#include <time.h>
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <vector>
#include <sys/time.h>
#include <map>
#include <string>
#include <sstream>
#include <unistd.h>
#include "PhxUtils.h"





using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC;
using namespace CSC::Diag::Dps16;


// **************************************************************
//

int CSCDpsDiagBaseClass::m_numInstantiation = 0;

// **************************************************************

std::map<CSC::Diag::Dps16::CurrentRange, dps16::CalCtrlFunc>  CSCDpsDiagBaseClass::m_resistorCalCtrlForCurRange;

std::map<CSC::Diag::Dps16::CurrentRange, double>  CSCDpsDiagBaseClass::m_refResistorForCurRange;

std::map<CSC::Diag::Dps16::CurrentRange, double> CSCDpsDiagBaseClass::m_currentRangeCtrl;

std::map<CSC::Diag::Dps16::CurrentRange, double> CSCDpsDiagBaseClass::m_maxCurrentRangeValue;

std::map<CSC::Diag::Dps16::DpsGangMode, unsigned int> CSCDpsDiagBaseClass::m_gangModeConfiguration;

/**************************************************************
 *
 *
 */
CSCDpsDiagBaseClass::CSCDpsDiagBaseClass( CTaskBase* dcInterface )
    : m_diagDisplayUtil ( 0 ), m_hdrDisplayedFlag ( 0 ), m_DPS16Type ( 0),
      m_DPS16CardImp( 0 ), m_testParams( 0 )
{
    m_dcInterface = dcInterface;

    m_THConfig        = CSCTHConfigMap::getInstance();
    m_IManager        = CSCInstrumentManager::getIMInstance();
    m_ResMapIfImpl    = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    m_MsgIF           = CSCMessageDriverInterface::getInstance();

    m_diagDisplayUtil = new DiagDisplayUtil ( dcInterface );

    m_freeDps16SigGroupNumber = 0;

    m_dpsToTest          = 0;
    m_currentRangeToTest = 0;

    UpdateCharParams();

    m_gangModeConfiguration[ CSC::Diag::Dps16::TwoAmpMode ]     = 0x0000FFFF;
    m_gangModeConfiguration[ CSC::Diag::Dps16::FourAmpMode ]    = 0x00FF0000;
    m_gangModeConfiguration[ CSC::Diag::Dps16::EightAmpMode ]   = 0x0F000000;
    m_gangModeConfiguration[ CSC::Diag::Dps16::SixteenAmpMode ] = 0x30000000;

}

CSCDpsDiagBaseClass::~CSCDpsDiagBaseClass()
{
    initAllDps16( );

    delete m_cscSigGroup;

    delete m_diagDisplayUtil;

    delete m_testParams;
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::getReferanceLoad ( )
{
    CSCDps16CalContainer calContainer ( m_currentSlot );
    calContainer.readCal ( );
    calContainer.getNistRref ( m_refLoad[ 0 ], m_refLoad[ 1 ],
			       m_refLoad[ 2 ], m_refLoad[ 3 ] );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::getReferanceVoltages( )
{
    CSCDps16CalContainer calContainer ( m_currentSlot );
    calContainer.readCal ( );
    calContainer.getNistVref ( m_ref3V, m_refGnd );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::getTestParams ( CTaskBase* dcInterface )
{
    if( m_testParams == 0)
        m_testParams =  new CSCDps16DiagTestParams ( dcInterface );

    m_dpsToTest          = 0;
    m_currentRangeToTest = 0;
}

/**************************************************************
 *
 *
 */

void CSCDpsDiagBaseClass::UpdateCharParams()
{
    getTestParams ( 0 );

    getDpsToTestTestParam();
    setTestDetailLevel();
}


void CSCDpsDiagBaseClass::setTestDetailLevel ( )
{
    m_testDetailLevel = eStandard;

    if( m_testParams->isParamSet("TEST_DETAIL_LEVEL") ){

	std::string strTestLevel;
	m_testParams->getTestParam ( "TEST_DETAIL_LEVEL",
				     strTestLevel );

	if ( "QUICK" == strTestLevel) m_testDetailLevel = eQuick;
	else if ( "DETAILED" == strTestLevel ) m_testDetailLevel = eDetailed;
	else  m_testDetailLevel = eStandard;

    }
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::setupCurrentRangeMaps ( )
{
    m_resistorCalCtrlForCurRange[ CSC::Diag::Dps16::CurRange2A    ] = dps16::R1;
    m_resistorCalCtrlForCurRange[ CSC::Diag::Dps16::CurRange200mA ] = dps16::R2;
    m_resistorCalCtrlForCurRange[ CSC::Diag::Dps16::CurRange2mA   ] = dps16::R3;
    m_resistorCalCtrlForCurRange[ CSC::Diag::Dps16::CurRange200uA ] = dps16::R4;

    m_currentRangeCtrl[ CSC::Diag::Dps16::CurRange2A    ] = dps16::IRange_2A;
    m_currentRangeCtrl[ CSC::Diag::Dps16::CurRange200mA ] = dps16::IRange_200mA;
    m_currentRangeCtrl[ CSC::Diag::Dps16::CurRange2mA   ] =  dps16::IRange_2mA;
    m_currentRangeCtrl[ CSC::Diag::Dps16::CurRange200uA ] =  dps16::IRange_200uA;

    m_maxCurrentRangeValue[ CSC::Diag::Dps16::CurRange2A    ] = 2;
    m_maxCurrentRangeValue[ CSC::Diag::Dps16::CurRange200mA ] = 200e-3;
    m_maxCurrentRangeValue[ CSC::Diag::Dps16::CurRange2mA   ] = 2e-3;
    m_maxCurrentRangeValue[ CSC::Diag::Dps16::CurRange200uA ] = 200e-6;

    m_refResistorForCurRange[ CSC::Diag::Dps16::CurRange2A    ] = m_refLoad[ 0 ];
    m_refResistorForCurRange[ CSC::Diag::Dps16::CurRange200mA ] = m_refLoad[ 1 ];
    m_refResistorForCurRange[ CSC::Diag::Dps16::CurRange2mA   ] = m_refLoad[ 2 ];
    m_refResistorForCurRange[ CSC::Diag::Dps16::CurRange200uA ] = m_refLoad[ 3 ];

}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::getDpsToTestTestParam ( )
{
    m_testParams->checkDpsToTest ( );
    m_dpsToTest = m_testParams->getDpsToTest ( );
}

/**************************************************************
 *
 *
 */
unsigned int CSCDpsDiagBaseClass::dpsToTestFlag ( )
{
    unsigned int dpsTestFlag = 0x0;

    for ( int i = 0 ; i < numOfDpsToTest ( ); ++i ) {
	dpsTestFlag |=  ( 1 << dpsToTest ( i ) );
    }

    return dpsTestFlag;
}
/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::getCurrentRangeToTestTestParam ( )
{
    m_testParams->checkCurrntRangeToTest ( );
    m_currentRangeToTest = m_testParams->getCurrentRangesToTest ( );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::initAllDps16 ( )
{
    if ( 0 != m_DPS16Type  ) {
	m_DPS16Type->initInstruments ( );
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::initializeDiag(csc::UINT32 signalID, csc::UINT32 slot)
{
    if (m_DPS16Type) {
        m_DPS16CardImp->setVForce(signalID, 0.0);
        m_DPS16Type->resetADCPointer(slot);
	clearCalRelays ( );
    } else {
        m_strStrm << " CSCDpsDiagBaseClass::initializeDiag(void):   ERROR " << endl;
        m_diagDisplayUtil->logFailOutPut ( slot, m_defChan, m_curTestID.get(),
                                           getTestName(), m_strStrm );
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::DpsGangMode dpsGangMode,
					    double filter )
{
    static std::string filterArg ("FILTER_US");

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    m_DPS16Type->setConfiguration( m_currentSlot, 0xFFFF );

    initializeDiag( signalID_AllElements, m_currentSlot );

    Current.m_iRange = 200.0e-6;
    m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );

    Current.m_iClamp = 2.0;
    m_DPS16Type->setIClamp( signalID_AllElements, 2.0, Current.m_iClamp );

    m_filterTime = filter;
    m_testParams->getTestParam ( filterArg, m_filterTime, m_filterTime );
    m_DPS16Type->setMeasFilter(signalID_AllElements, m_filterTime);

    m_DPS16Type->setConfiguration( m_currentSlot,
				   dpsConfigurationFor ( dpsGangMode ) );

    m_DPS16Type->turnOn( signalID_AllElements );

}


/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::init(int slot,
				 const string                  &configuration,
				 CSC::Diag::Dps16::DpsGangMode dpsGangMode )
{
    m_currentSlot = slot;

    // this has to be done before requesting for the instrument
    m_cscSigGroup = new CSCDiagSigGroup ( m_currentSlot,
						 csc::keInstrumentType_DPS16 );

    CSCInstrumentType *instrument = m_ResMapIfImpl->getInstrumentTypePtr( keInstrumentType_DPS16 );

    m_DPS16Type    = reinterpret_cast<CSCDPS16Type *>(instrument);

    if ( 0 == m_DPS16Type  ) {
	m_strStrm << "No DPS16 board available" << endl;
    m_diagDisplayUtil->logFailOutPut ( m_currentSlot, m_defChan, m_curTestID.get(),
                                       getTestName(), m_strStrm );
	return;
    }

    m_DPS16Type->initInstruments ( );

    // this has to be done after initializing the instrument.
    m_cscSigGroup->loadResource ( );

    csc::UINT32 signalId = signalIdFor ( 0 );

    m_DPS16CardImp =  m_DPS16Type->getDps16CardImp ( signalId );

    m_DPS16Type->setConfiguration( m_currentSlot,
				   dpsConfigurationFor ( dpsGangMode ) );

    getReferanceLoad ( );

    getReferanceVoltages ( );

    setupCurrentRangeMaps ( );
}

/**************************************************************
 *
 *
 */
csc::UINT32 CSCDpsDiagBaseClass::signalIdFor(int signal, int slot)
{
    UINT32 signalId = 0xFFFFFFFF;

    int msSignal = (slot << 16) | signal & 0xffff;

    if ( m_signalIdMap.find ( msSignal ) != m_signalIdMap.end ( ) ) {
	signalId = m_signalIdMap[ msSignal ];
    }

    return signalId;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::setQualifiedSite ( const std::vector<int>& validSites )
{
    m_cscSigGroup->setQualifiedSite ( validSites );
}

void CSCDpsDiagBaseClass::setQualifiedSite ( int site )
{
    std::vector<int> validSites;
    validSites.push_back ( site );
    m_cscSigGroup->setQualifiedSite ( validSites );
}

/**************************************************************
 *
 */
unsigned int CSCDpsDiagBaseClass::getSecondFpgaRevLevel(  )
{
    m_DPS16CardImp->waitUntilMsgFifoClear ( );

    m_DPS16CardImp->writeReg ( dps16::dpsWCmdReadSerializer, 0x0, 0 );

    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,10000);

    csc::UINT32 u112Rev;
    m_DPS16CardImp->readReg ( dps16::dpsRCmdReadResultSerializer, u112Rev, 0 );
    u112Rev &= 0xFFFF ;

    return u112Rev;
}

/**************************************************************
 *
 *
 */
unsigned int CSCDpsDiagBaseClass::getMasterFpgaRevLevel(  )
{
    csc::UINT32 regValue;
    m_DPS16CardImp->readReg ( dps16::dpsRArrayRevReg, regValue, 0 );

    return ( regValue >> 29 ) & 7 ;
}

//-------------------------------------------------------------------------------------
// Disconect all elments from cal bus.
//
void CSCDpsDiagBaseClass::clearCalRelays ( )
{
    m_DPS16Type->setHCCalBus(m_currentSlot, 0);
    m_DPS16Type->setLCCalBus(m_currentSlot, 0);
    // make sure the back plane cal bus is disconnected
    m_DPS16Type->turnOffCalRelay(m_currentSlot);
    m_DPS16Type->setCalCtrl(m_currentSlot, dps16::Normal_DPS );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::connectCalResistorForCurrentRange ( CSC::Diag::Dps16::CurrentRange currentRange )
{
    m_DPS16Type->setCalCtrl( m_currentSlot,
			     m_resistorCalCtrlForCurRange[ currentRange ] );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::connectDpsToCalBus ( int dpsNum, double current )
{
    if ( current >= 0.19 ) setHcalBus( dpsNum );
    else setLcalBus( dpsNum );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::setHcalBus( int  dpsNum )
{
    m_DPS16Type->setHCCalBus(m_currentSlot, 0x1 << dpsNum );
    m_DPS16Type->setLCCalBus(m_currentSlot, 0);
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::setLcalBus( int dpsNum )
{
    m_DPS16Type->setHCCalBus(m_currentSlot, 0x0 << dpsNum);
    m_DPS16Type->setLCCalBus(m_currentSlot, 0x1 << dpsNum);
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::vFdacOffset ( csc::UINT32 config )
{
    csc::UINT08 applyValue = static_cast<csc::UINT08>(config);

    if ( m_testParams->isParamSet ( CSC::Diag::Dps16::strVerbose ) ) {
    cout << "set the force voltage offset to "
	 << showbase << hex
	 << static_cast<int>(applyValue)
	 << noshowbase
	 << dec
	 <<  " " << static_cast<int>(applyValue)
	 << endl;
    }

    for (int dpsNum = 0; dpsNum < dps16::numPhysicalDPS; ++dpsNum ) {
	m_DPS16Type->writeCalDacTable( m_currentSlot, dpsNum,
				      dps16::Vforce_Offset, applyValue);
    }

    m_DPS16Type->dumpCalDacTable(m_currentSlot);
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,10000);
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::initMeasureParameter( DpsMeasureParameter& msrParam,
						dps16::MeasSource msrSource,
						bool accumulate )
{
    static const std::string strNumpt ( "NUM_OF_SAMPLES" );
    static const std::string strAdcRateUs ( "ADCRATE_US" );
    static const std::string strSfwAverage ( "SFW_AVERAGE" );
    static const std::string strDisplayMeasResult ( "DISPLAY_MEASURE_RESULT" );
    static const std::string strDpsToDisplay ( "DPS_TO_DISPLAY" );
    static const std::string strPrintStat ("PRINT_STAT");

    msrParam.m_measSource    = msrSource;
    msrParam.m_delay         = 10.0e-6;
    msrParam.m_templateLoc   = 0;

    if ( accumulate ) {
	msrParam.m_adcCtrl         = 0x410 | msrParam.m_templateLoc;
	msrParam.m_sampleInterval  = 10.0e-6;
	msrParam.m_numSample       = 100;
    } else {
	msrParam.m_adcCtrl  = 0x10  |  msrParam.m_templateLoc;
	msrParam.m_sampleInterval = dps16::nonAccumulateSampleInterval;
	msrParam.m_numSample      = dps16::nonAccumulateNumMeasurement;
    }

    m_testParams->getTestParam ( strNumpt, msrParam.m_numSample, msrParam.m_numSample );

    m_testParams->getTestParam ( strAdcRateUs, msrParam.m_sampleInterval, msrParam.m_sampleInterval );

    m_testParams->getTestParam ( strDisplayMeasResult, msrParam.m_displayResult, false );

    m_testParams->getTestParam ( strDpsToDisplay, msrParam.m_dpsToDisplay, dpsToTestFlag ( ) );

    m_testParams->getTestParam ( strPrintStat, msrParam.m_printStat, false );

    if ( msrParam.m_printStat ) {
	msrParam.m_useSfwAverage = true;
    } else {
	m_testParams->getTestParam ( strSfwAverage, msrParam.m_useSfwAverage, false );
    }

    if ( msrParam.m_printStat ) msrParam.m_useSfwAverage = true;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::doPreMeasurementSetup ( const DpsMeasureParameter& msrParam,
						  int signals )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( signals );

    m_DPS16Type->setMeasSource( signalID_AllElements, msrParam.m_measSource );

    m_DPS16Type->setMeasParam( signalID_AllElements, msrParam.m_templateLoc,
			       msrParam.m_delay, msrParam.m_sampleInterval,
			       msrParam.m_numSample );

    m_DPS16Type->resetADCPointer( m_currentSlot );
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::averageMeasurement ( std::vector<double>& averageResult,
					       std::vector<double>& measuredRawData,
					       unsigned int dpssToMeasure )
{
    bool sameVector = false;

    std::vector<double> tmpAverage;
    std::vector<double>* average;

    average = &averageResult;

    if ( &averageResult == &measuredRawData ) {
	average = &tmpAverage;
	sameVector = true;
    }

    if ( measuredRawData.size ( ) == static_cast<size_t>(dps16::numPhysicalDPS)
	 && sameVector ) {
	return;
    }

    if ( measuredRawData.size ( ) == static_cast<size_t>(dps16::numPhysicalDPS )) {
	copyVec<double,double> ( measuredRawData.begin ( ),
				 measuredRawData.end ( ), averageResult );
	return;
    }

    size_t startIndex = startIndexForAveraging ( measuredRawData );

    std::for_each ( measuredRawData.begin ( ) + startIndex,
		    measuredRawData.end ( ),
		    AdcRawDataAdder ( averageResult ) );

    int smaplesPerDps = ( measuredRawData.size ( ) - startIndex )
	/ dps16::numPhysicalDPS;

    std::transform ( average->begin ( ), average->end ( ),
		     average->begin ( ),
		     bind2nd(divides<double>( ), smaplesPerDps) );


    if ( average == &tmpAverage ) {
	copyVec<double,double> ( tmpAverage.begin ( ), tmpAverage.end ( ),
				 averageResult);
    }

}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::averageMeasurementWithStat ( std::vector<double>& result,
						       const std::vector<double>& measuredData,
						       unsigned int dpssToMeasure )
{
    std::vector<double> stdValue;

    findSpread( measuredData, m_maxMeasuredValue, m_minMeasuredValue,
		stdValue, result, dpssToMeasure );

    int w = 20;
    m_strStrm << endl
	 << setw( 8 ) << "DpsNum"
	 << setw( w ) << "Average " << setw( w ) <<" Min "
	 << setw( w ) <<" Max " << setw( w ) <<" delta  "
	 <<  setw( w ) <<" std dev. "  << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );

    for ( int dpsNum = 0 ; dpsNum < dps16::numPhysicalDPS; ++dpsNum ) {
	if ( (dpssToMeasure & ( 1 << dpsNum) ) == 0 ) continue;
	m_strStrm << setw( 8 ) << dpsNum
	     << setw( w ) << result[dpsNum]
	     << setw( w ) << m_minMeasuredValue[ dpsNum ]
	     << setw( w ) << m_maxMeasuredValue[ dpsNum ]
	     << setw( w ) << m_maxMeasuredValue[ dpsNum ] - m_minMeasuredValue[ dpsNum ]
	     << setw( w ) << stdValue[ dpsNum ] << endl;
        m_diagDisplayUtil->logOutPut ( m_strStrm );
    }
    m_strStrm << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );
}

/**************************************************************
 *
 * Given two gains and two slopes that coresponds ti the two gains
 * This routine calculates the gain that will result with a desired
 * slope. ( The desired slope is defaulted to 1.0 )
 *
 *  let the two gains be g1 and g2
 *  let the two slops be s1 and s2
 *  let the unknown gain be     gx
 *  let the desired slope be    sd
 *
 * then
 *   deltaG  = g2 - g1
 *   deltaGx = gx - g1
 *
 *   deltaS  = s2 - s1
 *   deltaSd = sd - s1
 *
 *   deltaG :: delatS
 *   deltaGx :: deltaSd
 * =>
 *  deltaGx * deltaS = deltaG * deltaSd
 *  deltaGx = (deltaG * deltaSd ) / deltaS
 *  gx - g1 = ((g2 - g1) * ( sd - s1 ) ) / ( s2 - s1)
 *
 *  gx = g1 + ( ( (g2 - g1) * ( sd - s1 ) ) / ( s2 - s1))
 *
 */
double CSCDpsDiagBaseClass::calcSlopeOfOneGain ( double   lowGain,
						 double   highGain,
						 double   lowGainSLope,
						 double   highGainSlop,
						 double   desiredGain)
{
    double deltaSlope = ( highGainSlop - lowGainSLope ) ;
    double deltaGain  = ( highGain - lowGain );

    double slopeOfOneGain = lowGain + (( deltaGain * ( desiredGain - lowGainSLope ) ) / deltaSlope );

    return slopeOfOneGain;
}

double CSCDpsDiagBaseClass::calcGain ( double y1, double y2, double x1, double x2 )
{
    return (y2 - y1) / (x2 - x1);
}

double CSCDpsDiagBaseClass::calcOffset ( double gain, double y, double x)
{
    return y - gain * x ;
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::displayMeasuredData ( std::vector<double>& measuredData,
						unsigned int dpsToDisplay )
{
    for ( size_t i = 0 ; i < measuredData.size ( ) ; ++i  ) {
	int dpsNum = i % dps16::numPhysicalDPS;
	if ( dpsNum == 0 ) m_strStrm << endl;
	if ( (dpsToDisplay & ( 1 << dpsNum )) == 0  ) continue;
	m_strStrm <<  " " << measuredData[ i ];
    }

    m_strStrm << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );
}



/**************************************************************
 *
 *
 */
int CSCDpsDiagBaseClass::getMeasurementFromAdc ( unsigned int dpssToRead,
						 std::vector<double>& result,
						 const DpsMeasureParameter& msrParam,
						 bool calibrated,
						 bool clearResulVectortFirst,
						 std::vector<double>* uncaledData )
{

    m_DPS16CardImp->resetADCPointer( );

    // for now until we know what is going on with the hw oscilation
    std::vector<double> measuredData;

    std::vector<double>* pmeasuredData = (msrParam.m_adcCtrl & 0x400 ) && msrParam.m_useSfwAverage
	? &measuredData : &result;

    csc::UINT32 adcCtrl = msrParam.m_useSfwAverage ? msrParam.m_adcCtrl & ~0x400 : msrParam.m_adcCtrl;

    m_DPS16CardImp->startADCConversion( adcCtrl );

    // save the template ID
    m_DPS16CardImp->selectADCTemplate(adcCtrl & 0xf);

    if ( clearResulVectortFirst ) {
	result.clear ( );
	if ( uncaledData ) uncaledData->clear( );
    }

    m_DPS16CardImp->waitForSequencer ( );

    if ( calibrated ) {
	m_DPS16CardImp->readADCDataViaRAM ( *pmeasuredData, uncaledData, dpssToRead );
    } else {
	m_DPS16CardImp->readADCDataViaRAM_NOSoftCaled( *pmeasuredData );
    }

    if ( msrParam.m_displayResult ) {
	displayMeasuredData ( *pmeasuredData, msrParam.m_dpsToDisplay );
    }

    if ( msrParam.m_useSfwAverage ) {
	if ( msrParam.m_printStat ) {
	    averageMeasurementWithStat ( result, *pmeasuredData, msrParam.m_dpsToDisplay );
	} else {
	    averageMeasurement ( result, *pmeasuredData, dpssToRead );
	}
    }

    return result.size ( );
}
void CSCDpsDiagBaseClass::findSpread( const std::vector<double>& measuredData,
				      std::vector<double>& maxValue,
				      std::vector<double>& minValue,
				      std::vector<double>& stdValue,
				      std::vector<double>& avgValue,
				      unsigned int dpssToMeasure )
{

    std::vector<double> totalValueLinear(dps16::numPhysicalDPS,0);
    std::vector<double> totalValueSquared(dps16::numPhysicalDPS,0);

    maxValue.clear( ); minValue.clear( );
    stdValue.clear( ); avgValue.clear( );

    CSC::Diag::initVec ( maxValue, dps16::numPhysicalDPS, -100000.0 );
    CSC::Diag::initVec ( minValue, dps16::numPhysicalDPS, 100000.0 );
    CSC::Diag::initVec ( stdValue, dps16::numPhysicalDPS, 0.0 );
    CSC::Diag::initVec ( avgValue, dps16::numPhysicalDPS, 0.0 );

    size_t startIndex = startIndexForAveraging ( measuredData );

    for ( size_t dataIndex = startIndex ; dataIndex < measuredData.size ( ) ; ++dataIndex ) {
	int dpsNum = dataIndex % dps16::numPhysicalDPS;
	if ( (dpssToMeasure & ( 1 << dpsNum) ) == 0 ) continue;

	double tmp = measuredData[ dataIndex ];
	if (  tmp  > maxValue[ dpsNum ] ) maxValue[ dpsNum ] = tmp;
	if (  tmp  < minValue[ dpsNum ]) minValue[ dpsNum ] = tmp;

	totalValueLinear[ dpsNum ]  = totalValueLinear[ dpsNum ] + tmp;
	totalValueSquared[ dpsNum ] = totalValueSquared[ dpsNum ] + tmp * tmp;

    }

    int numMeasurement = measuredData.size ( ) - startIndex;
    int numOfMeasurementPerDps =  numMeasurement / dps16::numPhysicalDPS;

    for (int dpsNum = 0; dpsNum < dps16::numPhysicalDPS; ++dpsNum) {
        avgValue[ dpsNum ] = totalValueLinear[ dpsNum ] / numOfMeasurementPerDps;
        stdValue[ dpsNum ] = sqrt(  ( (numMeasurement * totalValueSquared[ dpsNum ]) -
				      ( totalValueLinear[ dpsNum ] * totalValueLinear[ dpsNum ]))
				    / ( numMeasurement * (numMeasurement-1)));
    }
}

//##ModelId=4194F3F70210
bool CSCDpsDiagBaseClass::checkLoop(void)
{
    loop = false;

    if ( m_testParams->isParamSet("LOOP") ) {
	std::string input ;
        cout << "\t Press r and enter to repeat the last test. Else press enter only ..." ;
	cout.flush ( );
        getline(cin,input);

        loop = input.size ( ) > 0 && (input[ 1 ] = '0' || input[ 0 ] == 'R') ;
    }

    if ( m_userResponse == keCMD_REPEAT_MEASUREMENT ) {
	m_userResponse = keCMD_CONTINUE;
	loop = true;
    }


    return loop;
}


void CSCDpsDiagBaseClass::pause( const std::string& msg, double value)
{
    if ( m_testParams->isParamSet ( strPause ) ) {
	cout << msg;
	if ( value != CSC::Diag::Dps16::NoValue ) cout << value;

	std::string str;
	cout << "\t Paused. Please press enter to continue.";
	getline(cin, str);
    }
}

/**************************************************************
 *
 *
 */


#include <iomanip>


/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::initDisplayParam ( DisplayStruct& display,
					     CSCDiagControl& control,
					     double accuracy,
					     double tolerance)
{
    static const std::string guardband ( "GUARDBAND" );

    display.m_highGB      = dps16::DPS16_GUARD_BAND_HIGH;
    display.m_lowGB       = dps16::DPS16_GUARD_BAND_LOW;
    display.m_offsetAdj   = tolerance;
    display.m_rngError    = accuracy;
    display.m_fail_cntr   = 0;
    display.m_TestDetail  = STANDARD;

    control.m_DisplayLevel = DISPLAY_ALL;

    if ( m_testParams->isParamSet( guardband ) ) {
	double band;
	m_testParams->getTestParam ( guardband, band );
	display.m_highGB    = band;
	display.m_lowGB     = band;
    }

    if ( 0 != m_dcInterface ) {
	display.m_lowGB =  100.0;
	display.m_highGB = 100.0;
    }
}

/**************************************************************
 *
 *
 */
teDcState
CSCDpsDiagBaseClass::reportAtestResult ( bool testPassed )
{
     //m_userResponse = m_diagDisplayUtil->reportMeasurementResultToSpeCtrler ( testPassed );// TODO 129005

    bool reset_pushed = DiagSupportLib::DiagUserReset();
    if (reset_pushed)
    {
        string str = DiagSupportLib::GetExternalName();
        str += " Interrupted by User\n";
        m_diagDisplayUtil->traceMsg( str.c_str() );

        CSC::Diag::AbortTestException abortExcep ( "Interrupted by User" );
        throw abortExcep;
    }

    return m_userResponse;
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagBaseClass::displayOneCompareResultOSI ( UINT32  expectedValue,
                                                  UINT32  readValue,
                                                  UINT32  adrs,
                                                  bool    reportResult,
                                                  UINT32  mask )
{

    CSC::Diag::teDiagResult result =
        m_diagDisplayUtil->compareAndDisplayExpectDataOSI ( m_curTestID.get(),
                                                            DiagSupportLib::GetSlotNumber(),
                                                            m_defChan,
                                                            getDlogComment(),
                                                            expectedValue,
                                                            readValue,
                                                            adrs,
                                                            mask );

    if ( reportResult ) reportAtestResult ( keCalDiagPass == result );

    return result;
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagBaseClass::displayOneMeasurmentResult ( const std::string& regName,
						  double             measuredValue,
						  double             expectV,
						  const std::string& unit,
						  DisplayStruct&     display,
						  int                limitFlag,
						  bool               reportResult )
{
    CSC::Diag::teDiagResult result =
	m_diagDisplayUtil->compareIData3 ( regName, unit,
					   expectV, measuredValue,
					   display.m_highGB,
					   display.m_lowGB,
					   display.m_offsetAdj,
					   display.m_rngError,
					   m_hdrDisplayedFlag,
					   limitFlag );

    if ( keCalDiagPass != result ) ++display.m_fail_cntr;

    if ( reportResult ) reportAtestResult ( keCalDiagPass == result );

    return result;
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagBaseClass::displayOneMeasurmentResultOSI ( const std::string& regName,
                                                     double             measuredValue,
                                                     double             expectV,
                                                     int                chan,
                                                     STI_UNITS          unit,
                                                     DisplayStruct&     display,
                                                     int                limitFlag,
                                                     bool               reportResult )
{
    CSC::Diag::teDiagResult result =
        m_diagDisplayUtil->compareIData3OSI ( m_curTestID.get(),
                                              DiagSupportLib::GetSlotNumber(),
                                              chan,
                                              regName, unit,
                                              expectV, measuredValue,
                                              display.m_highGB,
                                              display.m_lowGB,
                                              display.m_offsetAdj,
                                              display.m_rngError,
                                              limitFlag );

    if ( keCalDiagPass != result ) ++display.m_fail_cntr;

    if ( reportResult ) reportAtestResult ( keCalDiagPass == result );

    return result;
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagBaseClass::displayDpsOneMeasurmentResultOSI ( const std::string& regName,
                                                     double             measuredValue,
                                                     double             expectV,
                                                     int                chan,
                                                     STI_UNITS          unit,
                                                     DisplayStruct&     display,
                                                     int                limitFlag,
                                                     bool               reportResult )
{
    CSC::Diag::teDiagResult result =
        m_diagDisplayUtil->compareDpsIData3OSI ( m_curTestID.get(),
                                                 DiagSupportLib::GetSlotNumber(),
                                                 chan,
                                              regName, unit,
                                              expectV, measuredValue,
                                              display.m_highGB,
                                              display.m_lowGB,
                                              display.m_offsetAdj,
                                              display.m_rngError,
                                              limitFlag );

    if ( keCalDiagPass != result ) ++display.m_fail_cntr;

    if ( reportResult ) reportAtestResult ( keCalDiagPass == result );

    return result;
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagBaseClass::displayMeasurementResultOSI( const std::vector<double>& measuredValue,
                                                  double                     expectValue,
                                                  STI_UNITS                  unit,
                                                  DisplayStruct&             display,
                                                  int                        limitFlag,
                                                  unsigned int               dpsToDisplay)
{
    CSC::Diag::teDiagResult measurementStatus = CSC::Diag::keCalDiagPass;

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
        int dpsNum =  dpsToTest( i );

        if ( (dpsToDisplay & (1 << dpsNum )) == 0 ) continue;

        string dlogComment = getDlogComment();

        bool reportResult = (i == numOfDpsToTest ( ) - 1);
        if ( keCalDiagFail == displayOneMeasurmentResultOSI ( dlogComment,
                                                              measuredValue[ dpsNum ],
                                                              expectValue, dpsNum, unit,
                                                              display,
                                                              limitFlag,
                                                              reportResult ) ) {

            measurementStatus = CSC::Diag::keCalDiagFail;
        }
    }

    return measurementStatus;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::slotDpsName(std::string &name, int currentSlot, int dpsNum, int dpsNum2)
{
#if 0
    std::ostringstream  strStream;
    strStream << currentSlot;

    if ( dpsNum2 == -1 )  strStream << setw ( 6 ) << dpsNum;
    else {
	std::ostringstream  strStream2;
	strStream2  << dpsNum << ":" << dpsNum2;
	strStream  << setw ( 6 ) << strStream2.str( );
    }
    name = strStream.str ( );
#endif
    name = "";
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::markTime ( )
{
    gettimeofday ( &m_timeVal, 0 );
}

/**************************************************************
 *
 *
 */
signed int CSCDpsDiagBaseClass::getTimeSinceMarkedkTime ( )
{
    struct timeval timeValNow;
    struct timeval timeValDiff;

    gettimeofday ( &timeValNow, 0 );

    timersub ( &timeValNow, &m_timeVal, &timeValDiff );

    return timeValDiff.tv_sec * static_cast<int>(1e6) + timeValDiff.tv_usec;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::clearTimeMarker ( )
{
    timerclear ( &m_timeVal );
}

/**************************************************************
 *
 *
 */
int CSCDpsDiagBaseClass::getPulsedMeasurement ( int dpsNum,
						double vForced,
						double resistor,
						std::vector<double>& result,
						const DpsMeasureParameter& msrParam,
						bool calibrated,
						double actualVoltage)
{
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot, 20 ); // do not take this out

    markTime ( );

    csc::UINT32 signalID = signalIdFor ( dpsNum );
    m_DPS16CardImp->setVForce( signalID, vForced);

    PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.020 ); // 20 milli seconds

    unsigned int dpssToRead = 1 << dpsNum;
    int numOfMeasureMents = getMeasurementFromAdc ( dpssToRead, result,
						    msrParam, calibrated );

    // allow the resistor to cool down.
    dutyCyclePowerOff ( signalID, actualVoltage != -1 ? actualVoltage : vForced, resistor );

    return numOfMeasureMents;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagBaseClass::dutyCyclePowerOff ( csc::UINT32 signalID,
					      double voltage,
					      double resistor )
{
    double maxContinousVoltage = 0;

    if ( resistor > 100 ) {       // 2mA and 200uA use 3K and 30K ohms
	maxContinousVoltage = 10;
    } else if ( resistor > 10 ) { // 200mA range uses 30ohms
	maxContinousVoltage = 3.55;
    } else { // 2A range uses 3 ohms
	maxContinousVoltage = 1.122;
    }

    // Allow expert users to override the max continuous voltage logic by
    // setting a parameter at run time.  The 3 ohm and 30 ohm cal resistors
    // are rated for 30W (thirty watts) continuous, assuming proper airflow is
    // present.
    bool no_pulsed_power = false;
    if (DiagSupportLib::GetFactoryMode()) {
	DiagSupportLib::GetCharParameter( "NO_PULSED_POWER", no_pulsed_power );
    }

    if ( voltage > maxContinousVoltage && (no_pulsed_power == false) ) {

	double ratio =  ( 0.42 * resistor ) / ( voltage * voltage );

	int totalTimeOn = getTimeSinceMarkedkTime ( );
	int neededOffTime     = static_cast<int>(totalTimeOn / ratio);

	m_DPS16CardImp->setVForce( signalID, 0.0);

	PhxUtils::DmdBus_waitSecDly(m_currentSlot, usec2Sec ( neededOffTime ) );

	if ( m_testParams->isParamSet("DISPLAY_POWER_OFF_TIME") ) {
	    m_strStrm << " totalTimeOn " << totalTimeOn << " offTime "
		      << neededOffTime << " ratio "  << 1 / ratio << " voltage " << voltage << endl;
        m_diagDisplayUtil->logOutPut ( m_strStrm );
	}

    }

    clearTimeMarker ( );
}

/**************************************************************
 *
 *
 */
AdcRawDataAdder::AdcRawDataAdder ( std::vector<double>& valuePerDps )
    : m_ValuePerDps ( valuePerDps )
{
    m_dpsNum       = 0;
    m_numOfSamples = 0;

    CSC::Diag::initVec ( m_ValuePerDps, dps16::numPhysicalDPS, 0.0 );
}

void AdcRawDataAdder::operator( ) ( double rawValue )
{
    m_ValuePerDps[ m_dpsNum ] += rawValue;

    if ( 0 == m_dpsNum ) m_numOfSamples++;

    m_dpsNum++;
    if ( m_dpsNum >= dps16::numPhysicalDPS) m_dpsNum = 0;
}

