///////////////////////////////////////////////////////////////////
// Name:          ModDemodIQCorrection.cpp
// Purpose:       IQ Correction Interface
// Author:        James Kondel
// Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Sep 26, 2014   Created
///////////////////////////////////////////////////////////////////
#include "UTL_ModDemodIQCorrection.h"
#include "UTL_ModDemodIQCorrectionManager.h"
#include <stdio.h>


namespace UTL {
    namespace APPS {

IqCorrector::IqCorrector(std::string implementationName)
{

    //  printf("Name = %s\n", implementationName.c_str());
    m_implName = implementationName;
}

IqCorrector &IqCorrector::operator=(const IqCorrector &that)
{
    m_implName = that.m_implName;

    return *this;
}
IqCorrector::IqCorrector(const IqCorrector &that) { *this = that; }

IqCorrector::~IqCorrector()
{
    // printf("~IqCorrector\n");
}
std::string IqCorrector::GetName() { return (m_implName); }

void IqCorrector::ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter,
                                  const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode,
                                  const StringS &waveName)
{

    //  printf("Nothing To Do here\n");
}
BoolS IqCorrector::RequiresWaveformPerCenterFreq() { return (false); }

SimpleCorrector::SimpleCorrector(const SimpleCorrector &that)
    : IqCorrector(that)
{
    *this = that;
};

IqCorrectorRegistrar::IqCorrectorRegistrar(std::string implementationName) { m_implName = implementationName; }
IqCorrectorRegistrar::~IqCorrectorRegistrar()
{
    // printf("Cleanup all %s\n", m_implName.c_str());
    IqCorrectorManager::getInstance()->MarkDirty(m_implName);
}

    }; // namespace APPS
};     // namespace UTL         
