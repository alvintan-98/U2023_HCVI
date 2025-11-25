#include <stdlib.h>
#include <cmath>

#include "CSCDpsCalILimit.h"
#include "system/include/diags/common/CSCAbortTestException.h"
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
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

double CSCDpsCalILimit::m_IClampCalPoint    = 1;
double CSCDpsCalILimit::m_clampOffsetToAdd  = 0.001;

//##ModelId=40BE827A00ED
CSCDpsCalILimit::CSCDpsCalILimit( const string &configuration,
				  int           slot,
				  CTaskBase    *dcInterface )
    : CSCDpsDiagBaseClass( dcInterface )
{
    init(slot, configuration);

    initGainAndOffsetTable ( );

    if ( getenv ( "DMD_OF" ) != 0 ) m_clampOffsetToAdd = atof ( getenv ( "DMD_OF" ) );

    if ( m_testParams->isParamSet ( strNoCalResistor ) ) {
	double resistor = m_refResistorForCurRange[ CurRange2A ] ;
	if ( getenv ("DMD_R") != 0 ) resistor = atof ( getenv ( "DMD_R" ) );
	m_refResistorForCurRange[ CurRange2A ] = resistor;
	cout << " m_refResistorForCurRange[ CurRange2A ] "<< m_refResistorForCurRange[ CurRange2A ]  << endl;
    }

}// end of CSCDpsCalILimit::CSCDpsCalILimit


//##ModelId=40BE827A00F7
CSCDpsCalILimit::~CSCDpsCalILimit()
{

}

void CSCDpsCalILimit:: initGainAndOffsetTable ( )
{
    double gain    = dps16::m_defaultIClampGain;
    CSC::Diag::initVec ( m_IClampGain,   dps16::numPhysicalDPS, gain );

    csc::UINT08 offset = 0xff;
    CSC::Diag::initVec ( m_IClampOffset, dps16::numPhysicalDPS, offset );

    CSC::Diag::initVec ( m_calStatus, dps16::numPhysicalDPS, keCalDiagPass );
}

/**************************************************************
 *
 *
 */
bool CSCDpsCalILimit::displayCalResult ( )
{
    bool calPassed = true;

    bool dlogDebug = false;
    DiagSupportLib::GetCharParameter( "DEBUG_INFO_ENABLE", dlogDebug );

    if( dlogDebug )
    {
        int elw = 15;
        int gw  = 15;
        int ofw = 18;

        m_diagDisplayUtil->displaySubTitle ( "CURRENT CLAMP CALIBRATION RESULT" );

        m_strStrm << endl
         << setw( elw ) << "ELEMENT"
         << setw( gw )  << "GAIN"
         << setw( ofw ) << "OFFSET"
         << endl;


        for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
        int dpsNum =  dpsToTest( i );

        m_strStrm << dec
              << setw( elw ) << dpsNum
              << hex << showbase
              << setw( gw )  << m_IClampGain[ dpsNum ]
              << setw( ofw ) << static_cast<int>(m_IClampOffset[ dpsNum ])
              << dec << noshowbase
              << (keCalDiagPass == m_calStatus[ dpsNum ] ? " " : " **FAIL**")
              << endl;

        if ( keCalDiagFail == m_calStatus[ dpsNum ] ) {
            calPassed = false;
            m_IClampOffset[ dpsNum ] = 0x7F;
            m_IClampGain[ dpsNum ]   = 1.0;
            // give the user the chance to abort the calibration
            reportAtestResult ( false );
        }
        }

        m_strStrm << endl;
        m_diagDisplayUtil->logOutPut ( m_strStrm );
    }
    else
    {
        for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
            int dpsNum =  dpsToTest( i );

            if ( keCalDiagFail == m_calStatus[ dpsNum ] ) {
                calPassed = false;
                m_IClampOffset[ dpsNum ] = 0x7F;
                m_IClampGain[ dpsNum ]   = 1.0;
                // give the user the chance to abort the calibration
                reportAtestResult ( false );
            }
        }
    }

    return calPassed;
}

/**************************************************************
 *
 *
 */
