//**************************************************************
//
//  Revision Information:
//
//  $Revision: 1 $
//  $Date:  10/20/03 5:30p $
//  $Author:    rtai $
//
//**************************************************************
//
//  $Workfile:   UT_Util.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       10/20/03
//
//  Author:     Regine Tai
//
//  Description: A unit test program to test the CSCUtil functions: 
//  cscUtil.dblToEng()
//  cscUtil.engToDbl()
//  And CSCEnv class
//
// <unitTestName>UT_Util</unitTestName>
// <unitTestFiles>
// Util.cpp
// CSCEnv.cpp
// </unitTestFiles>
//
//--------------------------------------------------------------
#include "Util.h"
#include "CException.h"
#include <iostream>
#include "CSCTracer.h"
#include "CSCEnv.h"
#include "CSCHostInfo.h"
#include "UtilImpl.h"

#include <math.h>

using namespace std;


void testEnv() 
{
    CSCEnv *env = CSCEnv::getInstance();

    string date = "08/08/05";
    string version = "1.1.1";
    string title = "Env Title";
    env->setVersion(version);
    env->setTitle(title);
    env->setDate(date);
    env->setEnv("ABC", "abc");
    env->setEnv("MODE", "mode");

    if (date.compare(env->getDate()) != 0) {
        cerr << "invalid date from CSCEnv";
        exit(1);
    }
    if (title.compare(env->getTitle()) != 0) {
        cerr << "invalid title from CSCEnv";
        exit(1);
    }
    if (version.compare(env->getVersion()) != 0) {
        cerr << "invalid version from CSCEnv";
        exit(1);
    }
    string str = env->getEnv("ABC");
    if (str.compare("abc") != 0) {
        cerr << "invalid getEnv(ABC) from CSCEnv";
        exit(1);
    }
    str = env->getEnv("MODE");
    if (str.compare("mode") != 0) {
        cerr << "invalid getEnv(MODE)from CSCEnv";
        exit(1);
    }

}

void testHostInfo()
{
    cout << "CPU speed  : " << CSCHostInfo::getCpuSpeed() << endl;
    cout << "Cache Size : " << CSCHostInfo::getCacheSize() << endl;
    cout << "OS Version : " << CSCHostInfo::getOsVersion() << endl;
    cout << "Kernel Ver : " << CSCHostInfo::getKernelVersion() << endl;
    cout << "DMD Version: " << CSCHostInfo::getDmdVersion() << endl;
    cout << "Host Name  : " << CSCHostInfo::getHostName() << endl;
    cout << "Mem Total  : " << CSCHostInfo::getMemTotal() << endl;
    cout << "Mem Free   : " << CSCHostInfo::getMemFree() << endl;
    cout << "Swap Total : " << CSCHostInfo::getSwapTotal() << endl;
    cout << "Swap Free  : " << CSCHostInfo::getSwapFree() << endl;
    cout << "Disk Total : " << CSCHostInfo::getDiskTotal() << endl;
    cout << "Disk Free  : " << CSCHostInfo::getDiskFree() << endl;
}

