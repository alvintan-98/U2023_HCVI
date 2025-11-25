/*****************************************************************
**                                                              **
**        LTX-Credence 2016                                     **
**        HUT for the HVVI driver                               **
**        This HUT used for both PHX and Xseries testers        **
**        It tests all the functionality of the qtmp driver     **
**                                                              **
*****************************************************************/
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include <dev/UTL_ModelSupport.h>
#include <UTL_ModelInterface.h>

#include <TestProg.hxx>
#include <PatSetup.hxx>
#include <EVO_SyncReference.hxx>
//* TEMP OSPREY VSV
#include "support_lib/include/system/CbitCtrl.h"

#include <unit_test/LtxUtso.h>
#include "QTMPGlobals.h"

using namespace std;
//#include "manager/TesterBusIf.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/phx_qtmp/QTMP_MatrixDefines.h"

using namespace LTXC;

bool DEBUG_FLAG = false;
bool BREAK_FLAG = false;

#define dcout if (DEBUG_FLAG) cout
#define dbreak(a) if (BREAK_FLAG) EV_BreakPoint(a);

#if 0
#define   	DEBUGGING
#define 	SHOW_DATA
#endif

#define   DEFAULTS
#define   CONSTRAINTS
#define   CONNECTIONS
#define   LEVELS
#define   DUT_CONNECTION_PATH
#define   NEGATIVE_TESTS
#define   SET_RISE_TIME_MEASURE_TEST_CH34
#define   SET_RISE_TIME_MEASURE_TEST
#define   SET_FALL_TIME_MEASURE_TEST
#define   SET_PULSE_WIDTH_TIME_DIRECT_PATH
#define   SET_PULSE_WIDTH_TIME_DIRECT_PATH_CH34
#define   SET_DELAY_MEASURE_TEST
#define   SET_DELAY_MEASURE_TEST_CH34
#define   SET_PULSE_WIDTH_TIME_25V_BUFFERED_PATH
#define   SET_PULSE_WIDTH_TIME_100V_BUFFERED_PATH
#define   MEASURE_RISE_FALL_TIME_DIG
#define   MEASURE_RISE_FALL_TIME_DIG_AB
#define   MEASURE_PULSE_WIDTH_TIME_DIG
#define   MEASURE_DELAY_DIG
#define   SET_FREQUENCY_MEASURE_ALL_VARIANTS
#define   SET_FREQUENCY_MEASURE
#define   SET_PERIOD_MEASURE
#define   SET_DUTY_CYCLE
#define   SET_DIGITIZE_MEASURE

double INVALID_MEASURE_VALUE  =  UTL_FAIL_VALUE;
double MIN_TRIGGER_TIME_DELAY =  25.0e-9;
double QTMP_DATA_TOLERANCE    =  1.0e-10;
double patClk = 1.0e-6;
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

  enum SystemTypes {UNKNOWN_SYS = 0, PHX_SYS, XSERIES_SYS};
  enum PhxTypes {UNKNOWN_TYPE = 0, DMDX_TYPE, VTAP_TYPE};
  SystemTypes getSystemType () {

    SystemTypes systemType = UNKNOWN_SYS;
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    if (testerType.empty())                     // No tester type found (when no user_config)
      return systemType;

    if (!testerType.compare("PHX")) {           // PHX tester
      systemType = PHX_SYS;
    } else if (!testerType.compare("Xseries")) { // Xseries tester
      systemType = XSERIES_SYS;
    }
    return systemType;
  }

  PhxTypes getPhxType () {

    PhxTypes phxType = UNKNOWN_TYPE;
    if (getSystemType() == PHX_SYS) {           // PHX tester
      std::string subType = Core::TesterBusIf().getSystemTypeName();
      if (!subType.compare("VTAP"))
	phxType = VTAP_TYPE;
      else
	phxType = DMDX_TYPE;
    }
    return phxType;
  }

  bool isVerbose = false; // for debug verbose mode
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  // close cbits
  void CbitClose(PinML cbits) {
      //* TEMP OSPREY VSV
      CloseCbits(cbits, ECBIT);
  }

  // open cbits
  void CbitOpen(PinML cbits) {
      //* TEMP OSPREY VSV
      OpenCbits(cbits, ECBIT);
  }

  struct RiseFallTestVal
  {
      const char*       tmuPins;
      const char*       tmuTrigPins;
      TMU_TRIGGER_TYPE  trigType;
      int               samples;
      double            triggerDelay;
  };

  struct DelayTestVal
  {
      const char*       tmuPins;
      const char*       tmuTrigPins;
      TMU_TRIGGER_TYPE  trigType;
      int               samples;
      double            triggerDelay;
  };

  struct FreqPeriodTestVal
  {
      const char*       tmuPins;
      const char*       tmuTrigPins;
      TMU_TRIGGER_TYPE  trigType;
      int               samples;
  };

// copy form "in" array to FloatS1D "array" and return it.
  static FloatS1D initFloatSArray( double *in, int size)
  {
    FloatS1D array(size);
    for (int i = 0; i < size; i++)
    {
      array[i] = in[i];
    }
    return array;
  }

}

//  Connections
//       New                          Old
//    QTMPx -> HVVI connections
//  QTMP1A_D-> HVVI1_AltB_HF       QTMP1A-> QFVI5_HF
//  QTMP1B_D-> HVVI5_AltB_HF       QTMP1B-> QFVI6_HF
//  QTMP2A_D-> HVVI2_AltB_HF       QTMP2A-> QFVI7_HF
//  QTMP2B_D-> HVVI6_AltB_HF       QTMP2B-> QFVI8_HF
//  QTMP3A_D-> HVVI3_AltB_HF
//  QTMP3B_D-> HVVI7_AltB_HF
//  QTMP4A_D-> HVVI4_AltB_HF
//  QTMP4B_D-> HVVI8_AltB_HF
//    QTMPx -> DPIN96 connections
//  QTMP1A_A -> DPIN96_CH00
//  QTMP2A_A -> DPIN96_CH03
//  QTMP3A_A -> DPIN96_CH06
//  QTMP4A_A -> DPIN96_CH09
//  QTMP1B_A -> DPIN96_CH01
//  QTMP2B_A -> DPIN96_CH04
//  QTMP3B_A -> DPIN96_CH07
//  QTMP4B_A -> DPIN96_CH10
//  QTMP1Trig_A -> DPIN96_CH02
//  QTMP2Trig_A -> DPIN96_CH05
//  QTMP3Trig_A -> DPIN96_CH08
//  QTMP4Trig_A -> DPIN96_CH11

TEST(Check_Resources)
{
    // run on simulator
    if (!isSim())
      return;

    printf ("\n--- Check Resources ---\n\n");

    LTXC::Core::ResourceManager &tbusRMgr(LTXC::Core::ResourceManager::Reference());
    UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
    int iDescriptorsCount = utlRMgr->GetDescriptorNum();
    std::cout << "Descriptor count is " << iDescriptorsCount << std::endl;
    UTL_RESOURCE_DESCRIPTOR *pRDcr = NULL;
    for(int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex)
    {
      UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
      if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), LTXC::UTL_HWTYPE_QTMU))
      {
        pRDcr = pTmpRDcr;
        break;
      }
    }

    if(pRDcr)
    {
      std::cout << "Resources count is " << pRDcr->GetResourceNum() << std::endl;
      std::cout << "Channels count is " << pRDcr->GetNumChannelsPerBoard() << std::endl;
      std::cout << "First resource is " << pRDcr->GetFirstResource() << std::endl;
      bool failed = false;
      int resNum = pRDcr->GetResourceNum();
      int firstRes = pRDcr->GetFirstResource();
      for(int Res = firstRes; Res < (firstRes + resNum); ++Res)
      {
        bool valid;
        int module = 0;
        int slot = -1;
        int pogoId = -1;
        int relativeId = -1;
        utlRMgr->GetSlotAndChannel(Res, slot, pogoId);
        const char *rsrcName(utlRMgr->GetResourceName(Res));
        Core::Resource tbusRsrc(rsrcName, &valid);
        int hwRsrcNum(tbusRMgr.getResourceId(rsrcName).getMask().first());
        if (hwRsrcNum >= 0)
            relativeId = tbusRMgr.getResourceItem(hwRsrcNum).getInstrRelativeId();
        const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(tbusRsrc.getFirstResourceItem()));
        if (slot     != pinSRec.GetBoardSlot())    valid = false;
        if (pogoId   != pinSRec.GetBoardChannel()) valid = false;
        int iResCount = Phoenix::QTMP_MatrixDefines::PortSize * Phoenix::QTMP_MatrixDefines::ModeSize;
        int instance = utlRMgr->GetInstance(Res);
        int instanceStep = (instance - 1) / iResCount;
        int instanceMeas = (instance - 1) % iResCount + 1;
        int instanceVal = (instanceMeas - 1) % Phoenix::QTMP_MatrixDefines::ModeSize + 1;
        instance = instanceVal + instanceStep * Phoenix::QTMP_MatrixDefines::ModeSize;
        int instanceOrig = utlRMgr->GetInstance(Res);

        std::cout << "  " << std::setw(25) << rsrcName
          << "  Slot: " << std::setw(2) << slot
          << ", Module = " << module
          << ", UTL_PinSRec.PogoId = "<< std::setw(2) << pogoId
          << ", InstrRelativeId = " << std::setw(2) << relativeId
          << ", Instance = " << instance
          << ", Instance original = " << instanceOrig;
        if (!valid)
        {
          failed = true;
          std::cout << " **NotValid";
        }
        std::cout << std::endl;
      }

      if(failed)
      {
        std::cout << "Check Resources is failed." << std::endl;
      }
    }
}

