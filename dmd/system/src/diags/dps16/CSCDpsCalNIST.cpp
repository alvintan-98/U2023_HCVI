#include <sstream>
#include <string.h>

#include "CSCDpsCalNIST.h"
#include "system/include/diags/common/CSCAbortTestException.h"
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

#include "PhxUtils.h"
#include "DcvPmu.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;

double CSCDpsCalNIST::m_expectedCalRefResistors[ 4 ] = { 3.02, 30.02, 3000.0, 30000.0 };

//##ModelId=4123AAF6023B
CSCDpsCalNIST::CSCDpsCalNIST( const string &configuration,
			      int           slot,
			      CTaskBase*    dcInterface )
    : CSCDpsDiagBaseClass( dcInterface )
{
    init(slot, configuration);

    m_dvm = new CSCHP34401AMeter();
      
    //if the meter is not found the following dmdInit() function will return false.
    if ( m_dvm->dmdInit() == false ) {
	delete m_dvm;
	m_dvm = 0;
	return;
    }
    
    m_calR.insert ( m_calR.begin(), &m_expectedCalRefResistors[0], 
		    &m_expectedCalRefResistors[4] );

    setSampleSize ( );

}// end of CSCDpsCalNIST::CSCDpsCalNIST


//##ModelId=4123AAF60246
CSCDpsCalNIST::~CSCDpsCalNIST()
{
//   m_IManager->detachedInstrumentManager(); 
}


//-------------------------------------------------------------------------------------
// 
//
void CSCDpsCalNIST::createSlotSigName(std::string &name, const std::string &sigName)
{
    std::ostringstream  strStream;
    strStream  << setw  (8) << sigName;
    name = strStream.str ( );
}

//-------------------------------------------------------------------------------------
// 
//
double CSCDpsCalNIST::doDvmMeasureMent ( MeasureFunc measureFunc )
{
    int numOfDvmMeasureCmds = m_sampleSize == 1 ? 5  : 1;

    m_dvm->setReadTimeOut ( ( m_sampleSize / 5 ) * 5000 );

    double measuredValue = 0;
    for ( int i = 0 ; i < numOfDvmMeasureCmds; i ++ ) {
	measuredValue += (m_dvm->*measureFunc) ( );
    }

    measuredValue = measuredValue / numOfDvmMeasureCmds;

    return measuredValue;
}

//-------------------------------------------------------------------------------------
// Read the 3V and Gnd referance voltage using a dvm
//
void CSCDpsCalNIST::calVoltage( DisplayStruct& grndDisplay,
				DisplayStruct& ref3vDisplay,
				CSCDiagControl& control,
				bool& calPassed )
{
    int sleepTime = 1;

    // Connect Cal Bus relay to the external dvm
    m_DPS16Type->turnOnCalRelay(m_currentSlot);
    
    m_dvm->confVoltRng ( tenVolt, m_sampleSize );

    /*    
	  m_DPS16Type->setCalCtrl(m_currentSlot, dps16::Meter_Null );
	  PhxUtils::DmdBus_waitSecDly(m_currentSlot, sleepTime);
	  for ( int i = 0 ; i < 10; i++ ) {
	  m_vRef = m_dvm->measVoltFH();
	  m_strStrm << "The null voltage is " << m_vRef << endl;
	  m_diagDisplayUtil->logOutPut ( m_strStrm );
	  }
    */

    // connect the 3v referance
    m_DPS16Type->setCalCtrl(m_currentSlot, dps16::Cal_Ref );
    PhxUtils::DmdBus_waitSecDly(m_currentSlot, sleepTime);

    m_vRef = doDvmMeasureMent ( &CSCHP34401AMeter::measVoltFH  );

    std::string name;

    createSlotSigName ( name, "3V" );

    if ( keCalDiagFail == displayOneMeasurmentResultOSI ( name , m_vRef,
						     3, m_defChan, U_V, ref3vDisplay) ) {
	calPassed = false;
	m_vRef = 3;
    }

    m_curTestID.incr();

    pause ( );

    m_dvm->confVoltRng ( hundredMiliVolt, m_sampleSize );

    // connect the grnd referance
    m_DPS16Type->setCalCtrl(m_currentSlot,  dps16::Cal_Gnd );
    PhxUtils::DmdBus_waitSecDly(m_currentSlot, sleepTime);

    m_vGnd = doDvmMeasureMent ( &CSCHP34401AMeter::measVoltFH  );

    createSlotSigName ( name, "Grnd" );

    if ( keCalDiagFail ==  displayOneMeasurmentResultOSI ( name, m_vGnd,
						      0, m_defChan, U_V, grndDisplay) ) {
	calPassed = false;
	// m_vGnd = 0;
    }

    m_curTestID.incr();

    pause ( );
}