void testStartStopTimer()
{
    cout << " Test start/stopTimer() with wait()" << endl;
    double timeMeasured = 10.0e-10;
    string result;
    for (int key=1; key<10; key++) {
        timeMeasured = timeMeasured * 10; 
        CSCUtil::dblToEng(timeMeasured, "S", result);
        CSCUtil::startTimer(key);
        CSCUtil::wait(timeMeasured);
        CSCUtil::stopTimer(key, result);
    }
    cout << " Test start/stopTimer() with wait()" << endl;
    timeMeasured = 10.0e-10;
    for (int key=1; key<10; key++) {
        timeMeasured = timeMeasured * 10; 
        CSCUtil::dblToEng(timeMeasured, "S", result);
        CSCUtil::startTimer(key);
        CSCUtil::wait(timeMeasured);
        CSCUtil::stopTimer(key, result);
    }
    cout << " Test start/stopTimer() with wait()" << endl;
    timeMeasured = 9.9e-10;
    for (int key=1; key<10; key++) {
        timeMeasured = timeMeasured * 10; 
        CSCUtil::dblToEng(timeMeasured, "S", result);
        CSCUtil::startTimer(key);
        CSCUtil::wait(timeMeasured);
        CSCUtil::stopTimer(key, result);
    }
    cout << " Test start/stopTimer() with wait()" << endl;
    timeMeasured = 9.9e-10;
    for (int key=1; key<10; key++) {
        timeMeasured = timeMeasured * 10; 
        CSCUtil::dblToEng(timeMeasured, "S", result);
        CSCUtil::startTimer(key);
        CSCUtil::wait(timeMeasured);
        CSCUtil::stopTimer(key, result);
    }
    cout << " Test nested start/stopTimer() to see the overhead" << endl;
    CSCUtil::startTimer(1);
    CSCUtil::wait(0.010);
    CSCUtil::startTimer(2);
    CSCUtil::wait(0.010);
    CSCUtil::startTimer(3);
    CSCUtil::wait(0.010);
    CSCUtil::stopTimer(3, "10mS");
    CSCUtil::stopTimer(2, "20mS with 1 nested overhead");
    CSCUtil::stopTimer(1, "30mS with 2 nested overhead");
}

