#include "CSCDpsCalDac.h"
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
#include <vector>
#include <string>
#include <map>
#include <sys/time.h>
#include <iostream>
#include <cmath>
#include "PhxUtils.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;

double CSCDpsCalDac::m_OffsetCalVoltage = 1;

//##ModelId=40BE827A00ED
CSCDpsCalDac::CSCDpsCalDac( const string &configuration,
			    int           slot,
			    CTaskBase    *dcInterface )
    : CSCDpsDiagBaseClass( dcInterface )
{

    init(slot, configuration);

    initGainAndOffsetTable ( );

    m_displayMeasureResult  = true;

}// end of CSCDpsCalDac::CSCDpsCalDac


//##ModelId=40BE827A00F7
CSCDpsCalDac::~CSCDpsCalDac()
{
}

void CSCDpsCalDac:: initGainAndOffsetTable ( )
{
    csc::UINT08 gain   = 0x7f;
    CSC::Diag::initVec ( m_VforceGain,   dps16::numPhysicalDPS, gain );

    csc::UINT08 offset = 0x7f;
    CSC::Diag::initVec ( m_VforceOffset, dps16::numPhysicalDPS, offset );

    CSC::Diag::initVec ( m_calStatus, dps16::numPhysicalDPS, keCalDiagPass );
}

/**************************************************************
 *
 *
 */
bool CSCDpsCalDac::displayCalResult ( )
{
    bool calPassed = true;


    bool dlogDebug = false;
    DiagSupportLib::GetCharParameter( "DEBUG_INFO_ENABLE", dlogDebug );

    if( !dlogDebug )
    {
        for ( int i = 0; i < numOfDpsToTest ( ) ; ++i )
        {
            int dpsNum =  dpsToTest( i );

            if ( keCalDiagFail == m_calStatus[ dpsNum ] ) calPassed = false;
        }

	return calPassed;
    }

    int elw = 15;
    int gw  = 15;
    int ofw = 18;

    m_diagDisplayUtil->displaySubTitle ( "FORCE VOLTAGE CALIBRATION RESULT" );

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
		  << setw( gw )  << static_cast<int>(m_VforceGain[ dpsNum ])
		  << setw( ofw ) << static_cast<int>(m_VforceOffset[ dpsNum ])
		  << dec << noshowbase
		  << (keCalDiagPass == m_calStatus[ dpsNum ] ? " " : " **FAIL**")
		  << endl;

	if ( keCalDiagFail == m_calStatus[ dpsNum ] ) calPassed = false;
    }

    m_strStrm << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );

    return calPassed;
}

/**************************************************************
 *
 *
 */
void CSCDpsCalDac::displayMeasureResult( double                    forcedV,
					 std::vector<double>&      measuredV,
					 std::vector<csc::UINT08>& gain ,
					 std::vector<csc::UINT08>& offset,
					 CSCDiagControl&           control)
{
    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );
	string regName;

	if ( keCalDiagFail == m_calStatus[dpsNum] ) continue;
#if 0
	std::ostringstream ostrm;
	ostrm << "Force " << forcedV << " volt(s) with a gain of "
	      << showbase << hex
	      << static_cast<unsigned int>(gain[ dpsNum ])
	      << " and offset of " << static_cast<unsigned int>(offset [ dpsNum ] )
	      << noshowbase << dec;

	slotDpsName(regName, m_currentSlot, dpsNum);
	m_diagDisplayUtil->printMeasuredValueOSI( m_curTestID.get(), DiagSupportLib::GetSlotNumber(), dpsNum,
                                              regName, U_V, forcedV, measuredV[ dpsNum ], ostrm.str( ) );
#endif

	const bool testPassed = true;
	reportAtestResult ( testPassed );
    }

    //m_curTestID.incr();

   // m_strStrm << endl;
   // m_diagDisplayUtil->logOutPut ( m_strStrm );

}


/**************************************************************
 *
 *
 */