void CSCDpsCalILimit::displayMeasureResult( int              dpsNum,
					    double           forcedIclamp,
					    double           measuredCurrent,
					    double           gain ,
					    csc::UINT08      offset,
					    CSCDiagControl&  control)
{
#if 0
    std::ostringstream ostrm;
    ostrm << " Clamp set to " << forcedIclamp
	  << " with a gain of " << gain
	  << showbase << hex
	  << " and offset of " << static_cast<unsigned int>( offset )
	  << noshowbase << dec;

    m_diagDisplayUtil->printMeasuredValueOSI( m_curTestID.get(), DiagSupportLib::GetSlotNumber(), dpsNum,
                                              getDlogComment(), U_A, forcedIclamp, measuredCurrent, ostrm.str( ) );

    // give the user the chance to abort the calibration
    reportAtestResult ( true );

#endif
}

/**************************************************************
 *
 *
 */
//##ModelId=40BE827A0153
void CSCDpsCalILimit::forceAndMeasureCurrent( int                  dpsNum,
					      double               iClamp,
					      double&              measuredI,
					      DpsMeasureParameter& msrParam )
{
    std::vector<double> data1;

    csc::UINT32 signalID = signalIdFor ( dpsNum );


    double resistor      = m_refResistorForCurRange[ CSC::Diag::Dps16::CurRange2A ];

    // force a voltage to get two amps
    double vForce        = resistor * 2;

    m_DPS16Type->setIClamp( signalID, 2.0, iClamp);

    // calculate the voltage that the resistor sees assuming that the clamp works
    double actualVoltage = resistor * iClamp;

    std::vector<double> result;

    bool calibrated      = true;

    getPulsedMeasurement ( dpsNum,
			   vForce,  resistor,
			   result, msrParam,
			   calibrated, actualVoltage );

    measuredI = result [ dpsNum ];
}


/**************************************************************
 *
 *
 */
//##ModelId=40BE827A0147
void CSCDpsCalILimit::measureSlope( int                       dpsNum,
				    double                    iClamp1,
				    double                    iClamp2,
				    double&                   slope,
				    double                    gain ,
				    csc::UINT08               offset,
				    DpsMeasureParameter&      msrParam,
				    CSCDiagControl&           control )
{
    double msrdI_1;
    double imsrdI_2;

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    msrParam.m_measSource =  I_MEAS;
    m_DPS16Type->setMeasSource( signalID_AllElements, msrParam.m_measSource );

    forceAndMeasureCurrent ( dpsNum, iClamp1, msrdI_1, msrParam );

    displayMeasureResult( dpsNum, iClamp1, msrdI_1, gain, offset, control );

    pause( );

    forceAndMeasureCurrent (  dpsNum, iClamp2, imsrdI_2, msrParam );

    displayMeasureResult( dpsNum, iClamp2, imsrdI_2, gain, offset, control );

    pause( );

    slope = calcGain( imsrdI_2, msrdI_1, iClamp2, iClamp1 );
}

/**************************************************************
 *
 *
 */
void CSCDpsCalILimit::sendGainAndOffsetToHdw ( std::vector<double>& gain,
					       std::vector<csc::UINT08>& offset )
{
    for (int dpsNum = 0; dpsNum < 16; ++dpsNum ) {

	m_DPS16CardImp->writeCalDacTable( dpsNum ,dps16::Ilimit_Gain, gain [ dpsNum ] );

	m_DPS16CardImp->writeCalDacTable ( dpsNum, dps16::Ilimit_Offset, offset[ dpsNum ] );
    }

    m_DPS16CardImp->dumpCalDacTable ( );
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,10000);
}
void CSCDpsCalILimit::sendGainToHdw ( int dpsNum,
				      double gain )
{
    m_DPS16CardImp->writeCalDacTable( dpsNum ,dps16::Ilimit_Gain, gain );

    m_DPS16CardImp->dumpCalDacTable(  );
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,10000);
}

void CSCDpsCalILimit::sendOffsetToHdw ( int dpsNum,
					csc::UINT08 offset )
{
    m_DPS16CardImp->writeCalDacTable ( dpsNum, dps16::Ilimit_Offset, offset );

    m_DPS16CardImp->dumpCalDacTable (  );
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,10000);
}

/**************************************************************
 *
 *
 */
