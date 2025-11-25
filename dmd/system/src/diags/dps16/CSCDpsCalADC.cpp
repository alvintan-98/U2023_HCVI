#include <algorithm>
#include <cmath>

#include "CSCDpsCalADC.h"
#include "system/include/diags/common/CSCAbortTestException.h"

#include <vector>
#include <string>
#include <map>
#include <sys/time.h>
#include <iostream>
#include "PhxUtils.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;

//##ModelId=40BE827A0043
CSCDpsCalADC::CSCDpsCalADC(const string &configuration, int slot, CTaskBase *dcInterface)
  : CSCDpsDiagBaseClass( dcInterface )
{
    init(slot, configuration);

    CSC::Diag::initVec ( m_8vAdcGain,   dps16::numPhysicalDPS, 1.0 );
    CSC::Diag::initVec ( m_8vAdcOffset, dps16::numPhysicalDPS, 0.0 );
    CSC::Diag::initVec ( m_4vAdcGain,   dps16::numPhysicalDPS, 1.0 );
    CSC::Diag::initVec ( m_4vAdcOffset, dps16::numPhysicalDPS, 0.0 );

    for ( int dpsNum = 0 ; dpsNum <= dps16::numPhysicalDPS; ++dpsNum ) {
	m_calStatus[ dpsNum ] [ dps16::V_REF_4V] = keCalDiagPass;
	m_calStatus[ dpsNum ] [ dps16::V_REF_8V] = keCalDiagPass;
    }

}// end of CSCDpsCalADC::CSCDpsCalADC


//##ModelId=40BE827A004E
CSCDpsCalADC::~CSCDpsCalADC()
{

}

/**************************************************************
 *
 *
 */
bool CSCDpsCalADC::displayCalResult ( )
{
    bool calPassed = true;

    bool dlogDebug = false;
    DiagSupportLib::GetCharParameter( "DEBUG_INFO_ENABLE", dlogDebug );

    if( dlogDebug )
    {
        int elw = 15;
        int gw  = 15;
        int ofw = 18;

        m_diagDisplayUtil->displaySubTitle ( "ADC CALIBRATION RESULT" );

        m_strStrm << endl 
              << setw( 40 ) << std::right << "4V Range A"
              << setw( 40 ) << std::right << "8V Range "
              << endl 
              << setw( elw ) << "    DPS"
              << setw( gw )  << "GAIN"
              << setw( ofw ) << "OFFSET" 
              << setw ( 8 ) << " "
              << setw( gw )  << "GAIN"
              << setw( ofw ) << "OFFSET" 
              << endl;

        for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
        int dpsNum =  dpsToTest( i );
        m_strStrm << dec 
              << setw( elw ) << dpsNum 
              << setw( gw )  << m_4vAdcGain[ dpsNum ] 
              << setw( ofw ) << m_4vAdcOffset[ dpsNum ] 
              << setw ( 8 ) 
              << (keCalDiagFail == m_calStatus[ dpsNum ][dps16::V_REF_4V] ? FAIL : "")
              << setw( gw )  << m_8vAdcGain[ dpsNum ] 
              << setw( ofw ) << m_8vAdcOffset[ dpsNum ] 
              << " "
              << (keCalDiagFail == m_calStatus[ dpsNum ][dps16::V_REF_8V] ? FAIL : "")
              << endl;

        
        if ( keCalDiagFail == m_calStatus[ dpsNum ][dps16::V_REF_4V] || 
             keCalDiagFail == m_calStatus[ dpsNum ][dps16::V_REF_8V] ) {
            calPassed = false;
        }
        }

        m_strStrm << endl;
        m_diagDisplayUtil->logOutPut ( m_strStrm );
    }
    else
    {
        for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
            int dpsNum =  dpsToTest( i );
           
            if ( keCalDiagFail == m_calStatus[ dpsNum ][dps16::V_REF_4V] || 
                 keCalDiagFail == m_calStatus[ dpsNum ][dps16::V_REF_8V] ) {
                calPassed = false;
            }
        }
    }

    return calPassed;
}

/**************************************************************
 *
 *
 */
void CSCDpsCalADC::displayMeasurementResult( dps16::MeasSource msrSource,
					     const std::vector<double>& measuredV, 
					     double expectV, 
					     DisplayStruct& display )
{
    CSCDiagControl control;
    control.m_DisplayLevel = DISPLAY_ALL;

    m_hdrDisplayedFlag = 0;

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );


	if ( CSC::Diag::keCalDiagFail == 
	     displayOneMeasurmentResultOSI ( getDlogComment(), 
					  measuredV[ dpsNum ], expectV, dpsNum, U_V,
					  display ) ) {
	
	    m_calStatus[ dpsNum ] [ msrSource] = keCalDiagFail;
	}
    }
}


    
/**************************************************************
 *
 *
 */
