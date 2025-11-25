//-----------------------------------------------------------------------------
// pd3xTmuEUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the pd3x tmu driver.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <UTLDigitalSupport.h>


#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"

#include <unit_test/LtxUtso.h>
#include "config/phx_pd3x/PD3xGlobals.h"
#include "tmu/pd3x/pd3xTmu.h"

////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace PHX_PD3x;
using namespace SEG1;
using namespace PD3;
using namespace Cosmos;
using namespace std;

////////////////////////////////////////////////////////////////////////////////
#define  ExtendedValidationTest            1
#define  CheckResourcesTest                1
#define  DefaultsTest                      1
#define  ConstraintsTest                   1
#define  ConnectTest                       1
#define  NegativeTest                      1
#define  MeasureDelayMixedPins             1 
#define  TriggerSetupTest                  1
#define  MeasureSetupTest                  1
#define  TimeStamperRiseFallTimeTest       1
#define  TimeStamperPulseWidthTest         1
#define  TimeStamperDelayTest              1
#define  TimeStamperFrequencyPeriodTest    1
#define  TimeStamperDutyCycleTest          1
#define  TimeStamperDigitizeTest           1
#define  FrequencyByCountTest              1
#define  MiscTest                          1

////////////////////////////////////////////////////////////////////////////////
#if ExtendedValidationTest
////////////////////////////////////////////////////////////////////////////////
TEST(ExtendedValidation)
{
    int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("PD3x");

    UTL_AddValidationTypes ("AllPins", &hwType, 1);  

    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("tmu")->
    GetPropertyManager()->SetExtendedValidation(true);
}
#endif // ExtendedValidationTest

////////////////////////////////////////////////////////////////////////////////
#if CheckResourcesTest
////////////////////////////////////////////////////////////////////////////////
TEST(Check_Resources)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Resources                       " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
    int iDescriptorsCount = utlRMgr->GetDescriptorNum();
    std::cout << "  Resource Descriptors number is \t\t" << iDescriptorsCount << std::endl;
    UTL_RESOURCE_DESCRIPTOR *chkRDcr(NULL);
    for(int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex) {
        UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
        if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), PHX_PD3x::UTL_PHX_HWTYPE_PD3x)) {
            chkRDcr = pTmpRDcr;
            break;
        }
    }
    CHECK(chkRDcr != 0);
    if (chkRDcr != 0) {
        std::cout << "  "<< PHX_PD3x::UTL_PHX_HWTYPE_PD3x << " Resource number = " << chkRDcr->GetResourceNum() << std::endl;
        std::cout << "     Channels per board    = " << chkRDcr->GetNumChannelsPerBoard() << std::endl;
        std::cout << "     Resources per channel = " << chkRDcr->GetNumResourcesPerChannel() << std::endl;
        std::cout << "     First resource is     = " << chkRDcr->GetFirstResource() << std::endl;
        std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
                  << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        int NumInvalidChanneslPerBoard = 16;
        int num_fails = 0;
        int resNum = chkRDcr->GetResourceNum();
        int firstRes = chkRDcr->GetFirstResource();
        UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
        for(int Res = firstRes; Res < (resNum + firstRes); ++Res) {
            bool valid;
            int slot = -1;
            int chnl = -1;
            utlRMgr->GetSlotAndChannel(Res, slot, chnl);
            int instance = utlRMgr->GetInstance(Res);
            const char *rsrcName(utlRMgr->GetResourceName(Res));
            Core::Resource tbusRsrc(rsrcName, &valid);

            const Core::ResourceItem &rItem(tbusRsrc.getFirstResourceItem());
            const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(rItem));
            if (slot     != pinSRec.GetBoardSlot())    valid = false;
            if (chnl     != pinSRec.GetBoardChannel()) valid = false;
            if (instance != pinSRec.GetInstance())     valid = false;

            std::cout <<"  " <<std::setw(20)<< rsrcName
                      <<", Instance=" << std::setw(3) <<instance
                      <<", Pgid=" << std::setw(5) << pinSRec.GetPgid()
                      <<", HwType="<< std::setw(2) << pinSRec.GetHardwareType()
                      <<", PinName="  << pinSRec.GetPinName()
                      <<", TesterBus:RItem="  << rItem.getName()
                      <<", TesterBus:Rsrc= "<< tbusRsrc;

            if (!valid) {
                ++num_fails;
                std::cout << " **NotValid";
            }
            std::cout << std::endl;
        }
        //CHECK(num_fails== ( NumInvalidChanneslPerBoard * (chkRDcr->GetResourceNum()/(chkRDcr->GetNumChannelsPerBoard()*chkRDcr->GetNumResourcesPerChannel()))  )   );
        std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
                  << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    }
}
#endif // CheckResourcesTest

////////////////////////////////////////////////////////////////////////////////
#if DefaultsTest
////////////////////////////////////////////////////////////////////////////////
TEST( Defaults )
{
    std::cout << "Start Defaults TEST ..." << std::endl;

    PinML pins("pinGroup1");
    CHECK( pins.Valid());

    TMU.Initialize(pins);
    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);

    // Trigger

    CHECK_EQUAL( TMU_TRIGGER_NOW, TMU.GetTriggerMode( pins ));
    CHECK_EQUAL( TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ));
    CHECK_EQUAL( PD3x_TMU_TRIGGER_EVENT_DELAY_MIN, TMU.GetTriggerEventDelay( pins ));
    CHECK_EQUAL( "", TMU.GetTriggerSyncRef( pins ));

    // Measure Setup

    CHECK_CLOSE( UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue( pins ), 1e-10);
    CHECK_EQUAL( TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins[0] ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins[0] ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins[0] ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStopEdge( pins ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStopEdge( pins[0] ));
    CHECK_EQUAL( TMU_DIGITIZE_ABSOLUTE, TMU.GetDigitizeMode( pins ));
    CHECK_EQUAL( PD3x_TMU_SAMPLES_MIN, TMU.GetMeasureSamples( pins ));

    // Frequency Measurement By Counting

    UnsignedM simPulseCount(PD3x_TMU_PULSE_COUNT_MAX);
    UnsignedM1D pulseCount(pins.GetNumPins());
    TMU.ReadPulseCount ( pins, pulseCount, simPulseCount );
    CHECK_EQUAL( simPulseCount, pulseCount);

    FloatM simGateTime(0.0);
    FloatM1D gateTime(pins.GetNumPins());
    TMU.ReadGateTime ( pins, gateTime, simGateTime );
    CHECK_CLOSE( simGateTime, gateTime, 1e-10);

    FloatM simResoln(0.0);
    FloatM1D resoln (pins.GetNumPins());
    TMU.ReadResolution ( pins, resoln, simResoln );
    CHECK_CLOSE( simResoln, resoln, 1e-10);

    // Miscellaneous

    CHECK_CLOSE( 1.0, TMU.GetTimeout(), 1e-10);

    TMU.Disconnect( pins );

    std::cout << "End Defaults TEST ..." << std::endl;

}
#endif // DefaultsTest

