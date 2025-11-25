#include <stdlib.h>
#include <iostream>
#include <algorithm>
#include <iterator>


#include "CSCDpsSeqTest.h"
#include <vector>
#include <string>
#include <iostream>                          //    cout, cin, cerr
#include "PhxUtils.h"
#include "Dps16StringCmds.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;

CSCDpsSeqTest::CSCDpsSeqTest( const std::string &configuration,
			      int                slot,
			      CTaskBase         *dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
    init(slot, configuration);

    m_force3VCmdHandle = -1;
    m_force4VCmdHandle = -1;

} // end of CSCDpsManufactureSuppt::CSCDpsManufactureSuppt


CSCDpsSeqTest::~CSCDpsSeqTest()
{
  
}

void CSCDpsSeqTest::initForAtestRun ( )
{
    m_filterTime = dps16::SlowFilterTime; 
    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );
}


CSC::Diag::teDiagResult  CSCDpsSeqTest::runTest()
{
    bool testPassed = true;

    initForAtestRun ( );

    DpsMeasureParameter msrParam;
    initMeasureParameter ( msrParam );
    doPreMeasurementSetup ( msrParam );

    csc::UINT32 signalID = signalIdFor ( CSC::Diag::SigAllChannel ); 
    m_DPS16Type->setIRange( signalID, 2 );
    m_DPS16Type->setIClamp( signalID, 2.0, 2 );

    m_allCmdsHandle = loadToSeqAllCommands ( );

    m_force3VCmdHandle = loadToSeqVforce3V ( );

    m_force4VCmdHandle = loadToSeqVforce4V ( );

    displaySeqMemory ( );

    runTest1 ( );

    if ( keCalDiagFail == checkAllSeqCommandsLoaded ( ) ) {
	testPassed = false;
	cout << "All int test failed " << endl;
    }

    if (  -1 == m_allCmdsHandle || -1 == m_force3VCmdHandle
	  || -1 == m_force4VCmdHandle ) {
	testPassed = false;
    }

    if ( keCalDiagFail == checkBadInstructionLoad ( ) ) {
	testPassed = false;
    }

    force1VandCheckLevel ( );

    runTest1 ( );

    return testPassed ? keCalDiagPass : keCalDiagFail;
}

/**************************************************************
 *
 *
 */
bool CSCDpsSeqTest::checkBadInstructionLoad ( )
{
    bool testPassed = false;

    dps16::SeqCommands seqCmds;
    seqCmds[ "ABC" ] = 1;

    int cmdHandle = loadSeqCommands ( seqCmds );

    return testPassed = (-1 == cmdHandle) ;
}

/**************************************************************
 *
 *
 */
int CSCDpsSeqTest::loadToSeqAllCommands ( )
{
    dps16::SeqCommands seqCmds;

    seqCmds[ TurnOff ];
    seqCmds[ TurnOn ];

    seqCmds[ TurnOn ];
    seqCmds[ Halt ];

    seqCmds[ VRange ] = 6.0;
    seqCmds[ VForce ] = 3.0;

    seqCmds[ VForce ] = 3.0;
    seqCmds[ Halt ];

    seqCmds[ IRange ]     = 200e-3; // 200 m amp range
    seqCmds[ IRange ]     = 200e-3; // 200 m amp range
    seqCmds[ Halt ];
    
    seqCmds[ ClampRange ] = 2.0;
    seqCmds[ ILimit ]     = 100e-3; // 100 m amp current clamp
    seqCmds[ ILimit ]     = 100e-3; // 100 m amp current clamp
    seqCmds[ Halt ];

    seqCmds[ MeasSrc ]    = dps16::V_MEAS_RCAL_4V;
    seqCmds[ MeasSrc ]    = dps16::V_MEAS_RCAL_4V;
    seqCmds[ Halt ];

    seqCmds[ AdcDelay ] = 20e-6; // 2 usec delay
    seqCmds[ AdcDelay ] = 20e-6; // 2 usec delay
    seqCmds[ Halt ];

    seqCmds[ SampleInterval ] = 10e-6; // 10 uesc sample interval
    seqCmds[ SampleInterval ] = 10e-6; // 10 uesc sample interval
    seqCmds[ Halt ];

    seqCmds[ NumOfSamples ] = 200;
    seqCmds[ NumOfSamples ] = 200;
    seqCmds[ Halt ];

    seqCmds [ TrigSrc ] = 1;
    seqCmds [ TrigSrc ] = 1;
    seqCmds[ Halt ];

    seqCmds [ SendTrigger ];
    seqCmds [ SendTrigger ];
    seqCmds[ Halt ];

    seqCmds[ GoTo ] = 20;
    seqCmds[ GoTo ] = 20;
    seqCmds[ Halt ];

    seqCmds[ Wait ] = 10e-6;
    seqCmds[ Wait ] = 10e-6;
    seqCmds[ Halt ];

    seqCmds[ Measure ]; 
    seqCmds[ Measure ]; 
    seqCmds[ Halt ];

    seqCmds[ IddqM ] = 1;
    seqCmds[ IddqM ] = 1;
    seqCmds[ Halt ];

    seqCmds[ WaitTrigger ];
    seqCmds[ WaitTrigger ];
    seqCmds[ Halt ];

    seqCmds[ Loc ] = 1;

    seqCmds[ Halt ];
    seqCmds[ AdcCtrl ] = 0x10;

    int cmdHandle = loadSeqCommands ( seqCmds );

    return cmdHandle;
}