bool CSCDpsCalILimit::calcSlopeOfOneGain ( int      dpsNum,
					   double&  iClampGain,
					   double   lowGain,
					   double   highGain,
					   double   lowGainSLope,
					   double   highGainSlop )
{
    bool calibrationOk = true;

    iClampGain = CSCDpsDiagBaseClass::calcSlopeOfOneGain ( lowGain, highGain,
							   lowGainSLope, highGainSlop );

    if ( m_testParams->isParamSet( strVerbose ) ) {
	m_strStrm << "\t Calculate Gain for " << dpsNum <<endl;
	m_strStrm << "\t\t Pt  \t%FS \t\t slope" << endl;

	m_strStrm << "\t\t ----------------------------------------" << endl;

	m_strStrm << "\t\t 1 \t" << lowGain << "\t\t" << lowGainSLope << endl;

	m_strStrm << "\t\t 2 \t" << highGain << "\t\t" << highGainSlop << endl ;

	m_strStrm << "\t\t Gain\t" << iClampGain <<  "\t1.0" <<endl;

    m_diagDisplayUtil->logOutPut ( m_strStrm );
    }

    m_curTestID.set( 0 );
    bool result = m_diagDisplayUtil->printMeasuredValueOSI( m_curTestID.get(), DiagSupportLib::GetSlotNumber(), dpsNum,
                                                            getDlogComment(), U_NULL, 0.8, 1.2, iClampGain, " gain" );


    if ( !result ) {
	m_calStatus[dpsNum] = keCalDiagFail;
	calibrationOk = false;

	m_strStrm <<"\t\t Can not calibrate the gain for dps " << dpsNum << endl;
	m_diagDisplayUtil->logFailOutPut ( DiagSupportLib::GetSlotNumber(), dpsNum, m_curTestID.get(),
                                       getTestName(), m_strStrm );

	iClampGain = dps16::m_defaultIClampGain;
    }

    return calibrationOk;
}

/**************************************************************
 *
 *
 */
void CSCDpsCalILimit::calibrateGain ( int                  dpsNum,
				      DpsMeasureParameter& msrParam,
				      CSCDiagControl&      control )
{
    double lowGain = 0.8;
    double highGain = 1.0;

    double iClamp1 = 0.2;
    double iClamp2 = 1.8;

    bool displayVerbose = m_testParams->isParamSet( strVerbose );

    // get the slope with the hardware set to a low gain
    if ( displayVerbose ) {
	m_strStrm << "Calculate slope with a gain of "
		  << hex << showbase << static_cast<int>(lowGain) << dec << noshowbase << endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );
    }


    sendGainToHdw ( dpsNum, lowGain );

    double  lowGainSlope;
    measureSlope( dpsNum, iClamp1, iClamp2,
		  lowGainSlope, lowGain,
		  m_IClampOffset[ dpsNum ],
		  msrParam, control );

    // get the slope with the hardware set to a high gain
    if ( displayVerbose ) {
	m_strStrm << endl << "Calculate slope with a gain of "
	     << hex << showbase << static_cast<int>(highGain) << dec << noshowbase <<endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );
    }

    sendGainToHdw ( dpsNum, highGain );

    double  highGainSlope;
    measureSlope( dpsNum, iClamp1, iClamp2,
		  highGainSlope, highGain,
		  m_IClampOffset[ dpsNum ],
		  msrParam, control);

    // from the two slops calculate the gain that will
    // give us a slope of 1
    calcSlopeOfOneGain ( dpsNum, m_IClampGain[ dpsNum ],
			lowGain, highGain, lowGainSlope, highGainSlope );

    sendGainAndOffsetToHdw ( m_IClampGain, m_IClampOffset );
}

/**************************************************************
 *
 *
 */
void CSCDpsCalILimit::calibrateGain ( DpsMeasureParameter& msrParam,
				      CSCDiagControl&      control )
{

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );

	if ( m_testParams->isParamSet ( strNoCalResistor ) == false ) {
	    connectDpsToCalBus ( dpsNum,
				 m_maxCurrentRangeValue[ CSC::Diag::Dps16::CurRange2A ] );
	}

	calibrateGain ( dpsNum, msrParam, control );

	//m_strStrm << endl;
	//m_diagDisplayUtil->logOutPut ( m_strStrm );

    }
}

/**************************************************************
 *
 *
 */
void CSCDpsCalILimit::getMaxDpsOffsets ( int                  dpsNum,
					 double&              error,
					 int                  intOffset,
					 DpsMeasureParameter& msrParam,
					 CSCDiagControl&      control)
{
    bool displayVerbose = m_testParams->isParamSet( strVerbose );

    csc::UINT08 offset = static_cast<csc::UINT08>(intOffset);

    //    doIt = true;
    sendOffsetToHdw ( dpsNum, offset );

    double measuredI;
    forceAndMeasureCurrent ( dpsNum, m_IClampCalPoint, measuredI, msrParam );

    displayMeasureResult( dpsNum, m_IClampCalPoint, measuredI, m_IClampGain[ dpsNum ],
			  offset, control );

    error = measuredI - m_IClampCalPoint  ;

    if ( displayVerbose ) {
	m_strStrm << "dps " << dpsNum << " the offset = "
		  <<  error << endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );
    }

    pause ( );
}