////////////////////////////////////////////////////////////////////////////////
#if ConstraintsTest
////////////////////////////////////////////////////////////////////////////////
TEST( Constraints )
{

    std::cout << "Start Constraints TEST ..." << std::endl;

    PinML pins("pinGroup1");
    UnsignedS min, max;

    TMU.GetConstraints(pins, TMU_CONSTR_MEASURE_SAMPLES, max, min);
    CHECK(max == PD3x_TMU_SAMPLES_MAX);
    CHECK(min == PD3x_TMU_SAMPLES_MIN);

    FloatS fmin, fmax;
    TMU.GetConstraints(pins, TMU_CONSTR_VOH, fmax, fmin);

    std::cout << "End Constraints TEST ..." << std::endl;

}
#endif // ConstraintsTest

////////////////////////////////////////////////////////////////////////////////
#if ConnectTest
////////////////////////////////////////////////////////////////////////////////
TEST( Connect )
{
    std::cout << "Start Connect TEST ..." << std::endl;

    PinML pins1("pinGroup1");
    PinML pins2("pinGroup2");

    CHECK_EQUAL( TMU_DISCONNECTED, TMU.GetConnectPath( pins1 ));
    CHECK_EQUAL( TMU_DISCONNECTED, TMU.GetConnectPath( pins2 ));

    TMU.Connect(pins1[0], TMU_DIGITAL_TO_DUT);
    CHECK_EQUAL( TMU_DIGITAL_TO_DUT, TMU.GetConnectPath( pins1[0] ));

    TMU.Connect(pins1, TMU_DIGITAL_TO_DUT);
    CHECK_EQUAL( TMU_DIGITAL_TO_DUT, TMU.GetConnectPath( pins1 ));

    TMU.Connect(pins2, TMU_DIGITAL_TO_DUT);
    CHECK_EQUAL( TMU_DIGITAL_TO_DUT, TMU.GetConnectPath( pins2 ));

    TMU.Disconnect( pins1[0] );
    CHECK_EQUAL( TMU_DISCONNECTED, TMU.GetConnectPath( pins1[0] ));

    TMU.Disconnect( pins1 );
    CHECK_EQUAL( TMU_DISCONNECTED, TMU.GetConnectPath( pins1 ));

    TMU.Disconnect( pins2 );
    CHECK_EQUAL( TMU_DISCONNECTED, TMU.GetConnectPath( pins2 ));

    std::cout << "End Connect TEST ..." << std::endl;

}
#endif // ConnectTest