//##ModelId=40BE827A0147
void CSCDpsCalDac::measureSlope( double v1, double         v2,
				 std::vector<double>&      slope,
				 DpsMeasureParameter&      msrParam,
				 std::vector<csc::UINT08>& gain ,
				 std::vector<csc::UINT08>& offset,
				 CSCDiagControl&           control )
{
    std::vector<double> data1;
    std::vector<double> data2;

    bool displayResult = m_testParams->isParamSet ( strPause ) || m_displayMeasureResult;

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    msrParam.m_measSource =  v1 <= 4 ? V_MEAS_4V : V_MEAS_8V;
    m_DPS16Type->setMeasSource( signalID_AllElements, msrParam.m_measSource );

    forceAndMeasureVoltage (  data1, v1, msrParam );

    if ( displayResult ) displayMeasureResult( v1, data1, gain, offset, control );

    pause( );

    // get Test Pt 2
    msrParam.m_measSource =  v2 <= 4 ? V_MEAS_4V : V_MEAS_8V;
    m_DPS16Type->setMeasSource( signalID_AllElements, msrParam.m_measSource );

    forceAndMeasureVoltage (  data2, v2, msrParam );

    if ( displayResult ) displayMeasureResult( v2, data2, gain, offset, control );

    pause( );

    CSC::Diag::initVec ( slope, dps16::numPhysicalDPS, 1.0 );
    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );
	slope[ dpsNum ] = ( ( data2[ dpsNum ] - data1[ dpsNum ] ) / (v2 - v1) );
    }

}

/**************************************************************
 *
 *
 */
//##ModelId=40BE827A0153
void CSCDpsCalDac::forceAndMeasureVoltage( std::vector<double>& measureResult,
						double vForce,
						DpsMeasureParameter& msrParam )
{
    std::vector<double> data1;

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    m_DPS16Type->setVForce( signalID_AllElements, 6.0, vForce); // range, value

    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,20 * 10000);

    getMeasurementFromAdc ( CSC::Diag::Dps16::AllDps, measureResult, msrParam );

}


/**************************************************************
 *
 *
 */
void CSCDpsCalDac::sendGainAndOffsetToHdw ( std::vector<csc::UINT08>& gain,
					    std::vector<csc::UINT08>& offset )
{
    for (int dpsNum = 0; dpsNum < 16; ++dpsNum ) {

        m_DPS16Type->writeCalDacTable(m_currentSlot,
				      dpsNum ,dps16::Vforce_Gain, gain [ dpsNum ] );

	m_DPS16Type->writeCalDacTable(m_currentSlot,
				      dpsNum, dps16::Vforce_Offset, offset[ dpsNum ] );
    }

    m_DPS16Type->dumpCalDacTable(m_currentSlot);
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,10000);
}

void CSCDpsCalDac::sendGainAndOffsetToHdw ( csc::UINT08 gain,
					    csc::UINT08 offset )
{
    for (int dpsNum = 0; dpsNum < 16; ++dpsNum ) {

        m_DPS16Type->writeCalDacTable( m_currentSlot,
				       dpsNum ,dps16::Vforce_Gain, gain );

	m_DPS16Type->writeCalDacTable(m_currentSlot,
				      dpsNum, dps16::Vforce_Offset, offset );
    }

    m_DPS16Type->dumpCalDacTable(m_currentSlot);
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,10000);
}

void CSCDpsCalDac::sendGainToHdw ( std::vector<csc::UINT08>& gain )
{
    for (int dpsNum = 0; dpsNum < 16; ++dpsNum ) {
	m_DPS16Type->writeCalDacTable( m_currentSlot,
				       dpsNum ,dps16::Vforce_Gain, gain[ dpsNum ] );
    }

    m_DPS16Type->dumpCalDacTable(m_currentSlot);
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,10000);
}

/**************************************************************
 *
 *
 */
