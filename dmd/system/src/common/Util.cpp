//*****************************************************************************
//
//  $Workfile: Util.cpp $
//
//-----------------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
// All rights reserved
//
// Description: 
// This class is cscUtil implementation
//
//
// @Author: Regine Tai
// @Version:
//*****************************************************************************
#include "Util.h"
#include "CSCGenericException.h"
#include "CpuTickTime.h"
//#include "TstExecCmdManager.h"
//#include "TstExecCmd.h"
//#include "TstExecTimerOn.h"

#include <iostream>
#if !defined(_MSC_VER)
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include "OutputImpl.h"
#endif

#include "cosmlib/time/MicroSecDelay.h"

#include <cstring>
#include <cstdlib>

#define UTIL_TIMER_OK 0
#define TIMER_ACTION_WRONG -1

using namespace std;
using LTXC::Cosmos::MicroSecDelay;

//##ModelId=3F721BBC011D
void CSCUtil::dblToEng(
    const double          value,
    const string    &unit,
    string          &sResult)
{
    double absValue;
    double resultValue;
    char unitScale = ' ';
    char resultStr[256];

    memset(resultStr, 0, sizeof(resultStr));   

    absValue = (value >= 0) ? value : -value;
    
    if (absValue < 1.0e-24) {
        // check if it is zero
        if (value == 0.0) {
            sprintf(resultStr, "%5.3f%c%s", value, ' ', unit.c_str());
            sResult = resultStr;
            return;
        }
        // out of range
        //sprintf(resultStr, "%s%s","*.***", unit);
        sprintf(resultStr, "%5.3e%s", value, unit.c_str());
    } else if (absValue < 9.999e-24) {  // yocto-
        resultValue = absValue * 1.0e24;
        unitScale = 'y';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e-24) {
        resultValue = absValue * 1.0e24;
        unitScale = 'y';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e-24) {
        resultValue = absValue * 1.0e24;
        unitScale = 'y';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e-21) {  // zepto-
        resultValue = absValue * 1.0e21;
        unitScale = 'z';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e-21) {
        resultValue = absValue * 1.0e21;
        unitScale = 'z';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e-21) {
        resultValue = absValue * 1.0e21;
        unitScale = 'z';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e-18) {  // atto-
        resultValue = absValue * 1.0e18;
        unitScale = 'a';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e-18) {
        resultValue = absValue * 1.0e18;
        unitScale = 'a';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e-18) {
        resultValue = absValue * 1.0e18;
        unitScale = 'a';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e-15) {  // femto-
        resultValue = absValue * 1.0e15;
        unitScale = 'f';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e-15) {
        resultValue = absValue * 1.0e15;
        unitScale = 'f';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e-15) {
        resultValue = absValue * 1.0e15;
        unitScale = 'f';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e-12) {  // pico-
        resultValue = absValue * 1.0e12;
        unitScale = 'p';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e-12) {
        resultValue = absValue * 1.0e12;
        unitScale = 'p';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e-12) {
        resultValue = absValue * 1.0e12;
        unitScale = 'p';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e-9) {  // nano-
        resultValue = absValue * 1.0e9;
        unitScale = 'n';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e-9) {
        resultValue = absValue * 1.0e9;
        unitScale = 'n';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e-9) {
        resultValue = absValue * 1.0e9;
        unitScale = 'n';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e-6) {  // micro-
        resultValue = absValue * 1.0e6;
        unitScale = 'u';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e-6) {
        resultValue = absValue * 1.0e6;
        unitScale = 'u';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e-6) {
        resultValue = absValue * 1.0e6;
        unitScale = 'u';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e-3) { // milli-
        resultValue = absValue * 1.0e3;
        unitScale = 'm';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e-3) {
        resultValue = absValue * 1.0e3;
        unitScale = 'm';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e-3) {
        resultValue = absValue * 1.0e3;
        unitScale = 'm';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999) {   // none-
        resultValue = absValue;
        unitScale = ' ';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99) {
        resultValue = absValue;
        unitScale = ' ';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9) {
        resultValue = absValue;
        unitScale = ' ';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e3) {  // kilo-
        resultValue = absValue * 1.0e-3;
        unitScale = 'k';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e3) {
        resultValue = absValue * 1.0e-3;
        unitScale = 'k';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e3) {
        resultValue = absValue * 1.0e-3;
        unitScale = 'k';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e6) {  // mega-
        resultValue = absValue * 1.0e-6;
        unitScale = 'M';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e6) {
        resultValue = absValue * 1.0e-6;
        unitScale = 'M';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e6) {
        resultValue = absValue * 1.0e-6;
        unitScale = 'M';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e9) {  // giga-
        resultValue = absValue * 1.0e-9;
        unitScale = 'G';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e9) {
        resultValue = absValue * 1.0e-9;
        unitScale = 'G';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e9) {
        resultValue = absValue * 1.0e-9;
        unitScale = 'G';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e12) {  // tera-
        resultValue = absValue * 1.0e-12;
        unitScale = 'T';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e12) {
        resultValue = absValue * 1.0e-12;
        unitScale = 'T';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e12) {
        resultValue = absValue * 1.0e-12;
        unitScale = 'T';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e15) {  // peta-
        resultValue = absValue * 1.0e-15;
        unitScale = 'P';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e15) {
        resultValue = absValue * 1.0e-15;
        unitScale = 'P';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e15) {
        resultValue = absValue * 1.0e-15;
        unitScale = 'P';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e18) {  // exa-
        resultValue = absValue * 1.0e-18;
        unitScale = 'E';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e18) {
        resultValue = absValue * 1.0e-18;
        unitScale = 'E';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e18) {
        resultValue = absValue * 1.0e-18;
        unitScale = 'E';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e21) {  // zetta-
        resultValue = absValue * 1.0e-21;
        unitScale = 'Z';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e21) {
        resultValue = absValue * 1.0e-21;
        unitScale = 'Z';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e21) {
        resultValue = absValue * 1.0e-21;
        unitScale = 'Z';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 9.999e24) {  // yotta-
        resultValue = absValue * 1.0e-24;
        unitScale = 'Y';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.3f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 99.99e24) {
        resultValue = absValue * 1.0e-24;
        unitScale = 'Y';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.2f%c%s", resultValue, unitScale, unit.c_str());
    } else if (absValue < 999.9e24) {
        resultValue = absValue * 1.0e-24;
        unitScale = 'Y';            
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%5.1f%c%s", resultValue, unitScale, unit.c_str());
    } else {
        // out of range
        //sprintf(resultStr, "%s%s","*.***", unit.c_str());
        sprintf(resultStr, "%5.3e%s", value, unit.c_str());
    }

    sResult = resultStr;
}