#if NegativeTest
TEST(NegativeTests)
{
    
    std::cout << "Start NegativeTests TEST ..." << std::endl;

    PinML pins("pinGroup1");
    PinML pins1("pinGroup1");
    PinML refpins("pinGroup2");
    PinML wrongRefPins("Lbus");
    
    // Connection  /////////////////////////////////////////////////////////////////

    TMU.Connect(pins1, TMU_DIRECT_TO_DUT); // -ve
    TMU.Connect(pins1, TMU_BUFFERED_TO_DUT); // -ve
    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
    TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

    TMU.Disconnect( pins1[0], true ); // -ve
    TMU.Disconnect( pins1, true ); // -ve
    TMU.Disconnect( pins1, false ); // -ve

    // Range / Filter  /////////////////////////////////////////////////////////////////
    
    double max = 15.0, min = -5;
    TMU.SetRange(pins, max, min,  TMU_MEASURE_VOLTAGE);
    TMU.GetRangeMax(pins, TMU_MEASURE_VOLTAGE);
    TMU.GetRangeMin(pins, TMU_MEASURE_VOLTAGE);
    TMU.GetRangeMax(pins, TMU_MEASURE_CURRENT);
    TMU.GetRangeMin(pins, TMU_MEASURE_CURRENT);
    TMU.SetFilter(pins, TMU_FILTER_BYPASS, 1 MHz);
    TMU.GetFilterType(pins);
    TMU.GetFilterFrequency(pins);

    FloatS1D minCon, maxCon;
    TMU.GetConstraints(pins, TMU_CONSTR_FILTER_FREQUENCY, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_RANGE_IMAX, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_RANGE_IMIN, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_RANGE_VMAX, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_RANGE_VMIN, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);
    
    // Levels //////////////////////////////////////////////////////////////////////
    
    TMU.SetVoh(pins, 2 V, 40 mV);
    TMU.SetVoh(pins, 2 V);
    TMU.SetVol(pins, -2 V, 40 mV);
    TMU.SetVol(pins, -2 V);
    TMU.SetVohVol(pins, 2 V, -2 V);
    TMU.SetVtrig(pins, 2 V, 40 mV);
    TMU.SetVtrig(pins, 2 V);
    TMU.GetVoh(pins);
    TMU.GetVohHysteresis(pins);
    TMU.GetVol(pins);
    TMU.GetVolHysteresis(pins);
    TMU.GetVtrig(pins);
    TMU.GetVtrigHysteresis(pins);
    TMU.SetIoh(pins, 200.0e-9);
    TMU.SetIol(pins, 200.0e-9);
    TMU.SetIohIol(pins, 200.0e-9, 200.0e-9);
    TMU.GetIoh(pins);
    TMU.GetIol(pins);

    TMU.GetConstraints(pins, TMU_CONSTR_VOH, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_VOL, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_VOH_HYST, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_VOL_HYST, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_IOH, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_IOL, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_IOH_HYST, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_IOL_HYST, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_VTRIG, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMU.GetConstraints(pins, TMU_CONSTR_VTRIG_HYST, maxCon, minCon);
    CHECK_EQUAL(0, maxCon);
    CHECK_EQUAL(0, minCon);

    TMUCMPStateM1D cmpState(pins.GetNumPins());
    TMResultM stateRes;
    PinML pSource("pSource");
    PinML trigPins("pinGroup2");
    
    TMU.TestCompareState(pins, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);    
    TMU.TestCompareState(pins, TMU_CMP_STATE_LOW, TMU_CMP_CURRENT, stateRes);
    TMU.ReadCompareState(pins, TMU_CMP_VOLTAGE, cmpState, (TMResultM) UTL_VOID);
    TMU.ReadCompareState(pins, TMU_CMP_CURRENT, cmpState, (TMResultM) UTL_VOID);

// Trigger /////////////////////////////////////////////////////////////////////
    TMU.SetTriggerTimeDelay(pins, 1.28e-06);
    TMU.SetTriggerEventDelay(pSource, PD3x_TMU_TRIGGER_EVENT_DELAY_MAX+1); // -ve
    TMU.SetTrigger(pins, refpins, (TMU_TRIGGER_TYPE) 10, (TMU_EDGE_TYPE) 10);
    TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_PIN); // -ve
    TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_ON_SYNCREF); // -ve
    TMU.SetTrigger(pins, TMU_TRIGGER_IMMEDIATE, "Sync1"); // -ve
    TMU.SetTrigger(pins, TMU_TRIGGER_ON_PIN, "Sync1"); // -ve
    
    // Measure Setup ///////////////////////////////////////////////////////////////

    // numSamples
    TMU.SetDelayMeasure(pins, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, PD3x_TMU_SAMPLES_MAX+1); // -ve
    TMU.SetDelayMeasure(pins, refpins, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_LOW); // -ve
    TMU.SetDelayMeasure(pins, refpins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW); // -ve
    TMU.SetDelayMeasure(pins, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_REF_PIN_MASK); // -ve

    
    TMU.SetRiseTimeMeasure(pins, 65);
    TMU.Start(pins);
    TMU.SetFallTimeMeasure(pins, 65);
    TMU.Start(pins);
    TMU.SetPulseWidthMeasure(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 0);
    TMU.SetDelayMeasure(pins, wrongRefPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 100);
    TMU.SetDelayMeasure(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 129);
    TMU.SetDigitizeMeasure(pins, 1.0, 0, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE);
    TMU.SetFrequencyMeasure(pins, 1.0, TMU_RISING_EDGE, 128);
    TMU.Start(pins);
    TMU.SetPeriodMeasure(pins, 1.0, TMU_RISING_EDGE, 0);
    
    TMU.SetDutyCycleMeasure(pins, 1.0, TMU_RISING_EDGE, 64);
    TMU.Start(pins);
    
    FloatM1D ResultsM1D(pins.GetNumPins());
    FloatM2D ResultsM2DBase(pins.GetNumPins(), 10);
    FloatM2D ResultsM2D(pins.GetNumPins(), 10);
    
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
    TMU.MeasureRiseTime(pins, 0, ResultsM2D, 1.0);
    TMU.MeasureFallTime(pins, 0, ResultsM2D, 1.0);
    TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 128, ResultsM2D, 1.0);
    TMU.MeasureDelay(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, TMUDelayDirectionS(TMU_DELAY_INPUT_TO_OUTPUT), 0, ResultsM2D, 1.0);
    TMU.MeasureDigitize(pins, 1.0, 129, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE, ResultsM2D, 1.0);
    TMU.MeasureFrequency(pins, 1e+3, TMU_RISING_EDGE, 0, ResultsM1D, 1e+3);
    TMU.MeasurePeriod(pins, 1e-3, TMU_RISING_EDGE, 128, ResultsM1D, 1e-3);
    TMU.MeasureDutyCycle(pins, 1.0, TMU_RISING_EDGE, 0, ResultsM1D, 1.0);
    TMU.MeasureDutyCycle(pins, FloatM1D(pins.GetNumPins(), 1.0), TMU_RISING_EDGE, UnsignedM1D(pins.GetNumPins(), 0), ResultsM1D, FloatM1D(pins.GetNumPins(), 1.0));
    TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
    TMU.GetMeasureMode(pins);

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    PinML pdPinGroup("pinGroup3");
    PinML pdPin1("P21");
    PinML pdPin2("P22");
    PinML pdPin12("P21 + P22");
  
    TMU.MeasureFrequencyByCount(pdPin1, 10000, 1.0, ResultsM1D, (FloatM1D) UTL_VOID);
    TMU.Connect(pdPinGroup, TMU_DIGITAL_TO_DUT);
    TMU.SetTrigger(pdPinGroup, pdPin1, TMU_TRIGGER_IMMEDIATE);
    TMU.SetTrigger(pdPin2, TMU_TRIGGER_ON_SYNCREF, "Sync3");
    TMU.MeasureFrequencyByCount(pdPinGroup, 10000, 1.0, ResultsM1D, (FloatM1D) UTL_VOID);
    TMU.SetTrigger(pdPin1, TMU_TRIGGER_ON_SYNCREF, "Sync4");
    TMU.Start(pdPin12);
    TMU.Disconnect(pdPinGroup);


    // Measure Setup: Misc /////////////////////////////////////////////////////////
    
    TMU.SetFrequencyMeasure(pins, 1.0, (TMU_EDGE_TYPE) 10, 80);
    TMU.SetPulseWidthMeasure(pins, (TMU_EDGE_TYPE) 10, TMU_CMP_HIGH, TMU_CMP_HIGH, 80);
    TMU.MeasureDelay(pins, refpins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 10, ResultsM2D, 0.0);  // SetValidSamples
    TMU.MeasureDelay(pins, refpins, TMU_RISING_EDGE, (TMU_COMPARATOR) 10, TMU_FALLING_EDGE, TMU_CMP_LOW, 10, ResultsM2D, 0.0);
    TMU.MeasureDutyCycle(pins, 0.0, (TMU_EDGE_TYPE) 10, 10, ResultsM1D, 0.0);

    TMU.SetDigitizeMeasure(pins, 0.0, (TMU_DIGITIZE_MODE) 10);
    
    TMU.SetRiseTimeMeasure(pins, 20);
    TMU.SetFallTimeMeasure(refpins, 20);
    
    TMU.Start(pins + refpins);
    
    TMU.SetRiseTimeMeasure(pins + refpins, 20);
    TMU.SetTrigger(refpins, refpins, TMU_TRIGGER_IMMEDIATE);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
    TMU.Start(pins + refpins);

    // Miscellaneous ///////////////////////////////////////////////////////////////

    TMU.GetMuxMode(pins);
    TMU.SetPrescaler(pins, (UnsignedM) 2);
    CHECK_EQUAL(UTL_VOID_VALUE, TMU.GetPrescaler(pins));

    TMU.SetTimeout( PD3x_TMU_TIMEOUT_MAX + 1); // -ve

    TMU.SetTimeout( 0.1 sec);

    std::cout << "End NegativeTests TEST ..." << std::endl;
   
}
#endif // NegativeTest