bool CSCDpsCalDac::calculateGain ( std::vector<csc::UINT08>& gain1,
				   std::vector<csc::UINT08>& gain2,
				   std::vector<double>& slope1,
				   std::vector<double>& slope2 )
{
    bool calibrationOk = true;

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );

	double vforceGain1 = ( ( gain2[dpsNum] - gain1[dpsNum] ) *
	    ( 1 - slope1[dpsNum] ) ) / ( slope2[ dpsNum ] - slope1[ dpsNum ] );

	double vforceGainLog = vforceGain1 + gain1[dpsNum];

	int intVforceGain1 = static_cast<csc::UINT32>( vforceGain1 );
	intVforceGain1 = intVforceGain1 + ( vforceGain1 - intVforceGain1 > 0.5 ? 1 : 0 );

	csc::UINT32 vforceGain = gain1[ dpsNum ] + intVforceGain1;

	if ( m_testParams->isParamSet( strVerbose ) ) {
            m_strStrm << "\t Calculate Gain for " << dpsNum <<endl;
            m_strStrm << "\t\t Pt  \t%FS \t\t slope" << endl;

            m_strStrm << "\t\t ----------------------------------------" << endl;

            m_strStrm << "\t\t 1 \t" << dec << (100 * static_cast<double>(gain1[dpsNum]/256.0) )
		 << "\t\t" << dec << slope1[dpsNum] << endl;

            m_strStrm << "\t\t 2 \t" << dec << (100 * static_cast<double>(gain2[dpsNum]/256.0) )
		 << "\t\t" << dec << slope2[dpsNum] << endl ;

	    m_strStrm << "\t\t Gain\t"
		      << dec << ((100.0 * intVforceGain1 ) / 256)
		      << "\t1.0" <<endl;

        m_diagDisplayUtil->logOutPut ( m_strStrm );
	}

        bool result = m_diagDisplayUtil->printMeasuredValueOSI( m_curTestID.get(), DiagSupportLib::GetSlotNumber(), dpsNum,
                                                            getDlogComment(), U_NULL, 0.0, 255.0, vforceGainLog,
															" gain DAC program value" );


	if ( result ) {
            m_VforceGain[dpsNum] = vforceGain;
        } else{
	    m_calStatus[dpsNum] = keCalDiagFail;
	    calibrationOk = false;

	    m_strStrm <<"\t\t Can not calibrate the gain for dps " << dpsNum << endl;
	    m_diagDisplayUtil->logFailOutPut (DiagSupportLib::GetSlotNumber(), dpsNum, m_curTestID.get(),
                                           getTestName(), m_strStrm  );

	    const bool testPassed = false;
	    reportAtestResult ( testPassed );
        }
    }

    m_curTestID.incr();

    return calibrationOk;
}

/**************************************************************
 *
 *
 */
void CSCDpsCalDac::prtAcceptGainMessage ( csc::UINT08 gain ,
					  double error )
{
    m_strStrm << "\t\t Accept gain of "
	      << hex << showbase << static_cast<int>(gain)
	      << " with a gain slope error of " << error << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );
}

void CSCDpsCalDac::initCheckDorSlopeOfOneVars ( AllDpsGainSlopeErrors& gainSlopeErrors,
						unsigned int& dpsToCalFlag )
{
    dpsToCalFlag = dpsToTestFlag ( );

    for ( int dpsNum = 0 ; dpsNum < dps16::numPhysicalDPS; ++dpsNum ) {
	gainSlopeErrors.push_back ( new AdpsGainSlopeErroMap );
    }

    for ( int j = 0; j < numOfDpsToTest ( ) ; ++j ) {
	int dpsNum =  dpsToTest( j );
	if ( keCalDiagFail == m_calStatus[ dpsNum ] ) {
	    clearDpsToCalFlag ( dpsToCalFlag, dpsNum );
	}
    }

}

csc::UINT08 CSCDpsCalDac::getGainWithSmallestSlopeError ( AdpsGainSlopeErroMap& adpsGainSlopeError)
{
    csc::UINT08 gain = 0;
    double smallestError = 10;
    AdpsGainSlopeErroMap::iterator itor;
    for (  itor = adpsGainSlopeError.begin ( ); itor != adpsGainSlopeError.end ( ) ; ++itor ) {
	if ( itor->second  < smallestError ) {
	    gain = itor->first;
	    smallestError = itor->second;
	}
    }

    return gain;
}

/**************************************************************
 *
 *
 */