/*******************************************************************************
 *
 * If the dps hw clamp offset dac is loaded with a 0
 *    it will offset the expected clamp to a higher value. If it is loaded
 *    with a value of 0xFF it will offset it to a lower value. We need
 *    to find a dac value that will create an offset of zero.
 *
 * How to get the dac value that will create an offset of zero.
 *   set the offset to the min 0x00 and measure a known current limit
 *   set the offset to the max 0xFF and measure the known current limit
 *   get the difference between the expected and actual values in each case
 *   make sure the measured is above the expected in the min offset case
 *   and it is below the expected in the max case.
 *   Find the delta between the max and min from there calculate the
 *   offset value that will give us the expected clamp.
 *
 * assume
 *   ERROR_1 = the difference between the expected and measured when the
 *             offset is min
 *   ERROR_2 = the difference between the expected and measured when the
 *             offset is max
 * let DELTA_ERROR = abs ( ERROR_1 - ERROR_2 )
 *
 * A change in the offset dac value of 0xFF results in a chnage of DELTA_ERROR
 *   we need to find a dac value that will give us a change of ERROR_1.
 *   If we load the dac with this dac value and do a measurement the error should be
 *   0. Let y be that value.
 *
 * then
 *    1 ) calculate the offset per bit
 *              OFFSET_PER_BIT = DELTA_ERROR / 0xFF
 *
 *    2) calculate the dac value for offset of ERROR_1
 *                 y = ERROR_1 / OFFSET_PER_BIT
 *
 * To round to the nearest integer the formula becomes
 *
 *  y = ( ERROR_1 +  OFFSET_PER_BIT / 2 ) / OFFSET_PER_BIT
 */
