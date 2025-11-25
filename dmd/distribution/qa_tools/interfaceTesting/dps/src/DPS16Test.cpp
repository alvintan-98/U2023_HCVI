#include <unistd.h>
#include <stdint.h>
#include "CscDmd.h"
#include "CSCTracer.h"

using namespace std;

//const uint64_t CPU_SPEED = 1977540000;        // dhoskin-lnx
//const uint64_t CPU_SPEED = 2395902000;        // curacao-lnx
const uint64_t CPU_SPEED = 2396087000;  // bonaire-lnx

#ifdef CSC_BENCHMARK_EN
CSCTracer dps_test_benchmark( "dps_test_benchmark" );
#endif

bool setAndGetTest();
bool singleDPSTest();
bool dualDPSTest();
bool exceptionTest();
//******************************************
//
// User Main Program
//
//*******************************************
int user_main( void )
{
#ifdef CSC_BENCHMARK_EN
    dps_test_benchmark.Normalize( CPU_SPEED );
#endif

    cout << "DPS16Test test" << endl;

    if ( singleDPSTest() == false) {
//        return 1;
    }
    if ( setAndGetTest() == false) {
//        return 1; 
    }   

    if ( dualDPSTest() == false) {
	    return 1;
    }	    
//    exceptionTest();

    cout << "DPS16Test test ... Finished" << endl;

    return( 0 );
}

bool exceptionTest()
{
    double setVForce = 6.5;
    double vRange = 6.0;
    cout << "-----------------------------------------------------------" << endl;
    cout << "< Exception Test >" << endl;
    cout << "-----------------------------------------------------------" << endl;
    cout << "set V force = " << setVForce << endl;; 
    cscTester->DPS()->Signal("Single_00")->setVForce(setVForce, vRange);
}