////////////////////////////////////////////////////////////////////////////////
#if MeasureDelayMixedPins 
///////////////////////////////////////////////////////////////////////////////
TEST( MeasureDelayMixedPins )
{
    std::cout << "Start MeasureDelayMixedPins TEST ..." << std::endl;

    PinML mixPins("P32 + P31 + P30");
    PinML refPins("P29 + P28 + P27");

    TMU.Initialize(mixPins);
    TMU.Initialize(refPins);

    TMU.Connect(mixPins, TMU_DIGITAL_TO_DUT);
    TMU.Connect(refPins, TMU_DIGITAL_TO_DUT);

    FloatM1D results(mixPins.GetNumPins());
    TMU.MeasureDelay(mixPins, refPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, (FloatM1D) UTL_VOID);

    TMU.Disconnect(mixPins);
    TMU.Disconnect(refPins);

    PinML pdPins("P30 + P29"); // all PD3x 
    PinML mixRefPins("P28 + P32"); 

    TMU.Initialize(pdPins);
    TMU.Initialize(mixRefPins);

    TMU.Connect(pdPins, TMU_DIGITAL_TO_DUT);
    TMU.Connect(mixRefPins, TMU_DIGITAL_TO_DUT);

    TMU.MeasureDelay(pdPins, mixRefPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, (FloatM1D) UTL_VOID);

    TMU.Disconnect(pdPins);
    TMU.Disconnect(mixRefPins);

    std::cout << "End MeasureDelayMixedPins TEST ..." << std::endl;
}
#endif // MeasureDelayMixedPins 

////////////////////////////////////////////////////////////////////////////////
#if TriggerSetupTest
////////////////////////////////////////////////////////////////////////////////
TEST( TriggerSetup )
{

    std::cout << "Start TriggerSetup TEST ..." << std::endl;

    PinML pins("pinGroup1");
    PinML trigPins("pinGroup2");

    TMU.Initialize(pins);

    // No Set(), only Get()
    CHECK_EQUAL( TMU_TRIGGER_NOW, TMU.GetTriggerMode( pins ));
    CHECK_EQUAL( TMU_TRIGGER_NOW, TMU.GetTriggerMode( pins[0] ));

    TMU.SetTriggerEventDelay(pins, 5);
    CHECK_EQUAL( 5, TMU.GetTriggerEventDelay( pins ));
    CHECK_EQUAL( 5, TMU.GetTriggerEventDelay( pins[0] ));

    TMU.SetTriggerTimeDelay(pins, 4.0e-08);
    CHECK_EQUAL( 4.0e-08, TMU.GetTriggerTimeDelay( pins ));
    CHECK_EQUAL( 4.0e-08, TMU.GetTriggerTimeDelay( pins[0] ));

    TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_IMMEDIATE);
    CHECK_EQUAL( trigPins, TMU.GetMeasureTriggerPins());
    CHECK_EQUAL( trigPins[0], TMU.GetMeasureTriggerPin( pins[0] ));
    CHECK_EQUAL( TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ));
    CHECK_EQUAL( TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins[0] ));

    TMU.SetTrigger(pins, trigPins, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE);
    CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetTriggerEdge( pins ));
    CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetTriggerEdge( pins[0] ));

    TMU.Initialize(pins);
    TMU.Initialize(trigPins);

    // TriggerSetup - using SyncTable

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    PinML pSource("pSource");
    PinML pDest("pDest");

    TMU.SetTrigger(pDest, TMU_TRIGGER_ON_SYNCREF, "Sync1");
    CHECK_EQUAL( "Sync1", TMU.GetTriggerSyncRef( pDest ));
    CHECK_EQUAL( "Sync1", TMU.GetTriggerSyncRef( pDest[0] ));

    CHECK_EQUAL( TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType( pDest ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetTriggerEdge( pSource ));

    //Trigger Setup - using Sync2 and using PD3x pins 

    PinML pdSource("P31");
    PinML pdDest("P30");

    TMU.SetTrigger(pdDest, TMU_TRIGGER_ON_SYNCREF, "Sync2");
    CHECK_EQUAL( "Sync2", TMU.GetTriggerSyncRef( pdDest ));
    CHECK_EQUAL( "Sync2", TMU.GetTriggerSyncRef( pdDest[0] ));

    CHECK_EQUAL( TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType( pdDest ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetTriggerEdge( pSource ));

    std::cout << "Start TriggerSetup TEST ..." << std::endl;

}
#endif // TriggerSetupTest

////////////////////////////////////////////////////////////////////////////////
#if MeasureSetupTest
////////////////////////////////////////////////////////////////////////////////
TEST( MeasureSetup )
{

    std::cout << "Start MeasureSetup TEST ..." << std::endl;

    PinML pins("pinGroup1");
    PinML refpins("pinGroup2");

    TMU.Initialize(pins);
    TMU.Initialize(refpins);

    TMU.SetInvalidMeasureValue(pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1);

    //TMU.SetPrescaler(pins, 4);
    //CHECK_EQUAL( 4, TMU.GetPrescaler( pins ));
    //CHECK_EQUAL( 4, TMU.GetPrescaler( pins[0] ));

    unsigned numSamples(25);
    TMU.SetDelayMeasure(pins, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, numSamples);
    CHECK_EQUAL( refpins, TMU.GetMeasureRefPins());
    CHECK_EQUAL( refpins[0], TMU.GetMeasureRefPin(pins[0]));
    CHECK_EQUAL( TMU_MEASURE_DELAY, TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_MEASURE_DELAY, TMU.GetMeasurementType( pins[0] ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( refpins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( refpins[0] ));
    CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins ));
    CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins[0] ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( refpins ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( refpins[0] ));
    CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins ));
    CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins[0] ));
    CHECK_EQUAL( numSamples, TMU.GetMeasureSamples( pins ));
    CHECK_EQUAL( numSamples, TMU.GetMeasureSamples( pins[0] ));
    CHECK_EQUAL( TMU_DIGITIZE_ABSOLUTE, TMU.GetDigitizeMode( pins ));
    CHECK_EQUAL( TMU_DIGITIZE_ABSOLUTE, TMU.GetDigitizeMode( pins[0] ));

    UnsignedM simPulseCount(10); // dummyValue to check syntax
    UnsignedM1D PulseCount;
    TMU.ReadPulseCount(pins, PulseCount, simPulseCount);
    UnsignedM PulseCountM;
    TMU.ReadPulseCount(pins[0], PulseCountM, simPulseCount);

    FloatM simGateTime(1.0e-8); // dummyValue to check syntax
    FloatM1D GateTime;
    TMU.ReadGateTime(pins, GateTime, simGateTime);
    FloatM GateTimeM;
    TMU.ReadGateTime(pins[0], GateTimeM, simGateTime);

    FloatM simResolution(5.0); // dummyValue to check syntax
    FloatM1D Resolution;
    TMU.ReadResolution(pins, Resolution, simResolution);
    FloatM ResolutionM;
    TMU.ReadResolution(pins[0], ResolutionM, simResolution);

    FloatM simAverage(5.0); // dummyValue to check syntax
    FloatM1D Average;
    TMU.ReadMeasureAverage(pins, Average, simAverage);
    FloatM AverageM;
    TMU.ReadMeasureAverage(pins[0], AverageM, simAverage);

    FloatM simSamples(5.0); // dummyValue to check syntax
    FloatM2D Samples;
    TMU.ReadMeasureSamples(pins, Samples, simSamples);
    FloatM SamplesM;
    TMU.ReadMeasureSamples(pins[0], SamplesM, simSamples);

    TMUStatusM simStatus(TMU_STATUS_IDLE);
    TMUStatusM1D Status;
    TMU.ReadStatus(pins, Status, simStatus);
    TMUStatusM StatusM;
    TMU.ReadStatus(pins[0], StatusM, simStatus);

    std::cout << "End MeasureSetup TEST ..." << std::endl;

}
#endif // MeasureSetupTest