void CSCDpsCalDac::checkForSlopeOfOne ( DpsMeasureParameter& msrParam,
					double vPt1,    double vPt2,
					CSCDiagControl& control )
{
    m_displayMeasureResult = false;

    bool dlogDebug = false;
    DiagSupportLib::GetCharParameter( "DEBUG_INFO_ENABLE", dlogDebug );

    if( dlogDebug )
    {
        m_strStrm << endl << "\t Checking for a slope of one " << endl;
        m_diagDisplayUtil->logOutPut ( m_strStrm );
    }

    AllDpsGainSlopeErrors alldpsGainSlopeErrors;
    unsigned int dpsToCalFlag;

    initCheckDorSlopeOfOneVars ( alldpsGainSlopeErrors, dpsToCalFlag );

    for ( int i = 0 ; dpsToCalFlag != 0 && i < 20; ++ i ) {

	sendGainToHdw ( m_VforceGain );

	std::vector<double>  slope;
	measureSlope( vPt1, vPt2, slope, msrParam, m_VforceGain, m_VforceOffset, control);

	for ( int j = 0; dpsToCalFlag != 0 && j < numOfDpsToTest ( ) ; ++j ) {
	    int dpsNum =  dpsToTest( j );

	    // if we have found the best gain for the dps or if we can not
	    // calibrate it skip this dps
	    if ( dpsNeedsCal ( dpsToCalFlag,  dpsNum) == false ) continue;

	    AdpsGainSlopeErroMap& adpsGainSlopeError = *(alldpsGainSlopeErrors [ dpsNum ]);

            if( dlogDebug )
            {
	        m_strStrm << "\t Dps " << dpsNum
		      << hex << showbase << " gain " << static_cast<int>(m_VforceGain[ dpsNum ])
		      << dec << noshowbase
		      << " slope = " << slope [ dpsNum ] << endl;
	        m_diagDisplayUtil->logOutPut ( m_strStrm );
            }
	    const bool testPassed = true;
	    reportAtestResult ( testPassed );

	    csc::UINT08 gain = m_VforceGain[ dpsNum ];
	    adpsGainSlopeError[ gain ] = abs(1 - slope[ dpsNum ]);

	    double maxSlopeError = 1.0e-5;
	    if ( adpsGainSlopeError[ gain ] <= maxSlopeError ) {
		clearDpsToCalFlag ( dpsToCalFlag, dpsNum );
        if( dlogDebug )
            prtAcceptGainMessage ( gain, adpsGainSlopeError[ gain ] );
		continue;
	    }

	    if ( slope[ dpsNum ] < 1.0 ) m_VforceGain [ dpsNum ] += 1;
	    else m_VforceGain [ dpsNum ] -= 1;

	    // if we have already seen the new gain end the search
	    gain = m_VforceGain[ dpsNum ];
	    if ( adpsGainSlopeError.find ( gain ) != adpsGainSlopeError.end ( ) ) {
		clearDpsToCalFlag ( dpsToCalFlag, dpsNum );
		gain = getGainWithSmallestSlopeError ( adpsGainSlopeError );
		m_VforceGain[ dpsNum ] = gain;
        if( dlogDebug )
            prtAcceptGainMessage ( m_VforceGain[ dpsNum ], adpsGainSlopeError[ gain ] );
		continue;
	    }
	} // for dps used
    } // for i = 0 ; i < 20

    for ( int dpsNum = 0 ; dpsNum < dps16::numPhysicalDPS; ++dpsNum ) {
	delete alldpsGainSlopeErrors[ dpsNum ];
    }

    m_displayMeasureResult = true;
}

/**************************************************************
 *
 *
 */