/**************************************************************
 *
 *
 */
bool CSCDpsSeqTest:: checkAllSeqCommandsLoaded ( )
{
    m_allExpectedSeqInstructions.insert ( m_allExpectedSeqInstructions.begin ( ),
					  &m_allSeqInst[ 0 ], 
					  &m_allSeqInst[ NUM_OF_SEQ_INST ] );

    std::vector<DpsSeqInst> loadedSeqCmds;

    readSeqMemory ( m_allCmdsHandle, loadedSeqCmds );

    bool testPassed = loadedSeqCmds == m_allExpectedSeqInstructions;

    return testPassed;
}

/**************************************************************
 *
 *
 */
int CSCDpsSeqTest::loadToSeqVforce3V ( )
{
    dps16::SeqCommands seqCmds;

    seqCmds[ TurnOn ];

    // what location do we use for measurement
    seqCmds[ Loc ] = 1;

    // set the measurement mode
    // number of samples to take 
    // and what to measure
    seqCmds[ AdcCtrl ]      = 0x10;
    seqCmds[ NumOfSamples ] = 200;
    seqCmds[ MeasSrc ]      = dps16::V_MEAS_4V;

    // force a 3 volt
    seqCmds[ VRange ] = 6.0;
    seqCmds[ VForce ] = 3.0;

    seqCmds[ Wait ] = 20e-3;

    // start a measurement
    seqCmds[ Measure ]; 

    seqCmds[ Wait ] = 20e-3;
    seqCmds[ Halt ];

    int cmdHandle = loadSeqCommands ( seqCmds );

    return cmdHandle;
}

/**************************************************************
 *
 *
 */
int CSCDpsSeqTest::loadToSeqVforce4V ( )
{
    dps16::SeqCommands seqCmds;

    seqCmds[ TurnOn ];
    seqCmds[ VRange ] = 6.0;
    seqCmds[ VForce ] = 4.0;
    seqCmds[ Halt ];

    int cmdHandle = loadSeqCommands ( seqCmds );

    return cmdHandle;
}


/**************************************************************
 *
 *
 */
void CSCDpsSeqTest::measureVoltage ( double vForce,
				     dps16::MeasSource msrSource,
				     std::vector<double>& vMeasured )
{
    csc::UINT32 signalID = signalIdFor ( CSC::Diag::SigAllChannel ); 

    DpsMeasureParameter msrParam;
    initMeasureParameter ( msrParam, msrSource );
    m_DPS16Type->setMeasSource( signalID, msrSource );

    if ( vForce > -1 ) {
	m_DPS16Type->setVForce( signalID, 6.0, 1.0); 
    }

    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot, 20 * 1000);

    getMeasurementFromAdc ( 0xffff, vMeasured, msrParam );
}

/**************************************************************
 *
 *
 */
bool CSCDpsSeqTest::force1VandCheckLevel ( )
{
    std::vector<double> vMeasured;
    measureVoltage ( 1.0, dps16::V_MEAS_4V, vMeasured);
    displayMeasuredVoltage ( vMeasured );

    return true;
}