////////////////////////////////////////////////////////////////////////////////
#if TimeStamperRiseFallTimeTest
////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperRiseFallTime)
{

    std::cout << "Start TimeStamperRiseFallTime TEST ..." << std::endl;

    PinML pins("pinGroup1");
    PinML refpins("pinGroup2");

    TMU.Initialize(pins);
    TMU.Initialize(refpins);

    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
    TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

    TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    int startEdge;

    for (startEdge = 0; startEdge < 2; ++startEdge)
    {
        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
        CHECK_EQUAL( refpins, TMU.GetMeasureTriggerPins());
        CHECK_EQUAL( refpins[0], TMU.GetMeasureTriggerPin( pins[0] ));

        TMU.SetRiseTimeMeasure(pins);
        CHECK_EQUAL( TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStopEdge( pins ));
        CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStartComparator( pins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
    }
    CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));

    TMU.Start(pins);
    TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);
    FloatM2D ResultsM2D;
    TMU.MeasureFallTime(pins, 10, ResultsM2D, UTL_VOID);

    CHECK_EQUAL( TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStartEdge( pins ));
    CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
    CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins ));
    CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));

    FloatM1D ResultsM1D;
    TMU.MeasureFallTime(pins, ResultsM1D, (FloatM1D) UTL_VOID);

    TMU.MeasureRiseTime(pins, 10, ResultsM2D, UTL_VOID);

    CHECK_EQUAL( TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStopEdge( pins ));
    CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStartComparator( pins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
    CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));

    TMU.MeasureRiseTime(pins, ResultsM1D, (FloatM1D) UTL_VOID);

    TMU.Disconnect( pins );
    TMU.Disconnect( refpins );

    std::cout << "Start TimeStamperRiseFallTime TEST ..." << std::endl;

}
#endif // TimeStamperRiseFallTimeTest

////////////////////////////////////////////////////////////////////////////////
#if TimeStamperPulseWidthTest
////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperPulseWidth)
{
    std::cout << "Start TimeStamperPulseWidth TEST ..." << std::endl;

    PinML pins("pinGroup1");
    PinML refpins("pinGroup2");

    TMU.Initialize(pins);
    TMU.Initialize(refpins);

    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
    TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

    FloatM1D results(pins.GetNumPins(), 0.0);
    FloatM1D expVal(pins.GetNumPins(), UTL_VOID);

    TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    TMU_COMPARATOR cmp[2] = { TMU_CMP_HIGH, TMU_CMP_LOW };
    int startEdge, stopEdge, startCmp, stopCmp;

    for (startEdge = 0; startEdge < 2; ++startEdge)
    {
        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
        CHECK_EQUAL( refpins, TMU.GetMeasureTriggerPins());
        CHECK_EQUAL( refpins[0], TMU.GetMeasureTriggerPin( pins[0] ));

        TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expVal);

        CHECK_EQUAL( TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
        CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
        CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins ));
    }
    CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));

    TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);

    for (startEdge = 0; startEdge < 2; ++startEdge)
        for (startCmp = 0; startCmp < 2; ++startCmp)
            for (stopCmp = 0; stopCmp < 2; ++stopCmp)
            {
                TMU.SetPulseWidthMeasure(pins, edge[startEdge], cmp[startCmp], cmp[stopCmp]);
                CHECK_EQUAL( edge[ startEdge ], TMU.GetStartEdge( pins ));
                CHECK_EQUAL( edge[ (startEdge + 1) % 2 ], TMU.GetStopEdge( pins ));
                CHECK_EQUAL( cmp[ startCmp ], TMU.GetStartComparator( pins ));
                CHECK_EQUAL( cmp[ stopCmp ], TMU.GetStopComparator( pins ));
            }

    TMU.Start(pins);

    FloatM2D ResultsM2D;

    for (startEdge = 0; startEdge < 2; ++startEdge)
        for (startCmp = 0; startCmp < 2; ++startCmp)
            for (stopCmp = 0; stopCmp < 2; ++stopCmp)
            {
                TMU.MeasurePulseWidth(pins, edge[startEdge], cmp[startCmp], cmp[stopCmp], 10, ResultsM2D, expVal);
                CHECK_EQUAL( TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ));
                CHECK_EQUAL( edge[ startEdge ], TMU.GetStartEdge( pins ));
                CHECK_EQUAL( edge[ (startEdge + 1) % 2 ], TMU.GetStopEdge( pins ));
                CHECK_EQUAL( cmp[ startCmp ], TMU.GetStartComparator( pins ));
                CHECK_EQUAL( cmp[ stopCmp ], TMU.GetStopComparator( pins ));
                CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));
            }

    TMU.Disconnect( pins );
    TMU.Disconnect( refpins );

    std::cout << "Start TimeStamperPulseWidth TEST ..." << std::endl;

}
#endif // TimeStamperPulseWidthTest