void CSCDpsCalDac::calibrateGain ( DpsMeasureParameter& msrParam,
				   CSCDiagControl& control )
{
    csc::UINT08 lowGain = 0x19;
    csc::UINT08 highGain = 0xe6;


    bool displayVerbose = m_testParams->isParamSet( strVerbose );

    double vPt1 = 1.0;
    double vPt2 = 5.5;

    // get the slope with the hardware set to a low gain
    if ( displayVerbose ) {
	m_strStrm << "Calculate slope with a gain of "
	     << hex << showbase << static_cast<int>(lowGain) << dec << noshowbase << endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );
    }

    std::string buf;
    std::vector<csc::UINT08> gain1( 16, lowGain );
    sendGainAndOffsetToHdw ( gain1, m_VforceOffset );

    std::vector<double>  slope1;
    measureSlope( vPt1, vPt2, slope1, msrParam, gain1, m_VforceOffset,
		  control );

    // get the slope with the hardware set to a high gain
    if ( displayVerbose ) {
	m_strStrm << endl << "Calculate slope with a gain of "
	     << hex << showbase << static_cast<int>(highGain) << dec << noshowbase <<endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );
    }

    std::vector<csc::UINT08> gain2(16, highGain );
    sendGainAndOffsetToHdw ( gain2, m_VforceOffset );

    std::vector<double>  slope2;
    measureSlope( vPt1, vPt2, slope2, msrParam, gain2, m_VforceOffset,
		  control);

    // from the two slops calculate the gain that will
    // give us a slope of 1
    calculateGain ( gain1, gain2, slope1, slope2 );

    sendGainAndOffsetToHdw ( m_VforceGain, m_VforceOffset );

    // make sure we have a slope of 1.
    checkForSlopeOfOne ( msrParam, vPt1, vPt2, control );
}

/**************************************************************
 *
 *
 */
void CSCDpsCalDac::calibrateTheOffsetOfAdps ( int dpsNum,
					      DpsMeasureParameter& msrParam )
{
    // ------------------------------------------------------------------------
    // OFFSET CALIBRATION: USE BINARY SEARCH
    // ------------------------------------------------------------------------

    bool displayVerbose = m_testParams->isParamSet( strVerbose );

    double vForce     = m_OffsetCalVoltage;

    double error      = 20;
    double Limit      = (4.0 / 0x1FFF ); // 4 volt range
    int maxIteration  = 20;
    int iteration    = 0;
    int highValue    = 0xFF;
    int lowValue     = 0;

    std::vector<double> measuredV;

    m_strStrm << endl << "\t CALIBRATING OFFSET FOR DPS "
	 << dec << dpsNum
	      << "\t\tWith a gain of 0x" << hex << static_cast<csc::UINT32>(m_VforceGain[ dpsNum ])
	 << dec << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );

    while ( keCalDiagPass == m_calStatus[ dpsNum ] && iteration < maxIteration ) {
	iteration = iteration + 1;

	csc::UINT08 currentOffset = ( highValue + lowValue ) / 2;

	m_strStrm << "\t\t Iteration " << iteration << hex << showbase
		  << " High " << highValue << " offset of " << static_cast<csc::UINT32>(currentOffset)
	     << " Low " << lowValue << dec <<  noshowbase << " " ;
	m_diagDisplayUtil->logOutPut ( m_strStrm );

	sendGainAndOffsetToHdw (  m_VforceGain[ dpsNum ], currentOffset );
	// sendOffsetToHdw (  dpsNum, currentOffset );

	forceAndMeasureVoltage( measuredV, vForce, msrParam );

	error = vForce - measuredV[ dpsNum ];

	m_strStrm << " Deviation = " << error << endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );

	if ( displayVerbose ) {
	    m_strStrm << "\t\t Force " << vForce << " volts"
		 << "\t Measured Voltage" << measuredV[ dpsNum ] << endl;
	    m_diagDisplayUtil->logOutPut ( m_strStrm );

	    pause ( );

	    m_strStrm << endl;
	    m_diagDisplayUtil->logOutPut ( m_strStrm );
	}

	if ( abs(error) < Limit || (abs ( highValue - lowValue ) <= 1) ) {
	    if ( abs(error) < 0.001 ) {
		m_VforceOffset[ dpsNum ] = currentOffset;
		m_strStrm << "\t\t SUCCESS !! " <<  endl;
	    } else {
		m_strStrm << "\t\t Can not calibrate the offset of dps " << dpsNum << endl;
	    }

	    m_diagDisplayUtil->logOutPut ( m_strStrm );
	    break;
	}

	if ( CSCDpsDiagBaseClass::checkLoop() ) {
	    iteration = iteration - 1;
	    continue;
	}

	if ( error < 0 ) lowValue = currentOffset;
	else highValue = currentOffset;

    }   // end of while

}