void CSCDpsCalILimit::calibrateOffset ( int                  dpsNum,
					DpsMeasureParameter& msrParam,
					CSCDiagControl&      control)
{
    // make sure the gain calibration was ok
    if ( keCalDiagFail == m_calStatus[ dpsNum ] ) return;

    double minOffsetError;
    double maxOffsetError;

    getMaxDpsOffsets( dpsNum, minOffsetError, 0x0, msrParam, control );

    getMaxDpsOffsets( dpsNum, maxOffsetError, 0xFF, msrParam, control );

    // m_curTestID.set( 1000000 );
    // bool canBeCalibrated = m_diagDisplayUtil->printMeasuredValueOSI( m_curTestID.get(), m_currentSlot,
	//			dpsNum, getDlogComment(), U_A, maxOffsetError, minOffsetError, 0.0, " report offset range" );

	double deltaError = abs ( minOffsetError - maxOffsetError );

	double offsetPerBit = deltaError / 0xff; // the number of offset bits in the hdw is 0xff
	double halfOffsetPerBit = offsetPerBit / 2;

	double log_dac_zero = abs(minOffsetError) / offsetPerBit;
	csc::UINT08 dacOffsetValueForOffsetOfZero = static_cast<csc::UINT08>
	    ( ( abs(minOffsetError) + halfOffsetPerBit )/ offsetPerBit );


	// Note : noramlly a hardwre always has a +/- error. That is in some
	// casses we will get a value more that we requested and in others less than
	// we requested.
	// In the dp clamp case the spec calls for the hardware to provide at least
	// the required current clamp. We get aroun this by adding an offset to the cal so that
	// we will never get a clamp below the requested value.
	//
	// calculate how many bits of offset we need to add
	//
	double log_dac_add = m_clampOffsetToAdd / offsetPerBit;
	csc::UINT08 offsetBitsToAdd = static_cast<csc::UINT08>
	    ( ( m_clampOffsetToAdd + halfOffsetPerBit ) / offsetPerBit );

    m_curTestID.set( 1000000 );
    bool canBeCalibrated = m_diagDisplayUtil->printMeasuredValueOSI( m_curTestID.get(), DiagSupportLib::GetSlotNumber(), dpsNum,
									getDlogComment(), U_NULL, 0.0, 255.0, log_dac_zero - log_dac_add,
									" offset DAC program value" );

	if ( canBeCalibrated ) {
	    // we subtract offsetBitsToAdd because the smaller the dac value the
	    // bigger the offset
	    m_IClampOffset[ dpsNum ] = dacOffsetValueForOffsetOfZero - offsetBitsToAdd;
	}


    if ( false == canBeCalibrated ) {
	m_calStatus[ dpsNum ] = keCalDiagFail;
	m_strStrm << endl << "\t ERROR: Can Not Calibrate the offset for element "
		  << dec << dpsNum <<endl
		  << "\t The cal offset does not span the required amount." << endl
		  << "\t The offset at cal dac 0x0 is " << minOffsetError << endl
		  << "\t and The offset at cal dac 0xFF is " <<  maxOffsetError
		  << endl;
	m_diagDisplayUtil->logFailOutPut (DiagSupportLib::GetSlotNumber(), dpsNum, m_curTestID.get(),
                                       getTestName(), m_strStrm );
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsCalILimit::calibrateOffset ( DpsMeasureParameter& msrParam,
					CSCDiagControl&      control )
{

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );

	if ( m_testParams->isParamSet ( strNoCalResistor ) == false ) {
	    connectDpsToCalBus ( dpsNum,
				 m_maxCurrentRangeValue[ CSC::Diag::Dps16::CurRange2A ] );
	}

	calibrateOffset ( dpsNum, msrParam, control );

	//m_strStrm << endl;
	//m_diagDisplayUtil->logOutPut ( m_strStrm );
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsCalILimit::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
void CSCDpsCalILimit::setUpMeasureParams ( DpsMeasureParameter& msrParam )
{
    initMeasureParameter( msrParam );
}


/**************************************************************
 *
 *
 */
void CSCDpsCalILimit::initForAtestRun ( DpsMeasureParameter&  msrParam )
{
    Voltage.m_slewRate = 0.01; // 10mV/us

    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode, dps16::SlowFilterTime );


    setUpMeasureParams ( msrParam );

    doPreMeasurementSetup ( msrParam );

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag(signalID_AllElements, m_currentSlot);

    Current.m_iRange = 2;
    m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
}

/**************************************************************
 *
 *
 */
//##ModelId=40BE827A0101
CSC::Diag::teDiagResult  CSCDpsCalILimit::runTest( )
{
#if 0
    m_strStrm << endl << endl
	      << "\t -----------------------------------------------------------------" << endl
	      << "\t DPS Current Limit CALIBRATION"<< endl
	      << "\t Calibrates the Current Limit gain and offsets.  " << endl
	      << "\t Calibrating Slot " << m_currentSlot << endl
	      << "\t -----------------------------------------------------------------"
	      << endl << endl ;
#endif
    bool calPassed = false;

    try {

	//m_diagDisplayUtil->logOutPut ( m_strStrm );

	DpsMeasureParameter msrParam;

	initForAtestRun ( msrParam );

	initGainAndOffsetTable ( );

	CSCDiagControl control;
	control.m_DisplayLevel = DISPLAY_ALL;

	connectCalResistorForCurrentRange ( CSC::Diag::Dps16::CurRange2A );
    setDlogComment( "2A range" );

	sendGainAndOffsetToHdw ( m_IClampGain, m_IClampOffset );

	// first calibrate the gain
	calibrateGain ( msrParam, control);

	// send the new gain settings to the hardware
	sendGainAndOffsetToHdw ( m_IClampGain, m_IClampOffset );

	// now calibrate the offset
	calibrateOffset ( msrParam, control );

	// send the new gain and offset settings to the hardware
	sendGainAndOffsetToHdw ( m_IClampGain, m_IClampOffset );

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


/**************************************************************
 *
 *
 */
//##ModelId=40BE827A012B
void CSCDpsCalILimit::loadCalValToEEPROM(csc::UINT32 slot)
{
#if 0
    m_strStrm << endl << endl
	 << "-----------------------------------------------------------------" << endl
	 << "\t Saving clamp calibration for Slot " << m_currentSlot << endl
	 << "-----------------------------------------------------------------" << endl
	 << endl ;
    m_diagDisplayUtil->logOutPut ( m_strStrm );
#endif

    CSCDps16CalContainer calContainer(m_currentSlot);

    std::vector<double> iclampGain;
    std::vector<double> iclampOffset;

    calContainer.getIClampCal ( iclampGain, iclampOffset );

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );
	iclampGain[ dpsNum ]   = m_IClampGain[ dpsNum ] ;
	iclampOffset[ dpsNum ] = m_IClampOffset[ dpsNum ] ;
    }

    calContainer.setIClampCal ( iclampGain, iclampOffset );

    calContainer.setIClampCalDate ( dpsToTestFlag ( ) );

    calContainer.writeIClampCal( );
}