////////////////////////////////////////////////////////////////////////////////
#if TimeStamperDelayTest
////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperDelay)
{

    std::cout << "Start TimeStamperDelay TEST ..." << std::endl;

    PinML pins("pinGroup1");
    PinML refpins("pinGroup2");

    TMU.Initialize(pins);
    TMU.Initialize(refpins);

    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
    TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

    FloatM1D results(pins.GetNumPins(), 0.0);
    FloatM1D expVal(pins.GetNumPins(), UTL_VOID);

    TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    TMU_COMPARATOR cmp[2] = { TMU_CMP_HIGH, TMU_CMP_LOW };
    int startEdge, stopEdge, startCmp, stopCmp;

    for (startEdge = 0; startEdge < 2; ++startEdge)
    {
        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
        CHECK_EQUAL( refpins, TMU.GetMeasureTriggerPins());
        CHECK_EQUAL( refpins[0], TMU.GetMeasureTriggerPin( pins[0] ));
        TMU.SetTrigger(refpins, pins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
        CHECK_EQUAL( pins, TMU.GetMeasureTriggerPins());
        CHECK_EQUAL( pins[0], TMU.GetMeasureTriggerPin( refpins[0] ));

        TMU.MeasureDelay(pins, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, expVal);

        CHECK_EQUAL( TMU_MEASURE_DELAY, TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( refpins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( refpins ));
        CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins ));
        CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins ));
    }
    CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));

    TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);

    for (startEdge = 0; startEdge < 2; ++startEdge)
        for (stopEdge = 0; stopEdge < 2; ++stopEdge)
            for (startCmp = 0; startCmp < 2; ++startCmp)
                for (stopCmp = 0; stopCmp < 2; ++stopCmp)
                {
                    TMU.SetDelayMeasure(pins, refpins, edge[startEdge], cmp[startCmp], edge[stopEdge], cmp[stopCmp]);
                    CHECK_EQUAL( edge[ startEdge ], TMU.GetStartEdge( refpins ));
                    CHECK_EQUAL( cmp[ startCmp ], TMU.GetStartComparator( refpins ));
                    CHECK_EQUAL( edge[ stopEdge ], TMU.GetStopEdge( pins ));
                    CHECK_EQUAL( cmp[ stopCmp ], TMU.GetStopComparator( pins ));

                    TMU.Start(pins);
                }

    TMU.Start(pins);

    FloatM2D ResultsM2D;
    TMU.MeasureDelay(pins, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 10, ResultsM2D, expVal);

    CHECK_EQUAL( TMU_MEASURE_DELAY, TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( refpins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( refpins ));
    CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins ));
    CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins ));
    CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));
    CHECK_EQUAL( refpins, TMU.GetMeasureRefPins());
    CHECK_EQUAL( refpins[0], TMU.GetMeasureRefPin(pins[0]));

    TMU.Disconnect( pins );
    TMU.Disconnect( refpins );

    std::cout << "Start TimeStamperDelay TEST ..." << std::endl;

}
#endif // TimeStamperDelayTest

////////////////////////////////////////////////////////////////////////////////
#if TimeStamperFrequencyPeriodTest
////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperFrequencyPeriod)
{

    std::cout << "Start TimeStamperFrequencyPeriod TEST ..." << std::endl;

    PinML pins("pinGroup1");
    PinML refpins("pinGroup2");

    TMU.Initialize(pins);
    TMU.Initialize(refpins);

    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
    TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

    FloatM2D resultsSample(pins.GetNumPins(), 5);
    FloatM1D results(pins.GetNumPins(), 0.0);
    FloatM1D expVal(pins.GetNumPins(), UTL_VOID);

    TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    int startEdge;

    for (startEdge = 0; startEdge < 2; ++startEdge)
    {
        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);

        TMU.SetPeriodMeasure(pins, 0.0);
        CHECK_EQUAL(TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_PERIOD), TMU.GetMeasurementType( pins ));

        if (RunTime.BreakpointActive("OnFail"))
            RunTime.Breakpoint("OnFail", "");

        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStopEdge( pins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
    }
    CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));

    TMU.Start(pins);
    TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);
    TMU.MeasurePeriod(pins, 0.0, TMU_FALLING_EDGE, 10, results, (FloatM1D) UTL_VOID);
    TMU.MeasureFrequency(pins, 0.0, TMU_FALLING_EDGE, 10, results, (FloatM1D) UTL_VOID);

    CHECK_EQUAL( TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_FREQUENCY), TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStartEdge( pins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
    CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));

    TMU.MeasurePeriod(pins, 0.0, TMU_RISING_EDGE, 10, results, (FloatM1D) UTL_VOID);
    TMU.MeasureFrequency(pins, 0.0, TMU_RISING_EDGE, 10, results, (FloatM1D) UTL_VOID);

    CHECK_EQUAL( TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_FREQUENCY), TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
    CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
    CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));

    for (startEdge = 0; startEdge < 2; ++startEdge)
    {
        TMU.SetPeriodMeasure(pins, 0.0, edge[startEdge], 5);
        CHECK_EQUAL(TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_PERIOD), TMU.GetMeasurementType( pins ));
        TMU.Start(pins);
        TMU.ReadMeasureSamples(pins, resultsSample, (FloatM2D) UTL_VOID); 

        TMU.SetFrequencyMeasure(pins, 0.0, edge[startEdge], 5);
        CHECK_EQUAL(TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_FREQUENCY), TMU.GetMeasurementType( pins ));
        TMU.Start(pins);
        TMU.ReadMeasureSamples(pins, resultsSample, (FloatM2D) UTL_VOID); 
    }

    TMU.Disconnect( pins );
    TMU.Disconnect( refpins );

    std::cout << "End TimeStamperFrequencyPeriod TEST ..." << std::endl;
}
#endif // TimeStamperFrequencyPeriodTest