//-------------------------------------------------------------------------------------
// Read the referance 3, 30, 3K, 30K resistors using a dvm
//
void CSCDpsCalNIST::calResistors ( DisplayStruct& resistorDisplay,
				   CSCDiagControl& control,
				   bool& calPassed)
{

    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    std::string rNames[ ] = { "3 ohm", "30 ohm" , "3 kohm", "30 Kohm" };
    STI_UNITS unit = U_Ohms;
    CalCtrlFunc refResistorCalCtrl[ ] = { dps16::Cal_R1, dps16::Cal_R2, dps16::Cal_R3, dps16::Cal_R4};

    eRrng dvmRmeasSetting[ ] = { tenOhm, fiftyOhm, tenKOhm, hundredKOhm};
    eVrng dvmVmeasSetting[ ] = { hundredMiliVolt, oneVolt, tenVolt};

    int	start_idx = 0;
    int sleepTime = 1;

    // Start to calibrate 3-Ohm and 30-Ohm resistors

   	if (testerType == "PHX")
	{
	int				gpmu_slot;
	double			iReading;
	double			vReading;

    start_idx = 2;

	LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
	int module;
	translator.systemSlot2physicalCageSlot(m_currentSlot, module);
	gpmu_slot = translator.physicalCageSlot2systemSlot(module, 30);
	g_pmu->init(gpmu_slot);

    // Start with current source reading. Use DMM to get accurate current source output
	// Close relays K2, K4, K27 
	PhxUtils::controlDvmMIRelay(gpmu_slot, true);
	PhxUtils::controlK1Relay(gpmu_slot, true);

	m_dvm->confIRng( hundredMiliAmp, m_sampleSize);

	// Force 20 mA (DPS16 cal switch on-resistance prevents use of 100 mA)
	g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.02, 0.1,  DcvPmu::ForceCurrent);
	// Close K17
	g_pmu->close_relay_cal_bus(gpmu_slot, 1);
	// Open K47, K5 that are closed under close_relay_cal_bus()
	PhxUtils::controlK47K5Rlay(gpmu_slot, false);
    PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.001 ); // 1 milli seconds

	// Activate DAC value for the force
	g_pmu->gate_on(gpmu_slot, 1);
    PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.001 ); // 1 milli seconds

	m_dvm->readMeter(iReading);

	g_pmu->gate_off(gpmu_slot, 1);
    PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.001 ); // 1 milli seconds

	// Open K17
	g_pmu->open_relay_cal_bus(gpmu_slot, 1);
	// Open relays K2, K4, K27 
	PhxUtils::controlDvmMIRelay(gpmu_slot, false);
    PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.001 ); // 1 milli seconds

    // Use DMM meter to measure the voltage drop of the cal resistor. 
    // Connect Cal Bus relay to the external dvm
    m_DPS16Type->turnOnCalRelay(m_currentSlot);

	// Open all the DVM related relays that are closed in the previous statement
    PhxUtils::controlDVMRelays(gpmu_slot, false);
	// Close relays K27, K41 and K44
	PhxUtils::controlDvmMVRelay(gpmu_slot, true);

    for ( int r = 0; r < 2; r++ )
	{
		// Connect the target resistor
		m_DPS16Type->setCalCtrl( m_currentSlot,
												refResistorCalCtrl[ r ] );
		PhxUtils::DmdBus_waitSecDly(m_currentSlot, sleepTime);

		g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.02, 0.1,  DcvPmu::ForceCurrent);
		// Close K17
		g_pmu->close_relay_cal_bus(gpmu_slot, 1);
	    // Open K47, K5
		PhxUtils::controlK47K5Rlay(gpmu_slot, false);
    	PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.001 ); // 1 milli seconds

		g_pmu->gate_on(gpmu_slot, 1);
    	PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.001 ); // 1 milli seconds

		m_dvm->confVoltRng(dvmVmeasSetting[r], 1);
		m_dvm->setInputImpedance(10.0e+9);
    	PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.001 ); // 1 milli seconds

		m_dvm->readMeter(vReading);

		g_pmu->gate_off(gpmu_slot, 1);
    	PhxUtils::DmdBus_waitSecDly(m_currentSlot, 0.001 ); // 1 milli seconds

		g_pmu->open_relay_cal_bus(gpmu_slot, 1);
	    m_calR[ r ] = vReading / iReading;

		std::string name;
		createSlotSigName ( name, rNames[ r ] );
		if ( keCalDiagFail == displayOneMeasurmentResultOSI ( name, m_calR[ r ],
							 m_expectedCalRefResistors[ r ],
							 m_defChan, unit, resistorDisplay) ) {
	    	calPassed = false;
	    	m_calR[ r ] = m_expectedCalRefResistors[ r ];
		}

    	m_curTestID.incr();
	}

    m_DPS16Type->turnOffCalRelay(m_currentSlot);
	g_pmu->init(gpmu_slot);

	} // end of PHX

	// Calibrate 3K Ohm and 30K Ohm resistors
    // Connect Cal Bus relay to the external dvm
    m_DPS16Type->turnOnCalRelay(m_currentSlot);

    int numOfCalResistors = 4;
    for ( int r = start_idx; r < numOfCalResistors; r++ ) {

	// connect the resistor to be measured to the cal bus
	m_DPS16Type->setCalCtrl( m_currentSlot,  refResistorCalCtrl[ r ] );
	PhxUtils::DmdBus_waitSecDly(m_currentSlot, sleepTime);

	// set the dvm to read the appropriate resistors 
	m_dvm->confResRng( dvmRmeasSetting[ r ], m_sampleSize);

	m_calR[ r ] = doDvmMeasureMent ( &CSCHP34401AMeter::measRes );

	std::string name;

	createSlotSigName ( name, rNames[ r ] );

	if ( keCalDiagFail == displayOneMeasurmentResultOSI ( name, m_calR[ r ],
							 m_expectedCalRefResistors[ r ],
							 m_defChan, unit, resistorDisplay) ) {
	    calPassed = false;
	    m_calR[ r ] = m_expectedCalRefResistors[ r ];
	}

    m_curTestID.incr();

	pause();
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsCalNIST::cleanup ( )
{
    // SPR 133569:  Don't set local mode.  It messes up subsequent (non-DPS)
    // diags.
    // m_dvm->setLocMode ( );
	// 
    // delete m_dvm ;
    // 	m_dvm = 0;

    clearCalRelays ( );
}

/**************************************************************
 *
 *
 */
void CSCDpsCalNIST::initForAtestRun ( DisplayStruct& grndDisplay,
				      DisplayStruct& ref3vDisplay,
				      DisplayStruct& resistorDisplay,
				      CSCDiagControl& Control )
{

    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );

    initDisplayParam ( grndDisplay, Control, 0, 100e-6 );

    initDisplayParam ( ref3vDisplay,  Control, 0.1, 0 );

    initDisplayParam ( resistorDisplay,  Control, 0.02, 0 );
}