/**************************************************************
 *
 *
 */
void CSCDpsCalDac::getMaxDpsOffsets ( std::vector<double>& measuredOffsets,
				      int                  intOffset,
				      DpsMeasureParameter& msrParam,
				      CSCDiagControl&      control)
{
    double vForce = m_OffsetCalVoltage;

    bool displayVerbose = m_testParams->isParamSet( strVerbose );

    csc::UINT08 offset = static_cast<csc::UINT08>(intOffset);
    std::vector<csc::UINT08> allDpsOffset ( 16, offset );

    //    doIt = true;
    sendGainAndOffsetToHdw ( m_VforceGain, allDpsOffset );

    std::vector<double> measuredV;
    forceAndMeasureVoltage( measuredV, vForce, msrParam );

    displayMeasureResult( vForce, measuredV, m_VforceGain,
			  allDpsOffset, control );

    CSC::Diag::initVec ( measuredOffsets, dps16::numPhysicalDPS, 0.0 );

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );
	measuredOffsets[ dpsNum ] = vForce - measuredV[ dpsNum ] ;

	if ( displayVerbose ) {
	    m_strStrm << "dps " << dpsNum << " the offset = "
		 <<  measuredOffsets[ dpsNum ] << endl;
	    m_diagDisplayUtil->logOutPut ( m_strStrm );
	}
    }

    pause ( );
}


/**************************************************************
 *
 *
 */
void CSCDpsCalDac::checkIfOffsetCanBeCalibrated ( DpsMeasureParameter& msrParam,
						  CSCDiagControl&      control)
{
    std::vector<double> measuredLowOffsetV;
    std::vector<double> measuredHighOffsetV;

    if ( m_testParams->isParamSet( strVerbose ) ) {
	m_strStrm << endl << "Checking if Offset DAC spans" << endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );
    }

    getMaxDpsOffsets( measuredLowOffsetV, 0x0, msrParam, control );

    getMaxDpsOffsets( measuredHighOffsetV, 0xFF, msrParam, control );

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );

	if ( keCalDiagFail == m_calStatus[ dpsNum ] ) continue;

#   if (0)
        bool result = m_diagDisplayUtil->printMeasuredValueOSI( m_curTestID.get(), DiagSupportLib::GetSlotNumber(), dpsNum, getDlogComment(), U_V,
                                                            measuredLowOffsetV[ dpsNum ], measuredHighOffsetV[ dpsNum ], 0.0, " offset" );

	if ( result ) {
	    double delta = abs ( measuredLowOffsetV[ dpsNum ] - measuredHighOffsetV[ dpsNum ] );
	    m_VforceOffset[ dpsNum ] = static_cast<csc::UINT08>
		(( 0xff * abs(measuredLowOffsetV[ dpsNum ]) ) / delta);
	} else {
	    m_calStatus[ dpsNum ] = keCalDiagFail;
	    m_strStrm << endl << "\t ERROR: Can Not Calibrate the offset for element "
		      << dec << dpsNum <<endl
		      << "\t The cal offset does not span the required amount." << endl
		      << "\t The offset at cal dac 0x0 is " << measuredLowOffsetV[ dpsNum ] << endl
		      << "\t and The offset at cal dac 0xFF is " <<  measuredHighOffsetV[ dpsNum ]
		      << endl;
	    m_diagDisplayUtil->logFailOutPut ( DiagSupportLib::GetSlotNumber(), dpsNum, m_curTestID.get(),
                                           getTestName(), m_strStrm );
	}