////////////////////////////////////////////////////////////////////////////////
#if TimeStamperDutyCycleTest
////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperDutyCycle)
{

    std::cout << "Start TimeStamperDutyCycle TEST ..." << std::endl;

    PinML pins("pinGroup1");
    PinML refpins("pinGroup2");

    TMU.Initialize(pins);
    TMU.Initialize(refpins);

    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
    TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

    FloatM2D resultsSamples(pins.GetNumPins(), 5);
    FloatM1D results(pins.GetNumPins(), 0.0);
    FloatM1D expVal(pins.GetNumPins(), UTL_VOID);

    TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    int startEdge;

    for (startEdge = 0; startEdge < 2; ++startEdge)
    {
        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
        TMU.SetDutyCycleMeasure(pins, 0.0);
        CHECK_EQUAL( TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_DUTY_CYCLE), TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
    }
    CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));

    TMU.Start(pins);
    TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);
    TMU.MeasureDutyCycle(pins, 0.0, TMU_FALLING_EDGE, 10, results, (FloatM1D) UTL_VOID);

    CHECK_EQUAL( TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_DUTY_CYCLE), TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStartEdge( pins ));
    CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));

    TMU.Start(pins);
    TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);
    TMU.MeasureDutyCycle(pins, 0.0, TMU_RISING_EDGE, 10, results, (FloatM1D) UTL_VOID);

    CHECK_EQUAL( TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_DUTY_CYCLE), TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
    CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));

    for (startEdge = 0; startEdge < 2; ++startEdge)
    {
        TMU.SetDutyCycleMeasure(pins, 0.0, edge[startEdge], 5);
        CHECK_EQUAL( TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_DUTY_CYCLE), TMU.GetMeasurementType( pins ));

        TMU.Start(pins);
        TMU.ReadMeasureSamples(pins, resultsSamples, (FloatM2D) UTL_VOID);
     }

    TMU.Disconnect( pins );
    TMU.Disconnect( refpins );

    std::cout << "End TimeStamperDutyCycle TEST ..." << std::endl;

}
#endif // TimeStamperDutyCycleTest

////////////////////////////////////////////////////////////////////////////////
#if TimeStamperDigitizeTest
////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperDigitize)
{

    std::cout << "Start TimeStamperDigitize TEST ..." << std::endl;

    PinML pins("pinGroup1");
    PinML refpins("pinGroup2");

    TMU.Initialize(pins);
    TMU.Initialize(refpins);

    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
    TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

    FloatM1D results(pins.GetNumPins(), 0.0);

    TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    TMU_DIGITIZE_MODE mode[2] = {TMU_DIGITIZE_ABSOLUTE, TMU_DIGITIZE_RELATIVE};
    int startEdge;

    for (startEdge = 0; startEdge < 2; ++startEdge)
    {
        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
        TMU.SetDigitizeMeasure(pins, 0.0, TMU_DIGITIZE_ABSOLUTE);
        CHECK_EQUAL( TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
        CHECK_EQUAL( TMU_DIGITIZE_ABSOLUTE, TMU.GetDigitizeMode( pins ));
    }
    CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));

    TMU.Start(pins);
    TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);
    FloatM2D ResultsM2D;
    TMU.MeasureDigitize(pins, 0.0, 10, TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE, ResultsM2D, (FloatM1D) UTL_VOID);

    CHECK_EQUAL( TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStartEdge( pins ));
    CHECK_EQUAL( TMU_DIGITIZE_RELATIVE, TMU.GetDigitizeMode( pins ));
    CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));

    TMU.MeasureDigitize(pins, 0.0, 10, TMU_RISING_EDGE, TMU_DIGITIZE_RELATIVE, ResultsM2D, (FloatM1D) UTL_VOID);
    CHECK_EQUAL( TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
    CHECK_EQUAL( TMU_DIGITIZE_RELATIVE, TMU.GetDigitizeMode( pins ));
    CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));

    for (startEdge = 0; startEdge < 2; ++startEdge)
    {
        TMU.SetDigitizeMeasure(pins, 0.0, 5, edge[startEdge], mode[startEdge]);
        CHECK_EQUAL( TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_DIGITIZED), TMU.GetMeasurementType( pins ));

        TMU.Start(pins);
        TMU.ReadMeasureAverage(pins, results, (FloatM1D) UTL_VOID);
    }

    TMU.Disconnect( pins );
    TMU.Disconnect( refpins );

    std::cout << "Start TimeStamperDigitize TEST ..." << std::endl;

}
#endif // TimeStamperDigitizeTest