/**************************************************************
 *
 *
 */
//##ModelId=4123AAF6024F
CSC::Diag::teDiagResult CSCDpsCalNIST::runTest( )
{
    bool calPassed = true;

    // make sure there is a dvm attached
    if ( 0 == m_dvm ) {
	m_strStrm << endl
		  <<" An external HP digital multi meter was not found." << endl
		  << " You need to connect an HP digital multi meter"
		  << " to the calibration bus." << endl <<endl;
	m_diagDisplayUtil->logFailOutPut( m_currentSlot, m_defChan, m_curTestID.get(), 
                                      getTestName(), m_strStrm );
	return keCalDiagFail;
    }
#if 0
    m_strStrm << endl << endl
	      << "-------------------------------------------------------------------" << endl
	      << "  Measuring The Referance Voltages and Resistors for Slot " << m_currentSlot << endl
	      << "-------------------------------------------------------------------" << endl
	      << endl;

    try {

	m_diagDisplayUtil->logOutPut ( m_strStrm );
#endif
    try {
	DisplayStruct grndDisplay;

	DisplayStruct ref3vDisplay;

	DisplayStruct resistorDisplay;

	CSCDiagControl Control;

	initForAtestRun ( grndDisplay, ref3vDisplay, 
			  resistorDisplay, Control );

    m_curTestID.set( 0 );
	calVoltage ( grndDisplay, ref3vDisplay, Control, calPassed );

    m_curTestID.set( 1000000 );
	calResistors ( resistorDisplay, Control, calPassed );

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

//##ModelId=4123AAF6025A
void CSCDpsCalNIST::loadCalValToEEPROM(csc::UINT32 slot)
{
    if ( 0 == m_dvm ) return;

    m_strStrm << endl << endl
	 << "-----------------------------------------------------------------" << endl
	 << "  Saving the Measured Referance Voltages and Resistors for Slot " << m_currentSlot << endl
	 << "-----------------------------------------------------------------" << endl
	 << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );


    CSCDps16CalContainer calContainer( m_currentSlot );
    calContainer.setNistVref ( m_vRef, m_vGnd );
    calContainer.setNistRref ( m_calR[ 0 ], m_calR[ 1 ], m_calR [ 2 ], m_calR[ 3 ] );

    calContainer.setNistCalDate ( 1 );

    calContainer.writeNistCal ( );
}

void CSCDpsCalNIST::setSampleSize( )
{
    m_testParams->getTestParam( "SAMPLE_SIZE", m_sampleSize, 5 );
}