int main(int argc, char *argv[])
{
    CSCTRACER_SETCLKRATE( CPU_SPEED ); // MHz

    CSCUtil cscUtil;
    string result;
    double value = -9.1234567890123456789012345;
    double retValue;
    int i;
    string strValue;
    string strResult, unit;

    // To test the dblToEng() & engToDbl()
    cout << "-----------------------------------------------------" << endl;
    cout << "Test dblToEng(double, string, string)" << endl;
    cout << "-----------------------------------------------------" << endl;
    for (i = 0; i< 30; i++) {
        cscUtil.dblToEng(value,  "Sec", result);
        cout << value << " (dblToEng) => " << result;
        strValue = result;
        retValue = cscUtil.engToDbl(strValue);
        cout << " (engToDbl) => " << retValue << endl;
        // if the value is different a lot, errors 
        if (fabs(retValue - value) > 0.001) {
            exit(1);
        }
        value = value * 0.1;
    }
    value = 9.1234567890123456789012345;
    double delta = 1.0;
    for (i = 0; i< 30; i++) {
        cscUtil.dblToEng(value,  "s", result);
        cout << value << " (dblToEng) => " << result;
        strValue = result;
        retValue = cscUtil.engToDbl(strValue);
        cout << " (engToDbl) => " << retValue << endl;
        // if the value is different a lot, errors 
        delta = delta * 10;
        if (fabs(retValue - value) > delta ) {
            exit(1);
        }
        delta = delta * 10;
        value = value * 10;
    }
    // more engToDbl testing
    strValue = "12abc23E+3us";
    try {
        retValue = cscUtil.engToDbl(strValue);
    } catch (CSCException &e) {
        cout << e.getMessage();
    }
    cout << "engToDbl( " << strValue << ") = " << retValue << endl;

    strValue = "abc123E+3us";
    try {
        retValue = cscUtil.engToDbl(strValue);
    } catch (CSCException &e) {
        cout << e.getMessage();
    }
    cout << "engToDbl( " << strValue << ") = " << retValue << endl;

    strValue = "1,230.5ms";
    try {
        retValue = cscUtil.engToDbl(strValue);
    } catch (CSCException &e) {
        cout << e.getMessage();
    }
    cout << "engToDbl( " << strValue << ") = " << retValue << endl;

    strValue = "1230.5mSeconds";
    try {
        retValue = cscUtil.engToDbl(strValue);
    } catch (CSCException &e) {
        cout << e.getMessage() << endl;
    }
    cout << "engToDbl( " << strValue << ") = " << retValue << endl;

    // test convert 0 to engineering notation 
    value = 0.0; // 0us
    unit = "sec";
    cscUtil.dblToEng(value , unit, strResult);
    cout << value << " (dblToEng) => " << strResult;
    retValue = cscUtil.engToDbl(strResult);
    cout << " (engToDbl) => " << retValue << endl;

    value = 0.0002;
    cscUtil.dblToEng(value , unit, strResult);
    cout << value << " (dblToEng) => " << strResult;
    retValue = cscUtil.engToDbl(strResult);
    cout << " (engToDbl) => " << retValue << endl;

    string valStr;
    valStr = "0.35";
    cout << "value = " << valStr;
    retValue = cscUtil.engToDbl(valStr);
    cout << " (engToDbl) => " << retValue << endl;

    valStr = "0.35Hz";
    cout << "value = " << valStr;
    retValue = cscUtil.engToDbl(valStr);
    cout << " (engToDbl) => " << retValue << endl;


    // test dblToEng with displayResolution
    cout << "-----------------------------------------------------" << endl;
    cout << "Test dblToEng(double, string, string, width, resolution)" << endl;
    cout << "-----------------------------------------------------" << endl;
    int width = 5;
    for (int res=-1; res >= -10; res--) {
        cout << "with width " << width << " and resolution " << res << endl;
        value = -9.1234567890123456789012345;
        for (i = 0; i< 10; i++) {
             cscUtil.dblToEng(value,  "A", result, width, res);
             cout << value << " (dblToEng) => " << result << endl;
             value = value * 0.1;
        }
        cout << "-----------------------------------------------------" << endl;
    }

    width = 8;
    for (int res=0; res <=10; res++) {
        value = 9.1234567890123456789012345;
        cout << "with width " << width << " and resolution " << res << endl;
        for (i = 0; i< 15; i++) {
            cscUtil.dblToEng(value,  "s", result, width, res);
            cout << value << " (dblToEng) => " << result << endl;
            value = value * 10;
        }
        cout << "-----------------------------------------------------" << endl;
    }

    // special case, out of range or 0 test
    cout << "out of range test with resolution" << endl;
    value = -6.10294656e-7;
    cscUtil.dblToEng(value,  "s", result, 5, -8);
    cout << value << " (dblToEng) with width 5 and res -8 => " << result << endl;

    value = 3.125e29;
    cscUtil.dblToEng(value,  "s", result, 5, -100);
    cout << value << " (dblToEng) with width 5 and res -100 => " << result << endl;
    value = 3.125e-29;
    cscUtil.dblToEng(value,  "s", result, 5, -100);
    cout << value << " (dblToEng) with width 5 and res -100 => " << result << endl;
    value = 0.0;
    cscUtil.dblToEng(value,  "s", result, 5, -100);
    cout << value << " (dblToEng) with width 5 and res -100 => " << result << endl;
    value = -0.0;
    cscUtil.dblToEng(value,  "s", result, 5, -100);
    cout << value << " (dblToEng) with width 5 and res -100 => " << result << endl;
    value = 4000000;
    cscUtil.dblToEng(value,  "s", result, 8, 0);
    cout << value << " (dblToEng) with width 8 and res 0 => " << result << endl;
    value = 4000000;
    cscUtil.dblToEng(value,  "s", result, 8, 3);
    cout << value << " (dblToEng) with width 8 and res 3 => " << result << endl;
    value = 123.1234567890;
    cscUtil.dblToEng(value,  "s", result, 9, -5);
    cout << value << " (dblToEng) with width 9 and res -5 => " << result << endl;
    value = 123456.1234567890;
    cscUtil.dblToEng(value,  "s", result, 9, -5);
    cout << value << " (dblToEng) with width 9 and res -5 => " << result << endl;

#if 0 
    // test the wait
    CSCUtilImpl::DMD_wait(10.0e-6);
#ifdef CSC_BENCHMARK_EN
    double wait = 1;
    for (i = 1; i<100; i++) {
        cout << "wait(" << wait << "us):" ;
        CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
        CSCUtilImpl::DMD_wait(i * 1.0e-6);
        CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
        wait = i;
    }
    CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait(1ms)" );
    CSCUtilImpl::DMD_wait(1.0e-3);
    CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait(1ms)", "" );

    CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait(10ms)" );
    CSCUtilImpl::DMD_wait(10.0e-3);
    CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait(10ms)", "" );

    CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait(50ms)" );
    CSCUtilImpl::DMD_wait(50.0e-3);
    CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait(50ms)", "" );

    CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait(100ms)" );
    CSCUtilImpl::DMD_wait(100.0e-3);
    CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait(100ms)", "" );
#endif 
#endif
    unsigned long long startTick;
    unsigned long long endTick;

    // test the wait
    //let the system calibrate
    //startTick = CSCUtilImpl::getNanoSecTime();
    CSCTracer::TimeStart( "Calibration" );
    CSCUtil::wait(1.0e-6);
    CSCTracer::TimeEnd( "Calibration", "" );
    //endTick = CSCUtilImpl::getNanoSecTime();
    //cout << "Calibration & wait for 1us takes " << (endTick-startTick) << " CPU ticks."<< endl;
    //For 1us wait
#if 0
    cout << "Characterizing wait functions for 1 us" << endl;
    cout << "Measure CSCUtil::wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtil::wait(1.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "cscUtil::wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }

    cout << "Measure CSCUtilImpl::DMD_wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtilImpl::DMD_wait(1.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "CSCUtilImpl::DMD_wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }
    //#endif
    cout << "Measure CSCUtilImpl::DMD_wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtilImpl::DMD_wait(1.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "CSCUtilImpl::DMD_wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }

    //For 10us wait
    cout << "Characterizing wait functions for 10 us" << endl;
    //#if 0
    cout << "Measure CSCUtil::wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtil::wait(10.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "cscUtil::wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }

    cout << "Measure CSCUtilImpl::DMD_wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtilImpl::DMD_wait(10.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "CSCUtilImpl::DMD_wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }
    //#endif
    cout << "Measure CSCUtilImpl::DMD_wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtilImpl::DMD_wait(10.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "CSCUtilImpl::DMD_wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }


    //For 100us wait
    cout << "Characterizing wait functions for 100 us" << endl;
    //#if 0 
   cout << "Measure CSCUtil::wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtil::wait(100.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "cscUtil::wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }

    cout << "Measure CSCUtilImpl::DMD_wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtilImpl::DMD_wait(100.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "CSCUtilImpl::DMD_wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }
    //#endif

    cout << "Measure CSCUtilImpl::DMD_wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtilImpl::DMD_wait(100.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "CSCUtilImpl::DMD_wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }

    //For 1000us wait
    cout << "Characterizing wait functions for 1000 us" << endl;
    //#if 0
    cout << "Measure CSCUtil::wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtil::wait(1000.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "cscUtil::wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }

    cout << "Measure CSCUtilImpl::DMD_wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtilImpl::DMD_wait(1000.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "CSCUtilImpl::DMD_wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }
#endif
    cout << "Characterizing wait functions for 1000 us" << endl;
    cout << "Measure CSCUtilImpl::DMD_wait()" << endl;
    for (i = 1; i<10000; i++) {
      //cout << "wait(" << wait << "us):" ;
      //CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait()" );
      startTick = CSCUtilImpl::getNanoSecTime();
      //CSCUtilImpl::DMD_wait(i * 1.0e-6);
      //CSCUtilImpl::DMD_wait(1.0e-6);
      CSCUtilImpl::DMD_wait(1000.0e-6);
      endTick = CSCUtilImpl::getNanoSecTime();
      cout << "CSCUtilImpl::DMD_wait():     " << (endTick-startTick) << endl;
      //CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait()", "" );
      //CSCTracer::TimeEnd( "CSCUtilImpl::DMD_wait()", "" );
      //wait = i;
    }

    CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait(1ms)" );
    CSCUtilImpl::DMD_wait(1.0e-3);
    CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait(1ms)", "" );

    CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait(10ms)" );
    CSCUtilImpl::DMD_wait(10.0e-3);
    CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait(10ms)", "" );

    CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait(50ms)" );
    CSCUtilImpl::DMD_wait(50.0e-3);
    CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait(50ms)", "" );

    CSCTRACER_TMRSTART( "CSCUtilImpl::DMD_wait(100ms)" );
    CSCUtilImpl::DMD_wait(100.0e-3);
    CSCTRACER_TMREND( "CSCUtilImpl::DMD_wait(100ms)", "" );
    //#endif    


    testEnv();

    testHostInfo();

    testStartStopTimer();

    cout << "DONE" << endl;

}