/**************************************************************
 *
 *
 */
void CSCDpsSeqTest::runTest1 ( )
{

    csc::UINT32 signalID = signalIdFor ( CSC::Diag::SigAllChannel ); 

    DpsMeasureParameter msrParam;
    initMeasureParameter ( msrParam, dps16::V_MEAS_4V );
    doPreMeasurementSetup ( msrParam );

    displayMeasurementSetup ( 0, 0, 16 );
    pause ( );

    m_DPS16Type->execSeqCommand ( signalID, m_force3VCmdHandle );
    m_DPS16Type->waitForSequencer(m_currentSlot);

    std::vector<double> vMeasured;
    m_DPS16Type->readADCDataViaRAM(m_currentSlot, vMeasured);

    cout << std::endl << std::endl;
    cout << "The number of measurements = " << vMeasured.size ( )
	 << " " << vMeasured.size ( ) / 16 << endl;

    displayMeasurementSetup ( 0, 0, 16 );

    pause ( );

    displayMeasuredVoltage ( vMeasured );
    
    msrParam.m_adcCtrl = 0x10;

    getMeasurementFromAdc ( 0xffff, vMeasured, msrParam );

    displayMeasuredVoltage ( vMeasured );

    cout << std::endl << std::endl;
    cout << "The number of measurements = " << vMeasured.size ( )
	 << " " << vMeasured.size ( ) / 16 << endl;

    displayMeasurementSetup ( 0, 0, 16 );

    pause ( );

    return;
}

int CSCDpsSeqTest::loadSeqCommands ( const dps16::SeqCommands& seqCmds )
{
    csc::UINT32 signalID = signalIdFor ( CSC::Diag::SigAllChannel ); 

    int cmdHandle = -1;
    try {
	cmdHandle = m_DPS16Type->loadSeqCommand ( signalID, seqCmds );
    } catch ( CSCException& e ) {
        cerr << e.getMessage( ) << endl;
    }

    return cmdHandle;
}

/**************************************************************
 *
 *
 */
void CSCDpsSeqTest::displayMeasuredVoltage ( const std::vector<double>& vMeasured )
{
    cout << std::endl << std::endl;
    std::ostream_iterator<double> outItor( cout, "\n" );
    std::copy ( vMeasured.begin ( ), vMeasured.begin ( ) + 8, outItor );
}

void CSCDpsSeqTest::displayMeasurementSetupHeader (  )
{
    cout << setw ( 4 ) << "Loc" 
	 << setw( 12 ) << "Meas Source" 
	 << setw ( 12 ) << " Delay " 
	 << setw ( 12 ) << "Sample Interval" 
	 << setw ( 12 ) << "Num Of Samples " << endl;

}

void CSCDpsSeqTest::displayMeasurementSetup ( int location, 
					      int startDpsNum,
					      int endDpsNum )
{
    cout << endl << endl;

    displayMeasurementSetupHeader (  );

    for ( int dpsNum = startDpsNum ; dpsNum < endDpsNum; ++dpsNum ) {

	csc::UINT32 signalID = signalIdFor ( dpsNum ); 

	dps16::MeasSource measSrc;
	m_DPS16Type->getMeasSource ( signalID, measSrc );

	double delay ;
	double sampleInterval;
	csc::UINT32 numOfSamples;

	m_DPS16Type->getMeasParam (signalID, location, delay, 
				   sampleInterval, numOfSamples);
				 
	cout << setw( 4 )  << location
	     << setw( 12 ) << static_cast<int>(measSrc)
	     << setw( 12 ) << delay 
	     << setw( 12 ) << sampleInterval
	     << setw( 12 ) << numOfSamples<< endl;
    }

}

void CSCDpsSeqTest::displaySeqMemory()
{

    displaySeqMemoryForCmdHandle ( m_allCmdsHandle );

    displaySeqMemoryForCmdHandle ( m_force3VCmdHandle );

    displaySeqMemoryForCmdHandle ( m_force4VCmdHandle );
}

