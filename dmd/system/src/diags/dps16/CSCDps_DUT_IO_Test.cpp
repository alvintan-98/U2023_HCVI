#include <functional>

#include <string>
#include <sstream>
#include "CSCDps_DUT_IO_Test.h"
#include "PhxUtils.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC;
using namespace CSC::Diag::Dps16;

CSCDpsDutIoTest::CSCDpsDutIoTest( const string &configuration,
                                          int slot,
                                          CTaskBase* dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
    init(slot, configuration);
}


CSCDpsDutIoTest::~CSCDpsDutIoTest()
{
}

/**************************************************************
 *
 *
 */
void CSCDpsDutIoTest::initDisplayParam ( DisplayStruct& display,
                                         CSCDiagControl& control )
{
   //NOTE: in CSCDpsDiagBaseClass
    CSCDpsDiagBaseClass::initDisplayParam ( display,
                                            control,
                                            0.001,     //Accuracy
                                            3.0e-3 );  //Tolerance
}

/**************************************************************
 *
 *
 */
void CSCDpsDutIoTest::cleanup ( )
{
   csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

   initializeDiag( signalID_AllElements, m_currentSlot);

   m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
void CSCDpsDutIoTest::initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
                                        DisplayStruct& display,
                                        CSCDiagControl& control)
{

   CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );

   initDisplayParam ( display, control );
}


/**************************************************************
 *
 *
 */
void CSCDpsDutIoTest::setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam )
{
    initMeasureParameter ( dpsMsrParam, dps16::I_MEAS );

    m_filterTime = dps16::SlowFilterTime;
}

/**************************************************************
 *
 *
 */

double CSCDpsDutIoTest::measureCurrent ( int dpsNum,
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

   if ( m_testParams->isParamSet ( CSC::Diag::Dps16::strVerbose ) )
   {
      m_strStrm << "\t measured " << iMeasured[ dpsNum ] << "A";

      if ( m_maxMeasuredValue.size ( ) > 0 )
      {
         m_strStrm << " Max current " << m_maxMeasuredValue[ dpsNum ]
                   << "  Min current " << m_minMeasuredValue[ dpsNum ]
                   << " spread " << m_maxMeasuredValue[ dpsNum ] - m_minMeasuredValue[ dpsNum ];
      }

      m_strStrm  << endl ;
      m_diagDisplayUtil->logOutPut ( m_strStrm );
   }

   return ( iMeasured[ dpsNum ] );
}


static const int DEBUG_DUT_IO = 0;
static const int localTestID[] = { 0, 1000000, 2000000, 3000000 };

/**************************************************************
 *
 *
 */