bool setAndGetTest()
{
    bool status = true;
    double setVForce = 1.0;
    double vRange = 6.0;
    double delta = 0.02;
    double setIClamp = 200.0e-3;   // 200mA
    double iRange = 2.0;
    double setIRange = 200.0e-3;   // 200mA
    double setMeasFilter = 15.0e-6;// 15us
    double setADCDelay = 20.0e-6;  // 20us
    double setADCSI = 10.0e-6;     // 10us
    unsigned long setADCSC = 100;  // sample count
    unsigned long ADCParamLoc = 0; // pamameter setup location

    CSC_BENCHMARK_START( dps_test_benchmark, "connect", "start" );
    cscTester->DPS()->Signal("Single_00")->connect();
    CSC_BENCHMARK_END( dps_test_benchmark, "connect", "end", true );

    cout << "-----------------------------------------------------------" << endl;
    cout << "< Set and Get Test >" << endl;
    cout << "-----------------------------------------------------------" << endl;
    cout << "set V force = " << setVForce << endl;; 
    CSC_BENCHMARK_START( dps_test_benchmark, "setVForce", "start" );
    cscTester->DPS()->Signal("Single_00")->setVForce(setVForce, vRange);
    CSC_BENCHMARK_END( dps_test_benchmark, "setVForce", "end", true );
    
    CSC_BENCHMARK_START( dps_test_benchmark, "getVForce", "start" );
    double getVForce = cscTester->DPS()->Signal("Single_00")->getVForce();
    CSC_BENCHMARK_END( dps_test_benchmark, "getVForce", "end", true );
    cout << "get V force = " << getVForce << endl;
    if ((setVForce > (getVForce+delta)) || (setVForce < (getVForce-delta))) {
        cout << "FAIL" << endl;
        status = false;
    }

    cout << "set I clamp = " << setIClamp << endl;; 
    CSC_BENCHMARK_START( dps_test_benchmark, "setIClamp", "start" );
    cscTester->DPS()->Signal("Single_00")->setIClamp(setIClamp, iRange);
    CSC_BENCHMARK_END( dps_test_benchmark, "setIClamp", "end", true );
    
    CSC_BENCHMARK_START( dps_test_benchmark, "getIClamp", "start" );
    double getIClamp = cscTester->DPS()->Signal("Single_00")->getIClamp();
    CSC_BENCHMARK_END( dps_test_benchmark, "getIClamp", "end", true );
    cout << "get I clamp = " << getIClamp << endl;
    if ((setIClamp > (getIClamp+delta)) || (setIClamp < (getIClamp-delta))) {
        cout << "FAIL" << endl;
        status = false;
    }

    cout << "set I range = " << setIRange << endl; 
    CSC_BENCHMARK_START( dps_test_benchmark, "setIRange", "start" );
    cscTester->DPS()->Signal("Single_00")->setIRange(setIRange);
    CSC_BENCHMARK_END( dps_test_benchmark, "setIRange", "end", true );
    
    CSC_BENCHMARK_START( dps_test_benchmark, "getIRange", "start" );
    double getIRange = cscTester->DPS()->Signal("Single_00")->getIRange();
    CSC_BENCHMARK_END( dps_test_benchmark, "getIRange", "end", true );
    cout << "get I range = " << getIRange << endl;
    if ((setIRange > (getIRange+delta)) || (setIRange < (getIRange-delta))) {
        cout << "FAIL" << endl;
        status = false;
    }

    cout << "set measure filter = " << setMeasFilter << endl; 
    CSC_BENCHMARK_START( dps_test_benchmark, "setMeasFilter", "start" );
    cscTester->DPS()->Signal("Single_00")->setMeasFilter(setMeasFilter);
    CSC_BENCHMARK_END( dps_test_benchmark, "setMeasFilter", "end", true );
    
    CSC_BENCHMARK_START( dps_test_benchmark, "getMeasFilter", "start" );
    double getMeasFilter = cscTester->DPS()->Signal("Single_00")->getMeasFilter();
    CSC_BENCHMARK_END( dps_test_benchmark, "getMeasFilter", "end", true );
    cout << "get measure filter = " << getMeasFilter << endl;
    if ((setMeasFilter > (getMeasFilter+delta)) || (setMeasFilter < (getMeasFilter-delta))) {
        cout << "FAIL" << endl;
        status = false;
    }

    double getADCDelay, getADCSI;
    unsigned long getADCSC;
    cout << "set measure parameter : " << endl; 
    cout << "    ADC delay = " << setADCDelay;
    cout << "    ADC SI = " << setADCSI;
    cout << "    ADC SC = " << setADCSC << endl;
    CSC_BENCHMARK_START( dps_test_benchmark, "setMeasParam", "start" );
    cscTester->DPS()->Signal("Single_00")->setMeasParam(ADCParamLoc, setADCDelay,
                                                        setADCSI, setADCSC);
    CSC_BENCHMARK_END( dps_test_benchmark, "setMeasParam", "end", true );
    
    CSC_BENCHMARK_START( dps_test_benchmark, "getMeasParam", "start" );
    cscTester->DPS()->Signal("Single_00")->getMeasParam(ADCParamLoc, getADCDelay,
                                                         getADCSI, getADCSC);
    CSC_BENCHMARK_END( dps_test_benchmark, "getMeasParam", "end", true );
    cout << "get measure parameter : " << endl;
    cout << "    ADC delay = " << getADCDelay;
    cout << "    ADC SI = " << getADCSI;
    cout << "    ADC SC = " << getADCSC << endl;
    if ((setADCDelay > (getADCDelay+delta)) || (setADCDelay < (getADCDelay-delta))) {
        cout << "ADC delay read back FAIL" << endl;
        status = false;
    }
    if ((setADCSI > (getADCSI+delta)) || (setADCSI < (getADCSI-delta))) {
        cout << "ADC SI read back FAIL" << endl;
        status = false;
    }
    if (setADCSC != getADCSC) {
        cout << "ADC SC read back FAIL" << endl;
        status = false;
    }

    cscTester->DPS()->Signal("Single_00")->setVForce(0.0, vRange);
    cscTester->DPS()->Signal("Single_00")->disconnect();

    return status;
}

    