void CSCDpsSeqTest::displaySeqMemoryForCmdHandle (int cmdHandle )
{
    std::vector<DpsSeqInst> loadedSeqCmds;
    readSeqMemory ( cmdHandle, loadedSeqCmds );

    std::vector<DpsSeqInst>::iterator itor = loadedSeqCmds.begin ( );
    for ( ; itor != loadedSeqCmds.end ( ); ++itor ) {
	itor->print( );
    }

}

void CSCDpsSeqTest::readSeqMemory ( int cmdHandle, 
				    std::vector<DpsSeqInst>& loadedSeqCmds )
{
    std::vector<std::string> strOpcodeVec;
    std::vector<csc::UINT32> addressVec;
    std::vector<csc::UINT32> opcodeVec;
    std::vector<csc::UINT32> argumentVec;

    csc::UINT32 signalID = signalIdFor ( 0 ); 
    m_DPS16Type->getSeqCommandMem ( signalID, cmdHandle,
				    addressVec, opcodeVec, argumentVec );

    m_DPS16Type->cmdOpcodeToNimonic ( opcodeVec, strOpcodeVec );
     

    std::vector<std::string>::iterator nimonic = strOpcodeVec.begin ( );
    std::vector<csc::UINT32>::iterator adrs    = addressVec.begin ( );
    std::vector<csc::UINT32>::iterator opcode  = opcodeVec.begin ( );
    std::vector<csc::UINT32>::iterator arg     = argumentVec.begin ( );

    for ( ; adrs != addressVec.end ( ); ++adrs, ++nimonic, ++opcode, ++arg ) {
	loadedSeqCmds.push_back ( DpsSeqInst ( *adrs, *nimonic, 
					     *opcode, *arg ) );
    }

}

CSCDpsSeqTest::SeqInst CSCDpsSeqTest::m_allSeqInst[] = {
    {0x1c0000,             "On",       0x81,          0},
    { 0x1c0010,             "On",       0x81,        0x1 },
    { 0x1c0020,             "On",       0x81,    0x80001 },
    { 0x1c0030,     "SetVoltage",       0x86,      0xfff },
    { 0x1c0040,     "SetVoltage",       0x86,    0x80fff },
    { 0x1c0050,         "IRange",       0x83,        0x1 },
    { 0x1c0060,         "IRange",       0x83,    0x80001 },
    { 0x1c0070,      "SetILimit",       0x87,      0x18a },
    { 0x1c0080,      "SetILimit",       0x87,    0x8018a },
    { 0x1c0090,  "MeasureSource",       0x85,        0x5 },
    { 0x1c00a0,  "MeasureSource",       0x85,    0x80005 },
    { 0x1c00b0,    "SetADCDelay",       0x88,        0x2 },
    { 0x1c00c0,    "SetADCDelay",       0x88,    0x80002 },
    { 0x1c00d0,     "SetADCRate",       0x89,        0x1 },
    { 0x1c00e0,     "SetADCRate",       0x89,    0x80001 },
    { 0x1c00f0,    "SetADCCount",       0x8a,       0xc8 },
    { 0x1c0100,    "SetADCCount",       0x8a,    0x800c8 },
    { 0x1c0110,  "SelTrigSource",       0x8b,       0x11 },
    { 0x1c0120,  "SelTrigSource",       0x8b,    0x80011 },
    { 0x1c0130,    "SendTrigger",       0xa6,    0x40000 },
    { 0x1c0140,    "SendTrigger",       0xa6,    0xc0000 },
    { 0x1c0150, "CmdSeqReadPter",       0x8e,       0x50 },
    { 0x1c0160, "CmdSeqReadPter",       0x8e,    0x80050 },
    { 0x1c0170,           "Wait",       0x90,        0xa },
    { 0x1c0180,           "Wait",       0x90,    0x8000a },
    { 0x1c0190,     "ADCConvert",       0x96,      0x410 },
    { 0x1c01a0,     "ADCConvert",       0x96,    0x80410 },
    { 0x1c01b0,    "IddqConvert",       0xa4,        0x1 },
    { 0x1c01c0,    "IddqConvert",       0xa4,    0x80001 },
    { 0x1c01d0, "WaitForTrigger",       0xa5,    0x20000 },
    { 0x1c01e0, "WaitForTrigger",       0xa5,    0xa0000 },
    { 0x1c01f0,           "NoOp",       0xa7,    0x80000 },
};