#   else
    {
	    double delta = abs ( measuredLowOffsetV[ dpsNum ] - measuredHighOffsetV[ dpsNum ] );
		double log_offset = abs(measuredLowOffsetV[dpsNum] * 255 / delta);
	    m_VforceOffset[ dpsNum ] = static_cast<csc::UINT08> (log_offset);

        m_diagDisplayUtil->printMeasuredValueOSI( m_curTestID.get(), DiagSupportLib::GetSlotNumber(), dpsNum, getDlogComment(), U_NULL,
                                                            0.0, 255.0, log_offset, " offset DAC program value" );
    }
#   endif
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsCalDac::calibrateOffset ( DpsMeasureParameter& msrParam,
				     CSCDiagControl&      control)
{

    checkIfOffsetCanBeCalibrated ( msrParam, control );

    if ( getenv("BSEARCH") == 0 ) return;

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );
	if ( keCalDiagFail == m_calStatus [ dpsNum ] ) {
	    calibrateTheOffsetOfAdps ( dpsNum, msrParam );
	}
    }
}


/**************************************************************
 *
 *
 */
void CSCDpsCalDac::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
void CSCDpsCalDac::setUpMeasureParams ( DpsMeasureParameter& msrParam )
{
    initMeasureParameter( msrParam );
}


/**************************************************************
 *
 *
 */
void CSCDpsCalDac::initForAtestRun ( DpsMeasureParameter&  msrParam )
{
    Voltage.m_slewRate = 0.01; // 10mV/us

    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode, dps16::SlowFilterTime );


    setUpMeasureParams ( msrParam );

    doPreMeasurementSetup ( msrParam );

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag(signalID_AllElements, m_currentSlot);

    Current.m_iRange = 2; // do the dac calibration at the two amp range
    m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
}

/**************************************************************
 *
 *
 */
//##ModelId=40BE827A0101
CSC::Diag::teDiagResult  CSCDpsCalDac::runTest( )
{
#if 0
    m_strStrm << endl << endl
	      << "\t -----------------------------------------------------------------" << endl
	      << "\t DPS Dac CALIBRATION"<< endl
	      << "\t Calibrates the force voltage gain and offsets.  " << endl
	      << "\t Calibrating Slot " << m_currentSlot << endl
	      << "\t -----------------------------------------------------------------"
	      << endl << endl ;
#endif
    bool calPassed = true;
    try {

	//m_diagDisplayUtil->logOutPut ( m_strStrm );

	DpsMeasureParameter msrParam;

	initForAtestRun ( msrParam );

	initGainAndOffsetTable ( );

	CSCDiagControl control;
	control.m_DisplayLevel = DISPLAY_ALL;

	sendGainAndOffsetToHdw ( m_VforceGain, m_VforceOffset );

    m_curTestID.set( 0 );
	calibrateGain ( msrParam, control );

	// send the new gain settings to the hardware
	sendGainAndOffsetToHdw ( m_VforceGain, m_VforceOffset );

    m_curTestID.set( 1000000 );
	calibrateOffset ( msrParam, control );

	// send the new gain and offset settings to the hardware
	sendGainAndOffsetToHdw ( m_VforceGain, m_VforceOffset );

    m_curTestID.set( 2000000 );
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
void CSCDpsCalDac::loadCalValToEEPROM(csc::UINT32 slot)
{
#if 0
    m_strStrm << endl << endl
	 << "-----------------------------------------------------------------" << endl
	 << "\t Saving the force voltage calibration for Slot " << m_currentSlot << endl
	 << "-----------------------------------------------------------------" << endl
	 << endl ;
    m_diagDisplayUtil->logOutPut ( m_strStrm );
#endif

    CSCDps16CalContainer calContainer(m_currentSlot);

    std::vector<double> vForceGain;
    std::vector<double> vForceOffset;

    calContainer.getVforceCal ( vForceGain, vForceOffset );

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {
	int dpsNum =  dpsToTest( i );
	vForceGain[ dpsNum ]   = m_VforceGain[ dpsNum ] ;
	vForceOffset[ dpsNum ] = m_VforceOffset[ dpsNum ] ;
    }

    calContainer.setVforceCal ( vForceGain, vForceOffset );

    calContainer.setVforceCalDate ( dpsToTestFlag ( ) );

    calContainer.writeVforceCal( );
}

