/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "include/thor.h"
#include "thor_driver/Thor/thor.h"

using namespace UTL;
using namespace LTXC;

BoolM Thor::Initialize()
{
    return ThorRF::getInstance()->Initialize();
}

void Thor::Source(const ThorPortS &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const FloatS &pulseWidth)
{
    ThorRF::getInstance()->Source(sourcePort, rfSourceLevel, rfFreq, pulseWidth);
}

void Thor::SourceTwoTones(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const FloatM &level2, const FloatS &freq2)
{
    ThorRF::getInstance()->SourceTwoTones(sourcePort, level1, freq1, level2, freq2);
}

void Thor::SourceMod(const ThorPortS &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const StringS &waveName, const FloatM1D &iData, const FloatM1D &qData, const FloatS &sampleRate, const UnsignedS &loop, const StringS &syncRef)
{
    ThorRF::getInstance()->SourceMod(sourcePort, rfSourceLevel, rfFreq, waveName, iData, qData, sampleRate, loop, syncRef);
}

void Thor::SourceTwoTonesCWMod(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &syncRef)
{
    ThorRF::getInstance()->SourceTwoTonesCWMod(sourcePort, level1, freq1, waveName1, iData1, qData1, sampleRate1, loop1, level2, freq2, syncRef);
}

void Thor::SourceTwoTonesMod(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &waveName2, const FloatM1D &iData2, const FloatM1D &qData2, const FloatS& sampleRate2, const UnsignedS &loop2, const StringS &syncRef)
{
    ThorRF::getInstance()->SourceTwoTonesMod(sourcePort, level1, freq1, waveName1, iData1, qData1, sampleRate1, loop1, level2, freq2, waveName2, iData2, qData2, sampleRate2, loop2, syncRef);
}

FloatM Thor::Measure(const ThorPortS &measurePort, const ThorMeasureTypeS &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &resBW, const UnsignedS &average, RFDataModeS dataMode, FloatM1D &timeDomain)
{
    return ThorRF::getInstance()->Measure(measurePort, measType, rfMeasureLevel, rfFreq, resBW, average, dataMode, timeDomain);
}

FloatM1D Thor::MeasureUser(const ThorPortS &measurePort, const ThorMeasureTypeS &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &LOOffset, const FloatS &sampleRate, const UnsignedS &samples, const UnsignedS &average, RFDataModeS dataMode, const StringS &syncRef)
{
    return ThorRF::getInstance()->MeasureUser(measurePort, measType, rfMeasureLevel, rfFreq, LOOffset, sampleRate, samples, average, dataMode, syncRef);
}

void Thor::Start(const PinM &trigPin, const StringS &syncRef)
{
    ThorRF::getInstance()->Start(trigPin, syncRef);
}

FloatM1D Thor::ReadTimeDomain()
{
    return ThorRF::getInstance()->ReadTimeDomain();
}

FloatM1D Thor::Measure1PortVector(const ThorPortS &thorPort, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, const FloatS &resBW, const UnsignedS &average)
{
    return ThorRF::getInstance()->Measure1PortVector(thorPort, rfMeasureLevel, rfFreq, resultType, resBW, average);
}

FloatM1D Thor::Measure2PortsVector(const ThorPortS &thorPort1, const ThorPortS &thorPort2, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, const FloatS &resBW, const UnsignedS &average)
{
    return ThorRF::getInstance()->Measure2PortsVector(thorPort1, thorPort2, rfMeasureLevel, rfFreq, resultType, resBW, average);
}

void Thor::CleanUp(const PinM &trigPin)

{
    ThorRF::getInstance()->CleanUp(trigPin);
}


void Thor::ShutDown()
{
    ThorRF::getInstance()->ShutDown();
}

Thor THOR;