#if 0
//##ModelId=40AD4F4D035B
void CSCUtil::dblToEngPrecise(
    double value,
    char   *unit,
    char   *resultStr)
{
    double absValue;
    double resultValue;
    char unitScale;

    absValue = (value >= 0) ? value : -value;

    if (absValue < 1.0e-14) {
        if (value >= -0.1e-15 && value <= 0.1e-15) {
            sprintf(resultStr, "%10.7f%c%s", value, ' ', unit);
            return;
        }
        // out of range
        //sprintf(resultStr, "%s%s","*.***", unit);
        sprintf(resultStr, "%10.7e%s", value, unit);
        return;
    } else if (absValue < 9.999e-12) {
        resultValue = absValue * 1.0e12;
        unitScale = 'p';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 99.99e-12) {
        resultValue = absValue * 1.0e12;
        unitScale = 'p';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 999.9e-12) {
        resultValue = absValue * 1.0e12;
        unitScale = 'p';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 9.999e-9) {
        resultValue = absValue * 1.0e9;
        unitScale = 'n';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 99.99e-9) {
        resultValue = absValue * 1.0e9;
        unitScale = 'n';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 999.9e-9) {
        resultValue = absValue * 1.0e9;
        unitScale = 'n';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 9.999e-6) {
        resultValue = absValue * 1.0e6;
        unitScale = 'u';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 99.99e-6) {
        resultValue = absValue * 1.0e6;
        unitScale = 'u';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 999.9e-6) {
        resultValue = absValue * 1.0e6;
        unitScale = 'u';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 9.999e-3) {
        resultValue = absValue * 1.0e3;
        unitScale = 'm';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 99.99e-3) {
        resultValue = absValue * 1.0e3;
        unitScale = 'm';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 999.9e-3) {
        resultValue = absValue * 1.0e3;
        unitScale = 'm';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 9.999) {
        resultValue = absValue;
        unitScale = ' ';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 99.99) {
        resultValue = absValue;
        unitScale = ' ';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 999.9) {
        resultValue = absValue;
        unitScale = ' ';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 9.999e3) {
        resultValue = absValue * 1.0e-3;
        unitScale = 'k';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 99.99e3) {
        resultValue = absValue * 1.0e-3;
        unitScale = 'k';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 999.9e3) {
        resultValue = absValue * 1.0e-3;
        unitScale = 'k';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 9.999e6) {
        resultValue = absValue * 1.0e-6;
        unitScale = 'M';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 99.99e6) {
        resultValue = absValue * 1.0e-6;
        unitScale = 'M';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 999.9e6) {
        resultValue = absValue * 1.0e-6;
        unitScale = 'M';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 9.999e9) {
        resultValue = absValue * 1.0e-9;
        unitScale = 'G';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 99.99e9) {
        resultValue = absValue * 1.0e-9;
        unitScale = 'G';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 999.9e9) {
        resultValue = absValue * 1.0e-9;
        unitScale = 'G';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else if (absValue < 999.9e12) {
        resultValue = absValue * 1.0e-12;
        unitScale = 'T';
        resultValue = (value >= 0.0) ? resultValue : -resultValue;
        sprintf(resultStr, "%10.7f%c%s", resultValue, unitScale, unit);
    } else {
        // out of range
        //sprintf(resultStr, "%s%s","*.***", unit);
        sprintf(resultStr, "%10.7e%s", value, unit);
    }

}

void CSCUtil::dblToEngPrecise(
    double   value,
    string   &unit,
    string   &sResult)
{
    char resultStr[256];
    memset(resultStr, 0, sizeof(resultStr));   
    dblToEngPrecise(value, const_cast<char*>(unit.c_str()), resultStr);
    sResult = resultStr;
}

#endif 


//##ModelId=407754F103A1
#if !defined(_MSC_VER)
namespace { // CR129090: use homebrew ticker instead of gettimeofday()
  // Read the CPU's time-stamp counter. This counts raw CPU clock cycle ticks.
  inline unsigned long long rdtsc() {
      unsigned long long ticks = LTXC::Cosmos::CpuTickTime::readCpuClockCount();  // 32_to_64_porting
      return ticks;
    /*
    unsigned int a, d;

    __asm__ volatile("rdtsc" : "=a" (a), "=d" (d));
    return ((unsigned long long) a) | (((unsigned long long) d) << 32);
    */
  }
}

void CSCUtil::wait(double seconds)
{
  // Calculate when we need to finish (the "end" time).
  unsigned long long start = rdtsc();
  static double ticksPerSecond = LTXC::Cosmos::CpuTickTime::getTickRate();

  unsigned long long end = start + (unsigned long long)(seconds * ticksPerSecond);

  // First of all, wait for whole seconds.
  if (seconds >= 1)
    sleep((int)seconds);

  unsigned long long current = rdtsc();
  if (current >= end)
    return;

  // Now wait for microseconds, as long as it is longer than the
  // thread timeslice of the OS (which is 20 milliseconds).
  seconds = (end - current) / ticksPerSecond;
  if (seconds >= 20e-3)
    usleep((unsigned int)(seconds * 1000000.0));

  // Finally, do a busy loop for the remaining time.
  // For short delays it is important that we do a busy loop and
  // do not call sleep or usleep which will yield the thread to
  // another process (and so may take a very very long time).
  do
  {
    current = rdtsc();
  }
  while (current < end);
}


// Gets the current time in nano-seconds.

unsigned long long CSCUtil::getNanoSecTime()
{
	struct timespec now;
	clock_getres(CLOCK_REALTIME, &now);

	return (unsigned long long)now.tv_sec * 1000000000ULL + now.tv_nsec;
}

#endif



CSCUtil::CSCUtil()
{
    // empty
}

CSCUtil::~CSCUtil()
{
    //empty
}

bool CSCUtil::m_isTimerTurnOn = true;
std::map<signed int, long long> CSCUtil::m_timerMap;