bool singleDPSTest()
{
    bool status = true;
    double setVForce = 1.0;
    double vRange = 6.0;
    double delta = 0.0000001;
    double setIClamp = 200.0e-3;   // 200mA
    double iRange = 2.0;
    double setIRange = 200.0e-3;   // 200mA
    double setMeasFilter = 80.0e-6;// 80us
    double setADCDelay = 20.0e-6;  // 20us
    double setADCSI = 20.0e-6;     // 10us
    unsigned long setADCSC = 100;  // sample count
    unsigned long ADCParamLoc = 2; // pamameter setup location

    // measure current for single dps mode
    cout << "-----------------------------------------------------------" << endl;
    cout << "< Measure current for single DPS mode >" << endl;
    cout << "-----------------------------------------------------------" << endl;
    cout << "clear over current latch status" << endl;

    cout << "set I range = " << setIRange << endl;; 
    CSC_BENCHMARK_START( dps_test_benchmark, "setIRange", "start" );
    cscTester->DPS()->Signal("Single_00")->setIRange(setIRange);
    CSC_BENCHMARK_END( dps_test_benchmark, "setIRange", "end", true );
    
    cout << "set measure filter = " << setMeasFilter << endl; 
    CSC_BENCHMARK_START( dps_test_benchmark, "setMeasFilter", "start" );
    cscTester->DPS()->Signal("Single_00")->setMeasFilter(setMeasFilter);
    CSC_BENCHMARK_END( dps_test_benchmark, "setMeasFilter", "end", true );
    
    cout << "set I clamp = " << setIClamp << endl;; 
    CSC_BENCHMARK_START( dps_test_benchmark, "setIClamp", "start" );
    cscTester->DPS()->Signal("Single_00")->setIClamp(setIClamp, iRange);
    CSC_BENCHMARK_END( dps_test_benchmark, "setIClamp", "end", true );
    cout << "set measure parameter : " << endl; 
    cout << "    ADC delay = " << setADCDelay;
    cout << "    ADC SI = " << setADCSI;
    cout << "    ADC SC = " << setADCSC << endl;
    CSC_BENCHMARK_START( dps_test_benchmark, "setMeasParam", "start" );
    cscTester->DPS()->Signal("Single_00")->setMeasParam(ADCParamLoc, setADCDelay,
                                                        setADCSI, setADCSC);
    CSC_BENCHMARK_END( dps_test_benchmark, "setMeasParam", "end", true );
    CSC_BENCHMARK_START( dps_test_benchmark, "connect", "start" );
    cscTester->DPS()->Signal("Single_00")->connect();
    CSC_BENCHMARK_END( dps_test_benchmark, "connect", "end", true );
    
    cout << "set V force = " << setVForce << endl;; 
    CSC_BENCHMARK_START( dps_test_benchmark, "setVForce", "start" );
    cscTester->DPS()->Signal("Single_00")->setVForce(setVForce, vRange);
    CSC_BENCHMARK_END( dps_test_benchmark, "setVForce", "end", true );
    
    // wait until it is setteled
    CSC_BENCHMARK_START( dps_test_benchmark, "measure", "start" );
    cscTester->DPS()->Signal("Single_00")->measure(ADCParamLoc);
    CSC_BENCHMARK_END( dps_test_benchmark, "measure", "end", true );
    usleep(1000);  // 1ms

    CSC_BENCHMARK_START( dps_test_benchmark, "setILimitHi", "start" );
    cscTester->DPS()->Signal("Single_00")->setILimitHi(0.5);
    CSC_BENCHMARK_END( dps_test_benchmark, "setILimitHi", "end", true );
    CSC_BENCHMARK_START( dps_test_benchmark, "setILimitLo", "start" );
    cscTester->DPS()->Signal("Single_00")->setILimitLo(-0.5);
    CSC_BENCHMARK_END( dps_test_benchmark, "setILimitLo", "end", true );

    CSC_BENCHMARK_START( dps_test_benchmark, "setMode", "start" );
    cscExec->Datalog()->setMode(DCTEST);
    CSC_BENCHMARK_END( dps_test_benchmark, "setMode", "end", true );
    CSC_BENCHMARK_START( dps_test_benchmark, "setCurrentName", "start" );
    cscExec->Test()->setCurrentName("DPS TEST");
    CSC_BENCHMARK_END( dps_test_benchmark, "setCurrentName", "end", true );
    cscExec->Test()->dps("Single_00");

#if 0
    cscTester->DPS()->acquireMeasData();
    //cscTester->DPS()->checkOverCurrentLatchStatus();
    int siteCount = cscTester->SignalMap()->getSiteCount();
    double measResult;
    bool latchResult;
    for (int siteNum = 0; siteNum < siteCount; siteNum++) {
        measResult = cscTester->DPS()->Signal("Single_00")->getMeasDataBySite(siteNum);
        //latchResult = cscTester->DPS()->Signal("Single_00")->getOverCurrentLatchStatus(siteNum);
        cout << "Site " << siteNum << ":\n";
        cout << "    measure current result = " << measResult << endl;
        //cout << "    over current latch status = " << latchResult << endl;
    }
#endif

    cscTester->DPS()->Signal("Single_00")->setVForce(0, vRange);
    cscTester->DPS()->Signal("Single_00")->disconnect();

}