void printResults(int numSites, int numPins, FloatM1D expFrequency, UnsignedM1D count, FloatM1D resGateTime, FloatM1D resResolution)
{
    printf("%6s%6s%12s%12s%12s%12s%12s\n", "Site", "Pin", "Frequency", "Count", "Gate Time", "Resolution", "Error");
    printf("%6s%6s%12s%12s%12s%12s%12s\n", "----", "---", "---------", "-----", "---------", "----------", "-----");
    for (int i = 0; i < numSites; i++)
    {
        SITE site = (SITE) (i + 1);
        for (int pin = 0; pin < numPins; pin++)
        {
            printf("%6d%6d%12.4g%12d%12.4g%12.4g%12.3g\n", site, pin, expFrequency[site][pin], count[site][pin], resGateTime[site][pin], resResolution[site][pin], resResolution[site][pin]
                                                                                                                                                                   / expFrequency[site][pin]);
        }
        printf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
#if FrequencyByCountTest
////////////////////////////////////////////////////////////////////////////////
TEST(FrequencyByCount)
{
    std::cout << "Start FrequencyByCount TEST ..." << std::endl;

    PinML pinsFC1("pinGroup1");
    PinML pinsFC2("pinGroup2");

    TMU.Connect(pinsFC1, TMU_DIGITAL_TO_DUT);
    TMU.Connect(pinsFC2, TMU_DIGITAL_TO_DUT);

    FloatM1D results;
    UnsignedM1D resCount;
    FloatM1D resGateTime;
    FloatM1D resResolution;

    UnsignedM1D expCount(pinsFC1.GetNumPins(), 0);
    FloatM1D expFrequency(pinsFC1.GetNumPins(), 0.0);
    FloatM1D expResolution(pinsFC1.GetNumPins(), 0.0);
    FloatM1D expGateTime(pinsFC1.GetNumPins(), 0.0);

    int numSites = ActiveSites.GetNumSites();
    int numPins  = pinsFC2.GetNumPins();
    uint32_t maxCount = PD3x_TMU_PULSE_COUNT_MAX;
    const double maxGateTime = 21.0;  

    ////////////////////////////////////////////////////////////////////////
    //  Same Frequency,Count for all pins
    {
        double tolerance  = 0.05;
        for (uint32_t count = 100; count <= 1000000; count *= 10)
        {
            for (double frequency = 1000; frequency < 600e6; frequency += 50e6)
            {

                for (int i = 0; i < numSites; i++)
                {
                    SITE site = (SITE) (i + 1);
                    for (int pin = 0; pin < numPins; pin++)
                    {
                        expCount[site][pin] = count;
                        expFrequency[site][pin] = frequency;
                        expGateTime[site][pin] = min(min(maxCount, expCount[site][pin]) / expFrequency[site][pin], maxGateTime);
                        expResolution[site][pin] = 1. / expGateTime[site][pin];
                    }
                }

                TMU.MeasureFrequencyByCount(pinsFC2, expCount, expFrequency, results, (FloatM1D) UTL_VOID);
                TMU.ReadPulseCount(pinsFC2, resCount, (UnsignedM1D) UTL_VOID);
                TMU.ReadGateTime(pinsFC2, resGateTime, (FloatM1D) UTL_VOID);
                TMU.ReadResolution(pinsFC2, resResolution, (FloatM1D) UTL_VOID);

                if (resGateTime > (expGateTime * (1 + tolerance))
                    || resGateTime < (expGateTime / (1 + tolerance))
                    || resResolution > (expResolution * (1 + tolerance))
                    || resResolution < (expResolution / (1 + tolerance))
                       )
                {
                    printResults(numSites, numPins, expFrequency, expCount, resGateTime, resResolution);
                }

                CHECK_CLOSE(expGateTime, resGateTime, expGateTime*tolerance);
                CHECK_CLOSE(expResolution, resResolution, expResolution*tolerance);
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////
    //  Different Frequencies,Counts per pin
    {
        double tolerance = 0.05;

        for (int i = 0; i < numSites; i++)
        {
            SITE site = (SITE) (i + 1);

            for (int pin = 0; pin < numPins; pin++)
            {
                expCount[site][pin] = 1000 * site;
                expFrequency[site][pin] = 10e6 * (pin + 1);
                expGateTime[site][pin] = 0.0001;
                expResolution[site][pin] = 1. / expGateTime[site][pin];
            }
        }

        TMU.MeasureFrequencyByCount(pinsFC2, expCount, expFrequency, results, (FloatM1D) UTL_VOID);
        TMU.ReadPulseCount(pinsFC2, resCount, (UnsignedM1D) UTL_VOID);
        TMU.ReadGateTime(pinsFC2, resGateTime, (FloatM1D) UTL_VOID);
        TMU.ReadResolution(pinsFC2, resResolution, (FloatM1D) UTL_VOID);

        if (resGateTime > (expGateTime * (1 + tolerance))
            || resGateTime < (expGateTime / (1 + tolerance))
            || resResolution > (expResolution * (1 + tolerance))
            || resResolution < (expResolution / (1 + tolerance))
               )
        {
            printResults(numSites, numPins, expFrequency, expCount, resGateTime, resResolution);
        }

        CHECK_CLOSE(expGateTime, resGateTime, expGateTime*tolerance);
        CHECK_CLOSE(expResolution, resResolution, expResolution*tolerance);
    }

    ////////////////////////////////////////////////////////////////////////
    //  Pulse count is 0

    TMU.MeasureFrequencyByCount(pinsFC2, 0.0, 1000, results, (FloatM1D) UTL_VOID);
    TMU.Wait(pinsFC2);

    TMU.Disconnect(pinsFC1);
    TMU.Disconnect(pinsFC2);

    std::cout << "Start FrequencyByCount TEST ..." << std::endl;

}
#endif // FrequencyByCountTest

////////////////////////////////////////////////////////////////////////////////
#if MiscTest
////////////////////////////////////////////////////////////////////////////////
TEST(Miscellaneous)
{

    std::cout << "Start Miscellaneous TEST ..." << std::endl;

    PinML pins("pinGroup1");
    CHECK( pins.Valid());

    TMU.Initialize(pins);

    FloatM2D Samples;
    TMU.ReadMeasureSamples(pins, Samples, (FloatM) UTL_VOID);

    TMUStatusM1D Status;
    TMU.ReadStatus(pins, Status, (TMUStatusM1D) UTL_VOID);

    FloatM1D results;
    UnsignedM1D expCount(pins.GetNumPins(), 100);
    FloatM1D expFrequency(pins.GetNumPins(), 1000);

    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
    TMU.MeasureFrequencyByCount(pins, expCount, expFrequency, results, (FloatM1D) UTL_VOID);
    TMU.ReadStatus(pins, Status, (TMUStatusM1D) UTL_VOID);

    TMU.SetTimeout( 1.5 sec);
    CHECK_CLOSE( 1.5, TMU.GetTimeout(), 1e-10);

    std::cout << "End Miscellaneous TEST ..." << std::endl;

}
#endif // MiscTest