//##ModelId=4123BA240275
CSC::Diag::teDiagResult  CSCDpsDutIoTest::runTest( )
{
   teDiagResult testStatus = keCalDiagPass;
   DpsMeasureParameter dpsMsrParam;
//   DpsMeasureParameter dpsVoltMsrParam;
   DisplayStruct displayStruct;
   CSCDiagControl control;
   bool continueTest = true;

   setupMeasurementParmameters ( dpsMsrParam ) ;

   initForAtestRun ( dpsMsrParam, displayStruct, control );

//   dpsVoltMsrParam = dpsMsrParam;

//   dpsVoltMsrParam.m_adcCtrl = 0x410 | dpsMsrParam.m_templateLoc;
//   dpsVoltMsrParam.m_measSource = dps16::V_MEAS_4V;

   DCV::GenericDlog     *m_dlog = new DCV::GenericDlog();

   csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

   m_DPS16CardImp->disConnectOutPut(signalID_AllElements);
   m_DPS16CardImp->disConnectIddqFet ( signalID_AllElements, false );

   for ( int i = 0; continueTest && i < numOfDpsToTest ( ) ; ++i )
   {
      m_curTestID.set( localTestID[0] );

      int dpsNum = dpsToTest ( i );

      csc::UINT32 signalID = signalIdFor ( dpsNum );

    if(PhxUtils::isPhoenixSystem())
    {
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(m_currentSlot, module);
      vector<std::string> fbNameList = {"LTXC_PHX_FINGER_VISDPS", "LTXC_FB_VIS16_DPS16"};
      if (LTXC::DCVAPI::DiagSupportAPI::rightFingerBoard(PhxUtils::getMainStreet(module),
            m_currentSlot, fbNameList) == false)
      {
        m_dlog->DLogFailMessage(m_currentSlot, 0, 0, "Finger board does not match what the test expects",
          " LTXC_PHX_FINGER_VISDPS or LTXC_FB_VIS16_DPS16 PN 974-1392");
        return testStatus;
      }
    }
      //The alternate channel is used in the IDDQ_FET_SW pin testing
      //if even pin, alt signalID = dpsNum + 1, else dpsNum - 1
      csc::UINT32 altSignalID = ((dpsNum & 1) == 0) ?  dpsNum + 1 : dpsNum - 1;

      initializeDiag( signalID, m_currentSlot);
      initializeDiag( altSignalID, m_currentSlot);

      m_DPS16CardImp->disConnectIddqFet ( signalID, false );
      m_DPS16CardImp->disConnectIddqFet ( altSignalID, false );

      if (DEBUG_DUT_IO)
         cout << "Testing DPS channel " << dpsNum << endl;

      //The original intent of these diags was to separately test
      //the HF, HS, and LS connections of the DPS16.  This plan
      //counted on the HF and HS/LS having separate control lines
      //but that is not the case for DPS16.

      //Test HF, HS, LS, and Gnd connections
      //IRange 2mA

      double vForce = 0.15;
      double currentExpected = 1.5e-3;
      double limit = 150e-6;
      double currentMeasured;
//      double resistor = m_refResistorForCurRange[ currentRange ];
      char   meas_str[256];

      m_DPS16Type->setVForce(signalID, 6.0, vForce); // range, value
      PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,20 * 1000);

      m_DPS16CardImp->connectOutPut(signalID);

      currentMeasured = measureCurrent ( dpsNum,
                                         dpsMsrParam,
                                         2e-3,
                                         vForce,
                                         100 );


      sprintf(meas_str, "DUT I/O measurement (force %f)",  vForce);
      if (false == m_dlog->DLog( m_curTestID.get() + 10,
                                 meas_str,
                                 currentMeasured,
                                 currentExpected - limit,
                                 currentExpected + limit,
                                 U_A,
                                 "",
                                 DiagSupportLib::GetSlotNumber(),
                                 dpsNum))
      {
         testStatus = keCalDiagFail;
      }

      pause ( );

      //Test IDDQ connection
      //IRange 2mA

      vForce = 0.012;
      currentExpected = -106e-6;

      //SPR 140942
      //The following changes are recommended for the DPS16 Connect check:
      //- change limits on the IDDQ test to -140uA & -72uA
      //- change voltage program value of the VI during the IDDQ test channel to 12mV and
      //  perform a spot calibration prior to connecting the IDDQ switch. This temporary
      //  measurement is subtracted from the final measurement taken after the IDDQ switch
      //  has been turned on.
      //- added wait time after connections.

      //NOTE: The limits are VERY wide here.  Using +/- 10% we had a CPk
      //of around 0.9.  Since this is just a connectivity test for a FET
      //contrl signal the though was that we don't need tight limits.
      double lowLimit = -140e-6;
      double highLimit = -72e-6;

      m_DPS16Type->setVForce( signalID, 6.0, vForce);

      PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,5000);

      //Take temporary measurement
      double currentMeasuredTemp = measureCurrent ( dpsNum,
                                                    dpsMsrParam,
                                                    2e-3,
                                                    vForce,
                                                    100 );

      m_DPS16CardImp->connectIddqFet ( altSignalID, false );

      PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,5000);

      currentMeasured = measureCurrent ( dpsNum,
                                         dpsMsrParam,
                                         2e-3,
                                         vForce,
                                         100 );


      sprintf(meas_str, "DUT I/O IDDQ pin measurement (force %f)",  vForce);
      if (false == m_dlog->DLog( m_curTestID.get() + 100,
                                 meas_str,
                                 currentMeasured - currentMeasuredTemp,
                                 lowLimit,
                                 highLimit,
                                 U_A,
                                 "",
                                 DiagSupportLib::GetSlotNumber(),
                                 dpsNum))
      {
         testStatus = keCalDiagFail;
      }

      pause ( );

      m_DPS16CardImp->disConnectIddqFet ( altSignalID, false );
      m_DPS16CardImp->disConnectOutPut(signalID);

   }  //DPS loop

   cleanup ( );

   return testStatus;
}