bool dualDPSTest()
{
    bool status = true;
    double setVForce = 1.0;
    double vRange = 6.0;
    double delta = 0.0000001;
    double setIClamp = 200.0e-3;   // 200mA
    double iRange = 2.0;
    double setIRange = 200.0e-3;   // 200mA
    double setMeasFilter = 80.0e-6;// 15us
    double setADCDelay = 20.0e-6;  // 20us
    double setADCSI = 10.0e-6;     // 10us
    unsigned long setADCSC = 100;  // sample count
    unsigned long ADCParamLoc = 0; // pamameter setup location

    // measure current for single dps mode
    cout << "-----------------------------------------------------------" << endl;
    cout << "< Measure current for ganging 2 DPSs >" << endl;
    cout << "-----------------------------------------------------------" << endl;

    cout << "set I range = " << setIRange << endl;; 
    cscTester->DPS()->Signal("Dual_17")->setIRange(setIRange);
    cout << "set measure filter = " << setMeasFilter << endl; 
    cscTester->DPS()->Signal("Dual_17")->setMeasFilter(setMeasFilter);
    cout << "set I clamp = " << setIClamp << endl;; 
    cscTester->DPS()->Signal("Dual_17")->setIClamp(setIClamp, iRange);
    cout << "set measure parameter : " << endl; 
    cout << "    ADC delay = " << setADCDelay;
    cout << "    ADC SI = " << setADCSI;
    cout << "    ADC SC = " << setADCSC << endl;
    cscTester->DPS()->Signal("Dual_17")->setMeasParam(ADCParamLoc, setADCDelay,
                                                        setADCSI, setADCSC);
    cscTester->DPS()->Signal("Dual_17")->connect();
    
    cout << "set V force = " << setVForce << endl;; 
    cscTester->DPS()->Signal("Dual_17")->setVForce(setVForce, vRange);
    
    // wait until it is setteled
    usleep(1000);  // 1ms
    cscTester->DPS()->Signal("Dual_17")->measure(ADCParamLoc);
    usleep(1000);  // 1ms
    cscTester->DPS()->acquireMeasData();
    
    //cscTester->DPS()->checkOverCurrentLatchStatus();
    int siteCount = cscTester->SignalMap()->getSiteCount();
    double measResult;
    bool latchResult;
    for (int siteNum = 0; siteNum < siteCount; siteNum++) {
        measResult = cscTester->DPS()->Signal("Dual_17")->getMeasDataBySite(siteNum);
        //latchResult = cscTester->DPS()->Signal("Dual_17")->getOverCurrentLatchStatus(siteNum);
        cout << "Site " << siteNum << ":\n";
        cout << "    measure current result = " << measResult << endl;
        //cout << "    over current latch status = " << latchResult << endl;
    }

    cscTester->DPS()->Signal("Dual_17")->setVForce(0, vRange);
    cscTester->DPS()->Signal("Dual_17")->disconnect();

}