#ifdef  DEFAULTS
// Test the default status values
TEST(Defaults)
{
    cout << endl;
    cout << "********* Test Defaults" << endl;
    SystemTypes systemType = getSystemType();

    PinML sigPins;
    PinML trigPins("groupTmuTrig");

    if (systemType == PHX_SYS) {
      sigPins = "groupTmuAB_dmdx";
    } else { // systemType = XSERIES_SYS
      sigPins = "groupTmuAB_xs";
    }

    TMU.Initialize( sigPins);
//    TMU.Initialize( trigPins);

    CHECK_CLOSE(INVALID_MEASURE_VALUE, TMU.GetInvalidMeasureValue(sigPins), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(0.0, TMU.GetVoh(sigPins), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(0.0, TMU.GetVohHysteresis(sigPins), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(0.0, TMU.GetVol(sigPins), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(0.0, TMU.GetVolHysteresis(sigPins), QTMP_DATA_TOLERANCE);

    CHECK_CLOSE(0.0, TMU.GetVtrig(trigPins), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(0.0, TMU.GetVtrigHysteresis(trigPins), QTMP_DATA_TOLERANCE);

    CHECK_EQUAL(UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(sigPins));
    CHECK_EQUAL(UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(sigPins));
    CHECK_CLOSE(MIN_TRIGGER_TIME_DELAY, TMU.GetTriggerTimeDelay(sigPins), QTMP_DATA_TOLERANCE);
    CHECK_EQUAL(0, TMU.GetTriggerEventDelay(sigPins));

    CHECK_CLOSE(-15.0, TMU.GetRangeMin(sigPins), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(100.0, TMU.GetRangeMax(sigPins), QTMP_DATA_TOLERANCE);
    CHECK_EQUAL(UTL::TMU_DISCONNECTED, TMU.GetConnectPath(sigPins));
    CHECK_EQUAL(UTL::TMU_FILTER_BYPASS, TMU.GetFilterType(sigPins));
    CHECK_CLOSE(0.0, TMU.GetFilterFrequency(sigPins), QTMP_DATA_TOLERANCE);

    CHECK_CLOSE(-15.0, TMU.GetRangeMin(trigPins), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(100.0, TMU.GetRangeMax(trigPins), QTMP_DATA_TOLERANCE);
    CHECK_EQUAL(UTL::TMU_DISCONNECTED, TMU.GetConnectPath(trigPins));
    CHECK_EQUAL(UTL::TMU_FILTER_BYPASS, TMU.GetFilterType(trigPins));
    CHECK_CLOSE(0.0, TMU.GetFilterFrequency(trigPins), QTMP_DATA_TOLERANCE);

    CHECK_CLOSE(1.0, TMU.GetTimeout(), QTMP_DATA_TOLERANCE);
    CHECK_EQUAL( TMU_NON_MUXED, TMU.GetMuxMode(sigPins) );

} // TEST(Defaults)
#endif

#ifdef  CONSTRAINTS
// Test the Constraints routines
TEST(Constraints)
{
    cout << "********* Constraints" << endl;
    SystemTypes systemType = getSystemType();

    PinML pins("pinGroup1");
    FloatS1D fmin, fmax;
    UnsignedS1D minUnsigned, maxUnsigned;

    TMU.GetConstraints (pins, TMU_CONSTR_RANGE_VMAX, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_VOLTAGE);
    CHECK(fmin ==  QTMP_MIN_VOLTAGE);

    TMU.GetConstraints (pins, TMU_CONSTR_RANGE_VMIN, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_VOLTAGE);
    CHECK(fmin ==  QTMP_MIN_VOLTAGE);

    TMU.GetConstraints (pins, TMU_CONSTR_FILTER_FREQUENCY, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_FILTER_FREQ);
    CHECK(fmin ==  QTMP_MIN_FILTER_FREQ);

    TMU.GetConstraints (pins, TMU_CONSTR_MEASURE_SAMPLES, maxUnsigned, minUnsigned);
    CHECK(minUnsigned == 1);
    CHECK(maxUnsigned == QTMP_MAX_SAMPLES);

  if (systemType == PHX_SYS) {
    // DIR_PATH
    TMU.SetRange(pins, 2.5, -2.5);
    TMU.Connect(pins, TMU_DIRECT_TO_DUT);
    TMUConnectPathM1D path = TMU.GetConnectPath(pins);
    CHECK(path == TMU_DIRECT_TO_DUT);
    FloatM fmax_constr, fmin_constr;
    fmax_constr =  QTMP_MAX_DIR_PATH_VOLTAGE;
    fmin_constr =  QTMP_MIN_DIR_PATH_VOLTAGE;

    TMU.GetConstraints (pins, TMU_CONSTR_VOH, fmax, fmin);
//    CHECK(fmax ==  QTMP_MAX_DIR_PATH_VOLTAGE);
//    CHECK(fmin ==  QTMP_MIN_DIR_PATH_VOLTAGE);
    CHECK(fmax ==  fmax_constr);
    CHECK(fmin ==  fmin_constr);

    TMU.GetConstraints (pins, TMU_CONSTR_VOH_HYST, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_DIR_PATH_HYST);
    CHECK(fmin ==  0);

    TMU.GetConstraints (pins, TMU_CONSTR_VOL, fmax, fmin);
    CHECK(fmax ==  2.5);
    CHECK(fmin == -2.5);

    TMU.GetConstraints (pins, TMU_CONSTR_VOL_HYST, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_DIR_PATH_HYST);
    CHECK(fmin ==  0);

    TMU.GetConstraints (pins, TMU_CONSTR_VTRIG, fmax, fmin);
    CHECK(fmax ==  2.5);
    CHECK(fmin == -2.5);

    TMU.GetConstraints (pins, TMU_CONSTR_VTRIG_HYST, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_DIR_PATH_HYST);
    CHECK(fmin ==  0);

    // BUFF_PATH_100V
    TMU.SetRange(pins, 100.0, -15.0);
    TMU.SetFilter(pins, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(pins, TMU_BUFFERED_TO_DUT);

    TMU.GetConstraints (pins, TMU_CONSTR_VOH, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_100V_VOLTAGE);
    CHECK(fmin ==  QTMP_MIN_BUFF_PATH_100V_VOLTAGE);

    TMU.GetConstraints (pins, TMU_CONSTR_VOH_HYST, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_100V_HYST);
    CHECK(fmin ==  0);

    TMU.GetConstraints (pins, TMU_CONSTR_VOL, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_100V_VOLTAGE);
    CHECK(fmin ==  QTMP_MIN_BUFF_PATH_100V_VOLTAGE);

    TMU.GetConstraints (pins, TMU_CONSTR_VOL_HYST, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_100V_HYST);
    CHECK(fmin ==  0);

    TMU.GetConstraints (pins, TMU_CONSTR_VTRIG, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_100V_VOLTAGE);
    CHECK(fmin ==  QTMP_MIN_BUFF_PATH_100V_VOLTAGE);

    TMU.GetConstraints (pins, TMU_CONSTR_VTRIG_HYST, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_100V_HYST);
    CHECK(fmin ==  0);

    // BUFF_PATH_25V
    TMU.SetRange(pins, 25.0, -5.0);
    TMU.Connect(pins, TMU_BUFFERED_TO_DUT);

    TMU.GetConstraints (pins, TMU_CONSTR_VOH, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_25V_VOLTAGE);
    CHECK(fmin ==  QTMP_MIN_BUFF_PATH_25V_VOLTAGE);

    TMU.GetConstraints (pins, TMU_CONSTR_VOH_HYST, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_25V_HYST);
    CHECK(fmin ==  0);

    TMU.GetConstraints (pins, TMU_CONSTR_VOL, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_25V_VOLTAGE);
    CHECK(fmin ==  QTMP_MIN_BUFF_PATH_25V_VOLTAGE);

    TMU.GetConstraints (pins, TMU_CONSTR_VOL_HYST, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_25V_HYST);
    CHECK(fmin ==  0);

    TMU.GetConstraints (pins, TMU_CONSTR_VTRIG, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_25V_VOLTAGE);
    CHECK(fmin ==  QTMP_MIN_BUFF_PATH_25V_VOLTAGE);

    TMU.GetConstraints (pins, TMU_CONSTR_VTRIG_HYST, fmax, fmin);
    CHECK(fmax ==  QTMP_MAX_BUFF_PATH_25V_HYST);
    CHECK(fmin ==  0);

    TMU.Disconnect(pins);
  }

} // TEST(Constraints)
#endif

#ifdef  CONNECTIONS
TEST(Connection)
{
    PinML pins("pinGroup1");
    cout << "********* Test Connection" << endl;
    SystemTypes systemType = getSystemType();

    double max = 2.5, min = -2.5;
    TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_VOLTAGE );
    CHECK_CLOSE( 2.5, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), 1e-10 );
  if (systemType == PHX_SYS) {
    CHECK_CLOSE( -2.5, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), 1e-10 );
  }

} // TEST(Connection)
#endif

#ifdef  LEVELS
TEST(Levels)
{
    PinML pins("tmuA12");
    PinML trigPin("tmuTrig12");
    cout << "********* Test Levels" << endl;

    enum { TMUVLevels = 4, TMUILevels = 7 };
    double voh[ TMUVLevels ] = { 1.0, 1.1, 1.2, 2.0 };
    int vvdx;
    for( int vdx = 0; vdx < TMUVLevels; ++vdx )
    {
      TMU.SetVoh( pins, voh[ vdx ] );
      CHECK_CLOSE( voh[ vdx ], TMU.GetVoh( pins ), 1e-10 );
      TMU.SetVol( pins, -voh[ vdx ] );
      CHECK_CLOSE( -voh[ vdx ], TMU.GetVol( pins ), 1e-10 );

      vvdx = TMUVLevels - 1 - vdx;
      TMU.SetVohVol( pins, voh[ vvdx ], -voh[ vvdx ] );
      CHECK_CLOSE( voh[ vvdx ], TMU.GetVoh( pins ), 1e-10 );
      CHECK_CLOSE( -voh[ vvdx ], TMU.GetVol( pins ), 1e-10 );

      TMU.SetVtrig(trigPin, voh[vdx]);
    }
} // TEST(Levels)
#endif

// Test DUT Connection path verification
#ifdef  DUT_CONNECTION_PATH
TEST(DUT_Connection_path)
{
  SystemTypes systemType = getSystemType();
  if (systemType == PHX_SYS) {
    cout << "********* DUT Connection path" << endl;

    PinML pins("groupTmuA_dmdx");
    PinML pin13AA_24BB("pin13A+pin24B");
    PinML pin_CD("pin12Trig+pin34Trig");
    PinML pin_12Alt_A("pin12AltA");
    PinML pin_34Alt_B("pin34AltB");

    PinML matrixPins("pin12AltA+pin34AltA");

    TMU.Initialize (pins);
    TMU.Initialize (pin13AA_24BB);
    TMU.Initialize (pin_CD);
    TMU.Initialize (pin_12Alt_A);
    TMU.Initialize (pin_34Alt_B);

    PinML  pin_tmp;
    PinML  pin_list[] = { pin13AA_24BB, pin_CD, pin_12Alt_A , pin_34Alt_B};
    TMUConnectPathM1D path;

    for (int i = 0; i < 4; i++) {
      pin_tmp = pin_list[i];

      TMU.SetRange(pin_tmp, 2.5, -2.5);
      // test TMU.Connect(PinML, path)
      TMU.Connect(pin_tmp, TMU_DIRECT_TO_DUT);
      path = TMU.GetConnectPath(pin_tmp);
      CHECK(path == TMU_DIRECT_TO_DUT);

      // test Disconnect
      TMU.Disconnect(pin_tmp);
      path = TMU.GetConnectPath(pin_tmp);
      CHECK(path == UTL::TMU_DISCONNECTED);

      // test TMU.Connect(PinML, path)
      TMU.SetFilter(pin_tmp, TMU_FILTER_LOW_PASS, 100.0e+3);
      TMU.Connect(pin_tmp, TMU_BUFFERED_TO_DUT);
      path = TMU.GetConnectPath(pin_tmp);
      CHECK(path == TMU_BUFFERED_TO_DUT);

      // test Disconnect
      TMU.Disconnect(pin_tmp);
      path = TMU.GetConnectPath(pin_tmp);
      CHECK(path == TMU_DISCONNECTED);
    }

    // Matrix Connection
    MATRIX.Connect(pins);  // Leaf close method
    ConnectStateM1D stateM1D = MATRIX.GetConnectState(pins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    MATRIX.Disconnect(pins, false); // otherwise leaf open.
    stateM1D = MATRIX.GetConnectState(pins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    // Path method
    MATRIX.Connect(pins,   matrixPins, true);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    MATRIX.Disconnect(pins, true); // clean all
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    MATRIX.Connect(pins,   matrixPins, false);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    MATRIX.Disconnect(pins, false); // disconnect the given pin from the MATRIX
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

  // test using single pin
//    int idx = 0;
//    for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++idx) {}
//      PinM pin(*pItr);
    for (int idx = 0; idx < pins.GetNumPins(); ++idx) {
      PinM pin(pins[idx]);

      TMU.SetRange(pin, 2.5, -2.5);
      TMU.Connect(pin, TMU_DIRECT_TO_DUT);
      path = TMU.GetConnectPath(pin);
      CHECK(path == TMU_DIRECT_TO_DUT);

      TMU.Disconnect(pin);
      path = TMU.GetConnectPath(pin);
      CHECK(path == TMU_DISCONNECTED);
    }
  }
} // TEST(DUT_Connection_path)
#endif

#ifdef  NEGATIVE_TESTS
/***************************************************************************
**                                                                        **
** Negative test of routines                                              **
** Test Error message expected from APIs (exception path in routines)     **
** Refer to section Unit Test support in                                  **
** http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf  **
** to generate TmuQtmpEUT.err gold file                                   **
**   setenv LTX_UT_ERROR_HANDLER Learn                                    **
**   TmuQtmpEUT.ut                                                        **
**   unsetenv LTX_UT_ERROR_HANDLER                                        **
**                                                                        **
****************************************************************************/
TEST(NegativeTests)
{
    // run on simulator only
    if (!isSim())
      return;

    printf ("********* NegativeTests \n");

    PinML pins("pinGroup1");

// Connection
    TMU.SetRange( pins, 0.5, -0.5, TMU_MEASURE_CURRENT );
    TMU.GetRangeMax( pins, TMU_MEASURE_CURRENT );
    TMU.GetRangeMin( pins, TMU_MEASURE_CURRENT );

// Trigger
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_SYNCREF );
    PinML trig_pins;
    TMU.SetTrigger(pins, trig_pins, TMU_TRIGGER_ON_PIN);

// Levels
    TMU.SetIohIol( pins, 0.2, -0.2 );
    TMU.GetIoh( pins );
    TMU.GetIol( pins );

// Measure
    TMU.SetMeasureMode( pins, TMU_MEASURE_VOLTAGE );
    TMU.SetMeasureMode( pins, TMU_MEASURE_CURRENT );
    TMU.GetMeasureMode( pins );
    TMU.SetPrescaler( pins, 2 );
    TMU.GetPrescaler( pins );


    TMU.SetDelayMeasure( pins, pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH );
    PinML dpins( "tmuA12" );
    PinML refPins( "tmuB12" );
    TMU.SetDelayMeasure( dpins, refPins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH );
    TMU.SetDelayMeasure( dpins, refPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH );
    TMU.SetDelayMeasure( dpins, refPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH );
    TMU.SetDelayMeasure( dpins, refPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW );

    TMU.SetDutyCycleMeasure( pins, 300, TMU_FALLING_EDGE );
    TMU.SetDigitizeMeasure( pins, 300, TMU_FALLING_EDGE, TMU_DIGITIZE_ABSOLUTE );

// Measure Frequency by count
    FloatM1D fResults;
    UnsignedM1D uResults;
    TMU.MeasureFrequencyByCount( pins, 10, 400, fResults, 400 );
    TMU.ReadPulseCount( pins, uResults, 10 );
    TMU.ReadGateTime( pins, fResults, 10 );
    TMU.ReadResolution( pins, fResults, 10 );
    TMU.GetTriggerMode( pins );

} // TEST(NegativeTests)
#endif


#ifdef  SET_RISE_TIME_MEASURE_TEST_CH34
TEST(SetRiseTimeMeasureTest_channel3_4)
{
  SystemTypes systemType = getSystemType();
  if (systemType == PHX_SYS) {
    if (getPhxType() == VTAP_TYPE)
      return;
    cout << "********* Test SetRiseTimeMeasureTest_channel3_4" << endl;

    RiseFallTestVal testVals[] =
    {
      {"tmuA34", "tmuA34",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
      {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
      {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     5, 2.0e-3},
      {"tmuA34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
      {"tmuA34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
      {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
      {"tmuB34", "tmuB34",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
      {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
      {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     5, 2.0e-3},
      {"tmuB34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
      {"tmuB34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
      {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
      {"End"}
    };

    PinML hvviPins("hvviA34+hvviB34");
    PinML digTrigSigs("DigTrigSigs");

    UnitTestSetupObjects setupObjects("MySyncTable_dmdx");
    CHECK(setupObjects.Valid());

    const double vStartLevel = -2.4;
    const double vPeakLevel  =  2.4;
    const double tStep = 0.25e-3;
    const double vStep = 0.025;

    VI.Initialize(digTrigSigs);
    VI.Initialize(hvviPins);
    VI.ForceV  (hvviPins, vStartLevel);
    VI.Connect (hvviPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate (hvviPins, VI_GATE_ON );
    VI.SetBandwidth(hvviPins, 5 kHz);
    VI.SetMeasureIRange(hvviPins, 0.5);
    VI.SetClampsI (hvviPins, 0.005, -0.005 );

    SEQ.DeleteAll();
    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("Ramp");
    double fv = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (fv = vStartLevel; fv < vPeakLevel; fv += vStep)
    {
      VI.ForceV (hvviPins, fv);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
    }
    for (fv = vStartLevel; fv < vPeakLevel; fv += vStep)
    {
      VI.ForceV (hvviPins, fv);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
    }
    SEQ.EndRecording();

    SEQ.BeginRecording ("Ramp7");
    double v = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<7; k++)
    {
      for (v = vStartLevel; v < vPeakLevel; v += vStep)
      {
        VI.ForceV (hvviPins, v);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    SEQ.EndRecording();

    VI.ForceV (hvviPins, vStartLevel);
    TIME.Wait (5 msec);

    TMU.SetTimeout(1.0); // 1 Sec
    PinML tmuA12B12("tmuA34+tmuB34");
    TMU.SetInvalidMeasureValue( tmuA12B12, 2e-8 );
    CHECK_CLOSE( 2e-8, TMU.GetInvalidMeasureValue(tmuA12B12), QTMP_DATA_TOLERANCE);
    TMU.SetInvalidMeasureValue( tmuA12B12, INVALID_MEASURE_VALUE );
    CHECK_CLOSE(INVALID_MEASURE_VALUE, TMU.GetInvalidMeasureValue(tmuA12B12), QTMP_DATA_TOLERANCE);

    TMU.SetRange(tmuA12B12, 2.5, -2.5);
    TMU.SetFilter(tmuA12B12, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(tmuA12B12, TMU_BUFFERED_TO_DUT);
    TMU.SetVoh(tmuA12B12,  0.5, 0.1);
    TMU.SetVol(tmuA12B12, -0.5, 0.1);

    PinML tmuTrigs("tmuTrig34");
    TMU.SetRange(tmuTrigs, 2.5, -2.5);
    TMU.SetFilter(tmuTrigs, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(tmuTrigs, TMU_BUFFERED_TO_DUT);
    TMU.SetVtrig(tmuTrigs, 1.0, 0.1);

    VI.Force(digTrigSigs, VI_FORCE_V, 0.0, 6.0, 0.025, -0.025);
    VI.Connect(digTrigSigs, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(digTrigSigs, VI_GATE_ON);

    SEQ.Stop();
    for (int i=0; strcmp(testVals[i].tmuPins, "End"); i++ )
    {
//      cout << "*****Rise_time_channel3_4 " << i << endl;
      TMU_TRIGGER_TYPE trigType = testVals[i].trigType;
      int samples = testVals[i].samples;
      double trigDelay = testVals[i].triggerDelay;
//      trigDelay = 5.0e-3; // +++

      if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
        continue;

      PinML pins(testVals[i].tmuPins);
      PinML trigPins(testVals[i].tmuTrigPins);
      PinM  syncPin(strcmp(testVals[i].tmuPins, "tmuA34") ? "trigpinB" : "trigpinA");
      StringS syncRef(strcmp(testVals[i].tmuPins, "tmuA34") ? "MySyncRef_B" : "MySyncRef_A");

      if (trigType == TMU_TRIGGER_IMMEDIATE)
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
      else if (trigType == TMU_TRIGGER_ON_PIN)
        TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
      else if (trigType == TMU_TRIGGER_ON_SYNCREF)
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRef);

      TMU.SetTriggerTimeDelay(pins, trigDelay);
      double expected  = 0.01;
      double tolerance = expected * 0.1;

      if (samples > 1)
        TMU.SetRiseTimeMeasure(pins, samples);
      else
        TMU.SetRiseTimeMeasure(pins);
      CHECK_EQUAL(TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pins));

      TMU.Start(pins);
//      TIME.Wait(0.001); // +++

      if (!strcmp(testVals[i].tmuTrigPins, "tmuTrig34"))
      {
        VI.ForceV(digTrigSigs, 2.5);
        TIME.Wait(0.001);
        VI.ForceV(digTrigSigs, 0.0);
      }

      if (trigType == TMU_TRIGGER_ON_SYNCREF)
      {
        SYS.ConnectSyncRef (syncPin, syncRef);
        SYS.GenerateTrigger(syncPin);
      }
      SEQ.SetTimeout(2.0);
      TMUStatusM1D resStatus;
      TMUStatusM1D simStatus(pins.GetNumPins(), TMU_STATUS_BUSY);
      TMU.ReadStatus(pins, resStatus, simStatus);
      CHECK_EQUAL(TMU_STATUS_BUSY, resStatus);
      if (samples > 1) {
        SEQ.Start("Ramp7");
      } else {
        SEQ.Start("Ramp");
      }
      if ( SEQ.Wait() ) {
        SEQ.Stop();
      }

      FloatM1D results;
      FloatM2D resultsM2D;
      FloatM1D simValM1D(pins.GetNumPins(), expected);
      BoolM1D bTimeOut = TMU.Wait(pins);
      CHECK(bTimeOut == false);

      if (samples > 1)
      {
        TMU.ReadMeasureSamples(pins, resultsM2D, simValM1D);
        CHECK_CLOSE(expected, resultsM2D, tolerance);
#ifdef	SHOW_DATA
		cout << "\t #####  expected   = " << expected << endl;
		cout << "\t        resultsM2D = " << resultsM2D << endl;
		cout << "\t        tolerance  = " << tolerance << endl;
#endif
      }
      else
      {
        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE(expected, results, tolerance);
#ifdef	SHOW_DATA
		cout << "\t #####  expected   = " << expected << endl;
		cout << "\t        results    = " << results  << endl;
		cout << "\t        tolerance  = " << tolerance << endl;
#endif
      }

      if (trigType == TMU_TRIGGER_ON_SYNCREF)
        SYS.DisconnectSyncRef (syncPin);

      VI.ForceV (hvviPins, vStartLevel);
    }

    PinML pinsA("tmuA34");
    VI.ForceV (hvviPins, 2.4);
    TIME.Wait(0.1);
    TMUCMPStateM1D result;
    TMUCMPStateM1D SimulatedValues(pinsA.GetNumPins(), TMU_CMP_STATE_HIGH);
    TMU.ReadCompareState(pinsA, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result);
    TMResultM stateRes;
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsA, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }
    VI.ForceV (hvviPins, -1.5);
    TIME.Wait(0.1);
    SimulatedValues = TMU_CMP_STATE_LOW;
    TMU.ReadCompareState(pinsA, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result );
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsA, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }

    VI.ForceV (hvviPins, 2.4);
    TIME.Wait(0.1);
    SimulatedValues = TMU_CMP_STATE_HIGH;
    TMU.ReadCompareState(pinsA, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result);
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsA, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }
    VI.ForceV (hvviPins, -1.5);
    TIME.Wait(0.1);
    SimulatedValues = TMU_CMP_STATE_LOW;
    TMU.ReadCompareState(pinsA, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result );
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsA, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }

    PinML pinsB("tmuB34");
    VI.ForceV (hvviPins, 2.4);
    TIME.Wait(0.1);
    SimulatedValues = TMU_CMP_STATE_HIGH;
    TMU.ReadCompareState(pinsB, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result);
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsB, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }

    VI.ForceV (hvviPins, -1.5);
    TIME.Wait(0.1);
    SimulatedValues = TMU_CMP_STATE_LOW;
    TMU.ReadCompareState(pinsB, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result );
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsB, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }

    VI.ForceV (hvviPins, 2.4);
    TIME.Wait(0.1);
    SimulatedValues = TMU_CMP_STATE_HIGH;
    TMU.ReadCompareState(pinsB, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result);
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsB, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }

    VI.ForceV (hvviPins, -1.5);
    TIME.Wait(0.1);
    SimulatedValues = TMU_CMP_STATE_LOW;
    TMU.ReadCompareState(pinsB, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result );
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsB, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }
//    cout << endl;

    TMU.Disconnect(tmuA12B12);
    TMU.Disconnect(tmuTrigs);
    VI.Gate(hvviPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(digTrigSigs);
    VI.Disconnect(hvviPins);
  }
} // TEST(SetRiseTimeMeasureTest_channel3_4)
#endif

#ifdef  SET_RISE_TIME_MEASURE_TEST
TEST(SetRiseTimeMeasureTest)
{
    if (getSystemType() == PHX_SYS && getPhxType() == VTAP_TYPE)
      return;
    cout << "********* Test SetRiseTimeMeasureTest" << endl;
    SystemTypes systemType = getSystemType();

    RiseFallTestVal testVals_DMDx[] =
    {
        {"tmuA12", "tmuA12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     5, 2.0e-3},
        {"tmuA12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     5, 2.0e-3},
        {"tmuB12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3}
    };

    RiseFallTestVal testVals_XS[] =
    {
        {"tmuA12", "tmuA12",    TMU_TRIGGER_IMMEDIATE,  1, 5.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 5.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     4, 5.0e-3},
        {"tmuA12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 5.0e-3},
        {"tmuA12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 5.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_SYNCREF, 1, 5.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_IMMEDIATE,  1, 5.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 5.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     4, 5.0e-3},
        {"tmuB12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 5.0e-3},
        {"tmuB12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 5.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_SYNCREF, 1, 5.0e-3}
    };

    const int num_testVals_DMDx = sizeof( testVals_DMDx ) / sizeof( testVals_DMDx[ 0 ] );
    const int num_testVals_XS = sizeof( testVals_XS ) / sizeof( testVals_XS[ 0 ] );
    int num_testVals = 0;

    RiseFallTestVal *testVals;

    StringS SyncTable;
    StringS syncRef;
    PinM  syncPin;
    PinML viPins;
    PinML digTrigSigs("DigTrigSigs");
    PinML cbits;

    const double vStartLevel = -2.4;
    const double vPeakLevel  =  2.4;
    const double tStep = 0.25e-3;
    const double vStep = 0.025;

    double expected  = 0.01;
    double tolerance = 0;
    double seqTimeOut = 0;
    double waitTimeOut = 0;
    double vLowLevel = 0;

    if (systemType == PHX_SYS) {
      tolerance = expected * 0.1;
      seqTimeOut = 2.0;
      waitTimeOut = 0.1;
      vLowLevel = -1.5;
      num_testVals = num_testVals_DMDx;
      viPins = "groupHVVI";
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      cbits = "cbit_A12B12";
      tolerance = expected * 0.25;
      seqTimeOut = 1.0;
      waitTimeOut = 0.3;
      vLowLevel = -2.0;
      num_testVals = num_testVals_XS;
      viPins = "groupQfvi";
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects(SyncTable);
    CHECK(setupObjects.Valid());

    VI.Initialize(digTrigSigs);
    VI.Initialize(viPins);

    if (systemType == XSERIES_SYS) {
      VI.SetRailsV(viPins, 4.0, -4.0);
      VI.Wait(viPins);
    }

    VI.ForceV  (viPins, vStartLevel);
    VI.Connect (viPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate (viPins, VI_GATE_ON );
    VI.SetBandwidth(viPins, 10 kHz);

    if (systemType == PHX_SYS) {
      VI.SetMeasureIRange(viPins, 0.5);
      VI.SetClampsI (viPins, 0.005, -0.005 );
    } else { // systemType = XSERIES_SYS
//      VI.ForceV (viPins, vStartLevel);
      VI.SetMeasureIRange(viPins, 5.0);
      VI.SetClampsI (viPins, 0.1, -0.1 );
    }

    SEQ.DeleteAll();
    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("Ramp");
    double fv = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (fv = vStartLevel; fv < vPeakLevel; fv += vStep)
    {
      VI.ForceV (viPins, fv);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
    }
    for (fv = vStartLevel; fv < vPeakLevel; fv += vStep)
    {
      VI.ForceV (viPins, fv);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
    }
    SEQ.EndRecording();

    SEQ.BeginRecording ("Ramp7");
    double v = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<7; k++)
    {
      for (v = vStartLevel; v < vPeakLevel; v += vStep)
      {
        VI.ForceV (viPins, v);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    SEQ.EndRecording();

    VI.ForceV (viPins, vStartLevel);
    TIME.Wait (5 msec);

    TMU.SetTimeout(1.0); // 1 Sec
    PinML tmuA12B12("groupTmu_A12_B12");
    TMU.SetInvalidMeasureValue( tmuA12B12, 2e-8 );
    CHECK_CLOSE( 2e-8, TMU.GetInvalidMeasureValue(tmuA12B12), QTMP_DATA_TOLERANCE);
    TMU.SetInvalidMeasureValue( tmuA12B12, INVALID_MEASURE_VALUE );
    CHECK_CLOSE(INVALID_MEASURE_VALUE, TMU.GetInvalidMeasureValue(tmuA12B12), QTMP_DATA_TOLERANCE);

    TMU.SetRange(tmuA12B12, 2.5, -2.5);
    CHECK_CLOSE(-2.5, TMU.GetRangeMin(tmuA12B12), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE( 2.5, TMU.GetRangeMax(tmuA12B12), QTMP_DATA_TOLERANCE);
    TMU.SetFilter(tmuA12B12, TMU_FILTER_LOW_PASS, 100.0e+3);
    CHECK_EQUAL(TMU_FILTER_LOW_PASS, TMU.GetFilterType(tmuA12B12));
    CHECK_CLOSE(100.0e+3, TMU.GetFilterFrequency(tmuA12B12), QTMP_DATA_TOLERANCE);
    TMU.Connect(tmuA12B12, TMU_BUFFERED_TO_DUT);
    CHECK_EQUAL(TMU_BUFFERED_TO_DUT, TMU.GetConnectPath(tmuA12B12));
    TMU.SetVoh(tmuA12B12,  0.5, 0.1);
    TMU.SetVol(tmuA12B12, -0.5, 0.1);
    CHECK_CLOSE(0.5, TMU.GetVoh(tmuA12B12), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(-0.5, TMU.GetVol(tmuA12B12), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(0.1, TMU.GetVohHysteresis(tmuA12B12), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(0.1, TMU.GetVolHysteresis(tmuA12B12), QTMP_DATA_TOLERANCE);

    PinML tmuTrigs("tmuTrig12");
    TMU.SetRange(tmuTrigs, 2.5, -2.5);
    TMU.SetFilter(tmuTrigs, TMU_FILTER_LOW_PASS, 100.0e+3);

    if (systemType == PHX_SYS) {
      TMU.Connect(tmuTrigs, TMU_BUFFERED_TO_DUT);
    } else { // systemType = XSERIES_SYS
      TMU.Connect(tmuTrigs, TMU_DIRECT_TO_DUT);
    }

    TMU.SetVtrig(tmuTrigs, 1.0, 0.1);
    CHECK_CLOSE(1.0, TMU.GetVtrig(tmuTrigs), QTMP_DATA_TOLERANCE);
    CHECK_CLOSE(0.1, TMU.GetVtrigHysteresis(tmuTrigs), QTMP_DATA_TOLERANCE);

    VI.Force(digTrigSigs, VI_FORCE_V, 0.0, 6.0, 0.025, -0.025);
    VI.Connect(digTrigSigs, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(digTrigSigs, VI_GATE_ON);

    if (systemType == PHX_SYS) {
      SEQ.Stop();
    } else { // systemType = XSERIES_SYS
      CbitClose(cbits);
      TIME.Wait(waitTimeOut);
    }

    for (int i=0; i<num_testVals; i++ )
    {
      if (systemType == PHX_SYS) {
        testVals = testVals_DMDx + i;
      } else { // systemType = XSERIES_SYS
        testVals = testVals_XS + i;
      }
//      cout << "*****Rise time " << i << endl;
      TMU_TRIGGER_TYPE trigType = testVals->trigType;
      int samples = testVals->samples;
      double trigDelay = testVals->triggerDelay;

      if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
        continue;

#ifdef  DEBUGGING
      printf( "\t ==== tmuPins %-10s  : tmuTrigPins %-10s : trigType %2d : samples %2d : trigDelay %9.6f\n",
              testVals->tmuPins, testVals->tmuTrigPins, testVals->trigType, testVals->samples, testVals->triggerDelay );
#endif

      PinML pins(testVals->tmuPins);
      PinML trigPins(testVals->tmuTrigPins);

      if (systemType == PHX_SYS) {
        syncPin = strcmp(testVals->tmuPins, "tmuA12") ? "trigpinB" : "trigpinA";
        syncRef = strcmp(testVals->tmuPins, "tmuA12") ? "MySyncRef_B" : "MySyncRef_A";
      } else { // systemType = XSERIES_SYS
        syncPin = strcmp(testVals->tmuPins, "tmuA12") ? "trigpin" : "trigpinA";
        syncRef = strcmp(testVals->tmuPins, "tmuA12") ? "MySyncRef1" : "MySyncRefA";
      }

      if (trigType == TMU_TRIGGER_IMMEDIATE)
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
      else if (trigType == TMU_TRIGGER_ON_PIN)
        TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
      else if (trigType == TMU_TRIGGER_ON_SYNCREF)
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRef);

      TMU.SetTriggerTimeDelay(pins, trigDelay);
      TMU.SetRiseTimeMeasure(pins, samples);
      CHECK_EQUAL(TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pins));

      TMU.Start(pins);
//      TIME.Wait(0.001);

      if (!strcmp(testVals->tmuTrigPins, "tmuTrig12"))
      {
        VI.ForceV(digTrigSigs, 2.5);
        TIME.Wait(0.001);
        VI.ForceV(digTrigSigs, 0.0);
      }

      if (trigType == TMU_TRIGGER_ON_SYNCREF)
      {
        SYS.ConnectSyncRef (syncPin, syncRef);
        SYS.GenerateTrigger(syncPin);
      }
      SEQ.SetTimeout(seqTimeOut);
      TMUStatusM1D resStatus;
      TMUStatusM1D simStatus(pins.GetNumPins(), TMU_STATUS_BUSY);
      TMU.ReadStatus(pins, resStatus, simStatus);
      CHECK_EQUAL(TMU_STATUS_BUSY, resStatus);

      if (samples > 1) {
        SEQ.Start("Ramp7");
      } else {
        SEQ.Start("Ramp");
      }
      if ( SEQ.Wait() ) {
        SEQ.Stop();
      }

      FloatM1D results;
      FloatM2D resultsM2D;
      FloatM1D simValM1D(pins.GetNumPins(), expected);
      BoolM1D bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      if (samples > 1) {
        TMU.ReadMeasureSamples(pins, resultsM2D, simValM1D);
        CHECK_CLOSE(expected, resultsM2D, tolerance);
#if 0
        cout << "\t #####  expected   = " << expected << endl;
        cout << "\t        resultsM2D = " << resultsM2D << endl;
#endif
      } else {
        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE(expected, results, tolerance);
#if 0
        cout << "\t #####  expected   = " << expected << endl;
        cout << "\t        results    = " << results  << endl;
#endif
      }

      simStatus = TMU_STATUS_IDLE;
      TMU.ReadStatus(pins, resStatus, simStatus);
      CHECK_EQUAL(TMU_STATUS_IDLE, resStatus);

      if (trigType == TMU_TRIGGER_ON_SYNCREF)
        SYS.DisconnectSyncRef (syncPin);

      VI.ForceV (viPins, vStartLevel);
    }

    PinML pinsA("tmuA12");
    VI.ForceV (viPins, 2.4);
    TIME.Wait(waitTimeOut);
    TMUCMPStateM1D result;
    TMUCMPStateM1D SimulatedValues(pinsA.GetNumPins(), TMU_CMP_STATE_HIGH);
    TMU.ReadCompareState(pinsA, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result);
    TMResultM stateRes;
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsA, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }
    VI.ForceV (viPins, vLowLevel);
    TIME.Wait(waitTimeOut);
    SimulatedValues = TMU_CMP_STATE_LOW;
    TMU.ReadCompareState(pinsA, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result );
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsA, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }

    VI.ForceV (viPins, 2.4);
    TIME.Wait(waitTimeOut);
    SimulatedValues = TMU_CMP_STATE_HIGH;
    TMU.ReadCompareState(pinsA, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result);
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsA, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }
    VI.ForceV (viPins, vLowLevel);
    TIME.Wait(waitTimeOut);
    SimulatedValues = TMU_CMP_STATE_LOW;
    TMU.ReadCompareState(pinsA, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result );
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsA, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }

    PinML pinsB("tmuB12");
    VI.ForceV (viPins, 2.4);
    TIME.Wait(waitTimeOut);
    SimulatedValues = TMU_CMP_STATE_HIGH;
    TMU.ReadCompareState(pinsB, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result);
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsB, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }
    VI.ForceV (viPins, vLowLevel);
    TIME.Wait(waitTimeOut);
    SimulatedValues = TMU_CMP_STATE_LOW;
    TMU.ReadCompareState(pinsB, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result );
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsB, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }

    VI.ForceV (viPins, 2.4);
    TIME.Wait(waitTimeOut);
    SimulatedValues = TMU_CMP_STATE_HIGH;
    TMU.ReadCompareState(pinsB, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result);
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsB, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }
    VI.ForceV (viPins, vLowLevel);
    TIME.Wait(waitTimeOut);
    SimulatedValues = TMU_CMP_STATE_LOW;
    TMU.ReadCompareState(pinsB, TMU_CMP_VOLTAGE, result, SimulatedValues);
    CHECK_EQUAL(SimulatedValues, result );
    if( !isSim() )
    {
      TMU.TestCompareState ( pinsB, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
      CHECK_EQUAL(UTL::TM_PASS, stateRes);
    }
//    cout << endl;
    if (systemType == XSERIES_SYS) {
      CbitOpen(cbits);
      TIME.Wait(waitTimeOut);
    }

    TMU.Disconnect(tmuA12B12);
    TMU.Disconnect(tmuTrigs);
    VI.Gate(viPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(digTrigSigs);
    VI.Disconnect(viPins);
} // TEST(SetRiseTimeMeasureTest)
#endif

#ifdef  SET_FALL_TIME_MEASURE_TEST
TEST(SetFallTimeMeasureTest)
{
    if (getSystemType() == PHX_SYS && getPhxType() == VTAP_TYPE)
      return;
    cout << "********* Test SetFallTimeMeasureTest" << endl;
    SystemTypes systemType = getSystemType();

    RiseFallTestVal testVals_DMDx[] =
    {
        {"tmuA12", "tmuA12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     5, 2.0e-3},
        {"tmuA12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     5, 2.0e-3},
        {"tmuB12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3}
    };

    RiseFallTestVal testVals_XS[] =
    {
        {"tmuA12", "tmuA12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     4, 2.0e-3},
        {"tmuA12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     4, 2.0e-3},
        {"tmuB12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3}
    };

    const int num_testVals_DMDx = sizeof( testVals_DMDx ) / sizeof( testVals_DMDx[ 0 ] );
    const int num_testVals_XS = sizeof( testVals_XS ) / sizeof( testVals_XS[ 0 ] );
    int num_testVals = 0;

    RiseFallTestVal *testVals;

    StringS SyncTable;
    StringS syncRef;
    PinM  syncPin;
    PinML viPins;
    PinML digTrigSigs("DigTrigSigs");
    PinML cbits;

    const double tStep = 0.25e-3;
    const double vStep = 0.025;
    double expected  = 0.01;
    double tolerance = 0;
    double seqTimeOut = 0;

    if (systemType == PHX_SYS) {
      tolerance = expected * 0.1;
      seqTimeOut = 2.0;
      num_testVals = num_testVals_DMDx;
      viPins = "groupHVVI";
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      cbits = "cbit_A12B12";
      tolerance = expected * 0.25;
      seqTimeOut = 1.0;
      num_testVals = num_testVals_XS;
      viPins = "groupQfvi";
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects(SyncTable);
    CHECK(setupObjects.Valid());

    VI.Initialize(digTrigSigs);
    VI.Initialize(viPins);

    if (systemType == XSERIES_SYS) {
      VI.SetRailsV(viPins, 4.0, -4.0);
      VI.Wait(viPins);
    }

    VI.ForceV  (viPins, 0 V);
    VI.Connect (viPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate (viPins, VI_GATE_ON );
    VI.SetBandwidth(viPins, 5 kHz);

    if (systemType == PHX_SYS) {
      VI.SetMeasureIRange(viPins, 0.5);
      VI.SetClampsI (viPins, 0.005, -0.005 );
    } else { // systemType = XSERIES_SYS
//      VI.ForceV (viPins, 0.0);
      VI.SetMeasureIRange(viPins, 5.0);
      VI.SetClampsI (viPins, 0.1, -0.1 );
    }

    SEQ.DeleteAll();
    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("Ramp");
    double fv = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (fv = 0.0; fv > -2.5; fv -= vStep)
    {
      VI.ForceV (viPins, fv);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
    }
    for (fv = 0.0; fv > -2.5; fv -= vStep)
    {
      VI.ForceV (viPins, fv);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
    }
    SEQ.EndRecording();

    SEQ.BeginRecording ("Ramp7");
    double v = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<7; k++)
    {
      for (v = 0.0; v > -2.5; v -= vStep)
      {
        VI.ForceV (viPins, v);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    SEQ.EndRecording();

    VI.ForceV (viPins, 0.0);
    TIME.Wait (5 msec);

    TMU.SetTimeout(1.0); // 1 Sec
    PinML tmuA12B12("groupTmu_A12_B12");
    TMU.SetRange(tmuA12B12, 2.5, -2.5);
    TMU.SetFilter(tmuA12B12, TMU_FILTER_LOW_PASS, 100.0e+3);

    if (systemType == PHX_SYS) {
      TMU.Connect(tmuA12B12, TMU_BUFFERED_TO_DUT);
    } else { // systemType = XSERIES_SYS
      TMU.Connect(tmuA12B12, TMU_DIRECT_TO_DUT);
    }

    TMU.SetVoh(tmuA12B12, -1.0, 0.1);
    TMU.SetVol(tmuA12B12, -2.0, 0.1);

    PinML tmuTrigs("tmuTrig12");
    TMU.SetRange(tmuTrigs, 2.5, -2.5);
    TMU.SetFilter(tmuTrigs, TMU_FILTER_LOW_PASS, 100.0e+3);

    if (systemType == PHX_SYS) {
      TMU.Connect(tmuTrigs, TMU_BUFFERED_TO_DUT);
    } else { // systemType = XSERIES_SYS
      TMU.Connect(tmuTrigs, TMU_DIRECT_TO_DUT);
    }
    TMU.SetVtrig(tmuTrigs, 1.0, 0.1);

    VI.Force(digTrigSigs, VI_FORCE_V, 0.0, 6.0, 0.025, -0.025);
    VI.Connect(digTrigSigs, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(digTrigSigs, VI_GATE_ON);

    if (systemType == PHX_SYS) {
      SEQ.Stop();
    } else { // systemType = XSERIES_SYS
      CbitClose(cbits);
      TIME.Wait(0.1);
    }

    for (int i=0; i<num_testVals; i++ )
    {
      if (systemType == PHX_SYS) {
        testVals = testVals_DMDx + i;
      } else { // systemType = XSERIES_SYS
        testVals = testVals_XS + i;
      }
//      cout << "*****Fall time " << i << endl;
      TMU_TRIGGER_TYPE trigType = testVals->trigType;
      int samples = testVals->samples;
      double trigDelay = testVals->triggerDelay;

      if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
        continue;

#ifdef  DEBUGGING
    printf( "\t ==== tmuPins %-10s  : tmuTrigPins %-10s : trigType %2d : samples %2d : trigDelay %9.6f\n",
            testVals->tmuPins, testVals->tmuTrigPins, testVals->trigType, testVals->samples, testVals->triggerDelay );
#endif

      PinML pins(testVals->tmuPins);
      PinML trigPins(testVals->tmuTrigPins);

      if (systemType == PHX_SYS) {
        syncPin = strcmp(testVals->tmuPins, "tmuA12") ? "trigpinB" : "trigpinA";
        syncRef = strcmp(testVals->tmuPins, "tmuA12") ? "MySyncRef_B" : "MySyncRef_A";
      } else { // systemType = XSERIES_SYS
        syncPin = strcmp(testVals->tmuPins, "tmuA12") ? "trigpin" : "trigpinA";
        syncRef = strcmp(testVals->tmuPins, "tmuA12") ? "MySyncRef1" : "MySyncRefA";
      }

      if (trigType == TMU_TRIGGER_IMMEDIATE)
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
      else if (trigType == TMU_TRIGGER_ON_PIN)
        TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
      else if (trigType == TMU_TRIGGER_ON_SYNCREF)
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRef);

      TMU.SetTriggerTimeDelay(pins, trigDelay);

      if (samples > 1) {
        TMU.SetFallTimeMeasure(pins, samples);
      } else {
        TMU.SetFallTimeMeasure(pins);
      }

      CHECK_EQUAL(TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType(pins));

      TMU.Start(pins);
//      TIME.Wait(0.001);

      if (!strcmp(testVals->tmuTrigPins, "tmuTrig12")) {
        VI.ForceV(digTrigSigs, 2.5);
        TIME.Wait(0.001);
        VI.ForceV(digTrigSigs, 0.0);
      }

      if (trigType == TMU_TRIGGER_ON_SYNCREF) {
        SYS.ConnectSyncRef (syncPin, syncRef);
        SYS.GenerateTrigger(syncPin);
      }
      SEQ.SetTimeout(seqTimeOut);
      if (samples > 1) {
        SEQ.Start("Ramp7");
      } else {
        SEQ.Start("Ramp");
      }
      if ( SEQ.Wait() ) {
        SEQ.Stop();
      }

      FloatM1D results;
      FloatM2D resultsM2D;
      FloatM1D simValM1D(pins.GetNumPins(), expected);
      BoolM1D bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      if (samples > 1) {
//        TMU.ReadMeasureSamples(pins, resultsM2D, simValM1D);
//        CHECK_CLOSE(expected, resultsM2D, tolerance);
//        cout << "resultsM2D = " << resultsM2D << endl;

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE(expected, results, tolerance);
#ifdef	SHOW_DATA
		cout << "\t #####  expected   = " << expected << endl;
		cout << "\t        results    = " << results    << endl;
		cout << "\t        tolerance  = " << tolerance << endl;
#endif

        TMUStatStruct statsSimulated;
        statsSimulated.Resize(pins.GetNumPins());

        statsSimulated.Min = expected;
        statsSimulated.Max = expected;
        statsSimulated.StandDev = 0;

        TMUStatStruct stats;
        TMU.ReadMeasureStats(pins, stats, statsSimulated);
        CHECK_CLOSE( expected, stats.Min, tolerance );
        CHECK_CLOSE( expected, stats.Max, tolerance );
        CHECK_CLOSE( 0, stats.StandDev, tolerance );
//        cout << "Min      = " << stats.Min << endl;
//        cout << "Max      = " << stats.Max << endl;
//        cout << "StandDev = " << stats.StandDev << endl;
//        cout << endl;
      } else {
        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE(expected, results, tolerance);
#ifdef	SHOW_DATA
		cout << "\t #####  expected   = " << expected << endl;
		cout << "\t        results    = " << results  << endl;
		cout << "\t        tolerance  = " << tolerance << endl;
#endif
      }

      if (trigType == TMU_TRIGGER_ON_SYNCREF)
        SYS.DisconnectSyncRef (syncPin);

      VI.ForceV (viPins, 0 V);
    }
//    cout << endl;

    if (systemType == XSERIES_SYS) {
      CbitOpen(cbits);
      TIME.Wait(0.1);
    }

    TMU.Disconnect(tmuA12B12);
    TMU.Disconnect(tmuTrigs);
    VI.Gate(viPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(digTrigSigs);
    VI.Disconnect(viPins);
} // TEST(SetFallTimeMeasureTest)
#endif

#ifdef  SET_PULSE_WIDTH_TIME_DIRECT_PATH
TEST(SetPulseWidthTimeMeasureTest_DirectPath)
{
    if (getSystemType() == PHX_SYS && getPhxType() == VTAP_TYPE)
      return;
    cout << "********* Test SetPulseWidthTimeMeasureTest_DirectPath" << endl;
    SystemTypes systemType = getSystemType();

    RiseFallTestVal testVals_DMDx[] =
    {
        {"tmuA12", "tmuA12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuA12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuB12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3}
    };

    RiseFallTestVal testVals_XS[] =
    {
        {"tmuA12", "tmuA12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuA12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuB12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3}
    };

    const int num_testVals_DMDx = sizeof( testVals_DMDx ) / sizeof( testVals_DMDx[ 0 ] );
    const int num_testVals_XS = sizeof( testVals_XS ) / sizeof( testVals_XS[ 0 ] );
    int num_testVals = 0;

    RiseFallTestVal *testVals;

    StringS SyncTable;
    StringS syncRef;
    PinM  syncPin;
    PinML viPins;
    PinML digTrigSigs("DigTrigSigs");
    PinML cbits;

    double vStartLevel = 0.0;
    double vPeakLevel  = 0.0;
    double tolerance_factor = 0.0;
    double seqTimeOut = 0.0;

    const double vStep = 0.1;
    const double tStep = 0.25e-3;
    const double tPeak = 10.0e-3;

    double vol  = 0.0;
    double voh  = 0.0;

    const double vhyst = 0.1;
    const double vtrig = 1.0;

    if (systemType == PHX_SYS) {
      vStartLevel = -2.4;
      vPeakLevel  = 2.4;
      vol  = -0.8;
      voh  =  0.8;
      tolerance_factor = 0.1;
      seqTimeOut = 2.0;
      num_testVals = num_testVals_DMDx;
      viPins = "groupHVVI";
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      cbits = "cbit_A12B12";
      vStartLevel = -3.4;
      vPeakLevel  = 3.4;
      vol  = 0.0;
      voh  = 1.6;
      tolerance_factor = 0.6;
      seqTimeOut = 1.0;
      num_testVals = num_testVals_XS;
      viPins = "groupQfvi";
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects(SyncTable);
    CHECK(setupObjects.Valid());

    double tRise = (vPeakLevel - vStartLevel) * tStep / vStep;

    double tRiseLow  = (vol - vStartLevel) * tStep / vStep;
    double tRiseHigh = (voh - vStartLevel) * tStep / vStep;
    double tFallHigh = tRise + tPeak + (vPeakLevel - voh) * tStep / vStep;
    double tFallLow  = tRise + tPeak + (vPeakLevel - vol) * tStep / vStep;

    if (systemType == PHX_SYS) {
      DIGITAL.Initialize(digTrigSigs);
    } else { // systemType = XSERIES_SYS
      VI.Initialize(digTrigSigs);
    }

    VI.Initialize(viPins);

    if (systemType == XSERIES_SYS) {
      VI.SetRailsV(viPins, 10.0, -10.0);
      VI.Wait(viPins);
    }

    VI.ForceV  (viPins, vStartLevel);
    VI.Connect (viPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate (viPins, VI_GATE_ON );
    VI.SetBandwidth(viPins, 5 kHz);
    VI.ForceV (viPins, vStartLevel);

    if (systemType == PHX_SYS) {
      VI.SetMeasureIRange(viPins, 0.5);
      VI.SetClampsI (viPins, 0.005, -0.005 );
    } else { // systemType = XSERIES_SYS
      VI.SetMeasureIRange(viPins, 5.0);
      VI.SetClampsI (viPins, 0.1, -0.1 );
    }

    SEQ.DeleteAll();
    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("Trapezium");
    double fv = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<2; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      SEQ.QueueDelay("StepDelay", tPeak);
      VI.ForceV (viPins, vPeakLevel);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    SEQ.EndRecording();

    SEQ.BeginRecording ("Trapezium10");
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<10; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      SEQ.QueueDelay("StepDelay", tPeak);
      VI.ForceV (viPins, vPeakLevel);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    SEQ.EndRecording();

    VI.ForceV (viPins, vStartLevel);
    TIME.Wait (5 msec);

    enum { edgeTypeSize = 2, compLevelSize = 2};
    TMU_EDGE_TYPE edgeType[edgeTypeSize] = {TMU_RISING_EDGE, TMU_FALLING_EDGE};
    TMU_COMPARATOR compLevels[compLevelSize] = { TMU_CMP_LOW, TMU_CMP_HIGH };

    TMU.SetTimeout(1.0); // 1 Sec
    PinML tmuA12B12("groupTmu_A12_B12");
    TMU.SetRange(tmuA12B12, 2.5, -2.5);
    TMU.SetFilter(tmuA12B12, TMU_FILTER_LOW_PASS, 100.0e+3);

    if (systemType == PHX_SYS) {
      TMU.Connect(tmuA12B12, TMU_BUFFERED_TO_DUT);
    } else { // systemType = XSERIES_SYS
      TMU.Connect(tmuA12B12, TMU_DIRECT_TO_DUT);
    }

    TMU.SetVoh(tmuA12B12, voh, vhyst);
    TMU.SetVol(tmuA12B12, vol, vhyst);

    PinML tmuTrigs("tmuTrig12");
    TMU.SetRange(tmuTrigs, 2.5, -2.5);

    if (systemType == PHX_SYS) {
      TMU.SetFilter(tmuTrigs, TMU_FILTER_BYPASS, 0.0);
    } else { // systemType = XSERIES_SYS
      TMU.SetFilter(tmuTrigs, TMU_FILTER_LOW_PASS, 100.0e+3);
    }

    TMU.Connect(tmuTrigs, TMU_DIRECT_TO_DUT);
    TMU.SetVtrig(tmuTrigs, vtrig, vhyst);

    if (systemType == PHX_SYS) {
      DIGITAL.Connect(digTrigSigs, DIGITAL_DCL_TO_DUT);
      DIGITAL.SetVih(digTrigSigs, 2.5);
      DIGITAL.SetVil(digTrigSigs, 0.0);

      SEQ.Stop();
    } else { // systemType = XSERIES_SYS
      VI.Force(digTrigSigs, VI_FORCE_V, 0.0, 6.0, 0.025, -0.025);
      VI.Connect(digTrigSigs, VI_TO_DUT, VI_MODE_LOCAL);
      VI.Gate(digTrigSigs, VI_GATE_ON);

      CbitClose(cbits);
      TIME.Wait(0.1);
    }

    for (int edgeIdx = 0; edgeIdx < edgeTypeSize; edgeIdx++)
    {
      TMU_EDGE_TYPE startEdge = edgeType[edgeIdx];
      TMU_EDGE_TYPE trigEdge = (startEdge == TMU_RISING_EDGE) ? TMU_FALLING_EDGE : TMU_RISING_EDGE;
      for (int startLevelIdx = 0; startLevelIdx < compLevelSize; startLevelIdx++)
      {
        TMU_COMPARATOR startLevel = compLevels[startLevelIdx];
        double tStart = 0;
        if (startEdge == TMU_RISING_EDGE)
          tStart = (startLevel == TMU_CMP_LOW) ? tRiseLow : tRiseHigh;
        else
          tStart = (startLevel == TMU_CMP_LOW) ? tFallLow : tFallHigh;
        for (int stopLevelIdx = 0; stopLevelIdx < compLevelSize; stopLevelIdx++)
        {
          TMU_COMPARATOR stopLevel = compLevels[stopLevelIdx];
          double tStop = 0;
          if (startEdge == TMU_RISING_EDGE)
            tStop = (stopLevel == TMU_CMP_LOW) ? tFallLow : tFallHigh;
          else
            tStop = (stopLevel == TMU_CMP_LOW) ? tRiseLow : tRiseHigh;

#ifdef  DEBUGGING
          cout << "    ";
          cout << " Start Edge  " << ((startEdge  == TMU_RISING_EDGE)  ? "RISE  " : "FALL  ");
          cout << " :  Trig  Edge  " << ((trigEdge   == TMU_FALLING_EDGE) ? "FALL  " : "RISE  ");
          cout << " :  Start Level " << ((startLevel == TMU_CMP_LOW)      ? "LOW   " : "HIGH  ");
          cout << " :  Stop  Level " << ((stopLevel  == TMU_CMP_LOW)      ? "LOW   " : "HIGH  ");
          cout << endl;
#endif

          for (int i=0; i<num_testVals; i++ )
          {
            if (systemType == PHX_SYS) {
              testVals = testVals_DMDx + i;
            } else { // systemType = XSERIES_SYS
              testVals = testVals_XS + i;
            }
//            cout << "*****PulseWidthTime_DirectPath " << i << endl;
            double expected = tStop - tStart;

            TMU_TRIGGER_TYPE trigType = testVals->trigType;
            int samples = testVals->samples;
            double trigDelay = testVals->triggerDelay;

            if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
              continue;

#ifdef  DEBUGGING
            printf( "\t ==== tmuPins %-10s  : tmuTrigPins %-10s : trigType %2d : samples %2d : trigDelay %9.6f\n",
                  testVals->tmuPins, testVals->tmuTrigPins, testVals->trigType, testVals->samples, testVals->triggerDelay );
#endif
            PinML pins(testVals->tmuPins);
            PinML trigPins(testVals->tmuTrigPins);

            if (systemType == PHX_SYS) {
              syncPin = strcmp(testVals->tmuPins, "tmuA12") ? "trigpinB" : "trigpinA";
              syncRef = strcmp(testVals->tmuPins, "tmuA12") ? "MySyncRef_B" : "MySyncRef_A";
            } else { // systemType = XSERIES_SYS
              syncPin = strcmp(testVals->tmuPins, "tmuA12") ? "trigpin" : "trigpinA";
              syncRef = strcmp(testVals->tmuPins, "tmuA12") ? "MySyncRef1" : "MySyncRefA";
            }

            if (trigType == TMU_TRIGGER_IMMEDIATE)
              TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
            else if (trigType == TMU_TRIGGER_ON_PIN)
            {
              if (strcmp(testVals->tmuTrigPins, "tmuTrig12"))
              {
                if (trigEdge == TMU_RISING_EDGE)
                {
                  expected += (tRise * 2 + tPeak);
                  trigDelay = tRise / 4 + tPeak;
                }
                else
                  trigDelay = tRise / 2;
              }
              TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, trigEdge);
              CHECK_EQUAL(trigEdge, TMU.GetTriggerEdge(pins));
            }
            else if (trigType == TMU_TRIGGER_ON_SYNCREF)
            {
              TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRef);
              CHECK_EQUAL(syncRef, TMU.GetTriggerSyncRef(pins));
            }

            CHECK_EQUAL(trigType, TMU.GetTriggerType(pins));

            double tolerance = fabs(expected) * tolerance_factor;

            TMU.SetTriggerTimeDelay(pins, trigDelay);
            CHECK_CLOSE(trigDelay, TMU.GetTriggerTimeDelay(pins), QTMP_DATA_TOLERANCE);

            TMU.SetPulseWidthMeasure(pins, startEdge, startLevel, stopLevel, samples);
            CHECK_EQUAL(TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(samples, TMU.GetMeasureSamples(pins));

            TIME.Wait(0.01);
            TMU.Start(pins);

            if (!strcmp(testVals->tmuTrigPins, "tmuTrig12"))
            {
              if (systemType == PHX_SYS) {
                DIGITAL.SetDriveMode(digTrigSigs, DIGITAL_DRV_MODE_HIGH);
                TIME.Wait(0.005);
                DIGITAL.SetDriveMode(digTrigSigs, DIGITAL_DRV_MODE_LOW);
              } else { // systemType = XSERIES_SYS
                VI.ForceV(digTrigSigs, 2.5);
                TIME.Wait(0.005);
                VI.ForceV(digTrigSigs, 0.0);
              }
            }

            if (trigType == TMU_TRIGGER_ON_SYNCREF)
            {
              SYS.ConnectSyncRef (syncPin, syncRef);
              SYS.GenerateTrigger(syncPin);
            }

            SEQ.SetTimeout(seqTimeOut);
            if (samples > 1)
              SEQ.Start("Trapezium10");
            else
              SEQ.Start("Trapezium");
            if ( SEQ.Wait() )
            {
              SEQ.Stop();
            }

            FloatM1D results;
            FloatM2D resultsM2D;
            FloatM1D simValM1D(pins.GetNumPins(), expected);
            BoolM1D bTimeOut = TMU.Wait(pins);
            CHECK_EQUAL(false, bTimeOut);

            if (samples > 1)
            {
              TMU.ReadMeasureSamples(pins, resultsM2D, simValM1D);
              CHECK_CLOSE(expected, resultsM2D, tolerance);
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        resultsM2D = " << resultsM2D << endl;
				cout << "\t        tolerance  = " << tolerance << endl;
#endif

              TMUStatStruct statsSimulated;
              statsSimulated.Resize(pins.GetNumPins());

              statsSimulated.Min = expected;
              statsSimulated.Max = expected;
              statsSimulated.StandDev = 0;

              TMUStatStruct stats;
              TMU.ReadMeasureStats(pins, stats, statsSimulated);
              CHECK_CLOSE( expected, stats.Min, tolerance );
              CHECK_CLOSE( expected, stats.Max, tolerance );
              CHECK_CLOSE( 0, stats.StandDev, tolerance );
//              cout << "Min      = " << stats.Min << endl;
//              cout << "Max      = " << stats.Max << endl;
//              cout << "StandDev = " << stats.StandDev << endl;
//              cout << endl;
            }
            else
            {
              TMU.ReadMeasureAverage(pins, results, simValM1D);
              CHECK_CLOSE(expected, results, tolerance);
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        results    = " << results  << endl;
				cout << "\t        tolerance  = " << tolerance << endl;
#endif
            }

            if (trigType == TMU_TRIGGER_ON_SYNCREF)
              SYS.DisconnectSyncRef (syncPin);

            VI.ForceV (viPins, vStartLevel);
          }
//            cout << endl;
        }
      }
    }
    if (systemType == XSERIES_SYS) {
      CbitOpen(cbits);
      TIME.Wait(0.1);
    }

    TMU.Disconnect(tmuA12B12);
    TMU.Disconnect(tmuTrigs);

    if (systemType == XSERIES_SYS) {
      VI.SetRailsV(viPins, 10.0, -10.0);
      VI.Wait(viPins);
    }

    VI.Gate(viPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(viPins);
    if (systemType == PHX_SYS) {
      DIGITAL.Disconnect(digTrigSigs, DIGITAL_ALL_PATHS);
    } else { // systemType = XSERIES_SYS
      VI.Disconnect(digTrigSigs);
    }
} // TEST(SetPulseWidthTimeMeasureTest_DirectPath)
#endif

#ifdef  SET_PULSE_WIDTH_TIME_DIRECT_PATH_CH34
TEST(SetPulseWidthTimeMeasureTest_DirectPath_channel3_4)
{
  SystemTypes systemType = getSystemType();
  if (systemType == PHX_SYS) {
    if (getPhxType() == VTAP_TYPE)
      return;
    cout << "********* Test SetPulseWidthTimeMeasureTest_DirectPath_channel3_4" << endl;

    RiseFallTestVal testVals[] =
    {
        {"tmuA34", "tmuA34",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuA34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuB34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"End"}
    };

    PinML hvviPins("hvviA34+hvviB34");
    PinML digTrigSigs("DigTrigSigs");

    const double vStartLevel = -2.4;
    const double vPeakLevel  = 2.4;
    const double vStep = 0.1;
    const double tStep = 0.25e-3;
    const double tPeak = 10.0e-3;

    const double vol  = -0.8;
    const double voh  =  0.8;
    const double vhyst = 0.1;

    const double vtrig = 1.0;

    double tRise = (vPeakLevel - vStartLevel) * tStep / vStep;

    double tRiseLow  = (vol - vStartLevel) * tStep / vStep;
    double tRiseHigh = (voh - vStartLevel) * tStep / vStep;
    double tFallHigh = tRise + tPeak + (vPeakLevel - voh) * tStep / vStep;
    double tFallLow  = tRise + tPeak + (vPeakLevel - vol) * tStep / vStep;

    UnitTestSetupObjects setupObjects("MySyncTable_dmdx");
    CHECK(setupObjects.Valid());

    DIGITAL.Initialize(digTrigSigs);
    VI.Initialize(hvviPins);
    VI.ForceV  (hvviPins, vStartLevel);
    VI.Connect (hvviPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate (hvviPins, VI_GATE_ON );
    VI.SetBandwidth(hvviPins, 5 kHz);
    VI.ForceV (hvviPins, vStartLevel);
    VI.SetMeasureIRange(hvviPins, 0.5);
    VI.SetClampsI (hvviPins, 0.005, -0.005 );

    SEQ.DeleteAll();
    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("Trapezium");
    double fv = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<2; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (hvviPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      SEQ.QueueDelay("StepDelay", tPeak);
      VI.ForceV (hvviPins, vPeakLevel);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (hvviPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    SEQ.EndRecording();

    SEQ.BeginRecording ("Trapezium10");
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<10; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (hvviPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      SEQ.QueueDelay("StepDelay", tPeak);
      VI.ForceV (hvviPins, vPeakLevel);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (hvviPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    SEQ.EndRecording();

    VI.ForceV (hvviPins, vStartLevel);
    TIME.Wait (5 msec);

    enum { edgeTypeSize = 2, compLevelSize = 2};
    TMU_EDGE_TYPE edgeType[edgeTypeSize] = {TMU_RISING_EDGE, TMU_FALLING_EDGE};
    TMU_COMPARATOR compLevels[compLevelSize] = { TMU_CMP_LOW, TMU_CMP_HIGH };

    TMU.SetTimeout(1.0); // 1 Sec
    PinML tmuA12B12("tmuA34+tmuB34");
    TMU.SetRange(tmuA12B12, 2.5, -2.5);
    TMU.SetFilter(tmuA12B12, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(tmuA12B12, TMU_BUFFERED_TO_DUT);
    TMU.SetVoh(tmuA12B12, voh, vhyst);
    TMU.SetVol(tmuA12B12, vol, vhyst);

    PinML tmuTrigs("tmuTrig34");
    TMU.SetRange(tmuTrigs, 2.5, -2.5);
    TMU.SetFilter(tmuTrigs, TMU_FILTER_BYPASS, 0.0);
    TMU.Connect(tmuTrigs, TMU_DIRECT_TO_DUT);
    TMU.SetVtrig(tmuTrigs, vtrig, vhyst);

    DIGITAL.Connect(digTrigSigs, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetVih(digTrigSigs, 2.5);
    DIGITAL.SetVil(digTrigSigs, 0.0);

    SEQ.Stop();
    for (int edgeIdx = 0; edgeIdx < edgeTypeSize; edgeIdx++)
    {
      TMU_EDGE_TYPE startEdge = edgeType[edgeIdx];
      TMU_EDGE_TYPE trigEdge = (startEdge == TMU_RISING_EDGE) ? TMU_FALLING_EDGE : TMU_RISING_EDGE;
      for (int startLevelIdx = 0; startLevelIdx < compLevelSize; startLevelIdx++)
      {
        TMU_COMPARATOR startLevel = compLevels[startLevelIdx];
        double tStart = 0;
        if (startEdge == TMU_RISING_EDGE)
          tStart = (startLevel == TMU_CMP_LOW) ? tRiseLow : tRiseHigh;
        else
          tStart = (startLevel == TMU_CMP_LOW) ? tFallLow : tFallHigh;
        for (int stopLevelIdx = 0; stopLevelIdx < compLevelSize; stopLevelIdx++)
        {
          TMU_COMPARATOR stopLevel = compLevels[stopLevelIdx];
          double tStop = 0;
          if (startEdge == TMU_RISING_EDGE)
            tStop = (stopLevel == TMU_CMP_LOW) ? tFallLow : tFallHigh;
          else
            tStop = (stopLevel == TMU_CMP_LOW) ? tRiseLow : tRiseHigh;

#ifdef  DEBUGGING
          cout << "    ";
          cout << " Start Edge  " << ((startEdge  == TMU_RISING_EDGE)  ? "RISE  " : "FALL  ");
          cout << " :  Trig  Edge  " << ((trigEdge   == TMU_FALLING_EDGE) ? "FALL  " : "RISE  ");
          cout << " :  Start Level " << ((startLevel == TMU_CMP_LOW)      ? "LOW   " : "HIGH  ");
          cout << " :  Stop  Level " << ((stopLevel  == TMU_CMP_LOW)      ? "LOW   " : "HIGH  ");
          cout << endl;
#endif

          for (int i=0; strcmp(testVals[i].tmuPins, "End"); i++ )
          {
//            cout << "*****PulseWidthTime_DirectPath_channel3_4 " << i << endl;
            double expected = tStop - tStart;

            TMU_TRIGGER_TYPE trigType = testVals[i].trigType;
            int samples = testVals[i].samples;
            double trigDelay = testVals[i].triggerDelay;

            if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
              continue;

            PinML pins(testVals[i].tmuPins);
            PinML trigPins(testVals[i].tmuTrigPins);
            PinM  syncPin(strcmp(testVals[i].tmuPins, "tmuA34") ? "trigpinB" : "trigpinA");
            StringS syncRef(strcmp(testVals[i].tmuPins, "tmuA34") ? "MySyncRef_B" : "MySyncRef_A");

            if (trigType == TMU_TRIGGER_IMMEDIATE)
              TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
            else if (trigType == TMU_TRIGGER_ON_PIN)
            {
              if (strcmp(testVals[i].tmuTrigPins, "tmuTrig34"))
              {
                if (trigEdge == TMU_RISING_EDGE)
                {
                  expected += (tRise * 2 + tPeak);
                  trigDelay = tRise / 4 + tPeak;
                }
                else
                  trigDelay = tRise / 2;
              }
              TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, trigEdge);
                CHECK_EQUAL(trigEdge, TMU.GetTriggerEdge(pins));
            }
            else if (trigType == TMU_TRIGGER_ON_SYNCREF)
            {
              TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRef);
                CHECK_EQUAL(syncRef, TMU.GetTriggerSyncRef(pins));
            }

            CHECK_EQUAL(trigType, TMU.GetTriggerType(pins));

            double tolerance = fabs(expected) * 0.1;

            TMU.SetTriggerTimeDelay(pins, trigDelay);
              CHECK_CLOSE(trigDelay, TMU.GetTriggerTimeDelay(pins), QTMP_DATA_TOLERANCE);

              TMU.SetPulseWidthMeasure(pins, startEdge, startLevel, stopLevel, samples);
            CHECK_EQUAL(TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(samples, TMU.GetMeasureSamples(pins));

            TMU.Start(pins);

            if (!strcmp(testVals[i].tmuTrigPins, "tmuTrig34"))
            {
              DIGITAL.SetDriveMode(digTrigSigs, DIGITAL_DRV_MODE_HIGH);
              TIME.Wait(0.005);
              DIGITAL.SetDriveMode(digTrigSigs, DIGITAL_DRV_MODE_LOW);
            }

            if (trigType == TMU_TRIGGER_ON_SYNCREF)
            {
              SYS.ConnectSyncRef (syncPin, syncRef);
              SYS.GenerateTrigger(syncPin);
            }

            SEQ.SetTimeout(2.0);
              if (samples > 1)
              SEQ.Start("Trapezium10");
            else
              SEQ.Start("Trapezium");
          if ( SEQ.Wait() )
          {
            SEQ.Stop();
          }

            FloatM1D results;
            FloatM2D resultsM2D;
            FloatM1D simValM1D(pins.GetNumPins(), expected);
            BoolM1D bTimeOut = TMU.Wait(pins);
            CHECK(bTimeOut == false);

            if (samples > 1)
            {
              TMU.ReadMeasureSamples(pins, resultsM2D, simValM1D);
              CHECK_CLOSE(expected, resultsM2D, tolerance);
//              cout << "expected = " << expected << " resultsM2D = " << resultsM2D << endl;

              TMUStatStruct statsSimulated;
              statsSimulated.Resize(pins.GetNumPins());

              statsSimulated.Min = expected;
              statsSimulated.Max = expected;
              statsSimulated.StandDev = 0;

              TMUStatStruct stats;
              TMU.ReadMeasureStats(pins, stats, statsSimulated);
              CHECK_CLOSE( expected, stats.Min, tolerance );
              CHECK_CLOSE( expected, stats.Max, tolerance );
              CHECK_CLOSE( 0, stats.StandDev, tolerance );
//              cout << "Min      = " << stats.Min << endl;
//              cout << "Max      = " << stats.Max << endl;
//              cout << "StandDev = " << stats.StandDev << endl;
//              cout << endl;
            }
            else
            {
              TMU.ReadMeasureAverage(pins, results, simValM1D);
              CHECK_CLOSE(expected, results, tolerance);
//              cout << "expected = " << expected << " results = " << results << endl;
            }

            if (trigType == TMU_TRIGGER_ON_SYNCREF)
              SYS.DisconnectSyncRef (syncPin);

            VI.ForceV (hvviPins, vStartLevel);
          }
//          cout << endl;
        }
      }
    }
    TMU.Disconnect(tmuA12B12);
    TMU.Disconnect(tmuTrigs);
    VI.Gate(hvviPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(hvviPins);
    DIGITAL.Disconnect(digTrigSigs, DIGITAL_ALL_PATHS);
  }
} // TEST(SetPulseWidthTimeMeasureTest_DirectPath_channel3_4)
#endif

#ifdef  SET_DELAY_MEASURE_TEST
TEST(SetDelayMeasureTest)
{
    if (getSystemType() == PHX_SYS && getPhxType() == VTAP_TYPE)
      return;
    cout << "********* Test SetDelayMeasureTest" << endl;
    SystemTypes systemType = getSystemType();

    DelayTestVal testVals[] =
    {
        {"tmuA12", "tmuA12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuA12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuB12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"End"}
    };

    StringS SyncTable;
    StringS syncRef;
    PinM  syncPin;
    PinML viPins;
    PinML viA12;
    PinML viB12;
    PinML digTrigSigs("DigTrigSigs");
    PinML cbits;

    double vStartLevel = 0.0;
    double vPeakLevel  = 0.0;
    const double vStep = 0.1;
    const double tStep = 0.25e-3;

    double vol  = 0.0;
    double voh  = 0.0;
    const double vhyst = 0.1;
    double vtrig = 0.0;

    double rangeMax = 0.0;
    double rangeMin = 0.0;
    double tolerance_factor = 0.0;

    double seqTimeOut = 0.0;
    double waitTimeOut = 0.0;

    if (systemType == PHX_SYS) {
      vStartLevel = -2.4;
      vPeakLevel  = 2.4;
      vol  = -0.8;
      voh  = 0.8;
      vtrig = 1.0;
      rangeMax = 2.5;
      rangeMin = -2.5;
      tolerance_factor = 0.2;
      seqTimeOut = 2.0;
      waitTimeOut = 0.001;
      viPins = "groupHVVI";
      viA12  = "hvviA12";
      viB12  = "hvviB12";
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      cbits = "cbit_A12B12";
      vStartLevel = -3.4;
      vPeakLevel  = 3.4;
      vol  = -1.1;
      voh  = 1.1;
      vtrig = 2.0;
      rangeMax = 3.4;
      rangeMin = -3.4;
      tolerance_factor = 0.6;
      seqTimeOut = 1.0;
      waitTimeOut = 0.01;
      viPins = "groupQfvi";
      viA12  = "qfviA12";
      viB12  = "qfviB12";
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects(SyncTable);
    CHECK(setupObjects.Valid());

    VI.Initialize(digTrigSigs);
    VI.Initialize(viPins);

    if (systemType == XSERIES_SYS) {
      VI.SetRailsV(viPins, 9.0, -9.0);
      VI.Wait(viPins);
    }

    VI.ForceV  (viPins, vStartLevel);
    VI.Connect (viPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate (viPins, VI_GATE_ON );

    if (systemType == PHX_SYS) {
      VI.SetBandwidth(viPins, 5 kHz);
      VI.ForceV (viPins, vStartLevel);
      VI.SetMeasureIRange(viPins, 0.5);
      VI.SetClampsI (viPins, 0.005, -0.005 );
    } else { // systemType = XSERIES_SYS
      VI.SetBandwidth(viPins, 10 kHz);
      VI.ForceV (viPins, vStartLevel);
      VI.SetMeasureIRange(viPins, 5.0);
      VI.SetClampsI (viPins, 0.1, -0.1 );
    }

    SEQ.DeleteAll();
    SEQ.SetTimeout(0.5);

    SEQ.BeginRecording ("Trapezium2");
    double fv  = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<2; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (viA12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (viB12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (viA12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (viB12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    VI.ForceV (viPins, vStartLevel );
    SEQ.EndRecording();

    SEQ.BeginRecording ("Trapezium6");
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<6; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (viA12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (viB12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (viA12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (viB12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    VI.ForceV (viPins, vStartLevel );
    SEQ.EndRecording();

    double tRise = (vPeakLevel - vStartLevel) * tStep / vStep;

    double taRiseLow  = (vol - vStartLevel) * tStep / vStep;
    double taRiseHigh = (voh - vStartLevel) * tStep / vStep;
    double taFallHigh = tRise * 2 + (vPeakLevel - voh) * tStep / vStep;
    double taFallLow  = tRise * 2 + (vPeakLevel - vol) * tStep / vStep;

    double tbRiseLow  = tRise + (vol - vStartLevel) * tStep / vStep;
    double tbRiseHigh = tRise + (voh - vStartLevel) * tStep / vStep;
    double tbFallHigh = tRise * 3 + (vPeakLevel - voh) * tStep / vStep;
    double tbFallLow  = tRise * 3 + (vPeakLevel - vol) * tStep / vStep;

    enum { edgeTypeSize = 2, compLevelSize = 2};
    TMU_EDGE_TYPE edgeType[edgeTypeSize] = {TMU_RISING_EDGE, TMU_FALLING_EDGE};
    TMU_COMPARATOR compLevels[compLevelSize] = { TMU_CMP_LOW, TMU_CMP_HIGH };

    TMU.SetTimeout(1.0); // 1 Sec

    PinML tmuA12B12("groupTmu_A12_B12");
    TMU.SetRange(tmuA12B12, rangeMax, rangeMin);
    TMU.SetFilter(tmuA12B12, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(tmuA12B12, TMU_BUFFERED_TO_DUT);
    TMU.SetVoh(tmuA12B12, voh, vhyst);
    TMU.SetVol(tmuA12B12, vol, vhyst);

    PinML tmuTrigs("tmuTrig12");
    TMU.SetRange(tmuTrigs, rangeMax, rangeMin);
    TMU.SetFilter(tmuTrigs, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(tmuTrigs, TMU_BUFFERED_TO_DUT);
    TMU.SetVtrig(tmuTrigs, vtrig, 0.1);

    VI.Force(digTrigSigs, VI_FORCE_V, 0.0, 6.0, 0.025, -0.025);
    VI.Connect(digTrigSigs, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(digTrigSigs, VI_GATE_ON);

    if (systemType == PHX_SYS) {
      SEQ.Stop();
    } else { // systemType = XSERIES_SYS
      CbitClose(cbits);
      TIME.Wait(0.1);

      double  expectedValues[ edgeTypeSize ][ compLevelSize ][ edgeTypeSize ][ compLevelSize ];
    }

    for (int edgeIdxA = 0; edgeIdxA < edgeTypeSize; edgeIdxA++)
    {
      TMU_EDGE_TYPE edgeA = edgeType[edgeIdxA];
      for (int levelIdxA = 0; levelIdxA < compLevelSize; levelIdxA++)
      {
        TMU_COMPARATOR compLevelA = compLevels[levelIdxA];
        double tA = 0;
        if (edgeA == TMU_RISING_EDGE)
          tA = (compLevelA == TMU_CMP_LOW) ? taRiseLow : taRiseHigh;
        else
          tA = (compLevelA == TMU_CMP_LOW) ? taFallLow : taFallHigh;
        for (int edgeIdxB = 0; edgeIdxB < edgeTypeSize; edgeIdxB++)
        {
          TMU_EDGE_TYPE edgeB = edgeType[edgeIdxB];
          for (int levelIdxB = 0; levelIdxB < compLevelSize; levelIdxB++)
          {
            TMU_COMPARATOR compLevelB = compLevels[levelIdxB];

#ifdef  DEBUGGING
            cout << "    A12 edge " << ((edgeA == TMU_RISING_EDGE) ? "Rising  " : "Falling ") << " Comp " <<  ((compLevelA == TMU_CMP_LOW) ? "Low   " : "High  ");
            cout << " :  B12 edge " << ((edgeB == TMU_RISING_EDGE) ? "Rising  " : "Falling ") << " Comp " <<  ((compLevelB == TMU_CMP_LOW) ? "Low   " : "High  ") << endl;;
#endif

            double tB = 0;
            if (edgeB == TMU_RISING_EDGE)
              tB = (compLevelB == TMU_CMP_LOW) ? tbRiseLow : tbRiseHigh;
            else
              tB = (compLevelB == TMU_CMP_LOW) ? tbFallLow : tbFallHigh;
            for (int i=0; strcmp(testVals[i].tmuPins, "End"); i++ )
            {
//              cout << "*****DelayMeasure " << i << endl;
              double aTime = tA;
              double bTime = tB;
              TMU_TRIGGER_TYPE trigType = testVals[i].trigType;
              int samples = testVals[i].samples;
              double trigDelay = testVals[i].triggerDelay;

              if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
                continue;

              PinML pins(testVals[i].tmuPins);
              PinML refPins(strcmp(testVals[i].tmuPins, "tmuA12") ? "tmuA12" : "tmuB12");
              PinML trigPins(testVals[i].tmuTrigPins);

              if (systemType == PHX_SYS) {
                syncPin = strcmp(testVals[i].tmuPins, "tmuA12") ? "trigpinB" : "trigpinA";
                syncRef = strcmp(testVals[i].tmuPins, "tmuA12") ? "MySyncRef_B" : "MySyncRef_A";
              } else { // systemType = XSERIES_SYS
                syncPin = strcmp(testVals[i].tmuPins, "tmuA12") ? "trigpin" : "trigpinA";
                syncRef = strcmp(testVals[i].tmuPins, "tmuA12") ? "MySyncRef1" : "MySyncRefA";
              }

#ifdef  DEBUGGING
            printf( "\t ==== pins %-10s  : refPins %-10s : tmuTrigPins %-10s : trigType %2d : samples %2d : trigDelay %9.6f\n",
                  ((string)(pins.GetName())).c_str(),
                  ((string)(refPins.GetName())).c_str(),
                  ((string)(trigPins.GetName())).c_str(),
                  testVals[i].trigType, testVals[i].samples, testVals[i].triggerDelay );
#endif

              if (trigType == TMU_TRIGGER_IMMEDIATE)
                TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
              else if (trigType == TMU_TRIGGER_ON_PIN)
              {
                TMU_EDGE_TYPE trigEdge = TMU_RISING_EDGE;
                if (!strcmp(testVals[i].tmuTrigPins, "tmuA12") && edgeA == TMU_RISING_EDGE)
                {
                  trigEdge = TMU_FALLING_EDGE;
                  aTime = tA + tRise * 4;
                  if (edgeB == TMU_RISING_EDGE)
                    bTime = tB + tRise * 4;
                }
                else if (!strcmp(testVals[i].tmuTrigPins, "tmuB12"))
                {
                  if (edgeB == TMU_RISING_EDGE)
                  {
                    trigEdge = TMU_FALLING_EDGE;
                  }
                  else
                  {
                    if (edgeA == TMU_RISING_EDGE)
                      aTime = tA + tRise * 4;
                  }
                }
                TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, trigEdge);
              }
              else if (trigType == TMU_TRIGGER_ON_SYNCREF)
              {
                TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRef);
              }
              TMU.SetTriggerTimeDelay(pins, trigDelay);
              double expected = 0;
              if (!strcmp(testVals[i].tmuPins, "tmuA12"))
              {
                TMU.SetDelayMeasure(pins, refPins, edgeB, compLevelB, edgeA, compLevelA, samples);
                CHECK_EQUAL(compLevelB, TMU.GetStartComparator(pins));
                CHECK_EQUAL(compLevelA, TMU.GetStopComparator(pins));
                CHECK_EQUAL(edgeB, TMU.GetStartEdge(pins));
                CHECK_EQUAL(edgeA, TMU.GetStopEdge(pins));
                CHECK_EQUAL(refPins, TMU.GetMeasureRefPins());
                expected = aTime - bTime;
              }
              else
              {
                TMU.SetDelayMeasure(pins, refPins, edgeA, compLevelA, edgeB, compLevelB, samples);
                expected = bTime - aTime;
              }
//              if ((edgeA == TMU_FALLING_EDGE) && (edgeB == TMU_RISING_EDGE))
//              {
//                if (expected > 0)
//                  expected += tStep * 3;
//                else
//                  expected -= tStep * 3;
//              }
              CHECK_EQUAL(TMU_MEASURE_DELAY, TMU.GetMeasurementType(pins));
//              expected = expected * 1.05;
              double tolerance = fabs(expected) * tolerance_factor;

              VI.ForceV (viA12, vStartLevel);
              VI.ForceV (viB12, vStartLevel);

              if (systemType == PHX_SYS) {
                if (tolerance < 0.001)
                  tolerance = 0.001;
                TIME.Wait (5 msec);
              } else { // systemType = XSERIES_SYS
                TIME.Wait (50 msec);
              }

              TMU.Start(pins);
              TIME.Wait(waitTimeOut);

              if (!strcmp(testVals[i].tmuTrigPins, "tmuTrig12"))
              {
                VI.ForceV(digTrigSigs, 2.5);
                TIME.Wait(waitTimeOut);
                VI.ForceV(digTrigSigs, 0.0);
              }

              if (trigType == TMU_TRIGGER_ON_SYNCREF)
              {
                SYS.ConnectSyncRef (syncPin, syncRef);
                SYS.GenerateTrigger(syncPin);
              }
              SEQ.SetTimeout(seqTimeOut);
              if (samples > 1)
                SEQ.Start("Trapezium6");
              else
                SEQ.Start("Trapezium2");
              if ( SEQ.Wait() )
              {
                SEQ.Stop();
              }

              FloatM1D results;
              FloatM2D resultsM2D;
              FloatM1D simValM1D(pins.GetNumPins(), expected);
              BoolM1D bTimeOut = TMU.Wait(pins);
              CHECK_EQUAL(false, bTimeOut);

              TIME.Wait(waitTimeOut);

              if (samples > 1)
              {
                TMU.ReadMeasureSamples(pins, resultsM2D, simValM1D);
              //  shouldn't need Abs below but so it works across testers
              //  in various states of calibration, etc.
              //  while not desireable, this is only a HUT intended to test syntax and not
              //  a checker intended to test hardware so if the result hits the expected value,
              //  even if absolute value is needed, declare it good
              //
                CHECK_CLOSE(MATH.Abs(expected), MATH.Abs(resultsM2D), tolerance);
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        resultsM2D = " << resultsM2D << endl;
				cout << "\t        tolerance  = " << tolerance << endl;
#endif
              }
              else
              {
                TMU.ReadMeasureAverage(pins, results, simValM1D);
              //  shouldn't need Abs below but so it works across testers
              //  in various states of calibration, etc.
              //  while not desireable, this is only a HUT intended to test syntax and not
              //  a checker intended to test hardware so if the result hits the expected value,
              //  even if absolute value is needed, declare it good
              //
                CHECK_CLOSE(MATH.Abs(expected), MATH.Abs(results), tolerance);
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        results    = " << results  << endl;
				cout << "\t        tolerance  = " << tolerance << endl;
#endif
              }

              if (trigType == TMU_TRIGGER_ON_SYNCREF)
                SYS.DisconnectSyncRef (syncPin);

              VI.ForceV (viPins, vStartLevel);
            }
//            cout << endl;
          }
        }
      }
    }

    if (systemType == XSERIES_SYS) {
      OpenCbits(cbits, ECBIT);
    }

    TIME.Wait(0.1);
    TMU.Disconnect(tmuA12B12);
    TMU.Disconnect(tmuTrigs);
    VI.Gate(viPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(digTrigSigs);
    VI.Disconnect(viPins);
} // TEST(SetDelayMeasureTest)
#endif

#ifdef  SET_DELAY_MEASURE_TEST_CH34
TEST(SetDelayMeasureTest_channel3_4)
{
  SystemTypes systemType = getSystemType();
  if (systemType == PHX_SYS) {
    if (getPhxType() == VTAP_TYPE)
      return;
    cout << "********* Test SetDelayMeasureTest_channel3_4" << endl;

    DelayTestVal testVals[] =
    {
        {"tmuA34", "tmuA34",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuA34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuB34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"End"}
    };

    PinML hvviPins("hvviA34+hvviB34");
    PinML hvviA12("hvviA34");
    PinML hvviB12("hvviB34");
    PinML digTrigSigs("DigTrigSigs");

    UnitTestSetupObjects setupObjects("MySyncTable_dmdx");
    CHECK(setupObjects.Valid());

    const double vStartLevel = -2.4;
    const double vPeakLevel  = 2.4;
    const double vStep = 0.1;
    const double tStep = 0.25e-3;

    VI.Initialize(digTrigSigs);
    VI.Initialize(hvviPins);
    VI.ForceV  (hvviPins, vStartLevel);
    VI.Connect (hvviPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate (hvviPins, VI_GATE_ON );
    VI.SetBandwidth(hvviPins, 5 kHz);
    VI.ForceV (hvviPins, vStartLevel);
    VI.SetMeasureIRange(hvviPins, 0.5);
    VI.SetClampsI (hvviPins, 0.005, -0.005 );

    SEQ.DeleteAll();
    SEQ.SetTimeout(0.5);

    SEQ.BeginRecording ("Trapezium2");
    double fv  = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<2; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (hvviA12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (hvviB12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (hvviA12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (hvviB12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    VI.ForceV (hvviPins, vStartLevel );
    SEQ.EndRecording();

    SEQ.BeginRecording ("Trapezium6");
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<6; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (hvviA12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (hvviB12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (hvviA12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (hvviB12, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    VI.ForceV (hvviPins, vStartLevel );
    SEQ.EndRecording();

    const double vol  = -0.8;
    const double voh  =  0.8;
    const double vhyst = 0.1;

    double tRise = (vPeakLevel - vStartLevel) * tStep / vStep;

    double taRiseLow  = (vol - vStartLevel) * tStep / vStep;
    double taRiseHigh = (voh - vStartLevel) * tStep / vStep;
    double taFallHigh = tRise * 2 + (vPeakLevel - voh) * tStep / vStep;
    double taFallLow  = tRise * 2 + (vPeakLevel - vol) * tStep / vStep;

    double tbRiseLow  = tRise + (vol - vStartLevel) * tStep / vStep;
    double tbRiseHigh = tRise + (voh - vStartLevel) * tStep / vStep;
    double tbFallHigh = tRise * 3 + (vPeakLevel - voh) * tStep / vStep;
    double tbFallLow  = tRise * 3 + (vPeakLevel - vol) * tStep / vStep;

    enum { edgeTypeSize = 2, compLevelSize = 2};
    TMU_EDGE_TYPE edgeType[edgeTypeSize] = {TMU_RISING_EDGE, TMU_FALLING_EDGE};
    TMU_COMPARATOR compLevels[compLevelSize] = { TMU_CMP_LOW, TMU_CMP_HIGH };

    TMU.SetTimeout(1.0); // 1 Sec

    PinML tmuA12B12("tmuA34+tmuB34");
    TMU.SetRange(tmuA12B12, 2.5, -2.5);
    TMU.SetFilter(tmuA12B12, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(tmuA12B12, TMU_BUFFERED_TO_DUT);
    TMU.SetVoh(tmuA12B12, voh, vhyst);
    TMU.SetVol(tmuA12B12, vol, vhyst);

    PinML tmuTrigs("tmuTrig34");
    TMU.SetRange(tmuTrigs, 2.5, -2.5);
    TMU.SetFilter(tmuTrigs, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(tmuTrigs, TMU_BUFFERED_TO_DUT);
    TMU.SetVtrig(tmuTrigs, 1.0, 0.1);

    VI.Force(digTrigSigs, VI_FORCE_V, 0.0, 6.0, 0.025, -0.025);
    VI.Connect(digTrigSigs, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(digTrigSigs, VI_GATE_ON);

    SEQ.Stop();
    for (int edgeIdxA = 0; edgeIdxA < edgeTypeSize; edgeIdxA++)
    {
      TMU_EDGE_TYPE edgeA = edgeType[edgeIdxA];
      for (int levelIdxA = 0; levelIdxA < compLevelSize; levelIdxA++)
      {
        TMU_COMPARATOR compLevelA = compLevels[levelIdxA];
        double tA = 0;
        if (edgeA == TMU_RISING_EDGE)
          tA = (compLevelA == TMU_CMP_LOW) ? taRiseLow : taRiseHigh;
        else
          tA = (compLevelA == TMU_CMP_LOW) ? taFallLow : taFallHigh;
        for (int edgeIdxB = 0; edgeIdxB < edgeTypeSize; edgeIdxB++)
        {
          TMU_EDGE_TYPE edgeB = edgeType[edgeIdxB];
          for (int levelIdxB = 0; levelIdxB < compLevelSize; levelIdxB++)
          {
            TMU_COMPARATOR compLevelB = compLevels[levelIdxB];

#ifdef  DEBUGGING
            cout << "    A34 edge " << ((edgeA == TMU_RISING_EDGE) ? "Rising  " : "Falling ") << " Comp " <<  ((compLevelA == TMU_CMP_LOW) ? "Low   " : "High  ");
            cout << " :  B34 edge " << ((edgeB == TMU_RISING_EDGE) ? "Rising  " : "Falling ") << " Comp " <<  ((compLevelB == TMU_CMP_LOW) ? "Low   " : "High  ") << endl;;
#endif

            double tB = 0;
            if (edgeB == TMU_RISING_EDGE)
              tB = (compLevelB == TMU_CMP_LOW) ? tbRiseLow : tbRiseHigh;
            else
              tB = (compLevelB == TMU_CMP_LOW) ? tbFallLow : tbFallHigh;
            for (int i=0; strcmp(testVals[i].tmuPins, "End"); i++ )
            {
//              cout << "*****DelayMeasure_channel3_4 " << i << endl;
              double aTime = tA;
              double bTime = tB;
              TMU_TRIGGER_TYPE trigType = testVals[i].trigType;
              int samples = testVals[i].samples;
              double trigDelay = testVals[i].triggerDelay;

              if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
                continue;

              PinML pins(testVals[i].tmuPins);
              PinML refPins(strcmp(testVals[i].tmuPins, "tmuA34") ? "tmuA34" : "tmuB34");
              PinML trigPins(testVals[i].tmuTrigPins);
              PinM  syncPin(strcmp(testVals[i].tmuPins, "tmuA34") ? "trigpinB" : "trigpinA");
              StringS syncRef(strcmp(testVals[i].tmuPins, "tmuA34") ? "MySyncRef_B" : "MySyncRef_A");

              if (trigType == TMU_TRIGGER_IMMEDIATE)
                TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
              else if (trigType == TMU_TRIGGER_ON_PIN)
              {
                TMU_EDGE_TYPE trigEdge = TMU_RISING_EDGE;
                if (!strcmp(testVals[i].tmuTrigPins, "tmuA34") && edgeA == TMU_RISING_EDGE)
                {
                  trigEdge = TMU_FALLING_EDGE;
                  aTime = tA + tRise * 4;
                  if (edgeB == TMU_RISING_EDGE)
                    bTime = tB + tRise * 4;
                }
                else if (!strcmp(testVals[i].tmuTrigPins, "tmuB34"))
                {
                  if (edgeB == TMU_RISING_EDGE)
                  {
                    trigEdge = TMU_FALLING_EDGE;
                  }
                  else
                  {
                    if (edgeA == TMU_RISING_EDGE)
                      aTime = tA + tRise * 4;
                  }
                }
                TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, trigEdge);
              }
              else if (trigType == TMU_TRIGGER_ON_SYNCREF)
                TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRef);
              TMU.SetTriggerTimeDelay(pins, trigDelay);
              double expected = 0;
              if (!strcmp(testVals[i].tmuPins, "tmuA34"))
              {
                TMU.SetDelayMeasure(pins, refPins, edgeB, compLevelB, edgeA, compLevelA, samples);
                CHECK_EQUAL(compLevelB, TMU.GetStartComparator(pins));
                CHECK_EQUAL(compLevelA, TMU.GetStopComparator(pins));
                CHECK_EQUAL(edgeB, TMU.GetStartEdge(pins));
                CHECK_EQUAL(edgeA, TMU.GetStopEdge(pins));
                CHECK_EQUAL(refPins, TMU.GetMeasureRefPins());
                expected = aTime - bTime;
              }
              else
              {
                TMU.SetDelayMeasure(pins, refPins, edgeA, compLevelA, edgeB, compLevelB, samples);
                expected = bTime - aTime;
              }
//              if ((edgeA == TMU_FALLING_EDGE) && (edgeB == TMU_RISING_EDGE))
//              {
//                if (expected > 0)
//                  expected += tStep * 3;
//                else
//                  expected -= tStep * 3;
//              }
              CHECK_EQUAL(TMU_MEASURE_DELAY, TMU.GetMeasurementType(pins));
//              expected = expected * 1.05;
              double tolerance = fabs(expected) * 0.2;
              if (tolerance < 0.001)
                tolerance = 0.001;

              VI.ForceV (hvviA12, vStartLevel);
              VI.ForceV (hvviB12, vStartLevel);
              TIME.Wait (5 msec);

              TMU.Start(pins);
              TIME.Wait(0.001);

              if (!strcmp(testVals[i].tmuTrigPins, "tmuTrig34"))
              {
                VI.ForceV(digTrigSigs, 2.5);
                TIME.Wait(0.001);
                VI.ForceV(digTrigSigs, 0.0);
              }

              if (trigType == TMU_TRIGGER_ON_SYNCREF)
              {
                SYS.ConnectSyncRef (syncPin, syncRef);
                SYS.GenerateTrigger(syncPin);
              }
              SEQ.SetTimeout(2.0);
              if (samples > 1)
                SEQ.Start("Trapezium6");
              else
                SEQ.Start("Trapezium2");
              if ( SEQ.Wait() )
              {
                SEQ.Stop();
              }

              FloatM1D results;
              FloatM2D resultsM2D;
              FloatM1D simValM1D(pins.GetNumPins(), expected);
              BoolM1D bTimeOut = TMU.Wait(pins);
              CHECK(bTimeOut == false);

              if (samples > 1)
              {
                TMU.ReadMeasureSamples(pins, resultsM2D, simValM1D);
                CHECK_CLOSE(expected, resultsM2D, tolerance);
//                cout << "expected = " << expected << " resultsM2D = " << resultsM2D << endl;
              }
              else
              {
                TMU.ReadMeasureAverage(pins, results, simValM1D);
                CHECK_CLOSE(expected, results, tolerance);
//                cout << "expected = " << expected << " results = " << results << endl;
              }

              if (trigType == TMU_TRIGGER_ON_SYNCREF)
                SYS.DisconnectSyncRef (syncPin);

              VI.ForceV (hvviPins, vStartLevel);
            }
//            cout << endl;
          }
        }
      }
    }
    TIME.Wait(0.1);
    TMU.Disconnect(tmuA12B12);
    TMU.Disconnect(tmuTrigs);
    VI.Gate(hvviPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(digTrigSigs);
    VI.Disconnect(hvviPins);
  }
} // TEST(SetDelayMeasureTest_channel3_4)
#endif

#ifdef  SET_PULSE_WIDTH_TIME_25V_BUFFERED_PATH
TEST(SetPulseWidthTimeMeasureTest_25V_BufferedPath)
{
//        return; // run PHX, when SPR141996 & SPR143921 are fixed

    if (getSystemType() == PHX_SYS && getPhxType() == VTAP_TYPE)
      return;
    cout << "********* Test SetPulseWidthTimeMeasureTest_25V_BufferedPath" << endl;
    SystemTypes systemType = getSystemType();

    RiseFallTestVal testVals[] =
    {
        {"tmuA12", "tmuA12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuA12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuB12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"End"}
    };

    StringS SyncTable;
    StringS syncRef;
    PinM  syncPin;
    PinML viPins;
    PinML digTrigSigs("DigTrigSigs");
    PinML cbits;

    const double vStartLevel = 0.0;
    const double vPeakLevel  = 22.5;
    const double vStep = 0.5;
    const double tStep = 0.5e-3;
    const double tPeak = 10.0e-3;

          double vol  =  0.0;
    const double voh  = 14.0;
    const double vhyst = 0.5;

    const double vtrig = 1.0;

          double tolerance_factor = 0.0;
          double seqTimeOut = 0.0;
          double waitTimeOut = 0.0;

    if (systemType == PHX_SYS) {
      tolerance_factor = 0.1;
      seqTimeOut = 2.0;
      waitTimeOut = 0.005;
      vol = 10.0;
      viPins = "groupHVVI";
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      cbits = "cbit_A12B12";
      tolerance_factor = 0.6;
      seqTimeOut = 1.0;
      waitTimeOut = 0.001;
      vol = 8.0;
      viPins = "groupQfvi";
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects(SyncTable);
    CHECK(setupObjects.Valid());

    double tRise = (vPeakLevel - vStartLevel) * tStep / vStep;

    double tRiseLow  = (vol - vStartLevel) * tStep / vStep;
    double tRiseHigh = (voh - vStartLevel) * tStep / vStep;
    double tFallHigh = tRise + tPeak + (vPeakLevel - voh) * tStep / vStep;
    double tFallLow  = tRise + tPeak + (vPeakLevel - vol) * tStep / vStep;

    VI.Initialize(digTrigSigs);
    VI.Initialize(viPins);

    if (systemType == XSERIES_SYS) {
      VI.SetRailsV(viPins, 25.0, -25.0);
      VI.Wait(viPins);
    }

    VI.ForceV  (viPins, 0 V);
    VI.Connect (viPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate (viPins, VI_GATE_ON );
    VI.SetBandwidth(viPins, 5 kHz);
    VI.ForceV (viPins, 0.0);
    VI.SetMeasureIRange(viPins, 0.00005);
    VI.SetClampsI (viPins, 0.00005, -0.00005 );

    SEQ.DeleteAll();
    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("Trapezium");
    double fv = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<2; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      SEQ.QueueDelay("StepDelay", tPeak);
      VI.ForceV (viPins, vPeakLevel);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    SEQ.EndRecording();

    SEQ.BeginRecording ("Trapezium10");
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<10; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      SEQ.QueueDelay("StepDelay", tPeak);
      VI.ForceV (viPins, vPeakLevel);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    SEQ.EndRecording();

    VI.ForceV (viPins, 0.0);
    TIME.Wait (5 msec);

    enum { edgeTypeSize = 2, compLevelSize = 2};
    TMU_EDGE_TYPE edgeType[edgeTypeSize] = {TMU_RISING_EDGE, TMU_FALLING_EDGE};
    TMU_COMPARATOR compLevels[compLevelSize] = { TMU_CMP_LOW, TMU_CMP_HIGH };

    TMU.SetTimeout(1.0); // 1 Sec
    PinML tmuA12B12("groupTmu_A12_B12");
    TMU.SetRange(tmuA12B12, 25.0, -5.0);
    TMU.SetFilter(tmuA12B12, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(tmuA12B12, TMU_BUFFERED_TO_DUT);
    TMU.SetVoh(tmuA12B12, voh, vhyst);
    TMU.SetVol(tmuA12B12, vol, vhyst);

    PinML tmuTrigs("tmuTrig12");
    TMU.SetRange(tmuTrigs, 2.5, -2.5);
    TMU.SetFilter(tmuTrigs, TMU_FILTER_LOW_PASS, 100.0e+3);

    if (systemType == PHX_SYS) {
      TMU.Connect(tmuTrigs, TMU_BUFFERED_TO_DUT);
    } else { // systemType = XSERIES_SYS
      TMU.Connect(tmuTrigs, TMU_DIRECT_TO_DUT);
    }

    TMU.SetVtrig(tmuTrigs, vtrig, 0.1);

    VI.Force(digTrigSigs, VI_FORCE_V, 0.0, 6.0, 0.025, -0.025);
    VI.Connect(digTrigSigs, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(digTrigSigs, VI_GATE_ON);

    if (systemType == PHX_SYS) {
      SEQ.Stop();
    } else { // systemType = XSERIES_SYS
      CbitClose(cbits);
      TIME.Wait(0.1);
    }

    for (int edgeIdx = 0; edgeIdx < edgeTypeSize; edgeIdx++)
    {
      TMU_EDGE_TYPE startEdge = edgeType[edgeIdx];
      TMU_EDGE_TYPE trigEdge = (startEdge == TMU_RISING_EDGE) ? TMU_FALLING_EDGE : TMU_RISING_EDGE;
      for (int startLevelIdx = 0; startLevelIdx < compLevelSize; startLevelIdx++)
      {
        TMU_COMPARATOR startLevel = compLevels[startLevelIdx];
        double tStart = 0;
        if (startEdge == TMU_RISING_EDGE)
          tStart = (startLevel == TMU_CMP_LOW) ? tRiseLow : tRiseHigh;
        else
          tStart = (startLevel == TMU_CMP_LOW) ? tFallLow : tFallHigh;
        for (int stopLevelIdx = 0; stopLevelIdx < compLevelSize; stopLevelIdx++)
        {
          TMU_COMPARATOR stopLevel = compLevels[stopLevelIdx];
          double tStop = 0;
          if (startEdge == TMU_RISING_EDGE)
            tStop = (stopLevel == TMU_CMP_LOW) ? tFallLow : tFallHigh;
          else
            tStop = (stopLevel == TMU_CMP_LOW) ? tRiseLow : tRiseHigh;

#ifdef  DEBUGGING
          cout << "    ";
          cout << " Start Edge  " << ((startEdge  == TMU_RISING_EDGE)  ? "RISE  " : "FALL  ");
          cout << " :  Trig  Edge  " << ((trigEdge   == TMU_FALLING_EDGE) ? "FALL  " : "RISE  ");
          cout << " :  Start Level " << ((startLevel == TMU_CMP_LOW)      ? "LOW   " : "HIGH  ");
          cout << " :  Stop  Level " << ((stopLevel  == TMU_CMP_LOW)      ? "LOW   " : "HIGH  ");
          cout << " :  Rise  High / Low  " << tRiseHigh << " / " << tRiseLow;
          cout << " :  Fall  High / Low  " << tFallHigh << " / " << tFallLow;
          cout << endl;
#endif

          for (int i=0; strcmp(testVals[i].tmuPins, "End"); i++ )
          {
//            cout << "*****PulseWidthTime_25V " << i << endl;
            double expected = tStop - tStart;

            TMU_TRIGGER_TYPE trigType = testVals[i].trigType;
            int samples = testVals[i].samples;
            double trigDelay = testVals[i].triggerDelay;

            if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
              continue;

#ifdef  DEBUGGING
            printf( "\t ==== tmuPins %-10s  : tmuTrigPins %-10s : trigType %2d : samples %2d : trigDelay %9.6f\n",
                    testVals[i].tmuPins, testVals[i].tmuTrigPins, testVals[i].trigType, testVals[i].samples, testVals[i].triggerDelay );
#endif
            PinML pins(testVals[i].tmuPins);
            PinML trigPins(testVals[i].tmuTrigPins);

            if (systemType == PHX_SYS) {
              syncPin = strcmp(testVals[i].tmuPins, "tmuA12") ? "trigpinB" : "trigpinA";
              syncRef = strcmp(testVals[i].tmuPins, "tmuA12") ? "MySyncRef_B" : "MySyncRef_A";
            } else { // systemType = XSERIES_SYS
              syncPin = strcmp(testVals[i].tmuPins, "tmuA12") ? "trigpin" : "trigpinA";
              syncRef = strcmp(testVals[i].tmuPins, "tmuA12") ? "MySyncRef1" : "MySyncRefA";
            }

            if (trigType == TMU_TRIGGER_IMMEDIATE)
              TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
            else if (trigType == TMU_TRIGGER_ON_PIN)
            {
              if (strcmp(testVals[i].tmuTrigPins, "tmuTrig12"))
              {
                if (trigEdge == TMU_RISING_EDGE)
                {
                  expected += (tRise * 2 + tPeak);
                  trigDelay = tRise / 2 + tPeak;
                }
                else
                  trigDelay = tRise / 2;
              }
              TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, trigEdge);
            }
            else if (trigType == TMU_TRIGGER_ON_SYNCREF)
              TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRef);

//            expected = expected * 1.1;
            double tolerance = fabs(expected) * tolerance_factor;

            TMU.SetTriggerTimeDelay(pins, trigDelay);
            TMU.SetPulseWidthMeasure(pins, startEdge, startLevel, stopLevel, samples);

            TMU.Start(pins);

            if (!strcmp(testVals[i].tmuTrigPins, "tmuTrig12"))
            {
              VI.ForceV(digTrigSigs, 2.5);
              TIME.Wait(waitTimeOut);
              VI.ForceV(digTrigSigs, 0.0);
              if (systemType == XSERIES_SYS) {
                TIME.Wait(0.001);
              }
            }

            if (trigType == TMU_TRIGGER_ON_SYNCREF)
            {
              SYS.ConnectSyncRef (syncPin, syncRef);
              SYS.GenerateTrigger(syncPin);
            }
            if (systemType == XSERIES_SYS) {
              TIME.Wait(0.0005);
            }

            SEQ.SetTimeout(seqTimeOut);
            if (samples > 1)
              SEQ.Start("Trapezium10");
            else
              SEQ.Start("Trapezium");
            if ( SEQ.Wait() )
            {
              SEQ.Stop();
            }

            FloatM1D results;
            FloatM2D resultsM2D;
            FloatM1D simValM1D(pins.GetNumPins(), expected);
            BoolM1D bTimeOut = TMU.Wait(pins);
            CHECK_EQUAL(false, bTimeOut);

            if (samples > 1)
            {
              TMU.ReadMeasureSamples(pins, resultsM2D, simValM1D);
            //  shouldn't need Abs below but so it works across testers
            //  in various states of calibration, etc.
            //  while not desireable, this is only a HUT intended to test syntax and not
            //  a checker intended to test hardware so if the result hits the expected value,
            //  even if absolute value is needed, declare it good
            //
              CHECK_CLOSE(MATH.Abs(expected), MATH.Abs(resultsM2D), tolerance);
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        resultsM2D = " << resultsM2D << endl;
				cout << "\t        tolerance  = " << tolerance << endl;
#endif
            }
            else
            {
              TMU.ReadMeasureAverage(pins, results, simValM1D);
            //  shouldn't need Abs below but so it works across testers
            //  in various states of calibration, etc.
            //  while not desireable, this is only a HUT intended to test syntax and not
            //  a checker intended to test hardware so if the result hits the expected value,
            //  even if absolute value is needed, declare it good
            //
              CHECK_CLOSE(MATH.Abs(expected), MATH.Abs(results), tolerance);
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        results    = " << results  << endl;
				cout << "\t        tolerance  = " << tolerance << endl;
#endif
            }

            if (trigType == TMU_TRIGGER_ON_SYNCREF)
            {
              SYS.DisconnectSyncRef (syncPin);
            }

            VI.ForceV (viPins, 0 V);

          }
//          cout << endl;
        }
      }
    }

    if (systemType == XSERIES_SYS) {
      CbitOpen(cbits);
      TIME.Wait(0.1);
    }

    TMU.Disconnect(tmuA12B12);
    TMU.Disconnect(tmuTrigs);

    if (systemType == XSERIES_SYS) {
      VI.SetRailsV(viPins, 10.0, -10.0);
      VI.Wait(viPins);
    }

    VI.Gate(viPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(digTrigSigs);
    VI.Disconnect(viPins);
} // TEST(SetPulseWidthTimeMeasureTest_25V_BufferedPath)
#endif

#ifdef  SET_PULSE_WIDTH_TIME_100V_BUFFERED_PATH
TEST(SetPulseWidthTimeMeasureTest_100V_BufferedPath)
{
//        return; // run PHX, when SPR141996 & SPR143921 are fixed

    if (getSystemType() == PHX_SYS && getPhxType() == VTAP_TYPE)
      return;
    cout << "********* Test SetPulseWidthTimeMeasureTest_100V_BufferedPath" << endl;
    SystemTypes systemType = getSystemType();

    RiseFallTestVal testVals[] =
    {
        {"tmuA12", "tmuA12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuA12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuA12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuA12", "tmuA12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_IMMEDIATE,  1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_PIN,     4, 1.0e-3},
        {"tmuB12", "tmuA12",    TMU_TRIGGER_ON_PIN,     1, 1.0e-3},
        {"tmuB12", "tmuTrig12", TMU_TRIGGER_ON_PIN,     1, 2.0e-3},
        {"tmuB12", "tmuB12",    TMU_TRIGGER_ON_SYNCREF, 1, 2.0e-3},
        {"End"}
    };

    StringS SyncTable;
    StringS syncRef;
    PinM  syncPin;
    PinML viPins;
    PinML digTrigSigs("DigTrigSigs");
    PinML cbits;

    const double vStartLevel =  0.0;
          double vPeakLevel  =  0.0;
    const double vStep = 2.0;
    const double tStep = 0.5e-3;
    const double tPeak = 5.0e-3;

          double vol   = 0.0;
          double voh   = 0.0;
    const double vhyst = 1.0;

          double vtrig = 0.0;
          double trig_hyst = 0.0;
          double rangeMax = 0.0;
          double rangeMin = 0.0;
          double tolerance_factor = 0.0;
          double seqTimeOut = 0.0;

    if (systemType == PHX_SYS) {
      tolerance_factor = 0.1;
      seqTimeOut = 2.0;
      vPeakLevel = 40.0;
      vol = 16.0;
      voh = 24.0;
      vtrig = 1.0;
      trig_hyst = 0.1;
      rangeMax = 2.5;
      rangeMin = -2.5;
      viPins = "groupHVVI";
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      cbits = "cbit_A12B12";
      tolerance_factor = 0.4;
      seqTimeOut = 1.0;
      vPeakLevel = 55.0;
      vol = 20.0;
      voh = 35.0;
      vtrig = 4.25;			// value is sensitive for TMU_TRIGGER_ON_PIN with tmuTrig12 tests
      trig_hyst = 0.5;
      rangeMax = 10.0;
      rangeMin = -10.0;
      viPins = "groupQfvi";
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects(SyncTable);
    CHECK(setupObjects.Valid());

    double tRise = (vPeakLevel - vStartLevel) * tStep / vStep;

    double tRiseLow  = (vol - vStartLevel) * tStep / vStep;
    double tRiseHigh = (voh - vStartLevel) * tStep / vStep;
    double tFallHigh = tRise + tPeak + (vPeakLevel - voh) * tStep / vStep;
    double tFallLow  = tRise + tPeak + (vPeakLevel - vol) * tStep / vStep;

    VI.Initialize(digTrigSigs);
    VI.Initialize(viPins);

    if (systemType == PHX_SYS) {
      VI.ForceV  (viPins, 0 V);
    } else { // systemType = XSERIES_SYS
      VI.SetRailsV(viPins, vPeakLevel + 10.0, -1.0, VI_RAILS_POSITIVE);
      VI.Wait(viPins);
      VI.ForceV  (viPins, 0 V, 60 V);
    }

    VI.Connect (viPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate (viPins, VI_GATE_ON );

    if (systemType == PHX_SYS) {
      VI.SetBandwidth(viPins, 5 kHz);
      VI.ForceV (viPins, 0.0);
      VI.SetMeasureIRange(viPins, 0.0005);
      VI.SetClampsI (viPins, 0.0005, -0.0005 );
    } else { // systemType = XSERIES_SYS
      VI.SetBandwidth(viPins, 10 kHz);
      VI.SetMeasureVRange (viPins, 50.0 V);
      VI.ForceV (viPins, 0.0, 60 V);
      VI.SetMeasureIRange(viPins, 0.05);
      VI.SetClampsI (viPins, 0.005, -0.005 );
    }

    SEQ.DeleteAll();
    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("Trapezium");
    double fv = 0.0;
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<2; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      SEQ.QueueDelay("StepDelay", tPeak);
      VI.ForceV (viPins, vPeakLevel);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      }
    SEQ.EndRecording();

    SEQ.BeginRecording ("Trapezium10");
    SEQ.QueueDelay("StepDelay", tStep);
    for (int k=0; k<10; k++)
    {
      for (fv  = vStartLevel; fv < vPeakLevel; fv += vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
      SEQ.QueueDelay("StepDelay", tPeak);
      VI.ForceV (viPins, vPeakLevel);
      SEQ.Wait("StepDelay");
      SEQ.QueueDelay("StepDelay", tStep);
      for (fv  = vPeakLevel; fv > vStartLevel; fv -= vStep)
      {
        VI.ForceV (viPins, fv);
        SEQ.Wait("StepDelay");
        SEQ.QueueDelay("StepDelay", tStep);
      }
    }
    SEQ.EndRecording();

    VI.ForceV (viPins, 0.0);
    TIME.Wait (5 msec);

    enum { edgeTypeSize = 2, compLevelSize = 2};
    TMU_EDGE_TYPE edgeType[edgeTypeSize] = {TMU_RISING_EDGE, TMU_FALLING_EDGE};
    TMU_COMPARATOR compLevels[compLevelSize] = { TMU_CMP_LOW, TMU_CMP_HIGH };

    TMU.SetTimeout(1.0); // 1 Sec
    PinML tmuA12B12("groupTmu_A12_B12");
    TMU.SetRange(tmuA12B12, 100.0, -15.0);
    TMU.SetFilter(tmuA12B12, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(tmuA12B12, TMU_BUFFERED_TO_DUT);
    TMU.SetVoh(tmuA12B12, voh, vhyst);
    TMU.SetVol(tmuA12B12, vol, vhyst);

    PinML tmuTrigs("tmuTrig12");
    TMU.SetRange(tmuTrigs, rangeMax, rangeMin);
    TMU.SetFilter(tmuTrigs, TMU_FILTER_LOW_PASS, 100.0e+3);
    TMU.Connect(tmuTrigs, TMU_BUFFERED_TO_DUT);
    TMU.SetVtrig(tmuTrigs, vtrig, trig_hyst);

    VI.Force(digTrigSigs, VI_FORCE_V, 0.0, 6.0, 0.025, -0.025);
    VI.Connect(digTrigSigs, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(digTrigSigs, VI_GATE_ON);

    if (systemType == PHX_SYS) {
      SEQ.Stop();
    } else { // systemType = XSERIES_SYS
      CbitClose(cbits);
      TIME.Wait(0.1);
    }

    for (int edgeIdx = 0; edgeIdx < edgeTypeSize; edgeIdx++)
    {
      TMU_EDGE_TYPE startEdge = edgeType[edgeIdx];
      TMU_EDGE_TYPE trigEdge = (startEdge == TMU_RISING_EDGE) ? TMU_FALLING_EDGE : TMU_RISING_EDGE;
      for (int startLevelIdx = 0; startLevelIdx < compLevelSize; startLevelIdx++)
      {
        TMU_COMPARATOR startLevel = compLevels[startLevelIdx];
        double tStart = 0;
        if (startEdge == TMU_RISING_EDGE)
          tStart = (startLevel == TMU_CMP_LOW) ? tRiseLow : tRiseHigh;
        else
          tStart = (startLevel == TMU_CMP_LOW) ? tFallLow : tFallHigh;

        for (int stopLevelIdx = 0; stopLevelIdx < compLevelSize; stopLevelIdx++)
        {
          TMU_COMPARATOR stopLevel = compLevels[stopLevelIdx];
          double tStop = 0;
          if (startEdge == TMU_RISING_EDGE)
            tStop = (stopLevel == TMU_CMP_LOW) ? tFallLow : tFallHigh;
          else
            tStop = (stopLevel == TMU_CMP_LOW) ? tRiseLow : tRiseHigh;

#ifdef  DEBUGGING
          cout << "    ";
          cout << " Start Edge  " << ((startEdge  == TMU_RISING_EDGE)  ? "RISE  " : "FALL  ");
          cout << " :  Trig  Edge  " << ((trigEdge   == TMU_FALLING_EDGE) ? "FALL  " : "RISE  ");
          cout << " :  Start Level " << ((startLevel == TMU_CMP_LOW)      ? "LOW   " : "HIGH  ");
          cout << " :  Stop  Level " << ((stopLevel  == TMU_CMP_LOW)      ? "LOW   " : "HIGH  ");
          cout << " :  Rise  High / Low  " << tRiseHigh << " / " << tRiseLow;
          cout << " :  Fall  High / Low  " << tFallHigh << " / " << tFallLow;
          cout << endl;
#endif

          for (int i=0; strcmp(testVals[i].tmuPins, "End"); i++ )
          {
//            cout << "*****PulseWidthTime_100V " << i << endl;
            double expected = tStop - tStart;
//            double tolerance = fabs(expected) * 0.15;

            TMU_TRIGGER_TYPE trigType = testVals[i].trigType;
            int samples = testVals[i].samples;
            double trigDelay = testVals[i].triggerDelay;

            if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
              continue;

#ifdef  DEBUGGING
            printf( "\t ==== tmuPins %-10s  : tmuTrigPins %-10s : trigType %2d : samples %2d : trigDelay %9.6f\n",
                  testVals[i].tmuPins, testVals[i].tmuTrigPins, testVals[i].trigType, testVals[i].samples, testVals[i].triggerDelay );
#endif
            PinML pins(testVals[i].tmuPins);
            PinML trigPins(testVals[i].tmuTrigPins);

            if (systemType == PHX_SYS) {
              syncPin = strcmp(testVals[i].tmuPins, "tmuA12") ? "trigpinB" : "trigpinA";
              syncRef = strcmp(testVals[i].tmuPins, "tmuA12") ? "MySyncRef_B" : "MySyncRef_A";
            } else { // systemType = XSERIES_SYS
              syncPin = strcmp(testVals[i].tmuPins, "tmuA12") ? "trigpin" : "trigpinA";
              syncRef = strcmp(testVals[i].tmuPins, "tmuA12") ? "MySyncRef1" : "MySyncRefA";
            }

            if (trigType == TMU_TRIGGER_IMMEDIATE)
              TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
            else if (trigType == TMU_TRIGGER_ON_PIN)
            {
              if (strcmp(testVals[i].tmuTrigPins, "tmuTrig12"))
              {
                if (trigEdge == TMU_RISING_EDGE)
                {
                  expected += (tRise * 2 + tPeak);
                  trigDelay = tRise / 2 + tPeak;
                }
                else
                  trigDelay = tRise / 2;
              }
              TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, trigEdge);
            }
            else if (trigType == TMU_TRIGGER_ON_SYNCREF)
              TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRef);

//            expected = expected * 1.1;
            double tolerance = fabs(expected) * tolerance_factor;

            TMU.SetTriggerTimeDelay(pins, trigDelay);
            if (samples > 1)
              TMU.SetPulseWidthMeasure(pins, startEdge, startLevel, stopLevel, samples);
            else
              TMU.SetPulseWidthMeasure(pins, startEdge, startLevel, stopLevel);
            TIME.Wait(0.001);
            TMU.Start(pins);

            if (!strcmp(testVals[i].tmuTrigPins, "tmuTrig12"))
            {
              if (systemType == PHX_SYS) {
                VI.ForceV(digTrigSigs, 2.5);
                TIME.Wait(0.005);
                VI.ForceV(digTrigSigs, 0.0);
              } else { // systemType = XSERIES_SYS
                VI.ForceV(digTrigSigs, 5.0);
                TIME.Wait(0.001);
                VI.ForceV(digTrigSigs, 0.0);
                TIME.Wait(0.001);
              }
            }

            if (trigType == TMU_TRIGGER_ON_SYNCREF)
            {
              SYS.ConnectSyncRef (syncPin, syncRef);
              SYS.GenerateTrigger(syncPin);
              if (systemType == XSERIES_SYS) {
                TIME.Wait(0.0005);
              }
            }
            if (systemType == XSERIES_SYS) {
              TIME.Wait(0.0005);
            }

            SEQ.SetTimeout(seqTimeOut);
            if (samples > 1)
              SEQ.Start("Trapezium10");
            else
              SEQ.Start("Trapezium");
            if ( SEQ.Wait() )
            {
              SEQ.Stop();
            }

            FloatM1D results;
            FloatM2D resultsM2D;
            FloatM1D simValM1D(pins.GetNumPins(), expected);
            BoolM1D bTimeOut = TMU.Wait(pins);
            CHECK_EQUAL(false, bTimeOut);

            if (systemType == XSERIES_SYS) {
              TIME.Wait(0.01);
            }

            if (samples > 1)
            {
              TMU.ReadMeasureSamples(pins, resultsM2D, simValM1D);
            //  shouldn't need Abs below but so it works across testers
            //  in various states of calibration, etc.
            //  while not desireable, this is only a HUT intended to test syntax and not
            //  a checker intended to test hardware so if the result hits the expected value,
            //  even if absolute value is needed, declare it good
            //
              CHECK_CLOSE(MATH.Abs(expected), MATH.Abs(resultsM2D), tolerance);
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        resultsM2D = " << resultsM2D << endl;
#endif
            }
            else
            {
              TMU.ReadMeasureAverage(pins, results, simValM1D);
            //  shouldn't need Abs below but so it works across testers
            //  in various states of calibration, etc.
            //  while not desireable, this is only a HUT intended to test syntax and not
            //  a checker intended to test hardware so if the result hits the expected value,
            //  even if absolute value is needed, declare it good
            //
              CHECK_CLOSE(MATH.Abs(expected), MATH.Abs(results), tolerance);
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        results    = " << results  << endl;
#endif
            }

            if (trigType == TMU_TRIGGER_ON_SYNCREF)
            {
              SYS.DisconnectSyncRef (syncPin);
            }

            VI.ForceV (viPins, 0 V);
          }
//          cout << endl;
        }
      }
    }

    if (systemType == XSERIES_SYS) {
      CbitOpen(cbits);
      TIME.Wait(0.1);
    }

    TMU.Disconnect(tmuA12B12);
    TMU.Disconnect(tmuTrigs);

    if (systemType == XSERIES_SYS) {
      VI.SetRailsV(viPins, 10.0, -10.0);
      VI.Wait(viPins);
    }

    VI.Gate(viPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(digTrigSigs);
    VI.Disconnect(viPins);
} // TEST(SetPulseWidthTimeMeasureTest_100V_BufferedPath)
#endif

#ifdef  MEASURE_RISE_FALL_TIME_DIG
TEST(MeasureRiseFallTime_DIG)
{
    if (isSim())
      return;
    cout << "********* Test MeasureRiseFallTime_DIG" << endl;
    SystemTypes systemType = getSystemType();

    RiseFallTestVal testVals_DMDx[] =
    {
        {"tmuA34DP", "tmuA34DP",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuA34DP", "tmuA34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34DP", "tmuA34DP",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuA34DP", "tmuB34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34DP", "tmuTrig34",   TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34DP", "tmuB34DP",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuB34DP", "tmuB34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34DP", "tmuB34DP",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuB34DP", "tmuA34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34DP", "tmuTrig34",   TMU_TRIGGER_ON_PIN,     1, 1.0e-6}
    };

    RiseFallTestVal testVals_XS[] =
    {
        {"tmuA34", "tmuA34",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuA34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuB34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 1.0e-6}
    };

    const int num_testVals_DMDx = sizeof( testVals_DMDx ) / sizeof( testVals_DMDx[ 0 ] );
    const int num_testVals_XS = sizeof( testVals_XS ) / sizeof( testVals_XS[ 0 ] );
    int num_testVals = 0;

    RiseFallTestVal *testVals;

    PinML tmuDigPins("tmuDigPins");

    if (systemType == PHX_SYS) {
      num_testVals = num_testVals_DMDx;
    } else { // systemType = XSERIES_SYS
      num_testVals = num_testVals_XS;
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels1", "Setup1");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {

      int measureTypeSize = 2;
      TMU_MEASURE_TYPE measureType[2] = {TMU_MEASURE_RISE_TIME, TMU_MEASURE_FALL_TIME};
      DIGITAL.Connect(tmuDigPins, DIGITAL_DCL_TO_DUT);
      TMU.SetTimeout(1.0); // 1 Sec
      for (int nMeasType = 0; nMeasType < 2; nMeasType++)
      {
//      cout << "Measure Type = " << nMeasType;
        for (int i=0; i<num_testVals; i++ )
        {
          if (systemType == PHX_SYS) {
            testVals = testVals_DMDx + i;
          } else { // systemType = XSERIES_SYS
            testVals = testVals_XS + i;
          }
//          cout << "   i = " << i;
          TMU_TRIGGER_TYPE trigType = testVals->trigType;
          int samples = testVals->samples;
          double trigDelay = testVals->triggerDelay;

          if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
            continue;

#ifdef  DEBUGGING
          printf( "\t ==== tmuPins %-10s  : tmuTrigPins %-10s : trigType %2d : samples %2d : trigDelay %9.6f\n",
                testVals->tmuPins, testVals->tmuTrigPins, testVals->trigType, testVals->samples, testVals->triggerDelay );
#endif

          PinML pins(testVals->tmuPins);
          PinML trigPins(testVals->tmuTrigPins);

          TMU.SetRange(pins, 2.5, -2.5);
          TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
          TMU.Connect(pins, TMU_DIRECT_TO_DUT);
          TMU.SetVohVol(pins, 1.1, 0.4);
          if (trigType == TMU_TRIGGER_IMMEDIATE)
            TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE); // by default tmu_rising_edge
          else if (trigType == TMU_TRIGGER_ON_PIN)
          {
            if (!strcmp(testVals->tmuTrigPins, "tmuTrig34"))
            {
              TMU.SetRange(trigPins, 1.1, 0.4);
              TMU.SetFilter(trigPins, TMU_FILTER_BYPASS, 0.0);
              TMU.Connect(trigPins, TMU_DIRECT_TO_DUT);
              TMU.SetVtrig(trigPins, 0.6);
            }
            else if (strcmp(testVals->tmuPins, testVals->tmuTrigPins))
            {
              TMU.SetRange(trigPins, 2.5, -2.5);
              TMU.SetFilter(trigPins, TMU_FILTER_BYPASS, 0.0);
              TMU.Connect(trigPins, TMU_DIRECT_TO_DUT);
              TMU.SetVohVol(trigPins, 1.1, 0.4);
            }
            TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
          }
          TMU.SetTriggerTimeDelay(pins, trigDelay);

          double minExpected = 0.5e-9;
          double maxExpected = 15.0e-9;

          TIME.Wait(0.1);

          DIGITAL.StartPattern ("MyPattern.PatSTSingleShot");

          FloatM1D results;
          FloatM2D resultsM2D;
          FloatM simValM((maxExpected - minExpected) / 2);
          if (samples > 1)
          {
            if (measureType[nMeasType] == TMU_MEASURE_RISE_TIME)
                TMU.MeasureRiseTime(pins, samples, resultsM2D, simValM);
            else
                TMU.MeasureFallTime(pins, samples, resultsM2D, simValM);
            CHECK_RANGE(minExpected, maxExpected, resultsM2D);
#ifdef	SHOW_DATA
			cout << "\t #####  minExpected = " << minExpected << endl;
			cout << "\t        maxExpected = " << maxExpected << endl;
			cout << "\t        resultsM2D  = " << resultsM2D << endl;
#endif
          }
          else
          {
            if (measureType[nMeasType] == TMU_MEASURE_RISE_TIME)
                TMU.MeasureRiseTime(pins, results, simValM);
            else
                TMU.MeasureFallTime(pins, results, simValM);
            CHECK_RANGE(minExpected, maxExpected, results);
#ifdef	SHOW_DATA
			cout << "\t #####  minExpected = " << minExpected << endl;
			cout << "\t        maxExpected = " << maxExpected << endl;
			cout << "\t        results     = " << results << endl;
#endif
          }

          DIGITAL.AbortPattern ();
          TMU.Disconnect(pins);
          if (trigType == TMU_TRIGGER_ON_PIN)
          {
            if (strcmp(testVals->tmuPins, testVals->tmuTrigPins))
            {
              TMU.Disconnect(trigPins);
            }
          }
        }
//        cout << endl;
      }
        DIGITAL.Disconnect(tmuDigPins, DIGITAL_ALL_PATHS);
    }
} // TEST(MeasureRiseFallTime_DIG)
#endif

#ifdef  MEASURE_RISE_FALL_TIME_DIG_AB
TEST(MeasureRiseFallTime_DIG_AB)
{
    if (isSim())
      return;
    cout << "********* Test MeasureRiseFallTime_DIG_AB" << endl;
    SystemTypes systemType = getSystemType();

    RiseFallTestVal testVals_DMDx[] =
    {
        {"groupTmu_A34_B34_dmdx", "groupTmu_A34_B34_dmdx",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"groupTmu_A34_B34_dmdx", "groupTmu_A34_B34_dmdx",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"groupTmu_A34_B34_dmdx", "groupTmu_A34_B34_dmdx",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"groupTmu_A34_B34_dmdx", "groupTmu_B34_A34_dmdx",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"groupTmu_B34_A34_dmdx", "groupTmu_B34_A34_dmdx",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"groupTmu_B34_A34_dmdx", "groupTmu_B34_A34_dmdx",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"groupTmu_B34_A34_dmdx", "groupTmu_B34_A34_dmdx",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"groupTmu_B34_A34_dmdx", "groupTmu_A34_B34_dmdx",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6}
    };

    RiseFallTestVal testVals_XS[] =
    {
        {"groupTmu_A34_B34_xs", "groupTmu_A34_B34_xs",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"groupTmu_A34_B34_xs", "groupTmu_A34_B34_xs",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"groupTmu_A34_B34_xs", "groupTmu_A34_B34_xs",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"groupTmu_A34_B34_xs", "groupTmu_B34_A34_xs",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"groupTmu_B34_A34_xs", "groupTmu_B34_A34_xs",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"groupTmu_B34_A34_xs", "groupTmu_B34_A34_xs",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"groupTmu_B34_A34_xs", "groupTmu_B34_A34_xs",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"groupTmu_B34_A34_xs", "groupTmu_A34_B34_xs",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6}
    };

    const int num_testVals_DMDx = sizeof( testVals_DMDx ) / sizeof( testVals_DMDx[ 0 ] );
    const int num_testVals_XS = sizeof( testVals_XS ) / sizeof( testVals_XS[ 0 ] );
    int num_testVals = 0;

    RiseFallTestVal *testVals;

    PinML tmuDigPins("tmuDigPins");

    if (systemType == PHX_SYS) {
      num_testVals = num_testVals_DMDx;
    } else { // systemType = XSERIES_SYS
      num_testVals = num_testVals_XS;
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels1", "Setup1");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {

      int measureTypeSize = 2;
      TMU_MEASURE_TYPE measureType[2] = {TMU_MEASURE_RISE_TIME, TMU_MEASURE_FALL_TIME};
      DIGITAL.Connect(tmuDigPins, DIGITAL_DCL_TO_DUT);
      TMU.SetTimeout(1.0); // 1 Sec
      for (int nMeasType = 0; nMeasType < 2; nMeasType++)
      {
//      cout << "Measure Type = " << nMeasType;
        for (int i=0; i<num_testVals; i++ )
        {
          if (systemType == PHX_SYS) {
            testVals = testVals_DMDx + i;
          } else { // systemType = XSERIES_SYS
            testVals = testVals_XS + i;
          }
//          cout << " " << i;
          TMU_TRIGGER_TYPE trigType = testVals->trigType;
          int samples = testVals->samples;
          double trigDelay = testVals->triggerDelay;

          if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
            continue;

#ifdef  DEBUGGING
        printf( "\t ==== tmuPins %-10s  : tmuTrigPins %-10s : trigType %2d : samples %2d : trigDelay %9.6f\n",
            testVals->tmuPins, testVals->tmuTrigPins, testVals->trigType, testVals->samples, testVals->triggerDelay );
#endif

          PinML pins(testVals->tmuPins);
          PinML trigPins(testVals->tmuTrigPins);

          TMU.SetRange(pins, 2.5, -2.5);
          TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
          TMU.Connect(pins, TMU_DIRECT_TO_DUT);
          TMU.SetVohVol(pins, 1.1, 0.4);
          if (trigType == TMU_TRIGGER_IMMEDIATE)
            TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
          else if (trigType == TMU_TRIGGER_ON_PIN)
          {
            if (strcmp(testVals->tmuPins, testVals->tmuTrigPins))
            {
              TMU.SetRange(trigPins, 2.5, -2.5);
              TMU.SetFilter(trigPins, TMU_FILTER_BYPASS, 0.0);
              TMU.Connect(trigPins, TMU_DIRECT_TO_DUT);
              TMU.SetVohVol(trigPins, 1.1, 0.4);
            }
            TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
          }
          TMU.SetTriggerTimeDelay(pins, trigDelay);

          double minExpected = 0.5e-9;
          double maxExpected = 15.0e-9;

          TIME.Wait(0.1);

          DIGITAL.StartPattern ("MyPattern.PatSTSingleShot");

          FloatM1D results;
          FloatM2D resultsM2D;
          FloatM simValM((maxExpected - minExpected) / 2);
          if (samples > 1)
          {
            if (measureType[nMeasType] == TMU_MEASURE_RISE_TIME)
                TMU.MeasureRiseTime(pins, samples, resultsM2D, simValM);
            else
                TMU.MeasureFallTime(pins, samples, resultsM2D, simValM);
            CHECK_RANGE(minExpected, maxExpected, resultsM2D);
#ifdef	SHOW_DATA
			cout << "\t #####  minExpected = " << minExpected << endl;
			cout << "\t        maxExpected = " << maxExpected << endl;
			cout << "\t        resultsM2D  = " << resultsM2D << endl;
#endif
          }
          else
          {
            if (measureType[nMeasType] == TMU_MEASURE_RISE_TIME)
                TMU.MeasureRiseTime(pins, results, simValM);
            else
                TMU.MeasureFallTime(pins, results, simValM);
            CHECK_RANGE(minExpected, maxExpected, results);
#ifdef	SHOW_DATA
			cout << "\t #####  minExpected = " << minExpected << endl;
			cout << "\t        maxExpected = " << maxExpected << endl;
			cout << "\t        results     = " << results    << endl;
#endif
          }

          DIGITAL.AbortPattern ();

          TMU.Disconnect(pins);
          if (trigType == TMU_TRIGGER_ON_PIN)
          {
            if (strcmp(testVals->tmuPins, testVals->tmuTrigPins))
            {
              TMU.Disconnect(trigPins);
            }
          }
        }
//        cout << endl;
      }
        DIGITAL.Disconnect(tmuDigPins, DIGITAL_ALL_PATHS);
    }
} // TEST(MeasureRiseFallTime_DIG_AB)
#endif

#ifdef  MEASURE_PULSE_WIDTH_TIME_DIG
TEST(MeasurePulseWidthTime_DIG)
{
    if (isSim())
      return;
    cout << "********* Test MeasurePulseWidthTime_DIG" << endl;
    SystemTypes systemType = getSystemType();

    RiseFallTestVal testVals_DMDx[] =
    {
        {"tmuA34DP", "tmuA34DP",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuA34DP", "tmuA34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34DP", "tmuA34DP",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuA34DP", "tmuB34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34DP", "tmuTrig34",   TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34DP", "tmuB34DP",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuB34DP", "tmuB34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34DP", "tmuB34DP",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuB34DP", "tmuA34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34DP", "tmuTrig34",   TMU_TRIGGER_ON_PIN,     1, 1.0e-6}
    };

    RiseFallTestVal testVals_XS[] =
    {
        {"tmuA34", "tmuA34",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuA34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuB34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 1.0e-6}
    };

    const int num_testVals_DMDx = sizeof( testVals_DMDx ) / sizeof( testVals_DMDx[ 0 ] );
    const int num_testVals_XS = sizeof( testVals_XS ) / sizeof( testVals_XS[ 0 ] );
    int num_testVals = 0;

    RiseFallTestVal *testVals;

    double tolerance_factor = 0.0;

    char refTmuPins_DMDx[] = "tmuA34DP";
    char refTmuPins_XS[]   = "tmuA34";
    char* refTmuPins;

    PinML tmuDigPins("tmuDigPins");

    const double period = 200.0e-5;
    const double posA   =  80.0e-5;
    const double negA   = 120.0e-5;
    const double posB   =  50.0e-5;
    const double negB   = 150.0e-5;

    if (systemType == PHX_SYS) {
      num_testVals = num_testVals_DMDx;
      refTmuPins = &refTmuPins_DMDx[0];
      tolerance_factor = 0.1;
    } else { // systemType = XSERIES_SYS
      num_testVals = num_testVals_XS;
      refTmuPins = &refTmuPins_XS[0];
      tolerance_factor = 0.25;
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels1", "Setup1");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
      int measureTypeSize = 2;
      DIGITAL.Connect(tmuDigPins, DIGITAL_DCL_TO_DUT);

        TMU_EDGE_TYPE edgeType[2] = {TMU_RISING_EDGE, TMU_FALLING_EDGE};

        TMU.SetTimeout(1.0); // 1 Sec
        for (int edgeIdx = 0; edgeIdx < 2; edgeIdx++)
        {
          TMU_EDGE_TYPE startEdge = edgeType[edgeIdx];
          for (int i=0; i<num_testVals; i++ )
          {
            if (systemType == PHX_SYS) {
              testVals = testVals_DMDx + i;
            } else { // systemType = XSERIES_SYS
              testVals = testVals_XS + i;
            }

            TMU_TRIGGER_TYPE trigType = testVals->trigType;
            int samples = testVals->samples;
            double trigDelay = testVals->triggerDelay;

            if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
              continue;

#ifdef  DEBUGGING
        printf( "\t ==== tmuPins %-10s  : tmuTrigPins %-10s : trigType %2d : samples %2d : trigDelay %9.6f\n",
              testVals->tmuPins, testVals->tmuTrigPins, testVals->trigType, testVals->samples, testVals->triggerDelay );
#endif

            PinML pins(testVals->tmuPins);
            PinML trigPins(testVals->tmuTrigPins);

            TMU.SetRange(pins, 2.5, -2.5);
            TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
            TMU.Connect(pins, TMU_DIRECT_TO_DUT);
            TMU.SetVohVol(pins, 1.1, 0.4);
            if (trigType == TMU_TRIGGER_IMMEDIATE)
              TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
            else if (trigType == TMU_TRIGGER_ON_PIN)
            {
              TMU_EDGE_TYPE trigEdge = (startEdge == TMU_RISING_EDGE) ? TMU_FALLING_EDGE : TMU_RISING_EDGE;
              if (startEdge == TMU_RISING_EDGE)
                trigEdge = TMU_FALLING_EDGE;
              else
              {
                trigEdge = TMU_RISING_EDGE;
                trigDelay = posA / 2;
              }
              if (!strcmp(testVals->tmuTrigPins, "tmuTrig34"))
              {
                TMU.SetRange(trigPins, 1.1, 0.4);
                TMU.SetFilter(trigPins, TMU_FILTER_BYPASS, 0.0);
                TMU.Connect(trigPins, TMU_DIRECT_TO_DUT);
                TMU.SetVtrig(trigPins, 0.6);
              }
              else if (strcmp(testVals->tmuPins, testVals->tmuTrigPins))
              {
                TMU.SetRange(trigPins, 2.5, -2.5);
                TMU.SetFilter(trigPins, TMU_FILTER_BYPASS, 0.0);
                TMU.Connect(trigPins, TMU_DIRECT_TO_DUT);
                TMU.SetVohVol(trigPins, 1.1, 0.4);
              }
              TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, trigEdge);
            }
            TMU.SetTriggerTimeDelay(pins, trigDelay);

            double expected;
            if ((trigType == TMU_TRIGGER_ON_PIN) && (strcmp(testVals->tmuTrigPins, "tmuTrig34")))
            {
              if (!strcmp(testVals->tmuPins, refTmuPins))
                expected = (startEdge == TMU_RISING_EDGE) ? posA : negA;
              else
                expected = (startEdge == TMU_RISING_EDGE) ? posB : negB;
            }
            else
            {
                if (!strcmp(testVals->tmuPins, refTmuPins))
                  expected = (startEdge == TMU_RISING_EDGE) ? posA : -posA;
                else
                  expected = (startEdge == TMU_RISING_EDGE) ? posB : -posB;
            }

            double tolerance = fabs(expected) * tolerance_factor;

            TIME.Wait(0.1);

            DIGITAL.StartPattern ("MyPattern.PatSTSingleShot");

            FloatM1D results;
            FloatM2D resultsM2D;
            FloatM simValM(expected);
            if (samples > 1)
            {
              TMU.MeasurePulseWidth(pins, startEdge, TMU_CMP_LOW, TMU_CMP_LOW,samples, resultsM2D, simValM);
              CHECK_CLOSE(expected, resultsM2D, tolerance);
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        resultsM2D = " << resultsM2D << endl;
				cout << "\t        tolerance  = " << tolerance << endl;
#endif
            }
            else
            {
              if (systemType == PHX_SYS) {
                TMU.MeasurePulseWidth(pins, startEdge, TMU_CMP_HIGH, TMU_CMP_HIGH,results, simValM);
              } else { // systemType = XSERIES_SYS
                TMU.MeasurePulseWidth(pins, startEdge, TMU_CMP_LOW, TMU_CMP_LOW,results, simValM);
              }
              CHECK_CLOSE( expected, results, tolerance );
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        results    = " << results  << endl;
				cout << "\t        tolerance  = " << tolerance << endl;
#endif
            }

            DIGITAL.AbortPattern ();
            TMU.Disconnect(pins);
            if (trigType == TMU_TRIGGER_ON_PIN)
            {
              if (strcmp(testVals->tmuPins, testVals->tmuTrigPins))
              {
                TMU.Disconnect(trigPins);
              }
            }
          }
        }
      DIGITAL.Disconnect(tmuDigPins, DIGITAL_ALL_PATHS);
    }
} // TEST(MeasurePulseWidthTime_DIG)
#endif

#ifdef  MEASURE_DELAY_DIG
TEST(MeasureDelay_DIG)
{
    if (isSim())
      return;
    cout << "********* Test MeasureDelay_DIG" << endl;
    SystemTypes systemType = getSystemType();

    RiseFallTestVal testVals_DMDx[] =
    {
        {"tmuA34DP", "tmuA34DP",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuA34DP", "tmuA34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34DP", "tmuA34DP",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuA34DP", "tmuB34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34DP", "tmuTrig34",   TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34DP", "tmuB34DP",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuB34DP", "tmuB34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34DP", "tmuB34DP",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuB34DP", "tmuA34DP",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34DP", "tmuTrig34",   TMU_TRIGGER_ON_PIN,     1, 1.0e-6}
    };

    RiseFallTestVal testVals_XS[] =
    {
        {"tmuA34", "tmuA34",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34", "tmuA34",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuA34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuA34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_IMMEDIATE,  1, 3.0e-3},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34", "tmuB34",    TMU_TRIGGER_ON_PIN,     5, 1.0e-6},
        {"tmuB34", "tmuA34",    TMU_TRIGGER_ON_PIN,     1, 1.0e-6},
        {"tmuB34", "tmuTrig34", TMU_TRIGGER_ON_PIN,     1, 1.0e-6}
    };

    const int num_testVals_DMDx = sizeof( testVals_DMDx ) / sizeof( testVals_DMDx[ 0 ] );
    const int num_testVals_XS = sizeof( testVals_XS ) / sizeof( testVals_XS[ 0 ] );
    int num_testVals = 0;

    RiseFallTestVal *testVals;

    double tolerance_factor = 0.0;

    char TmuA34_DMDx[] = "tmuA34DP";
    char TmuA34_XS[]   = "tmuA34";
    char* pTmuA34;

    char TmuB34_DMDx[] = "tmuB34DP";
    char TmuB34_XS[]   = "tmuB34";
    char* pTmuB34;

    PinML tmuDigPins("tmuDigPins");

    const double period = 200.0e-5;
    const double taRise = 0.0;
    const double taFall = 80.0e-5;
    const double tbRise = 20.0e-5;
    const double tbFall = 70.0e-5;

    if (systemType == PHX_SYS) {
      num_testVals = num_testVals_DMDx;
      pTmuA34 = &TmuA34_DMDx[0];
      pTmuB34 = &TmuB34_DMDx[0];
      tolerance_factor = 0.1;
    } else { // systemType = XSERIES_SYS
      num_testVals = num_testVals_XS;
      pTmuA34 = &TmuA34_XS[0];
      pTmuB34 = &TmuB34_XS[0];
      tolerance_factor = 0.25;
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels1", "Setup1");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {

      int measureTypeSize = 2;
      DIGITAL.Connect(tmuDigPins, DIGITAL_DCL_TO_DUT);

      TMU_EDGE_TYPE edgeType[2] = {TMU_RISING_EDGE, TMU_FALLING_EDGE};

      TMU.SetTimeout(1.0); // 1 Sec
        for (int edgeIdxA = 0; edgeIdxA < 2; edgeIdxA++)
        {
          TMU_EDGE_TYPE edgeA = edgeType[edgeIdxA];
          double tA = (edgeA == TMU_RISING_EDGE) ? taRise : taFall;
          for (int edgeIdxB = 0; edgeIdxB < 2; edgeIdxB++)
          {
              TMU_EDGE_TYPE edgeB = edgeType[edgeIdxB];
              double tB = (edgeB == TMU_RISING_EDGE) ? tbRise : tbFall;

#ifdef  DEBUGGING
            cout << "    A12 " << ((edgeA == TMU_RISING_EDGE) ? "Rising  " : "Falling ");;
            cout << " :  B12 " << ((edgeB == TMU_RISING_EDGE) ? "Rising  " : "Falling ") <<  endl;;
#endif

            for (int i=0; i<num_testVals; i++ )
            {
              if (systemType == PHX_SYS) {
                testVals = testVals_DMDx + i;
              } else { // systemType = XSERIES_SYS
                testVals = testVals_XS + i;
              }
              double aTime = tA;
              double bTime = tB;
              TMU_TRIGGER_TYPE trigType = testVals->trigType;
              int samples = testVals->samples;
              double trigDelay = testVals->triggerDelay;

              if (isSim() && (trigType == TMU_TRIGGER_ON_SYNCREF))
                continue;

#ifdef  DEBUGGING
          printf( "\t ==== tmuPins %-10s  : tmuTrigPins %-10s : trigType %2d : samples %2d : trigDelay %9.6f\n",
              testVals->tmuPins, testVals->tmuTrigPins, testVals->trigType, testVals->samples, testVals->triggerDelay );
#endif

              PinML pins(testVals->tmuPins);
              PinML refPins(strcmp(testVals->tmuPins, pTmuA34) ? pTmuA34 : pTmuB34);
              PinML trigPins(testVals->tmuTrigPins);

              TMU.SetRange(pins, 2.5, -2.5);
              TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
              TMU.Connect(pins, TMU_DIRECT_TO_DUT);
              TMU.SetVohVol(pins, 1.1, 0.4);

              TMU.SetRange(refPins, 2.5, -2.5);
              TMU.SetFilter(refPins, TMU_FILTER_BYPASS, 0.0);
              TMU.Connect(refPins, TMU_DIRECT_TO_DUT);
              TMU.SetVohVol(refPins, 1.1, 0.4);

              if (trigType == TMU_TRIGGER_IMMEDIATE)
                TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
              else if (trigType == TMU_TRIGGER_ON_PIN)
              {
                TMU_EDGE_TYPE trigEdge = TMU_RISING_EDGE;
                if (!strcmp(testVals->tmuTrigPins, pTmuA34) && edgeA == TMU_RISING_EDGE)
                {
                  trigEdge = TMU_FALLING_EDGE;
                }
                else if (!strcmp(testVals->tmuTrigPins, pTmuB34))
                {
                  if (edgeB == TMU_RISING_EDGE)
                  {
                    trigEdge = TMU_FALLING_EDGE;
                    bTime += period;
                  }
                    if (edgeA == TMU_RISING_EDGE)
                      aTime += period;
                  }
                  if (!strcmp(testVals->tmuTrigPins, "tmuTrig34"))
                  {
                    TMU.SetRange(trigPins, 1.1, 0.4);
                    TMU.SetFilter(trigPins, TMU_FILTER_BYPASS, 0.0);
                    TMU.Connect(trigPins, TMU_DIRECT_TO_DUT);
                    TMU.SetVtrig(trigPins, 0.6);
                  }
                  TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, trigEdge);
              }
              TMU.SetTriggerTimeDelay(pins, trigDelay);

              TIME.Wait(0.1);

              DIGITAL.StartPattern ("MyPattern.PatSTSingleShot");

              FloatM1D results;
              FloatM2D resultsM2D;
              double expected = 0;
              if (samples > 1)
              {
                if (!strcmp(testVals->tmuPins, pTmuA34))
                {
                  expected = aTime - bTime;
                  TMU.MeasureDelay(pins, refPins, edgeB, TMU_CMP_LOW, edgeA, TMU_CMP_LOW, samples, resultsM2D, FloatM(expected));
                }
                else
                {
                  expected = bTime - aTime;
                  TMU.MeasureDelay(pins, refPins, edgeA, TMU_CMP_LOW, edgeB, TMU_CMP_LOW, samples, resultsM2D, FloatM(expected));
                }
                  double tolerance = fabs(expected) * tolerance_factor;
                CHECK_CLOSE(expected, resultsM2D, tolerance);
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        resultsM2D = " << resultsM2D << endl;
				cout << "\t        tolerance  = " << tolerance << endl;
#endif
              }
              else
              {
                if (!strcmp(testVals->tmuPins, pTmuA34))
                {
                  expected = aTime - bTime;
                  if (systemType == PHX_SYS) {
                    TMU.MeasureDelay(pins, refPins, edgeB, TMU_CMP_HIGH, edgeA, TMU_CMP_HIGH, results, FloatM(expected));
                  } else { // systemType = XSERIES_SYS
                    TMU.MeasureDelay(pins, refPins, edgeB, TMU_CMP_LOW, edgeA, TMU_CMP_LOW, results, FloatM(expected));
                  }
                }
                else
                {
                  expected = bTime - aTime;
                  if (systemType == PHX_SYS) {
//                    TMU.MeasureDelay(pins, refPins, edgeA, TMU_CMP_LOW, edgeB, TMU_CMP_LOW, results, FloatM(expected));
                    TMU.MeasureDelay(pins, refPins, edgeA, TMU_CMP_LOW, edgeB, TMU_CMP_HIGH, results, FloatM(expected));
                  } else { // systemType = XSERIES_SYS
                    TMU.MeasureDelay(pins, refPins, edgeA, TMU_CMP_LOW, edgeB, TMU_CMP_LOW, results, FloatM(expected));
                  }
                }
                  double tolerance = fabs(expected) * tolerance_factor;
                CHECK_CLOSE( expected, results, tolerance );
#ifdef	SHOW_DATA
				cout << "\t #####  expected   = " << expected << endl;
				cout << "\t        results    = " << results  << endl;
				cout << "\t        tolerance  = " << tolerance << endl;
#endif
              }

              DIGITAL.AbortPattern ();
              TMU.Disconnect(pins);
              TMU.Disconnect(refPins);
              if (trigType == TMU_TRIGGER_ON_PIN)
              {
                if (strcmp(testVals->tmuPins, testVals->tmuTrigPins))
                {
                  TMU.Disconnect(trigPins);
                }
              }
            }
          }
        }
      DIGITAL.Disconnect(tmuDigPins, DIGITAL_ALL_PATHS);
    }
} // TEST(MeasureDelay_DIG)
#endif

#ifdef  SET_FREQUENCY_MEASURE_ALL_VARIANTS
TEST(SetFrequencyMeasure_AllVariants)
{
    if (isSim())
        return;
    cout << "********* SetFrequencyMeasure_AllVariants\n";
    SystemTypes systemType = getSystemType();

/*  These tables are not used in code

    FreqPeriodTestVal testValsT_DMDx[] =
    {
        {"tmuA12DP", "tmuA12DP",   TMU_TRIGGER_IMMEDIATE , 1},
        {"tmuA12DP", "tmuA12DP",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuA12DP", "tmuA12DP",   TMU_TRIGGER_ON_PIN,     10},
        {"tmuA12DP", "tmuB12DP",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuA12DP", "tmuTrig12",  TMU_TRIGGER_ON_PIN,     1},
        {"tmuA12DP", "tmuA12DP",   TMU_TRIGGER_ON_SYNCREF, 1},
        {"tmuB12DP", "tmuB12DP",   TMU_TRIGGER_IMMEDIATE,  1},
        {"tmuB12DP", "tmuB12DP",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuB12DP", "tmuB12DP",   TMU_TRIGGER_ON_PIN,     10},
        {"tmuB12DP", "tmuA12DP",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuB12DP", "tmuTrig12",  TMU_TRIGGER_ON_PIN,     1},
        {"tmuB12DP", "tmuB12DP",   TMU_TRIGGER_ON_SYNCREF, 1},
        {"End"}
    };

    FreqPeriodTestVal testValsT_XS[] =
    {
        {"tmuA12", "tmuA12",   TMU_TRIGGER_IMMEDIATE , 1},
        {"tmuA12", "tmuA12",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuA12", "tmuA12",   TMU_TRIGGER_ON_PIN,    10},
        {"tmuA12", "tmuB12",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuA12", "tmuTrig12",TMU_TRIGGER_ON_PIN,     1},
        {"tmuA12", "tmuA12",   TMU_TRIGGER_ON_SYNCREF, 1},
        {"tmuB12", "tmuB12",   TMU_TRIGGER_IMMEDIATE,  1},
        {"tmuB12", "tmuB12",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuB12", "tmuB12",   TMU_TRIGGER_ON_PIN,    10},
        {"tmuB12", "tmuA12",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuB12", "tmuTrig12",TMU_TRIGGER_ON_PIN,     1},
        {"tmuB12", "tmuB12",   TMU_TRIGGER_ON_SYNCREF, 1},
        {"End"}
    };
*/
    FreqPeriodTestVal testVals_DMDx[] =
    {
        {"tmuA34DP", "tmuA34DP",   TMU_TRIGGER_IMMEDIATE,  1},
        {"tmuA34DP", "tmuA34DP",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuA34DP", "tmuA34DP",   TMU_TRIGGER_ON_PIN,     10},
        {"tmuA34DP", "tmuB34DP",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuA34DP", "tmuTrig34",  TMU_TRIGGER_ON_PIN,     1},
        {"tmuA34DP", "tmuA34DP",   TMU_TRIGGER_ON_SYNCREF, 1},
        {"tmuB34DP", "tmuB34DP",   TMU_TRIGGER_IMMEDIATE,  1},
        {"tmuB34DP", "tmuB34DP",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuB34DP", "tmuB34DP",   TMU_TRIGGER_ON_PIN,     10},
        {"tmuB34DP", "tmuA34DP",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuB34DP", "tmuTrig34",  TMU_TRIGGER_ON_PIN,     1},
        {"tmuB34DP", "tmuB34DP",   TMU_TRIGGER_ON_SYNCREF, 1}
    };

    FreqPeriodTestVal testVals_XS[] =
    {
        {"tmuA34", "tmuA34",   TMU_TRIGGER_IMMEDIATE,  1},
        {"tmuA34", "tmuA34",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuA34", "tmuA34",   TMU_TRIGGER_ON_PIN,    10},
        {"tmuA34", "tmuB34",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuA34", "tmuTrig34",TMU_TRIGGER_ON_PIN,     1},
        {"tmuA34", "tmuA34",   TMU_TRIGGER_ON_SYNCREF, 1},
        {"tmuB34", "tmuB34",   TMU_TRIGGER_IMMEDIATE,  1},
        {"tmuB34", "tmuB34",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuB34", "tmuB34",   TMU_TRIGGER_ON_PIN,    10},
        {"tmuB34", "tmuA34",   TMU_TRIGGER_ON_PIN,     1},
        {"tmuB34", "tmuTrig34",TMU_TRIGGER_ON_PIN,     1},
        {"tmuB34", "tmuB34",   TMU_TRIGGER_ON_SYNCREF, 1}
    };

    const int num_testVals_DMDx = sizeof( testVals_DMDx ) / sizeof( testVals_DMDx[ 0 ] );
    const int num_testVals_XS = sizeof( testVals_XS ) / sizeof( testVals_XS[ 0 ] );
    int num_testVals = 0;

    FreqPeriodTestVal *testVals;

    StringS SyncTable;
    StringS syncRef;
    PinM  syncPin;
    PinML digPins("groupDigSigs");
    PinML digTrigSigs("DigTrigSigs");
    FloatM ExpectedFreq = 0.05e6; // 50KHz
    FloatM tolerance = ExpectedFreq * 0.01; // 0.3%

    if (systemType == PHX_SYS) {
      num_testVals = num_testVals_DMDx;
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      num_testVals = num_testVals_XS;
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels2", "Setup1", SyncTable);
    CHECK(setupObjects.Valid());

    DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(digTrigSigs, DIGITAL_DCL_TO_DUT);

    DIGITAL.StartPattern ("MyPattern.PatST1");

    for (int i=0; i<num_testVals; i++ )
    {
      if (systemType == PHX_SYS) {
        testVals = testVals_DMDx + i;
      } else { // systemType = XSERIES_SYS
        testVals = testVals_XS + i;
      }
//      cout << i << " ";
      TMU_TRIGGER_TYPE trigType = testVals->trigType;

#ifdef  DEBUGGING
      printf( "\t ==== tmuPins %-10s  : tmuTrigPins %-10s : trigType %2d : samples %2d\n",
            testVals->tmuPins, testVals->tmuTrigPins, testVals->trigType, testVals->samples );
#endif

      PinML pins(testVals->tmuPins);
      PinML trigPins(testVals->tmuTrigPins);
      if (systemType == PHX_SYS) {
        syncPin = strcmp(testVals->tmuPins, "tmuA34DP") ? "trigpinB" : "trigpinA";
        syncRef = strcmp(testVals->tmuPins, "tmuA34DP") ? "MySyncRef_B" : "MySyncRef_A";
      } else { // systemType = XSERIES_SYS
        syncPin = strcmp(testVals->tmuPins, "tmuA34") ? "trigpin" : "trigpinA";
        syncRef = strcmp(testVals->tmuPins, "tmuA34") ? "MySyncRef1" : "MySyncRefA";
      }
      UnsignedM SamplesToAverage(testVals->samples);
      double trigDelay = 5.0e-6;

      TMU.SetRange(pins, 2.5, -2.5);
      if (systemType == PHX_SYS) {
        TMU.SetFilter(pins, TMU_FILTER_LOW_PASS, 1.0e6);
      } else { // systemType = XSERIES_SYS
        TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
      }
      TMU.Connect(pins, TMU_DIRECT_TO_DUT);
      TMU.SetVoh(pins, 1.2, 0.1);
      TMU.SetVol(pins, 0.4, 0.1);

      if (trigType == TMU_TRIGGER_IMMEDIATE)
      {
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE,TMU_RISING_EDGE);
        trigDelay = 100.0e-3;
      }
      else if (trigType == TMU_TRIGGER_ON_PIN)
      {
        if (strcmp(testVals->tmuPins, testVals->tmuTrigPins))
        {
          TMU.SetRange(trigPins, 2.5, -2.5);
          if (systemType == PHX_SYS) {
            TMU.SetFilter(trigPins, TMU_FILTER_LOW_PASS, 1.0e6);
          } else { // systemType = XSERIES_SYS
            TMU.SetFilter(trigPins, TMU_FILTER_BYPASS, 0.0);
          }
          TMU.Connect(trigPins, TMU_DIRECT_TO_DUT);
          if (systemType == PHX_SYS) {
            if (!strcmp(testVals->tmuTrigPins, "tmuTrig34"))
            {
              TMU.SetVtrig(trigPins, 1.0);
            }
            else
            {
                TMU.SetVoh(trigPins, 1.2, 0.1);
                TMU.SetVol(trigPins, 0.4, 0.1);
            }
          }
        }
        if (!strcmp(testVals->tmuTrigPins, "tmuTrig34"))
        {
          if (systemType == XSERIES_SYS) {
            TMU.SetVtrig(trigPins, 1.0, 0.1); //+++ tmuTrig34
          }
          TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
        }
        else
        {
          if (systemType == XSERIES_SYS) {
            TMU.SetVoh(trigPins, 1.2, 0.1);
            TMU.SetVol(trigPins, 0.4, 0.1);
          }
          TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
        }
      }
      else if (trigType == TMU_TRIGGER_ON_SYNCREF)
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRef);


      TMU.SetTriggerTimeDelay(pins, trigDelay);
//      TMU.SetTriggerTimeDelay(trigPins, 1.0e-6);
      TMU.SetTimeout(1.05);


      FloatM1D results(0);
      FloatM1D simValM1D(pins.GetNumPins(), ExpectedFreq);

      TMU.SetFrequencyMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
      CHECK_EQUAL(TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(pins));
      TIME.Wait(0.1);
      TMU.Start(pins);
      if (trigType == TMU_TRIGGER_ON_SYNCREF)
      {
        SYS.ConnectSyncRef (syncPin, syncRef);
        TIME.Wait(0.01);
        SYS.GenerateTrigger(syncPin);
      }
      BoolM1D bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);
      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( ExpectedFreq, results, tolerance );
      dcout << SamplesToAverage  << ": results = " << results << endl;
      if (trigType == TMU_TRIGGER_ON_SYNCREF)
        SYS.DisconnectSyncRef (syncPin);

      TMU.Disconnect(pins);
      TMU.Disconnect(trigPins);

      if (systemType == XSERIES_SYS) {
        TIME.Wait(0.1);
      }
    }
//    cout << endl;

    // disconnect all
    DIGITAL.AbortPattern ();
    DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
    DIGITAL.Disconnect(digTrigSigs, DIGITAL_ALL_PATHS);
}
#endif

#ifdef  SET_FREQUENCY_MEASURE
TEST(SetFrequencyMeasure)
{
    if (isSim())
      return;
    cout << "********* SetFrequencyMeasure\n";
    SystemTypes systemType = getSystemType();

    StringS SyncTable;
    PinML pins;
    PinML digPins("groupDigSigs");
    FloatM ExpectedFreq = 0.05e6; // 50KHz

    if (systemType == PHX_SYS) {
      pins = "groupTmuA_dmdx";
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      pins = "groupTmuA_xs";
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels2", "Setup1", SyncTable);
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
      TMU.SetRange(pins, 2.5, -2.5);
      if (systemType == PHX_SYS) {
        TMU.SetFilter(pins, TMU_FILTER_LOW_PASS, 1.0e6);
      } else { // systemType = XSERIES_SYS
        TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
      }
      TMU.Connect(pins, TMU_DIRECT_TO_DUT);
      TMU.SetVoh(pins, 1.2, 0.1);
      TMU.SetVol(pins, 0.4, 0.1);
      TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
      TMU.SetTriggerTimeDelay(pins, 5.0e-6);
      TMU.SetTimeout(1.05);
      FloatM tolerance = ExpectedFreq * 0.01;
      if (systemType == PHX_SYS) {
        CHECK_EQUAL(pins, TMU.GetMeasureTriggerPins());
      }

      FloatM1D results;
      FloatM1D simValM1D(pins.GetNumPins(), ExpectedFreq);

      DIGITAL.StartPattern ("MyPattern.PatST1");
      DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

      // SetTrigger TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE
      // Simple SetFrequencyMeasure
      TMU.SetFrequencyMeasure(pins, ExpectedFreq);
      TIME.Wait(0.1);
      TMU.Start(pins);
      BoolM1D bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);
      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( ExpectedFreq, results, tolerance );
      dcout << "results = " << results << endl;

      // SetFrequencyMeasure with SamplesToAverage
      UnsignedM SamplesToAverage(1);
      for (int i = 0; i < 4; i++)
      {
          TMU.SetFrequencyMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
          TIME.Wait(0.1);
          TMU.Start(pins);
          bTimeOut = TMU.Wait(pins);
          CHECK_EQUAL(false, bTimeOut);
          TMU.ReadMeasureAverage(pins, results, simValM1D);
          CHECK_CLOSE( ExpectedFreq, results, tolerance );
          dcout << SamplesToAverage  << ": results = " << results << endl;

          results = 0;
          TMU.MeasureFrequency(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage, results, simValM1D);
          CHECK_CLOSE( ExpectedFreq, results, tolerance );
          dcout << "results MeasureFrequency = " << results << endl;

          SamplesToAverage *= 10; // more samples
//           tolerance /= 10;        // less tolerance
      }

      if (systemType == PHX_SYS) {
        results = 0;
        TMU.MeasureFrequency(pins, ExpectedFreq, TMU_FALLING_EDGE, 20, results, simValM1D);
        CHECK_CLOSE( ExpectedFreq, results, tolerance );
        dcout << "results MeasureFrequency = " << results << endl;
      }

      // SetTrigger TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE
      tolerance = ExpectedFreq * 0.01;
      TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);

      if (systemType == PHX_SYS) {
        TMU.SetFrequencyMeasure(pins, ExpectedFreq, TMU_RISING_EDGE);
        CHECK_EQUAL( TMU_NON_MUXED, TMU.GetMuxMode(pins) );
      } else { // systemType = XSERIES_SYS
        TMU.SetFrequencyMeasure(pins, ExpectedFreq);
      }

      TIME.Wait(0.01);
      TMU.Start(pins);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( ExpectedFreq, results, tolerance );
      dcout << "results = " << results << endl;

      // SetTrigger TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE
      DIGITAL.AbortPattern ();
      TIME.Wait(0.1);
      TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE);
      if (systemType == PHX_SYS) {
        TMU.SetFrequencyMeasure(pins, ExpectedFreq, TMU_FALLING_EDGE);
      } else { // systemType = XSERIES_SYS
        TMU.SetFrequencyMeasure(pins, ExpectedFreq);
      }
      TIME.Wait(0.1);
      TMU.Start(pins);

      DIGITAL.StartPattern ("MyPattern.PatST1");  // start pattern after starting measure

      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( ExpectedFreq, results, tolerance );
      dcout << "TMU_TRIGGER_IMMEDIATE results = " << results << endl;

      if (systemType == PHX_SYS) {
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "MySyncRef_A");
      }

      // SetTrigger TMU_TRIGGER_ON_SYNCREF
      PinML trigpin ("trigpinA");
      SamplesToAverage = 100;

      if (systemType == PHX_SYS) {
        SYS.ConnectSyncRef (trigpin, "MySyncRef_A");
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "MySyncRef_A");
      } else { // systemType = XSERIES_SYS
        SYS.ConnectSyncRef (trigpin, "MySyncRefA");
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "MySyncRefA");
      }

      TMU.SetTriggerTimeDelay(pins, 5.0e-6);
      TMU.SetTimeout(0.05); // 50 mSec
      TMU.SetFrequencyMeasure(pins, ExpectedFreq);
      TIME.Wait(0.1);
      TMU.Start(pins);
      if (systemType == XSERIES_SYS) {
        TIME.Wait(0.01);
      }
      SYS.GenerateTrigger (trigpin);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( ExpectedFreq, results, tolerance );
      dcout << "SyncRef results 1 = " << results << endl;

      TMU.SetTimeout(0.05); // 50 mSec
      TMU.SetFrequencyMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
      TIME.Wait(0.1);
      TMU.Start(pins);
      if (systemType == XSERIES_SYS) {
        TIME.Wait(0.01);
      }
      SYS.GenerateTrigger (trigpin);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( ExpectedFreq, results, tolerance );
      dcout << SamplesToAverage << endl;
      dcout << "SyncRef results 2 = " << results << endl;

      // disconnect all
      SYS.DisconnectSyncRef (trigpin);
      DIGITAL.AbortPattern ();
      DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
      TMU.Disconnect(pins);
  }
}
#endif

#ifdef  SET_PERIOD_MEASURE
TEST(SetPeriodMeasure)
{
    if (isSim())
        return;
    cout << "********* SetPeriodMeasure\n";
    SystemTypes systemType = getSystemType();

    StringS SyncTable;
    PinML pins;
    PinML digPins("groupDigSigs");
    FloatM ExpectedFreq = 0.05e6; // 50KHz

    double tolerance_factor = 0.0;

    if (systemType == PHX_SYS) {
      pins = "groupTmuA_dmdx";
      tolerance_factor = 0.01;
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      pins = "groupTmuA_xs";
      tolerance_factor = 0.025;
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels2", "Setup1", SyncTable);
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {

      TMU.SetRange(pins, 2.5, -2.5);
      if (systemType == PHX_SYS) {
        TMU.SetFilter(pins, TMU_FILTER_LOW_PASS, 1.0e6);
      } else { // systemType = XSERIES_SYS
        TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
      }

      TMU.Connect(pins, TMU_DIRECT_TO_DUT);
      TMU.SetVohVol(pins, 1.2, 0.4);
      TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
      TMU.SetTriggerTimeDelay(pins, 5.0e-6);
      TMU.SetTimeout(1.05); // 50 mSec
      double expected = 20.0e-6;  // 2 uSec
      double tolerance = expected * 0.01;

      FloatM1D results;
      FloatM1D simValM1D(pins.GetNumPins(), expected);

      DIGITAL.StartPattern ("MyPattern.PatST1");
      DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

      // SetTrigger TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE
      // Simple SetPeriodMeasure
      TMU.SetPeriodMeasure(pins, ExpectedFreq);
      CHECK_EQUAL(TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pins));
      TIME.Wait(0.1);
      TMU.Start(pins);
      BoolM1D bTimeOut = TMU.Wait(pins);
      CHECK(bTimeOut == false);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( expected, results, tolerance );
      dcout << "results = " << results << endl;

      // SetPeriodMeasure with SamplesToAverage
      UnsignedM SamplesToAverage(1);
      for (int i = 0; i < 4; i++)
      {
        TMU.SetPeriodMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
        TIME.Wait(0.1);
        TMU.Start(pins);
        bTimeOut = TMU.Wait(pins);
        CHECK_EQUAL(false, bTimeOut);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( expected, results, tolerance );
        dcout << SamplesToAverage <<  ": results = " << results << endl;

        results = 0;
        TMU.MeasurePeriod(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage,results,simValM1D);
        CHECK_CLOSE( expected, results, tolerance );
        dcout << "results MeasurePeriod = " << results << endl;

        SamplesToAverage *= 10; // more samples
//        tolerance /= 10;        // less tolerance
      }

      if (systemType == PHX_SYS) {
        results = 0;
        TMU.MeasurePeriod(pins, ExpectedFreq, TMU_FALLING_EDGE, 20, results, simValM1D);
        CHECK_CLOSE( expected, results, tolerance );
        dcout << "results MeasurePeriod = " << results << endl;
      }

      // SetTrigger TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE
      // Simple SetPeriodMeasure
      tolerance = expected * tolerance_factor;
      TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
      if (systemType == PHX_SYS) {
        TMU.SetPeriodMeasure(pins, ExpectedFreq, TMU_RISING_EDGE);
      } else { // systemType = XSERIES_SYS
        TMU.SetPeriodMeasure(pins, ExpectedFreq);
      }
      TIME.Wait(0.01);
      TMU.Start(pins);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( expected, results, tolerance );
      dcout << "results = " << results << endl;

      // SetTrigger TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE
      DIGITAL.AbortPattern ();
      TIME.Wait(0.1);
      TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE);
      if (systemType == PHX_SYS) {
        TMU.SetPeriodMeasure(pins, ExpectedFreq, TMU_FALLING_EDGE);
      } else { // systemType = XSERIES_SYS
        TMU.SetPeriodMeasure(pins, ExpectedFreq);
      }
      TIME.Wait(0.1);
      TMU.Start(pins);

      DIGITAL.StartPattern ("MyPattern.PatST1");  // start pattern after starting measure

      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( expected, results, tolerance );
      dcout << "TMU_TRIGGER_IMMEDIATE results = " << results << endl;

      // SetTrigger TMU_TRIGGER_ON_SYNCREF
      PinML trigpin ("trigpinA");
      SamplesToAverage = 100;

      if (systemType == PHX_SYS) {
        SYS.ConnectSyncRef (trigpin, "MySyncRef_A");
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "MySyncRef_A");
      } else { // systemType = XSERIES_SYS
        SYS.ConnectSyncRef (trigpin, "MySyncRefA");
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "MySyncRefA");
      }

      TMU.SetTriggerTimeDelay(pins, 5.0e-6);
      TMU.SetTimeout(0.05); // 50 mSec
      TMU.SetPeriodMeasure(pins, ExpectedFreq);
      TIME.Wait(0.1);
      TMU.Start(pins);
      if (systemType == XSERIES_SYS) {
        TIME.Wait(0.01);
      }
      SYS.GenerateTrigger (trigpin);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( expected, results, tolerance );
      dcout << "SyncRef results 1 = " << results << endl;

      TMU.SetTimeout(0.05); // 50 mSec
      TMU.SetPeriodMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
      TIME.Wait(0.1);
      TMU.Start(pins);
      if (systemType == XSERIES_SYS) {
        TIME.Wait(0.01);
      }
      SYS.GenerateTrigger (trigpin);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( expected, results, tolerance );
      dcout << expected << endl;
      dcout << "SyncRef results 2 = " << results << endl;

      // disconnect all
      SYS.DisconnectSyncRef (trigpin);
      DIGITAL.AbortPattern ();
      DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
      TMU.Disconnect(pins);
    }
}
#endif

#ifdef  SET_DUTY_CYCLE
TEST(SetDutyCycle)
{
    if (isSim())
        return;

    cout << "********* SetDutyCycleMeasure\n";
    SystemTypes systemType = getSystemType();

    StringS SyncTable;
    PinML pins;
    PinML digPins("groupDigSigs");
    FloatM ExpectedFreq = 0.05e6; // 50KHz

    if (systemType == PHX_SYS) {
      pins = "groupTmuA_dmdx";
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      pins = "groupTmuA_xs";
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels2", "Setup1", SyncTable);
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {

      TMU.SetRange(pins, 25.0, -5.0);
      TMU.SetFilter(pins, TMU_FILTER_LOW_PASS, 1.0e6);
      TMU.Connect(pins, TMU_BUFFERED_TO_DUT);
      TMU.SetVohVol(pins, 1.2, 0.4);
      TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
      TMU.SetTriggerTimeDelay(pins, 5.0e-6);
      TMU.SetTimeout(1.05);
      double expected = 50;
      double tolerance = expected * 0.02;

      FloatM1D results;
      FloatM1D simValM1D(pins.GetNumPins(), expected);

      DIGITAL.StartPattern ("MyPattern.PatST1");
      DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

      // Simple SetDutyCycleMeasure, TMU_RISING_EDGE
      if (systemType == PHX_SYS) {
        TMU.SetDutyCycleMeasure(pins, ExpectedFreq);
      } else { // systemType = XSERIES_SYS
        TMU.SetDutyCycleMeasure(pins, ExpectedFreq,TMU_RISING_EDGE);
      }
      CHECK_EQUAL(TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pins));
      TIME.Wait(0.1);
      TMU.Start(pins);
      BoolM1D bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( expected, results, tolerance );
      dcout << "results = " << results << endl;

      // SetDutyCycleMeasure with SamplesToAverage
      tolerance = expected * 0.02;
      UnsignedM SamplesToAverage(1);
      for (int i = 0; i < 4; i++)
      {
        TMU.SetDutyCycleMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
        TIME.Wait(0.1);
        TMU.Start(pins);
        bTimeOut = TMU.Wait(pins);
        CHECK_EQUAL(false, bTimeOut);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( expected, results, tolerance );
        dcout << SamplesToAverage <<  ": results = " << results << endl;

        results = 0;
        TMU.MeasureDutyCycle(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage,results, simValM1D);
        CHECK_CLOSE( expected, results, tolerance );
        dcout << "results MeasureDutyCycle = " << results << endl;
        SamplesToAverage *= 10; // more samples
        // tolerance /= 2;        // ???  is not became less tolerance
      }

      if (systemType == PHX_SYS) {
        results = 0;
        TMU.MeasureDutyCycle(pins, ExpectedFreq,TMU_FALLING_EDGE,SamplesToAverage,results, simValM1D);
        CHECK_CLOSE( expected, results, tolerance );
        dcout << "results MeasureDutyCycle = " << results << endl;
      }

      // Simple SetDutyCycleMeasure,TMU_FALLING_EDGE
      expected = 50;
      tolerance = expected * 0.02;
      TMU.SetDutyCycleMeasure(pins, ExpectedFreq,TMU_FALLING_EDGE);
      TIME.Wait(0.01);
      TMU.Start(pins);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( expected, results, tolerance );
      dcout << "results = " << results << endl;

      // SetTrigger TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE
      DIGITAL.AbortPattern ();
      TIME.Wait(0.1);
      TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
      TMU.SetDutyCycleMeasure(pins, ExpectedFreq,TMU_RISING_EDGE);
      TIME.Wait(0.1);
      TMU.Start(pins);

      DIGITAL.StartPattern ("MyPattern.PatST1");  // start pattern after starting measure

      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( expected, results, tolerance );
      dcout << "TMU_TRIGGER_IMMEDIATE results = " << results << endl;

      // SetTrigger TMU_TRIGGER_ON_SYNCREF
      PinML trigpin ("trigpinA");
      SamplesToAverage = 100;

      if (systemType == PHX_SYS) {
        SYS.ConnectSyncRef (trigpin, "MySyncRef_A");
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "MySyncRef_A");
      } else { // systemType = XSERIES_SYS
        SYS.ConnectSyncRef (trigpin, "MySyncRefA");
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "MySyncRefA");
      }

      TMU.SetTriggerTimeDelay(pins, 5.0e-6);
      TMU.SetTimeout(0.05); // 50 mSec
      TMU.SetDutyCycleMeasure(pins, ExpectedFreq,TMU_RISING_EDGE);
      TIME.Wait(0.1);
      TMU.Start(pins);
      if (systemType == XSERIES_SYS) {
        TIME.Wait(0.01);
      }
      SYS.GenerateTrigger (trigpin);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( expected, results, tolerance );
      dcout << "SyncRef results 1 = " << results << endl;

      TMU.SetTimeout(0.05); // 50 mSec
      TMU.SetDutyCycleMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
      TIME.Wait(0.1);
      TMU.Start(pins);
      if (systemType == XSERIES_SYS) {
        TIME.Wait(0.01);
      }
      SYS.GenerateTrigger (trigpin);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( expected, results, tolerance );
      dcout << expected << endl;
      dcout << "SyncRef results 2 = " << results << endl;
      // disconnect all
      SYS.DisconnectSyncRef (trigpin);
      DIGITAL.AbortPattern ();
      DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
      TMU.Disconnect(pins);
    }
}
#endif

#ifdef  SET_DIGITIZE_MEASURE
TEST(SetDigitizeMeasure)
{
    if (isSim())
        return;
    cout << "********* SetDigitizeMeasure\n";
    SystemTypes systemType = getSystemType();

    StringS SyncTable;
    PinML pins;
    PinML digPins("groupDigSigs");
    FloatM ExpectedFreq = 0.05e6; // 50KHz

    if (systemType == PHX_SYS) {
      pins = "tmuA12DP";
      SyncTable = "MySyncTable_dmdx";
    } else { // systemType = XSERIES_SYS
      pins = "groupTmuA_xs";
      SyncTable = "MySyncTable_xs";
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels2", "Setup1", SyncTable);
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {

      TMU.SetRange(pins, 25.0, -5.0);
      TMU.SetFilter(pins, TMU_FILTER_LOW_PASS, 1.0e6);
      TMU.Connect(pins, TMU_BUFFERED_TO_DUT);
      TMU.SetVohVol(pins, 1.2, 0.4);
      TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
      TMU.SetTriggerTimeDelay(pins, 5.0e-6);
      TMU.SetTimeout(1.05);

      DIGITAL.StartPattern ("MyPattern.PatST1");
      DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);
      UnsignedM SamplesToCapture;

      // SetDigitizeMeasure with TMU_RISING_EDGE,TMU_DIGITIZE_ABSOLUTE
      double tolerance = 1.0e-6;
      SamplesToCapture = 6;
      FloatM2D results2D(pins.GetNumPins(),6);
      FloatM2D simValM2D(pins.GetNumPins(),6);
      double answersAbs[6] = {0, 10e-06, 20e-6, 30e-6, 40e-6, 50e-6};

      TMU.SetDigitizeMeasure(pins, ExpectedFreq, SamplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE);
      CHECK_EQUAL(TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType(pins));
      CHECK_EQUAL(TMU_DIGITIZE_ABSOLUTE, TMU.GetDigitizeMode(pins));
      TIME.Wait(0.1);
      TMU.Start(pins);
      BoolM1D bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureSamples(pins, results2D, simValM2D);
      for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
      {
          for (int pIndex = 0; pIndex < pins.GetNumPins(); ++pIndex)
          {
            for (int sInd = 0; sInd<6; sInd++)
            {
                double res = results2D[*siter][pIndex][sInd];
                CHECK_CLOSE( answersAbs[sInd], res , tolerance );
                dcout << "TMU_DIGITIZE_ABSOLUTE, TMU_RISING_EDGE " <<  sInd << " " << res << endl;
            }
          }
      }

      TMUStatStruct statsSimulated;
      statsSimulated.Resize(pins.GetNumPins());

      statsSimulated.Min = 0;
      statsSimulated.Max = 50.0e-6;
      statsSimulated.StandDev = 0;
      statsSimulated.EventCount = 6;

      TMUStatStruct stats;
      TMU.ReadMeasureStats(pins, stats, statsSimulated);
      CHECK_EQUAL( 6, stats.EventCount);
//    cout << "Min      = " << stats.Min << endl;
//    cout << "Max      = " << stats.Max << endl;
//    cout << "StandDev = " << stats.StandDev << endl;
//    cout << "EventCount = " << stats.EventCount << endl;
//    cout << endl;

      results2D = 0;
      FloatM2D AnswerAbsM2D(pins.GetNumPins(),6);
      FloatS1D AnswerS1D = initFloatSArray( answersAbs, 6);

      for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        for (int pIndex = 0; pIndex < pins.GetNumPins(); ++pIndex)
          AnswerAbsM2D[*siter][pIndex] = AnswerS1D;

      TMU.MeasureDigitize(pins, ExpectedFreq, SamplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE,results2D, simValM2D);
      CHECK_ARRAY2D_CLOSE( AnswerAbsM2D, results2D , pins.GetNumPins(), 6, tolerance );

      if (systemType == PHX_SYS) {
        TMU.MeasureDigitize(pins, ExpectedFreq, SamplesToCapture, TMU_FALLING_EDGE, TMU_DIGITIZE_ABSOLUTE,results2D, simValM2D);
        CHECK_ARRAY2D_CLOSE( AnswerAbsM2D, results2D , pins.GetNumPins(), 6, tolerance );
      }

      // SetDigitizeMeasure with TMU_FALLING_EDGE,TMU_DIGITIZE_ABSOLUTE
      TMU.SetDigitizeMeasure(pins, ExpectedFreq, SamplesToCapture, TMU_FALLING_EDGE, TMU_DIGITIZE_ABSOLUTE);
      TIME.Wait(0.1);
      TMU.Start(pins);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureSamples(pins, results2D, simValM2D);
      for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
      {
          for (int pIndex = 0; pIndex < pins.GetNumPins(); ++pIndex)
          {
            for (int sInd = 0; sInd<6; sInd++)
            {
                double res = results2D[*siter][pIndex][sInd];
                CHECK_CLOSE( answersAbs[sInd], res , tolerance );
                dcout << "TMU_DIGITIZE_ABSOLUTE, TMU_FALLING_EDGE " <<  sInd << " " << res << endl;
            }
          }
      }

      FloatM1D results;
      FloatM1D simValM1D(pins.GetNumPins(),answersAbs[5]);
      TMU.SetDigitizeMeasure(pins, ExpectedFreq, SamplesToCapture, TMU_RISING_EDGE,TMU_DIGITIZE_ABSOLUTE);
      TIME.Wait(0.1);
      TMU.Start(pins);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureAverage(pins, results, simValM1D);
      CHECK_CLOSE( answersAbs[5], results, tolerance );
      dcout << "results = " << results << endl;


      TMU.SetDigitizeMeasure(pins, ExpectedFreq, SamplesToCapture, TMU_RISING_EDGE,TMU_DIGITIZE_RELATIVE);
      CHECK_EQUAL(TMU_DIGITIZE_RELATIVE, TMU.GetDigitizeMode(pins));
      double answersRel[6] = {0, 10e-06, 10e-06, 10e-06, 10e-06, 10e-06};
      TIME.Wait(0.1);
      TMU.Start(pins);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureSamples(pins, results2D, simValM2D);
      for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
      {
          for (int pIndex = 0; pIndex < pins.GetNumPins(); ++pIndex)
          {
              for (int sInd = 0; sInd < 6; sInd++)
              {
                  double res = results2D[*siter][pIndex][sInd];
                  CHECK_CLOSE( answersRel[sInd], res , tolerance );
                  dcout << "TMU_DIGITIZE_RELATIVE " <<  sInd << " " << res << endl;
              }
          }
      }

      if (systemType == PHX_SYS) {
        TMU.SetTriggerEventDelay(pins, 3);
        simValM1D = answersAbs[3];
        TMU.SetDigitizeMeasure(pins, ExpectedFreq, TMU_DIGITIZE_RELATIVE);
        TIME.Wait(0.1);
        TMU.Start(pins);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( answersAbs[3], results, tolerance );
        dcout << "results = " << results << endl;
        CHECK_EQUAL(3, TMU.GetTriggerEventDelay(pins));
        TMU.SetTriggerEventDelay(pins, 0);

        results2D = 0;
        FloatM2D AnswerRelM2D(pins.GetNumPins(),6);
        AnswerS1D = initFloatSArray( answersRel, 6);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            for (int pIndex = 0; pIndex < pins.GetNumPins(); ++pIndex)
                AnswerRelM2D[*siter][pIndex] = AnswerS1D;
        TMU.MeasureDigitize(pins, ExpectedFreq, SamplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_RELATIVE,results2D, simValM2D);
        CHECK_ARRAY2D_CLOSE( AnswerRelM2D, results2D , pins.GetNumPins(), 6, tolerance );

        TMU.MeasureDigitize(pins, ExpectedFreq, SamplesToCapture, TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE,results2D, simValM2D);
        CHECK_ARRAY2D_CLOSE( AnswerRelM2D, results2D , pins.GetNumPins(), 6, tolerance );
      }

      // SetTrigger TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE
      DIGITAL.AbortPattern ();
      TIME.Wait(0.1);
      TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);

      if (systemType == PHX_SYS) {
        TMU.SetDigitizeMeasure(pins, ExpectedFreq, SamplesToCapture, TMU_DIGITIZE_ABSOLUTE);
      } else { // systemType = XSERIES_SYS
        TMU.SetDigitizeMeasure(pins, ExpectedFreq, SamplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE);
      }

      TIME.Wait(0.1);
      TMU.Start(pins);

      DIGITAL.StartPattern ("MyPattern.PatST1");  // start pattern after starting measure

      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureSamples(pins, results2D, simValM2D);
      for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
      {
          for (int pIndex = 0; pIndex < pins.GetNumPins(); ++pIndex)
          {
            for (int sInd = 0; sInd<6; sInd++)
            {
                double res = results2D[*siter][pIndex][sInd];
                CHECK_CLOSE( answersAbs[sInd], res , tolerance );
                dcout << "TMU_TRIGGER_IMMEDIATE" <<  sInd << " " << res << endl;
            }
          }
      }

      // SetTrigger TMU_TRIGGER_ON_SYNCREF
      PinML trigpin ("trigpinA");

      if (systemType == PHX_SYS) {
        SYS.ConnectSyncRef (trigpin, "MySyncRef_A");
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "MySyncRef_A");
      } else { // systemType = XSERIES_SYS
        SYS.ConnectSyncRef (trigpin, "MySyncRefA");
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "MySyncRefA");
      }

      TMU.SetTimeout(0.05); // 50 mSec
      CHECK_CLOSE( 0.05, TMU.GetTimeout(), QTMP_DATA_TOLERANCE ); // 50 mSec
      TMU.SetDigitizeMeasure(pins, ExpectedFreq, SamplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE);
      TIME.Wait(0.1);
      TMU.Start(pins);
      TIME.Wait(0.01);
      SYS.GenerateTrigger (trigpin);
      bTimeOut = TMU.Wait(pins);
      CHECK_EQUAL(false, bTimeOut);

      TMU.ReadMeasureSamples(pins, results2D, simValM2D);
      for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
      {
          for (int pIndex = 0; pIndex < pins.GetNumPins(); ++pIndex)
          {
            for (int sInd = 0; sInd<6; sInd++)
            {
                double res = results2D[*siter][pIndex][sInd];
                CHECK_CLOSE( answersAbs[sInd], res , tolerance );
                dcout << "SyncRef results " <<  sInd << " " << res << endl;
            }
          }
      }
      // disconnect all
      SYS.DisconnectSyncRef (trigpin);
      DIGITAL.AbortPattern ();
      DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
      TMU.Disconnect(pins);
    }
}
#endif