void CSCDpsCalADC::calculateGainAndOffset ( int dpsNum, 
    					    dps16::MeasSource msrSource,
    					    double expected3V , double expected0V,
    					    double measured3V, double measured0V,
    					    std::vector<double>& gain,
    					    std::vector<double>& offset )
{
    gain[ dpsNum ] = ( expected3V - expected0V ) / ( measured3V - measured0V );
    offset[ dpsNum ] = expected3V - gain[ dpsNum ] * measured3V;

    if ( (abs( offset[ dpsNum ]) > dps16::offsetMax_8V) 
    	 ||  (abs( gain[ dpsNum ]) > dps16::gainMax_8V) ) {

    	m_calStatus[ dpsNum ] [ msrSource] = keCalDiagFail;

    	gain[ dpsNum ] = 1.0;
    	offset[ dpsNum ] =  0;
    }

}

/**************************************************************
 *
 *
 */
void CSCDpsCalADC::calculateGainAndOffset ( dps16::MeasSource msrSource,
    					    std::vector<double>& msrdGrndRef,
    					    std::vector<double>& msrd3vRef,
    					    std::vector<double>& gain,
    					    std::vector<double>& offset )
{

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
    	int dpsNum =  dpsToTest( i );
    	calculateGainAndOffset ( dpsNum, msrSource,
    				 m_ref3V , m_refGnd, 
    				 msrd3vRef[ dpsNum ],
    				 msrdGrndRef[ dpsNum ],
    				 gain, offset );

    }
}


/**************************************************************
 *
 *
 */
void CSCDpsCalADC::measureGndRef ( dps16::MeasSource msrSource,
    				   std::vector<double>& measured_grndV,
    				   const DpsMeasureParameter& dpsMsrParam,
    				   DisplayStruct& displayCtrl )
{
    // connect the ground referance
    m_DPS16Type->setCalCtrl(m_currentSlot, dps16::Cal_Gnd);

    // PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,20 * 000);
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,1000);

    const bool calibrated = false;
    getMeasurementFromAdc ( CSC::Diag::Dps16::AllDps, measured_grndV, dpsMsrParam, calibrated );

    displayMeasurementResult ( msrSource, measured_grndV, m_refGnd, displayCtrl );

    m_curTestID.incr();

    pause( "\t CalCtrl is connected to GND " );

    m_DPS16Type->setCalCtrl(m_currentSlot, dps16::Normal_DPS);

}


/**************************************************************
 *
 *
 */
void CSCDpsCalADC::measure3VRef ( dps16::MeasSource msrSource,
    				  std::vector<double>& measured_ref3V,
    				  const DpsMeasureParameter& dpsMsrParam,
    				  DisplayStruct& displayCtrl )
{


    // connect the 3V referance
    m_DPS16Type->setCalCtrl(m_currentSlot, dps16::Cal_Ref);

    // PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,20 * 000);
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,1000);

    const bool calibrated = false;
    getMeasurementFromAdc ( CSC::Diag::Dps16::AllDps, measured_ref3V, dpsMsrParam, calibrated );

    displayMeasurementResult ( msrSource, measured_ref3V, m_ref3V, displayCtrl );

    m_curTestID.incr();

    pause("\t CalCtrl is connected to 3V Ref" );

    m_DPS16Type->setCalCtrl(m_currentSlot, dps16::Normal_DPS);

}

/**************************************************************
 *
 *
 */
void CSCDpsCalADC::calAmeasurementRange ( dps16::MeasSource msrSource,
    					  DpsMeasureParameter dpsMsrParam,
    					  std::vector<double>& gain,
    					  std::vector<double>& offset,
    					  DisplayStruct& grndDisplay,
    					  DisplayStruct& ref3vDisplay )
{

    std::vector<double> msrdGrndRef;
    std::vector<double> msrd3vRef;

    dpsMsrParam.m_measSource  = msrSource;

    doPreMeasurementSetup ( dpsMsrParam );

    measureGndRef ( msrSource, msrdGrndRef, dpsMsrParam, grndDisplay );

    measure3VRef  ( msrSource, msrd3vRef, dpsMsrParam, ref3vDisplay );
	 

    calculateGainAndOffset ( msrSource, msrdGrndRef, msrd3vRef, gain, offset );
}

/**************************************************************
 *
 *
 */
void CSCDpsCalADC::setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam )
{
    initMeasureParameter( dpsMsrParam );

    Current.m_iClamp = 1.95;

    m_filterTime = dps16::SlowFilterTime;

}


/**************************************************************
 *
 *
 */
void CSCDpsCalADC::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag(signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
void CSCDpsCalADC::initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
    				     DisplayStruct& ref4vRangeDisplay,
    				     DisplayStruct& ref8vRangeDisplay,
    				     CSCDiagControl& Control )
{

    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );

    initDisplayParam ( ref4vRangeDisplay, Control, dps16::gainMax_4V - 1.0,
    		       dps16::offsetMax_4V );

    initDisplayParam ( ref8vRangeDisplay,  Control, dps16::offsetMax_8V - 1.0,
    		       dps16::offsetMax_8V);
}

/**************************************************************
 *
 *
 */
//##ModelId=40BE827A0057
CSC::Diag::teDiagResult   CSCDpsCalADC::runTest(void)
{
#if 0
    m_strStrm << endl << endl
    	      << "\t " << setfill ('-') << setw ( 90 ) << ('-') << setfill (' ') << endl
    	      << "\t DPS ADC CALIBRATION"<< endl
    	      << "\t Calibrates the ADC using the internal 3V and ground as reference. " << endl
    	      << "\t Calculates the CAL DAC gain and offsets.  " << endl
    	      << "\t Calibrating Slot " << m_currentSlot << endl
    	      << "\t " << setfill ('-') << setw ( 90 ) << ('-') << setfill (' ') << endl
    	      << endl << endl ;
#endif
    bool calPassed = true;

    try {

//	m_diagDisplayUtil->logOutPut ( m_strStrm );

	DpsMeasureParameter dpsMsrParam;

	DisplayStruct ref4vRangeDisplay;

	DisplayStruct ref8vRangeDisplay;

	CSCDiagControl Control;

	setupMeasurementParmameters ( dpsMsrParam ) ;

	initForAtestRun ( dpsMsrParam, ref4vRangeDisplay, ref8vRangeDisplay, Control);


	setDlogComment( "4V range" );

    m_curTestID.set( 0 );

	calAmeasurementRange ( dps16::V_REF_4V, dpsMsrParam,
			       m_4vAdcGain, m_4vAdcOffset,
			       ref4vRangeDisplay, ref4vRangeDisplay );

	setDlogComment( "8V range" );

    m_curTestID.set( 1000000 );

	calAmeasurementRange ( dps16::V_REF_8V, dpsMsrParam,
			       m_8vAdcGain, m_8vAdcOffset,
			       ref8vRangeDisplay, ref8vRangeDisplay );

	calPassed = displayCalResult ( );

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

    return calPassed ? keCalDiagPass : keCalDiagFail;
}

//##ModelId=40BE827A007F
void CSCDpsCalADC::loadCalValToEEPROM(csc::UINT32 slot)
{
#if 0
    m_strStrm << endl << endl
    	      << "-----------------------------------------------------------------" << endl
    	      << "  Saving the adc calibration for " 
    	      << " Slot " << m_currentSlot << endl
    	      << "-----------------------------------------------------------------" << endl
    	      << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );
#endif

    CSCDps16CalContainer calContainer(m_currentSlot);

    std::vector<double> v4AdcGain, v4AdcOffset;
    std::vector<double> v8AdcGain, v8AdcOffset;

    calContainer.getAdcCal ( v4AdcGain, v4AdcOffset,
    			     v8AdcGain, v8AdcOffset );

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
    	int dpsNum =  dpsToTest( i );
    	double g = v4AdcGain [ dpsNum ]   = m_4vAdcGain[ dpsNum ];
    	g = v4AdcOffset [ dpsNum ] = m_4vAdcOffset[ dpsNum ];
    	g = v8AdcGain [ dpsNum ]   = m_8vAdcGain[ dpsNum ];
    	g = v8AdcOffset [ dpsNum ] = m_8vAdcOffset[ dpsNum ];
    }

    calContainer.setAdcCal ( v4AdcGain, v4AdcOffset,
    			     v8AdcGain, v8AdcOffset );

    calContainer.setAdcCalDate ( dpsToTestFlag ( ) );

    calContainer.writeAdcCal( );

    m_DPS16Type->loadHardwareCalDAC(static_cast<signed int>(m_currentSlot));
}
